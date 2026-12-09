// Keep One HP -- hold every hostile monster at one drop of HP so nothing dies.
//
// The floor is the game's own HP lock (AliveProperty.AddLockHpData), the same
// mechanism the built-in kill aura uses to keep a target alive. Because the lock
// belongs to the target rather than to a damage call, every damage source keeps
// the target alive: our attacks, teammates, and monsters fighting each other.
//
// The lock band is expressed in ten-thousandths of the maximum HP. The floor is
// the smallest unit the game accepts and is never zero, so a locked target can be
// beaten down to one unit and no further.

#include "cabbird/plugin_support/feature_hotkeys.hpp"
#include "cabbird/plugin_support/native_runtime.hpp"

#include "cabbird/sdk/config_save_queue.hpp"
#include "cabbird/sdk/cpp.hpp"
#include "cabbird/sdk/localization.hpp"
#include "cabbird/sdk/services/il2cpp.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <map>
#include <mutex>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {
using namespace cabbird::sdk;
using cabbird::plugins::native::Require;
using Object = CabbirdIl2CppObjectV1;
using Class = CabbirdIl2CppClassV1;
using Runtime = cabbird::plugins::native::Runtime;
using Clock = std::chrono::steady_clock;

constexpr auto kSettingsId = "keep-one-hp-settings";
// Every field except `enabled` is optional so a document written by the first
// release keeps loading after the filter and interval settings were added.
constexpr const char* kSchema = R"({"type":"object","additionalProperties":false,"required":["enabled"],"properties":{"enabled":{"type":"boolean"},"interval":{"type":"integer","minimum":10,"maximum":5000},"excludeBoss":{"type":"boolean"},"onlyFlash":{"type":"boolean"},"onlyColor":{"type":"boolean"},"onlyColorful":{"type":"boolean"}}})";

constexpr std::uint32_t kMinimumInterval = 10, kMaximumInterval = 5000, kDefaultInterval = 300;

// Managed identities. Only full-name/type/size validated metadata is used; this
// plugin carries no offset profile of its own.
constexpr const char* kManager = "Lens.Gameplay.Modules.BigWorld.EntityManager";
constexpr const char* kHandle = "Lens.Gameplay.Modules.BigWorld.EntityHandle";
constexpr const char* kEntity = "Lens.Gameplay.Modules.BigWorld.Entity";
constexpr const char* kData = "Lens.Gameplay.Modules.BigWorld.BaseData";
constexpr const char* kAliveProperty = "Lens.Gameplay.Modules.BigWorld.AliveProperty";
constexpr const char* kEntityType = "Lens.Gameplay.Modules.BigWorld.EEntityType";
constexpr const char* kCampType = "Lens.Gameplay.Modules.BigWorld.ECampType";
constexpr const char* kAliveState = "Lens.Gameplay.Modules.BigWorld.EEntityAliveState";
constexpr const char* kSpecialType = "Lens.Gameplay.Modules.BigWorld.EMonsterSpecialType";
constexpr const char* kMonsters =
    "System.Collections.Generic.List<Lens.Gameplay.Modules.BigWorld.EntityHandle>";
constexpr const char* kInt = "System.Int32";

// HP lock band in ten-thousandths of the maximum HP.
constexpr std::int32_t kFloor = 1;
constexpr std::int32_t kCeiling = 10000;

struct Settings {
    int enabled{};
    std::uint32_t interval{kDefaultInterval};
    int excludeBoss{};
    int onlyFlash{};
    int onlyColor{};
    int onlyColorful{};
    bool operator==(const Settings&) const = default;
};

// EMonsterSpecialType, resolved by name: Normal / Color / Flash / FlashAndColor /
// Colorful / FlashAndColorful.
struct Rarity {
    std::int32_t color{}, flash{}, flash_color{}, colorful{}, flash_colorful{};
};
struct Held {
    std::int32_t entity{};
    std::int32_t version{};
    std::int32_t lock{};
    bool total{};
};
struct State {
    std::map<std::int32_t, Held> held;
    cabbird::plugins::native::Cache cache;
    bool enums_ready{};
    std::int32_t alive{};
    std::int32_t boss{};
    std::set<std::int32_t> kinds;
    std::set<std::int32_t> camps;
    Rarity rarity;
};
struct PassRequest {
    State* state{};
    Settings settings{};
};

const CabbirdCoreServiceV1* g_core{};
const CabbirdUiServiceV1* g_ui{};
const CabbirdIl2CppServiceV2* g_il2cpp{};
const CabbirdConfigServiceV1* g_config{};
const CabbirdJsonServiceV1* g_json{};
cabbird::sdk::Localizer g_text;
cabbird::sdk::ConfigSaveQueue g_save;
cabbird::plugins::FeatureHotkeys g_hotkeys;
State g_state;
std::mutex g_lock;
Settings g_settings;   // desired, persisted
Settings g_effective;  // applied this frame (a held hotkey may override it)
std::atomic_bool g_running{};
std::atomic<std::uint32_t> g_locked{};
std::atomic_bool g_failed{};
bool g_applied{};
Clock::time_point g_next_pass{};
std::mutex g_status_mutex;
std::string g_status;

CabbirdStatusV1 Status(std::uint32_t code) { return {code, 0, {}}; }
CabbirdStatusV1 Success() { return Status(CABBIRD_STATUS_V1_OK); }
void Publish(const char* key, const char* fallback, std::string_view detail = {}) {
    try {
        const std::string_view values[]{detail};
        auto text = g_text.Format(key, fallback, values);
        std::scoped_lock lock(g_status_mutex);
        if (g_status == text) return;
        g_status = std::move(text);
        if (g_core && g_core->log)
            g_core->log(g_core->user, CABBIRD_CORE_LOG_LEVEL_V1_WARNING, StringView(g_status));
    } catch (...) {}
}
std::string StatusDetail(CabbirdStatusV1 status) {
    const auto code = std::to_string(status.code);
    const std::string message = status.message.data
        ? std::string(status.message.data, status.message.size) : std::string{};
    const std::string_view values[]{code, message};
    return g_text.Format("status.detail", "code {0}: {1}", values);
}
CabbirdByteSpanV1 Bytes(std::string_view text) {
    return {reinterpret_cast<const std::uint8_t*>(text.data()), text.size()};
}
struct JsonNode {
    CabbirdGenerationHandleV1 handle{};
    ~JsonNode() { if (handle.id && g_json) static_cast<void>(g_json->release(g_json->user, handle)); }
};

// ---------------------------------------------------------------------------
// Managed access (Game thread only, inside one with_runtime callback)
// ---------------------------------------------------------------------------

Class* ClassOf(Runtime& r, Object* object) { return r.Api().v1.il2cpp_object_get_class(object); }

Object* Property(Runtime& r, Object* object, const char* name, const char* type) {
    const std::string getter = std::string("get_") + name;
    return r.Invoke(r.Method(ClassOf(r, object), getter.c_str(), type), object);
}
template <class T>
T Get(Runtime& r, Object* object, const char* name, const char* type) {
    return r.Value<T>(Property(r, object, name, type), type);
}

Object* DataOf(Runtime& r, Object* handle) {
    if (!handle) return nullptr;
    if (!r.Value<bool>(r.Invoke(r.Method(ClassOf(r, handle), "IsValid", "System.Boolean"), handle)))
        return nullptr;
    auto* entity = r.Invoke(r.Method(ClassOf(r, handle), "get_entity", kEntity), handle);
    if (!entity) return nullptr;
    auto* data = r.Ref(entity, "data", "@ref");
    Require(!data || r.Is(data, r.Class(kData)), "entity data reference type mismatch");
    return data;
}

bool EntityDead(Runtime& r, std::int32_t entity) {
    auto value = entity;
    return r.Value<bool>(r.Invoke(
        r.Method(kManager, "IsEntityDead", "System.Boolean", {kInt}, true), nullptr, {&value}));
}

// Resolves the entity/camp/alive/special enumerators once. A miss stops the pass
// instead of guessing numeric values: an unknown enum would either lock allies or
// nothing at all.
void ResolveEnums(Runtime& r, State& state) {
    if (state.enums_ready) return;
    state.alive = r.Enum(kAliveState, "Alive");
    state.boss = r.Enum(kEntityType, "KiBoBoss");
    for (const char* name : {"Monster", "KiBoMonster", "KiBoBoss"})
        state.kinds.insert(r.Enum(kEntityType, name));
    for (const char* name : {"Monster", "Monster2"})
        state.camps.insert(r.Enum(kCampType, name));
    state.rarity.color = r.Enum(kSpecialType, "Color");
    state.rarity.flash = r.Enum(kSpecialType, "Flash");
    state.rarity.flash_color = r.Enum(kSpecialType, "FlashAndColor");
    state.rarity.colorful = r.Enum(kSpecialType, "Colorful");
    state.rarity.flash_colorful = r.Enum(kSpecialType, "FlashAndColorful");
    state.enums_ready = true;
}

// True when the selected variant filters accept this monster. An empty selection
// means "lock every variant".
bool VariantAllowed(const State& state, std::int32_t special, const Settings& settings) {
    const bool any = settings.onlyFlash != 0 || settings.onlyColor != 0 || settings.onlyColorful != 0;
    if (!any) return true;
    const bool flash = special == state.rarity.flash || special == state.rarity.flash_color ||
        special == state.rarity.flash_colorful;
    const bool color = special == state.rarity.color || special == state.rarity.flash_color;
    const bool colorful = special == state.rarity.colorful || special == state.rarity.flash_colorful;
    return (settings.onlyFlash != 0 && flash) || (settings.onlyColor != 0 && color) ||
        (settings.onlyColorful != 0 && colorful);
}

void Unlock(Runtime& r, const Held& held) noexcept {
    try {
        auto id = held.entity;
        auto* handle = r.Invoke(r.Method(kManager, "GetEntity", kHandle, {kInt}, true), nullptr, {&id});
        auto* data = DataOf(r, handle);
        if (!data) return;
        auto* property = Property(r, data, "aliveProperty", kAliveProperty);
        if (!property) return;
        auto lock = held.lock;
        r.Invoke(r.Method(ClassOf(r, property), "RemoveLockHpData", "System.Void", {kInt}),
            property, {&lock});
    } catch (...) {
        // The target may already be gone or recycled; its lock dies with it.
    }
}

// Locks every live hostile monster that passes the filters at the HP floor, and
// releases locks whose target left, changed identity, or no longer qualifies.
CabbirdStatusV1 CABBIRD_CALL LockPass(void* raw, const CabbirdIl2CppApiV2* api) noexcept {
    auto& request = *static_cast<PassRequest*>(raw);
    auto& state = *request.state;
    const auto settings = request.settings;
    try {
        if (!api || api->struct_size < sizeof(*api) || api->api_version != 2)
            return Status(CABBIRD_STATUS_V1_UNAVAILABLE);
        Runtime r(*api, &state.cache);
        ResolveEnums(r, state);

        std::map<std::int32_t, Held> live;
        auto* list = r.Invoke(r.Method(kManager, "GetAllMonsters", kMonsters, {}, true));
        for (auto* handle : r.Items(list)) {
            try {
                auto* data = DataOf(r, handle);
                if (!data) continue;
                const auto kind = Get<std::int32_t>(r, data, "entityType", kEntityType);
                if (state.kinds.count(kind) == 0) continue;
                if (settings.excludeBoss != 0 && kind == state.boss) continue;
                if (state.camps.count(Get<std::int32_t>(r, data, "campType", kCampType)) == 0) continue;
                if (Get<std::int32_t>(r, data, "aliveState", kAliveState) != state.alive) continue;
                // The variant getter is only touched while a variant filter is active,
                // so a data class without it cannot silently stop the whole pass.
                if (settings.onlyFlash != 0 || settings.onlyColor != 0 || settings.onlyColorful != 0) {
                    std::int32_t special{};
                    try {
                        special = Get<std::int32_t>(r, data, "SpecialTypeParam", kSpecialType);
                    } catch (...) {
                        continue;
                    }
                    if (!VariantAllowed(state, special, settings)) continue;
                }
                const auto entity = Get<std::int32_t>(r, data, "entityId", kInt);
                if (entity <= 0 || EntityDead(r, entity)) continue;
                const auto version = Get<std::int32_t>(r, data, "version", kInt);
                if (const auto found = state.held.find(entity);
                    found != state.held.end() && found->second.version == version) {
                    live.emplace(entity, found->second);
                    continue;
                }
                auto* property = Property(r, data, "aliveProperty", kAliveProperty);
                if (!property) continue;
                // A multi-bar enemy must be locked on its total HP; a bar lock would
                // hold the first bar forever.
                const bool total = Get<std::int32_t>(r, property, "hpCount", kInt) > 1;
                auto lower = kFloor, upper = kCeiling;
                bool lock_total = total;
                const auto lock = r.Value<std::int32_t>(r.Invoke(
                    r.Method(ClassOf(r, property), "AddLockHpData", "System.Int32",
                        {kInt, kInt, "System.Boolean"}),
                    property, {&lower, &upper, &lock_total}));
                live[entity] = {entity, version, lock, total};
            } catch (...) {
                // One malformed target must not drop the whole pass.
            }
        }

        std::vector<Held> stale;
        for (const auto& [entity, held] : state.held) {
            const auto found = live.find(entity);
            if (found != live.end() && found->second.lock == held.lock) continue;
            stale.push_back(held);
        }
        for (const auto& held : stale) Unlock(r, held);
        state.held = std::move(live);
        g_locked.store(static_cast<std::uint32_t>(state.held.size()), std::memory_order_relaxed);
        return Success();
    } catch (const std::exception& error) {
        g_failed.store(true, std::memory_order_relaxed);
        try { Publish("status.failed", "Lock pass failed: {0}", error.what()); } catch (...) {}
        return Status(CABBIRD_STATUS_V1_FAILED);
    } catch (...) {
        g_failed.store(true, std::memory_order_relaxed);
        return Status(CABBIRD_STATUS_V1_FAILED);
    }
}

CabbirdStatusV1 CABBIRD_CALL ReleaseAll(void* raw, const CabbirdIl2CppApiV2* api) noexcept {
    auto& state = *static_cast<State*>(raw);
    try {
        if (!api || api->struct_size < sizeof(*api) || api->api_version != 2)
            return Status(CABBIRD_STATUS_V1_UNAVAILABLE);
        Runtime r(*api, &state.cache);
        for (const auto& item : state.held) Unlock(r, item.second);
        state.held.clear();
        g_locked.store(0, std::memory_order_relaxed);
        return Success();
    } catch (...) {
        return Status(CABBIRD_STATUS_V1_FAILED);
    }
}

// ---------------------------------------------------------------------------
// Settings
// ---------------------------------------------------------------------------

const char* Toggle(bool value) { return value ? "true" : "false"; }
// The caller holds g_lock.
void PersistLocked() {
    const std::string document =
        std::string("{\"enabled\":") + Toggle(g_settings.enabled != 0) +
        ",\"interval\":" + std::to_string(g_settings.interval) +
        ",\"excludeBoss\":" + Toggle(g_settings.excludeBoss != 0) +
        ",\"onlyFlash\":" + Toggle(g_settings.onlyFlash != 0) +
        ",\"onlyColor\":" + Toggle(g_settings.onlyColor != 0) +
        ",\"onlyColorful\":" + Toggle(g_settings.onlyColorful != 0) + "}";
    if (!g_save.Queue(document))
        Publish("settings.queue-failed", "Settings could not be queued for saving.");
}
void Persist() {
    std::scoped_lock guard(g_lock);
    PersistLocked();
}
std::uint32_t ClampInterval(std::uint32_t value) {
    return (std::max)(kMinimumInterval, (std::min)(value, kMaximumInterval));
}

void RestoreSettings() {
    std::size_t size{};
    std::uint32_t version{};
    auto status = g_config->read(g_config->user, StringView(kSettingsId), &version, {}, &size);
    if (status.code == CABBIRD_STATUS_V1_NOT_FOUND) return;
    if ((status.code != CABBIRD_STATUS_V1_OK && status.code != CABBIRD_STATUS_V1_BUFFER_TOO_SMALL) ||
        version != 1 || size == 0 || size > 4096)
        throw std::runtime_error(StatusDetail(status));
    std::vector<std::uint8_t> bytes(size);
    status = g_config->read(g_config->user, StringView(kSettingsId), &version,
        {bytes.data(), bytes.size()}, &size);
    if (status.code != CABBIRD_STATUS_V1_OK || version != 1 || size > bytes.size())
        throw std::runtime_error(StatusDetail(status));
    JsonNode document;
    status = g_json->parse(g_json->user, {reinterpret_cast<const char*>(bytes.data()), size}, &document.handle);
    if (status.code != CABBIRD_STATUS_V1_OK) throw std::runtime_error(StatusDetail(status));

    Settings restored;
    const auto boolean = [&](const char* key, int& target, bool required) {
        JsonNode node;
        const auto found = g_json->object_find(g_json->user, document.handle, StringView(key), &node.handle);
        if (found.code == CABBIRD_STATUS_V1_NOT_FOUND) {
            if (required) throw std::runtime_error("missing required setting");
            return;
        }
        std::int32_t value{};
        if (found.code != CABBIRD_STATUS_V1_OK ||
            g_json->boolean_value(g_json->user, node.handle, &value).code != CABBIRD_STATUS_V1_OK)
            throw std::runtime_error("boolean setting failed the registered contract");
        target = value != 0 ? 1 : 0;
    };
    boolean("enabled", restored.enabled, true);
    boolean("excludeBoss", restored.excludeBoss, false);
    boolean("onlyFlash", restored.onlyFlash, false);
    boolean("onlyColor", restored.onlyColor, false);
    boolean("onlyColorful", restored.onlyColorful, false);
    JsonNode interval;
    const auto found = g_json->object_find(g_json->user, document.handle, StringView("interval"), &interval.handle);
    if (found.code == CABBIRD_STATUS_V1_OK) {
        double value{};
        if (g_json->number_value(g_json->user, interval.handle, &value).code != CABBIRD_STATUS_V1_OK ||
            !std::isfinite(value) || std::floor(value) != value ||
            value < kMinimumInterval || value > kMaximumInterval)
            throw std::runtime_error("interval failed the registered contract");
        restored.interval = static_cast<std::uint32_t>(value);
    } else if (found.code != CABBIRD_STATUS_V1_NOT_FOUND) {
        throw std::runtime_error("interval failed the registered contract");
    }
    std::scoped_lock guard(g_lock);
    g_settings = restored;
    g_effective = restored;
}

// ---------------------------------------------------------------------------
// Plugin entry points
// ---------------------------------------------------------------------------

CabbirdStatusV1 BindHotkeys(const CabbirdHostApiV1* host) {
    const auto toggle = [](const char* id, const char* key, const char* english, int Settings::* member) {
        return cabbird::plugins::FeatureHotkeys::Entry{id, key, english,
            [member] {
                std::scoped_lock guard(g_lock);
                return bool(g_effective.*member);
            },
            [member](bool value, bool transient) {
                std::scoped_lock guard(g_lock);
                g_effective.*member = value ? 1 : 0;
                if (transient || g_settings.*member == (value ? 1 : 0)) return;
                g_settings.*member = value ? 1 : 0;
                PersistLocked();
            },
            {}};
    };
    return g_hotkeys.Bind(host, g_text,
        {toggle("enable", "hotkeys.toggle", "Toggle the 1 HP lock", &Settings::enabled)});
}

CabbirdStatusV1 CABBIRD_CALL Load(const CabbirdHostApiV1* host, void** context) {
    if (!host || !context) return Status(CABBIRD_STATUS_V1_INVALID_ARGUMENT);
    *context = nullptr;
    try {
        const Host services(host);
        g_core = services.Query<CabbirdCoreServiceV1>(CABBIRD_CORE_SERVICE_V1_ID).get();
        g_ui = services.Query<CabbirdUiServiceV1>(CABBIRD_UI_SERVICE_V1_ID).get();
        g_config = services.Query<CabbirdConfigServiceV1>(CABBIRD_CONFIG_SERVICE_V1_ID).get();
        g_json = services.Query<CabbirdJsonServiceV1>(CABBIRD_JSON_SERVICE_V1_ID).get();
        const auto il2cpp = Host(host).Query<CabbirdIl2CppServiceV2>(CABBIRD_IL2CPP_SERVICE_V2_ID, 2);
        g_il2cpp = il2cpp && il2cpp->struct_size >= sizeof(CabbirdIl2CppServiceV2) ? il2cpp.get() : nullptr;
        if (!g_core || g_core->struct_size < sizeof(*g_core) || !g_core->log ||
            !g_ui || g_ui->struct_size < sizeof(*g_ui) || !g_ui->begin_window || !g_ui->end_window ||
            !g_ui->checkbox || !g_ui->text || !g_ui->input_uint32 ||
            !g_config || g_config->struct_size < sizeof(*g_config) || !g_config->register_schema ||
            !g_config->read || !g_config->write_atomic ||
            !g_json || g_json->struct_size < sizeof(*g_json) || !g_json->parse || !g_json->release ||
            !g_json->object_find || !g_json->boolean_value || !g_json->number_value ||
            !g_il2cpp || g_il2cpp->struct_size < sizeof(*g_il2cpp) || !g_il2cpp->with_runtime_v2)
            return Status(CABBIRD_STATUS_V1_UNAVAILABLE);
        g_text = cabbird::sdk::Localizer(host);
        g_save.Bind(host, g_config, kSettingsId, 1);
        g_state = {};
        {
            std::scoped_lock guard(g_lock);
            g_settings = {};
            g_effective = {};
        }
        g_locked.store(0);
        g_failed.store(false);
        g_applied = false;
        g_next_pass = {};
        g_status.clear();
        CabbirdGenerationHandleV1 registration{};
        auto status = g_config->register_schema(g_config->user, StringView(kSettingsId), 1,
            Bytes(kSchema), &registration);
        if (status.code != CABBIRD_STATUS_V1_OK) return status;
        try { RestoreSettings(); }
        catch (const std::exception& error) {
            Publish("settings.restore-failed", "Saved settings could not be restored: {0}", error.what());
        }
        status = BindHotkeys(host);
        if (status.code != CABBIRD_STATUS_V1_OK) return status;
        *context = &g_state;
        return Success();
    } catch (...) { return Status(CABBIRD_STATUS_V1_FAILED); }
}

CabbirdStatusV1 CABBIRD_CALL Start(void*) {
    g_running.store(true);
    g_next_pass = {};
    return Success();
}

CabbirdStatusV1 CABBIRD_CALL Stop(void*, std::uint32_t) {
    try {
        g_running.store(false);
        {
            std::scoped_lock guard(g_lock);
            g_settings.enabled = 0;
            g_effective = g_settings;
        }
        g_applied = false;
        // Locks are game state: release them before the plugin leaves the process.
        static_cast<void>(g_il2cpp->with_runtime_v2(g_il2cpp->user, ReleaseAll, &g_state));
        g_hotkeys.Stop();
        const bool saved = g_save.Flush();
        g_state.held.clear();
        return saved ? Success() : Status(CABBIRD_STATUS_V1_FAILED);
    } catch (...) { return Status(CABBIRD_STATUS_V1_FAILED); }
}

void CABBIRD_CALL Unload(void*) {
    try {
        g_save.Reset();
        static_cast<void>(g_hotkeys.ReleaseHolds());
        g_core = nullptr; g_ui = nullptr; g_il2cpp = nullptr; g_config = nullptr; g_json = nullptr;
        g_text = {};
        g_status.clear();
        g_state = {};
    } catch (...) {}
}

void CABBIRD_CALL Update(void*, double) {
    try {
        if (!g_running.load()) return;
        // Desired first, then the hotkey helper may override the effective copy.
        {
            std::scoped_lock guard(g_lock);
            g_effective = g_settings;
        }
        g_hotkeys.Update();
        Settings effective;
        {
            std::scoped_lock guard(g_lock);
            effective = g_effective;
        }
        if (!effective.enabled) {
            if (g_applied) {
                g_applied = false;
                g_next_pass = {};
                static_cast<void>(g_il2cpp->with_runtime_v2(g_il2cpp->user, ReleaseAll, &g_state));
            }
            return;
        }
        g_applied = true;
        const auto now = Clock::now();
        if (now < g_next_pass) return;
        g_next_pass = now + std::chrono::milliseconds(ClampInterval(effective.interval));
        PassRequest request{&g_state, effective};
        static_cast<void>(g_il2cpp->with_runtime_v2(g_il2cpp->user, LockPass, &request));
    } catch (...) {}
}

void DrawSettings(const CabbirdUiServiceV1* ui, Settings& edited) {
    const auto toggle = [&](const char* key, const char* fallback, int& value, const char* id) {
        int state = value != 0 ? 1 : 0;
        const auto text = g_text.Text(key, fallback) + "###" + id;
        if (ui->checkbox(ui->user, StringView(text), &state)) value = state != 0 ? 1 : 0;
    };
    toggle("settings.enabled", "Enabled", edited.enabled, "keep-one-hp-enabled");

    auto interval = edited.interval;
    const auto interval_label = g_text.Text("settings.interval", "Refresh interval (ms)") + "###keep-one-hp-interval";
    if (ui->input_uint32(ui->user, StringView(interval_label), &interval, 10, 100))
        edited.interval = ClampInterval(interval);
    const std::string_view interval_values[]{std::to_string(edited.interval)};
    const auto interval_hint = g_text.Format("settings.interval-hint", "Range 10-5000 ms, current {0} ms",
        interval_values);
    ui->text(ui->user, StringView(interval_hint));

    toggle("settings.exclude_boss", "Exclude bosses", edited.excludeBoss, "keep-one-hp-exclude-boss");

    const auto only = g_text.Text("settings.only_variants", "Only these variants");
    ui->text(ui->user, StringView(only));
    toggle("settings.only_flash", "Flash", edited.onlyFlash, "keep-one-hp-only-flash");
    toggle("settings.only_color", "Color", edited.onlyColor, "keep-one-hp-only-color");
    toggle("settings.only_colorful", "Starry", edited.onlyColorful, "keep-one-hp-only-colorful");
}

void CABBIRD_CALL Draw(void*, const CabbirdUiServiceV1* ui) {
    try {
        if (!ui || !g_running.load()) return;
        const auto title = g_text.Label("window.title", "Keep One HP", "keep-one-hp");
        int open = 1;
        const cabbird::sdk::UiWindow window(ui, title, &open);
        if (!window) {
            g_hotkeys.CancelCapture();
            return;
        }
        Settings edited;
        {
            std::scoped_lock guard(g_lock);
            edited = g_settings;
        }
        const auto previous = edited;
        DrawSettings(ui, edited);
        if (!(previous == edited)) {
            {
                std::scoped_lock guard(g_lock);
                g_settings = edited;
                g_effective = edited;
            }
            Persist();
        }
        const std::string_view locked_values[]{std::to_string(g_locked.load())};
        const auto locked = g_text.Format("status.locked", "Locked monsters: {0}", locked_values);
        ui->text(ui->user, StringView(locked));
        if (g_failed.load()) {
            const auto failed = g_text.Text("status.failed-hint", "Lock pass failed, see the log");
            ui->text(ui->user, StringView(failed));
        }
        g_hotkeys.Draw(ui);
    } catch (...) {}
}
} // namespace

CABBIRD_SDK_EXPORT CabbirdStatusV1 CABBIRD_CALL CabbirdPluginEntryV1(CabbirdPluginDescriptorV1* descriptor) {
    if (!descriptor || descriptor->struct_size < sizeof(*descriptor))
        return {CABBIRD_STATUS_V1_INVALID_ARGUMENT, 0, {}};
    *descriptor = {sizeof(*descriptor), CABBIRD_PLUGIN_API_V1_MAJOR, CABBIRD_PLUGIN_API_V1_MINOR,
        StringView("laoyb114514.keep-one-hp"), StringView("Keep One HP"), StringView("laoyb114514"),
        StringView("1.0.0"), Load, Start, Stop, Unload, Update, Draw};
    return Success();
}
