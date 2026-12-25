// Graphics, log and memory adjustments plus hitch statistics for Azur Promilia (Cabbird ABI v1).
//
// Every group is off by default and has its own switch. While all are off the Game callback
// returns after two atomic loads.
//
//   Hitches   lowers Time.maximumDeltaTime so a long frame cannot trigger a burst of
//             fixed-step catch-up updates.
//   Shadows   QualitySettings shadow distance / cascades / resolution / lodBias / shadows.
//   Logs      Application.SetStackTraceLogType(None) and Debug.unityLogger.logEnabled = false.
//   Memory    periodic or manual GC.Collect + Resources.UnloadUnusedAssets. This releases
//             unreferenced assets; it cannot shrink the Boehm heap.
//   Stats     hitch counters, appended to <state>/logs/performance-<session>.log on Worker.
//             One file per game launch, the three most recent are kept.
//
// The game's own value is read before the first write and put back on switch-off, stop and
// unload; a value that could not be read is neither overridden nor restored.
//
// No compatibility profile: every method is resolved by name from live IL2CPP metadata.

#include "cabbird/sdk/cpp.hpp"
#include "cabbird/sdk/il2cpp.hpp"
#include "cabbird/sdk/localization.hpp"
#include "cabbird/sdk/config_save_queue.hpp"
#include "cabbird/sdk/services/core.h"
#include "cabbird/sdk/services/game_lifecycle.h"
#include "cabbird/sdk/services/il2cpp.h"
#include "cabbird/sdk/services/platform.h"
#include "cabbird/sdk/services/plugin_state.h"
#include "cabbird/sdk/services/ui.h"
#include "cabbird/sdk/services/ui_resources.h"

#include <Windows.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <bit>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <initializer_list>
#include <memory>
#include <mutex>
#include <span>
#include <string>
#include <string_view>
#include <system_error>
#include <utility>
#include <vector>

namespace {

using namespace cabbird::sdk;
using Object = CabbirdIl2CppObjectV1;
using Class = CabbirdIl2CppClassV1;
using Method = CabbirdMethodInfoV1;
using Runtime = cabbird::sdk::il2cpp::Context;
using Clock = std::chrono::steady_clock;

constexpr const char* kPluginVersion = "1.0.0";

constexpr float kMinimumDelta = 0.0340f;
constexpr float kMaximumDelta = 0.3333f;
constexpr float kDefaultDelta = 0.0667f;

constexpr float kMinimumShadowDistance = 0.0f;
constexpr float kMaximumShadowDistance = 150.0f;
constexpr float kMinimumLodBias = 0.3f;
constexpr float kMaximumLodBias = 2.0f;

constexpr int kMinimumHeapMinutes = 1;
constexpr int kMaximumHeapMinutes = 120;
constexpr int kMaximumReminderMinutes = 240;

constexpr std::uint32_t kSchemaVersion = 3;

constexpr auto kSyncInterval = std::chrono::milliseconds(500);
constexpr auto kStatsLogInterval = std::chrono::seconds(60);
constexpr double kStallThreshold = 0.050;
constexpr double kClampMarginMs = 20.0;
constexpr std::size_t kRetainedSessionLogs = 3;
constexpr std::size_t kMaximumPendingLog = 64 * 1024;

constexpr const char* kSchemaId = "performance-tuning-settings";
constexpr const char* kSchemaJson =
    "{\"type\":\"object\",\"properties\":{"
    "\"enabled\":{\"type\":\"integer\",\"minimum\":0,\"maximum\":1},"
    "\"maximum_delta_time\":{\"type\":\"number\",\"minimum\":0.034,\"maximum\":0.3333},"
    "\"tune_shadows\":{\"type\":\"integer\",\"minimum\":0,\"maximum\":1},"
    "\"shadow_distance\":{\"type\":\"number\",\"minimum\":0,\"maximum\":150},"
    "\"shadow_cascades\":{\"type\":\"number\",\"minimum\":1,\"maximum\":4},"
    "\"shadow_resolution\":{\"type\":\"number\",\"minimum\":0,\"maximum\":3},"
    "\"lod_bias\":{\"type\":\"number\",\"minimum\":0.3,\"maximum\":2},"
    "\"disable_shadows\":{\"type\":\"integer\",\"minimum\":0,\"maximum\":1},"
    "\"tune_logs\":{\"type\":\"integer\",\"minimum\":0,\"maximum\":1},"
    "\"mute_logs\":{\"type\":\"integer\",\"minimum\":0,\"maximum\":1},"
    "\"strip_stack\":{\"type\":\"integer\",\"minimum\":0,\"maximum\":1},"
    "\"clean_heap\":{\"type\":\"integer\",\"minimum\":0,\"maximum\":1},"
    "\"heap_interval_minutes\":{\"type\":\"integer\",\"minimum\":1,\"maximum\":120},"
    "\"reminder_minutes\":{\"type\":\"integer\",\"minimum\":0,\"maximum\":240},"
    "\"track_stats\":{\"type\":\"integer\",\"minimum\":0,\"maximum\":1}},"
    "\"required\":[\"enabled\",\"maximum_delta_time\"],\"additionalProperties\":false}";

CabbirdStatusV1 Status(std::uint32_t code) noexcept { return {code, 0, {}}; }

template <class Service>
const Service* Query(const CabbirdHostApiV1* host, std::string_view id) noexcept {
    const auto service = cabbird::sdk::Host(host).Query<Service>(id);
    return service && service->struct_size >= sizeof(Service) ? service.get() : nullptr;
}

struct Settings {
    int enabled{0};
    float maximum_delta_time{kDefaultDelta};

    int tune_shadows{0};
    float shadow_distance{kMaximumShadowDistance};
    float shadow_cascades{4.0f};
    float shadow_resolution{2.0f};
    float lod_bias{1.0f};
    int disable_shadows{0};

    int tune_logs{0};
    int mute_logs{0};
    int strip_stack{1};

    int clean_heap{0};
    int heap_interval_minutes{30};
    int reminder_minutes{0};

    int track_stats{0};

    bool operator==(const Settings&) const = default;
};

bool InRange(double value, double low, double high) noexcept {
    return std::isfinite(value) && value >= low && value <= high;
}

bool IsFlag(int value) noexcept { return value == 0 || value == 1; }

bool Valid(const Settings& s) noexcept {
    return IsFlag(s.enabled) && InRange(s.maximum_delta_time, kMinimumDelta, kMaximumDelta) &&
        IsFlag(s.tune_shadows) && InRange(s.shadow_distance, kMinimumShadowDistance, kMaximumShadowDistance) &&
        InRange(s.shadow_cascades, 1.0, 4.0) && InRange(s.shadow_resolution, 0.0, 3.0) &&
        InRange(s.lod_bias, kMinimumLodBias, kMaximumLodBias) && IsFlag(s.disable_shadows) &&
        IsFlag(s.tune_logs) && IsFlag(s.mute_logs) && IsFlag(s.strip_stack) && IsFlag(s.clean_heap) &&
        s.heap_interval_minutes >= kMinimumHeapMinutes && s.heap_interval_minutes <= kMaximumHeapMinutes &&
        s.reminder_minutes >= 0 && s.reminder_minutes <= kMaximumReminderMinutes && IsFlag(s.track_stats);
}

std::string Serialize(const Settings& s) {
    char buffer[640];
    std::snprintf(buffer, sizeof buffer,
        "{\"enabled\":%d,\"maximum_delta_time\":%.4f,\"tune_shadows\":%d,\"shadow_distance\":%.1f,"
        "\"shadow_cascades\":%.0f,\"shadow_resolution\":%.0f,\"lod_bias\":%.3f,\"disable_shadows\":%d,"
        "\"tune_logs\":%d,\"mute_logs\":%d,\"strip_stack\":%d,\"clean_heap\":%d,"
        "\"heap_interval_minutes\":%d,\"reminder_minutes\":%d,\"track_stats\":%d}",
        s.enabled, static_cast<double>(s.maximum_delta_time), s.tune_shadows,
        static_cast<double>(s.shadow_distance), static_cast<double>(s.shadow_cascades),
        static_cast<double>(s.shadow_resolution), static_cast<double>(s.lod_bias), s.disable_shadows,
        s.tune_logs, s.mute_logs, s.strip_stack, s.clean_heap, s.heap_interval_minutes, s.reminder_minutes,
        s.track_stats);
    return buffer;
}

const char* NumberAt(const std::string& text, const char* key) {
    const std::string needle = std::string("\"") + key + "\"";
    const auto key_at = text.find(needle);
    if (key_at == std::string::npos) return nullptr;
    const auto colon = text.find(':', key_at + needle.size());
    if (colon == std::string::npos) return nullptr;
    const char* start = text.c_str() + colon + 1;
    while (*start == ' ' || *start == '\t' || *start == '\r' || *start == '\n') ++start;
    return start;
}

// Missing keys keep the caller's default, so documents written before a key existed stay readable.
double ConfigNumber(const std::string& text, const char* key, double fallback) {
    const char* at = NumberAt(text, key);
    if (!at) return fallback;
    char* end{};
    const double value = std::strtod(at, &end);
    if (end == at || !std::isfinite(value)) return fallback;
    return value;
}

void ReadConfig(const std::string& text, const char* key, float& value) {
    value = static_cast<float>(ConfigNumber(text, key, static_cast<double>(value)));
}

void ReadConfig(const std::string& text, const char* key, int& value) {
    const double number = ConfigNumber(text, key, value);
    if (InRange(number, -1.0e6, 1.0e6)) value = static_cast<int>(std::lround(number));
}

bool Parse(const std::string& text, Settings& out) {
    Settings parsed;
    ReadConfig(text, "enabled", parsed.enabled);
    ReadConfig(text, "maximum_delta_time", parsed.maximum_delta_time);
    ReadConfig(text, "tune_shadows", parsed.tune_shadows);
    ReadConfig(text, "shadow_distance", parsed.shadow_distance);
    ReadConfig(text, "shadow_cascades", parsed.shadow_cascades);
    ReadConfig(text, "shadow_resolution", parsed.shadow_resolution);
    ReadConfig(text, "lod_bias", parsed.lod_bias);
    ReadConfig(text, "disable_shadows", parsed.disable_shadows);
    ReadConfig(text, "tune_logs", parsed.tune_logs);
    ReadConfig(text, "mute_logs", parsed.mute_logs);
    ReadConfig(text, "strip_stack", parsed.strip_stack);
    ReadConfig(text, "clean_heap", parsed.clean_heap);
    ReadConfig(text, "heap_interval_minutes", parsed.heap_interval_minutes);
    ReadConfig(text, "reminder_minutes", parsed.reminder_minutes);
    ReadConfig(text, "track_stats", parsed.track_stats);
    if (!Valid(parsed)) return false;
    out = parsed;
    return true;
}

// Unity accepts 1, 2 or 4 cascades.
int Cascades(float value) noexcept { return value >= 3.0f ? 4 : (value >= 1.5f ? 2 : 1); }

// Missing is sticky until the group is switched off, so a failed lookup never rescans the
// assemblies on every sync.
enum class Lookup { Untried, Ready, Missing };

// One four-byte static engine property (float or int/enum, compared as bits).
struct Override {
    const Method* get{};
    const Method* set{};
    std::uint32_t original{};
    std::uint32_t written{};
    bool held{};
    bool written_known{};
};

struct Methods {
    const Method* get_delta{};
    const Method* get_fixed{};

    const Method* set_stack_trace{};
    const Method* get_stack_trace{};
    Class* logger_class{};
    const Method* get_unity_logger{};
    const Method* set_log_enabled{};
    const Method* get_log_enabled{};

    const Method* unload_unused{};
    const Method* gc_collect{};
};

std::uint32_t Bits(float value) noexcept { return std::bit_cast<std::uint32_t>(value); }
std::uint32_t Bits(int value) noexcept { return static_cast<std::uint32_t>(value); }

template <class T>
bool ReadValue(Runtime& runtime, const CabbirdIl2CppApiV1* api, const Method* method, Object* instance,
               void** arguments, T& out) noexcept {
    if (!method) return false;
    Object* boxed{};
    if (!runtime.Invoke(method, instance, arguments, &boxed) || !boxed) return false;
    const void* value = api->il2cpp_object_unbox(boxed);
    if (!value) return false;
    std::memcpy(&out, value, sizeof(out));
    return true;
}

template <class T>
bool WriteValue(Runtime& runtime, const Method* method, Object* instance, T value) noexcept {
    void* arguments[]{&value};
    Object* ignored{};
    return runtime.Invoke(method, instance, arguments, &ignored);
}

// A property that could not be resolved is skipped, not a failure.
bool Hold(Runtime& runtime, const CabbirdIl2CppApiV1* api, Override& p, std::uint32_t requested) noexcept {
    if (!p.get || !p.set) return true;
    std::uint32_t current{};
    if (!ReadValue(runtime, api, p.get, nullptr, nullptr, current)) return false;
    // Anything but our own last write is the game's value, including one it set meanwhile.
    if (!p.held || (p.written_known && current != p.written)) p.original = current;
    if (current != requested && !WriteValue(runtime, p.set, nullptr, requested)) return false;
    p.held = true;
    p.written_known = ReadValue(runtime, api, p.get, nullptr, nullptr, p.written);
    return true;
}

bool Release(Runtime& runtime, const CabbirdIl2CppApiV1* api, Override& p) noexcept {
    if (!p.held) return true;
    std::uint32_t current{};
    const bool replaced = p.written_known && ReadValue(runtime, api, p.get, nullptr, nullptr, current) &&
        current != p.written;
    if (!replaced && !WriteValue(runtime, p.set, nullptr, p.original)) return false;
    p.held = false;
    return true;
}

float Shown(const Override& p) noexcept {
    return p.held && p.written_known ? std::bit_cast<float>(p.written) : -1.0f;
}

void Bind(Runtime& runtime, Class* klass, Override& p, const char* getter, const char* setter) {
    p.get = runtime.FindMethod(klass, getter, 0);
    p.set = runtime.FindMethod(klass, setter, 1);
}

std::string FormatLocalTime(std::time_t value, const char* format) {
    std::tm local{};
    if (localtime_s(&local, &value) != 0) return {};
    char buffer[64]{};
    if (std::strftime(buffer, sizeof buffer, format, &local) == 0) return {};
    return buffer;
}

std::wstring Utf8ToWide(const std::string& value) {
    if (value.empty()) return {};
    const int size = MultiByteToWideChar(CP_UTF8, 0, value.data(), static_cast<int>(value.size()), nullptr, 0);
    if (size <= 0) return {};
    std::wstring result(static_cast<std::size_t>(size), L'\0');
    if (MultiByteToWideChar(CP_UTF8, 0, value.data(), static_cast<int>(value.size()), result.data(), size) <= 0) return {};
    return result;
}

unsigned long long Ticks(const FILETIME& time) noexcept {
    return (static_cast<unsigned long long>(time.dwHighDateTime) << 32) | time.dwLowDateTime;
}

// Start of the game process in FILETIME ticks, 0 when unknown.
unsigned long long ProcessStartTicks() noexcept {
    FILETIME creation{}, exit{}, kernel{}, user{};
    return GetProcessTimes(GetCurrentProcess(), &creation, &exit, &kernel, &user) ? Ticks(creation) : 0;
}

long long UptimeMinutes(unsigned long long start) noexcept {
    FILETIME now{};
    GetSystemTimeAsFileTime(&now);
    const auto ticks = Ticks(now);
    return start != 0 && ticks > start ? static_cast<long long>((ticks - start) / 600000000ULL) : 0;
}

std::string SessionId() {
    const auto ticks = ProcessStartTicks();
    constexpr unsigned long long kEpochOffset = 116444736000000000ULL;
    if (ticks <= kEpochOffset) return "unknown";
    return FormatLocalTime(static_cast<std::time_t>((ticks - kEpochOffset) / 10000000ULL), "%Y%m%d-%H%M%S");
}

struct StallStats {
    std::uint64_t frames{};
    std::uint64_t stalls{};
    std::uint64_t stalls_100{};
    std::uint64_t stalls_200{};
    std::uint64_t clamped_frames{};
    std::uint64_t logged_stalls{};
    double truncated_ms{};
    double max_wall_ms{};
    double max_unity_ms{-1.0};
    double last_wall_ms{};
    double last_unity_ms{-1.0};
};

struct Context {
    explicit Context(const CabbirdHostApiV1* host) : text(host) {}
    Localizer text;
    ConfigSaveQueue queue;
    const CabbirdConfigServiceV1* config{};
    const CabbirdUiServiceV1* ui{};
    const CabbirdCoreServiceV1* core{};
    const CabbirdIl2CppServiceV1* il2cpp{};
    const CabbirdWindowServiceV1* windows{};
    const CabbirdGameLifecycleServiceV1* lifecycle{};
    const CabbirdPluginStateServiceV1* plugin_state{};
    const CabbirdSchedulerServiceV1* scheduler{};
    CabbirdGenerationHandleV1 window{}, cleanup{};
    unsigned long long process_start{};

    // Render edits the settings and raises a flag; Game copies them.
    std::mutex settings_mutex;
    Settings settings;
    std::atomic_bool settings_dirty{true};
    std::atomic_bool force_heap_clean{false};

    // Game domain only.
    Settings game_settings;
    bool live{};
    Clock::time_point next_sync{};
    Clock::time_point next_heap_clean{};
    bool clean_requested{};
    Methods methods;
    Override maximum_delta;
    Override shadow_distance, shadow_cascades, shadow_resolution, lod_bias, shadows;
    // The game's StackTraceLogType by LogType (Error, Assert, Warning, Log, Exception), -1 while
    // we have not replaced it.
    std::array<std::int32_t, 5> stack_originals{-1, -1, -1, -1, -1};
    bool logs_muted{};
    Clock::time_point last_tick{};
    bool tick_known{};
    Clock::time_point next_stats_log{};
    float stall_delta{-1.0f};

    // Written on Game, shown on Render; a negative number is unknown.
    std::atomic<Lookup> time_lookup{Lookup::Untried}, shadows_lookup{Lookup::Untried},
        logs_lookup{Lookup::Untried}, heap_lookup{Lookup::Untried};
    std::atomic<float> shown_delta{-1.0f};
    std::atomic<float> shown_original_delta{-1.0f};
    std::atomic<float> shown_fixed{-1.0f};
    std::atomic<float> shown_shadow_distance{-1.0f};
    std::atomic<float> shown_lod_bias{-1.0f};
    std::atomic_bool shown_logs_muted{false};

    std::mutex stats_mutex;
    StallStats stats;

    // Session log. log_io_mutex serialises file access and guards log_file; log_mutex, the inner
    // lock, guards the members after it.
    std::filesystem::path log_directory;
    std::mutex log_io_mutex;
    std::filesystem::path log_file;
    std::mutex log_mutex;
    std::string log_name;
    std::string log_pending;
    bool log_flush_scheduled{};

    std::atomic_bool apply_failure_logged{}, save_failure_logged{}, draw_failure_logged{},
        cleanup_failure_logged{};
};

void LogOnce(Context& c, std::atomic_bool& reported, std::string_view key, std::string_view english) noexcept {
    if (!c.core || !c.core->log || reported.exchange(true)) return;
    try {
        c.core->log(c.core->user, CABBIRD_CORE_LOG_LEVEL_V1_ERROR, StringView(c.text.Text(key, english)));
    } catch (...) {}
}

bool Resolved(std::atomic<Lookup>& state, bool found) noexcept {
    state.store(found ? Lookup::Ready : Lookup::Missing);
    return found;
}

bool ResolveTime(Runtime& runtime, Context& c) {
    if (c.time_lookup.load() != Lookup::Untried) return c.time_lookup.load() == Lookup::Ready;
    auto* time = runtime.FindClassAnyImage("UnityEngine", "Time");
    if (!time) return Resolved(c.time_lookup, false);
    Bind(runtime, time, c.maximum_delta, "get_maximumDeltaTime", "set_maximumDeltaTime");
    c.methods.get_delta = runtime.FindMethod(time, "get_deltaTime", 0);
    c.methods.get_fixed = runtime.FindMethod(time, "get_fixedDeltaTime", 0);
    return Resolved(c.time_lookup, c.maximum_delta.get && c.maximum_delta.set);
}

bool ResolveShadows(Runtime& runtime, Context& c) {
    if (c.shadows_lookup.load() != Lookup::Untried) return c.shadows_lookup.load() == Lookup::Ready;
    auto* quality = runtime.FindClassAnyImage("UnityEngine", "QualitySettings");
    if (!quality) return Resolved(c.shadows_lookup, false);
    Bind(runtime, quality, c.shadow_distance, "get_shadowDistance", "set_shadowDistance");
    Bind(runtime, quality, c.shadow_cascades, "get_shadowCascades", "set_shadowCascades");
    Bind(runtime, quality, c.shadow_resolution, "get_shadowResolution", "set_shadowResolution");
    Bind(runtime, quality, c.lod_bias, "get_lodBias", "set_lodBias");
    Bind(runtime, quality, c.shadows, "get_shadows", "set_shadows");
    return Resolved(c.shadows_lookup, c.shadow_distance.get && c.shadow_distance.set &&
        c.lod_bias.get && c.lod_bias.set);
}

bool ResolveLogs(Runtime& runtime, Context& c) {
    if (c.logs_lookup.load() != Lookup::Untried) return c.logs_lookup.load() == Lookup::Ready;
    auto* app = runtime.FindClassAnyImage("UnityEngine", "Application");
    auto* debug = runtime.FindClassAnyImage("UnityEngine", "Debug");
    auto* logger = runtime.FindClassAnyImage("UnityEngine", "Logger");
    if (!app || !debug || !logger) return Resolved(c.logs_lookup, false);
    auto& m = c.methods;
    m.set_stack_trace = runtime.FindMethod(app, "SetStackTraceLogType", 2);
    m.get_stack_trace = runtime.FindMethod(app, "GetStackTraceLogType", 1);
    m.logger_class = logger;
    m.get_unity_logger = runtime.FindMethod(debug, "get_unityLogger", 0);
    m.set_log_enabled = runtime.FindMethod(logger, "set_logEnabled", 1);
    m.get_log_enabled = runtime.FindMethod(logger, "get_logEnabled", 0);
    return Resolved(c.logs_lookup, m.set_stack_trace && m.get_stack_trace && m.get_unity_logger &&
        m.set_log_enabled && m.get_log_enabled);
}

bool ResolveHeap(Runtime& runtime, Context& c) {
    if (c.heap_lookup.load() != Lookup::Untried) return c.heap_lookup.load() == Lookup::Ready;
    auto* resources = runtime.FindClassAnyImage("UnityEngine", "Resources");
    auto* gc = runtime.FindClassAnyImage("System", "GC");
    c.methods.unload_unused = resources ? runtime.FindMethod(resources, "UnloadUnusedAssets", 0) : nullptr;
    c.methods.gc_collect = gc ? runtime.FindMethod(gc, "Collect", 0) : nullptr;
    return Resolved(c.heap_lookup, c.methods.unload_unused != nullptr);
}

bool SyncTime(Runtime& runtime, const CabbirdIl2CppApiV1* api, Context& c) {
    const auto& s = c.game_settings;
    bool ok = true;
    if (s.enabled) {
        ok = ResolveTime(runtime, c) && Hold(runtime, api, c.maximum_delta,
            Bits(std::clamp(s.maximum_delta_time, kMinimumDelta, kMaximumDelta)));
        float fixed{};
        if (ok && ReadValue(runtime, api, c.methods.get_fixed, nullptr, nullptr, fixed)) c.shown_fixed.store(fixed);
    } else {
        ok = Release(runtime, api, c.maximum_delta);
    }
    c.shown_delta.store(Shown(c.maximum_delta));
    c.shown_original_delta.store(c.maximum_delta.held ? std::bit_cast<float>(c.maximum_delta.original) : -1.0f);
    return ok;
}

bool SyncShadows(Runtime& runtime, const CabbirdIl2CppApiV1* api, Context& c) {
    const auto& s = c.game_settings;
    bool ok = true;
    if (s.tune_shadows) {
        ok = ResolveShadows(runtime, c);
        if (ok) {
            ok &= Hold(runtime, api, c.shadow_distance,
                Bits(std::clamp(s.shadow_distance, kMinimumShadowDistance, kMaximumShadowDistance)));
            ok &= Hold(runtime, api, c.shadow_cascades, Bits(Cascades(s.shadow_cascades)));
            ok &= Hold(runtime, api, c.shadow_resolution,
                Bits(std::clamp(static_cast<int>(std::lround(s.shadow_resolution)), 0, 3)));
            ok &= Hold(runtime, api, c.lod_bias, Bits(std::clamp(s.lod_bias, kMinimumLodBias, kMaximumLodBias)));
            ok &= s.disable_shadows ? Hold(runtime, api, c.shadows, Bits(0)) : Release(runtime, api, c.shadows);
        }
    } else {
        for (auto* p : {&c.shadow_distance, &c.shadow_cascades, &c.shadow_resolution, &c.lod_bias, &c.shadows})
            ok &= Release(runtime, api, *p);
    }
    c.shown_shadow_distance.store(Shown(c.shadow_distance));
    c.shown_lod_bias.store(Shown(c.lod_bias));
    return ok;
}

bool WriteStackTrace(Runtime& runtime, Context& c, std::int32_t type, std::int32_t value) noexcept {
    void* arguments[]{&type, &value};
    Object* ignored{};
    return runtime.Invoke(c.methods.set_stack_trace, nullptr, arguments, &ignored);
}

bool SyncStackTraces(Runtime& runtime, const CabbirdIl2CppApiV1* api, Context& c, bool strip) noexcept {
    constexpr std::int32_t kNone = 0;
    bool ok = true;
    for (std::int32_t type = 0; type < static_cast<std::int32_t>(c.stack_originals.size()); ++type) {
        auto& original = c.stack_originals[static_cast<std::size_t>(type)];
        if (!strip && original < 0) continue;
        std::int32_t argument = type;
        void* arguments[]{&argument};
        std::int32_t current{};
        const bool known = ReadValue(runtime, api, c.methods.get_stack_trace, nullptr, arguments, current);
        if (strip) {
            if (!known) { ok = false; continue; }
            if (current == kNone) continue;
            if (WriteStackTrace(runtime, c, type, kNone)) original = current;
            else ok = false;
        } else if ((known && current != kNone) || WriteStackTrace(runtime, c, type, original)) {
            original = -1;
        } else {
            ok = false;
        }
    }
    return ok;
}

bool SyncLogger(Runtime& runtime, const CabbirdIl2CppApiV1* api, Context& c, bool mute) noexcept {
    if (!mute && !c.logs_muted) return true;
    Object* logger{};
    if (!runtime.Invoke(c.methods.get_unity_logger, nullptr, nullptr, &logger) || !logger) return false;
    // The property is an ILogger; the accessors resolved above belong to UnityEngine.Logger.
    auto* klass = api->il2cpp_object_get_class(logger);
    if (!klass || !api->il2cpp_class_is_assignable_from(c.methods.logger_class, klass)) return false;
    bool enabled{};
    if (!ReadValue(runtime, api, c.methods.get_log_enabled, logger, nullptr, enabled)) return false;
    if (enabled == mute && !WriteValue(runtime, c.methods.set_log_enabled, logger, !mute)) return false;
    // A logger the game had already switched off is not ours to switch back on.
    if (!mute) c.logs_muted = false;
    else if (enabled) c.logs_muted = true;
    return true;
}

bool HoldsStackTraces(const Context& c) noexcept {
    return std::any_of(c.stack_originals.begin(), c.stack_originals.end(),
        [](std::int32_t value) { return value >= 0; });
}

bool SyncLogs(Runtime& runtime, const CabbirdIl2CppApiV1* api, Context& c) {
    const auto& s = c.game_settings;
    bool ok = true;
    if (s.tune_logs || c.logs_muted || HoldsStackTraces(c)) {
        ok = ResolveLogs(runtime, c);
        if (ok) {
            ok &= SyncStackTraces(runtime, api, c, s.tune_logs && s.strip_stack);
            ok &= SyncLogger(runtime, api, c, s.tune_logs && s.mute_logs);
        }
    }
    c.shown_logs_muted.store(c.logs_muted);
    return ok;
}

bool SyncHeap(Runtime& runtime, Context& c) {
    if (!std::exchange(c.clean_requested, false)) return true;
    if (!ResolveHeap(runtime, c)) return false;
    Object* ignored{};
    if (c.methods.gc_collect) static_cast<void>(runtime.Invoke(c.methods.gc_collect, nullptr, nullptr, &ignored));
    return runtime.Invoke(c.methods.unload_unused, nullptr, nullptr, &ignored);
}

// Brings the engine in line with game_settings; a default Settings restores everything.
CabbirdStatusV1 CABBIRD_CALL Sync(void* raw, const CabbirdIl2CppApiV1* api) noexcept {
    try {
        auto& c = *static_cast<Context*>(raw);
        if (!api || api->struct_size < sizeof(*api) || api->api_version != 1)
            return Status(CABBIRD_STATUS_V1_UNAVAILABLE);
        Runtime runtime(*api);
        bool ok = SyncTime(runtime, api, c);
        ok &= SyncShadows(runtime, api, c);
        ok &= SyncLogs(runtime, api, c);
        ok &= SyncHeap(runtime, c);
        return ok ? Ok() : Status(CABBIRD_STATUS_V1_FAILED);
    } catch (...) { return Status(CABBIRD_STATUS_V1_FAILED); }
}

CabbirdStatusV1 CABBIRD_CALL SampleDelta(void* raw, const CabbirdIl2CppApiV1* api) noexcept {
    try {
        auto& c = *static_cast<Context*>(raw);
        if (!api || api->struct_size < sizeof(*api) || api->api_version != 1)
            return Status(CABBIRD_STATUS_V1_UNAVAILABLE);
        Runtime runtime(*api);
        float value{};
        if (!ResolveTime(runtime, c) || !ReadValue(runtime, api, c.methods.get_delta, nullptr, nullptr, value))
            return Status(CABBIRD_STATUS_V1_FAILED);
        c.stall_delta = value;
        return Ok();
    } catch (...) { return Status(CABBIRD_STATUS_V1_FAILED); }
}

bool HoldsAnything(const Context& c) noexcept {
    return c.maximum_delta.held || c.shadow_distance.held || c.shadow_cascades.held || c.shadow_resolution.held ||
        c.lod_bias.held || c.shadows.held || c.logs_muted || HoldsStackTraces(c);
}

// Runs on Game under a lifecycle lease after ordinary callbacks were frozen. A failure here
// quarantines the generation, so with_runtime is only entered when something must be put back.
CabbirdStatusV1 CABBIRD_CALL Cleanup(void* raw) noexcept {
    auto& c = *static_cast<Context*>(raw);
    if (!HoldsAnything(c)) return Ok();
    c.game_settings = {};
    c.clean_requested = false;
    const auto status = c.il2cpp->with_runtime(c.il2cpp->user, Sync, &c);
    if (!Succeeded(status))
        LogOnce(c, c.cleanup_failure_logged, "log.restore_failed",
            "Performance Tuning could not restore every original game setting.");
    return status;
}

// Under stats_mutex.
void RecordStall(StallStats& s, double wall_seconds, float unity_seconds) noexcept {
    const bool sampled = unity_seconds >= 0.0f;
    const double unity_ms = sampled ? static_cast<double>(unity_seconds) * 1000.0 : -1.0;
    const double wall_ms = wall_seconds * 1000.0;
    ++s.stalls;
    if (wall_seconds >= 0.100) ++s.stalls_100;
    if (wall_seconds >= 0.200) ++s.stalls_200;
    s.last_wall_ms = wall_ms;
    s.last_unity_ms = unity_ms;
    if (wall_ms > s.max_wall_ms) {
        s.max_wall_ms = wall_ms;
        s.max_unity_ms = unity_ms;
    }
    if (sampled && wall_ms - unity_ms > kClampMarginMs) {
        ++s.clamped_frames;
        s.truncated_ms += wall_ms - unity_ms;
    }
}

// Creates this launch's log and prunes older ones. Under log_io_mutex.
bool OpenSessionLog(Context& c) {
    const auto& directory = c.log_directory;
    std::error_code error;
    std::filesystem::create_directories(directory, error);
    if (error) return false;

    const auto session = SessionId();
    auto current = directory / ("performance-" + session + ".log");

    std::vector<std::filesystem::path> sessions;
    for (std::filesystem::directory_iterator it(directory, error), end; !error && it != end; it.increment(error)) {
        std::error_code entry_error;
        if (!it->is_regular_file(entry_error)) continue;
        const auto candidate = it->path();
        if (candidate.filename().wstring().rfind(L"performance-", 0) != 0 || candidate.extension() != L".log") continue;
        if (candidate == current) continue;
        sessions.push_back(candidate);
    }
    std::sort(sessions.begin(), sessions.end());
    while (sessions.size() + 1 > kRetainedSessionLogs) {
        std::error_code remove_error;
        std::filesystem::remove(sessions.front(), remove_error);
        sessions.erase(sessions.begin());
    }

    std::error_code exists_error;
    const bool fresh = !std::filesystem::exists(current, exists_error);
    std::ofstream stream(current, std::ios::app | std::ios::binary);
    if (!stream) return false;
    if (fresh) stream << "# performance session " << session << " plugin " << kPluginVersion << "\n";
    auto name = current.filename().string();
    c.log_file = std::move(current);
    std::scoped_lock lock(c.log_mutex);
    c.log_name = std::move(name);
    return true;
}

// Under log_mutex.
void TrimPendingLog(std::string& pending) {
    if (pending.size() > kMaximumPendingLog) pending.erase(0, pending.size() - kMaximumPendingLog);
}

// Lines that could not be written stay queued for the next flush.
bool WritePendingLog(Context& c) noexcept {
    try {
        std::scoped_lock io(c.log_io_mutex);
        std::string pending;
        {
            std::scoped_lock lock(c.log_mutex);
            pending.swap(c.log_pending);
        }
        if (pending.empty()) return true;
        bool written = false;
        try {
            if (!c.log_file.empty() || OpenSessionLog(c)) {
                std::ofstream stream(c.log_file, std::ios::app | std::ios::binary);
                stream.write(pending.data(), static_cast<std::streamsize>(pending.size()));
                stream.flush();
                written = stream.good();
            }
        } catch (...) {}
        if (written) return true;
        std::scoped_lock lock(c.log_mutex);
        pending += c.log_pending;
        c.log_pending = std::move(pending);
        TrimPendingLog(c.log_pending);
    } catch (...) {}
    return false;
}

void ScheduleLogFlush(Context& c) noexcept;

void CABBIRD_CALL FlushLogTask(void* user, CabbirdGenerationHandleV1) noexcept {
    auto& c = *static_cast<Context*>(user);
    const bool written = WritePendingLog(c);
    std::scoped_lock lock(c.log_mutex);
    c.log_flush_scheduled = false;
    if (written && !c.log_pending.empty()) ScheduleLogFlush(c);
}

// Under log_mutex.
void ScheduleLogFlush(Context& c) noexcept {
    if (c.log_flush_scheduled || !c.scheduler || !c.scheduler->schedule) return;
    CabbirdGenerationHandleV1 task{};
    c.log_flush_scheduled = Succeeded(c.scheduler->schedule(c.scheduler->user, 0, FlushLogTask, &c, &task));
}

void LogStats(Context& c, const char* phase) noexcept {
    StallStats stats;
    {
        std::scoped_lock lock(c.stats_mutex);
        stats = c.stats;
    }
    char fields[640];
    std::snprintf(fields, sizeof fields,
        "tuning phase=%s frames=%llu stalls=%llu over100=%llu over200=%llu clamped=%llu "
        "swallowed_ms=%.0f max_wall_ms=%.0f max_unity_ms=%.0f last_wall_ms=%.0f last_unity_ms=%.0f "
        "clamp=%.4f original=%.4f fixed=%.4f shadow_dist=%.0f lod=%.2f mute=%d heap=%d",
        phase,
        static_cast<unsigned long long>(stats.frames),
        static_cast<unsigned long long>(stats.stalls),
        static_cast<unsigned long long>(stats.stalls_100),
        static_cast<unsigned long long>(stats.stalls_200),
        static_cast<unsigned long long>(stats.clamped_frames),
        stats.truncated_ms, stats.max_wall_ms, stats.max_unity_ms, stats.last_wall_ms, stats.last_unity_ms,
        static_cast<double>(c.shown_delta.load()), static_cast<double>(c.shown_original_delta.load()),
        static_cast<double>(c.shown_fixed.load()), static_cast<double>(c.shown_shadow_distance.load()),
        static_cast<double>(c.shown_lod_bias.load()), c.shown_logs_muted.load() ? 1 : 0,
        c.game_settings.clean_heap);
    try {
        std::string line = FormatLocalTime(std::time(nullptr), "%Y-%m-%d %H:%M:%S");
        line += ' ';
        line += fields;
        if (c.log_directory.empty()) {
            if (c.core && c.core->log) c.core->log(c.core->user, CABBIRD_CORE_LOG_LEVEL_V1_INFO, StringView(line));
            return;
        }
        line += '\n';
        std::scoped_lock lock(c.log_mutex);
        c.log_pending += line;
        TrimPendingLog(c.log_pending);
        ScheduleLogFlush(c);
    } catch (...) {}
}

void TrackFrame(Context& c, Clock::time_point now) noexcept {
    const double wall = c.tick_known ? std::chrono::duration<double>(now - c.last_tick).count() : 0.0;
    c.last_tick = now;
    c.tick_known = true;
    const bool stalled = wall > kStallThreshold;
    if (stalled) {
        c.stall_delta = -1.0f;
        static_cast<void>(c.il2cpp->with_runtime(c.il2cpp->user, SampleDelta, &c));
    }
    bool report = false;
    {
        std::scoped_lock lock(c.stats_mutex);
        ++c.stats.frames;
        if (stalled) RecordStall(c.stats, wall, c.stall_delta);
        if (now >= c.next_stats_log) {
            c.next_stats_log = now + kStatsLogInterval;
            report = c.stats.stalls != c.stats.logged_stalls;
            c.stats.logged_stalls = c.stats.stalls;
        }
    }
    if (report) LogStats(c, c.game_settings.enabled ? "on" : "off");
}

void TakeSettings(Context& c, Clock::time_point now) noexcept {
    const Settings old = c.game_settings;
    {
        std::scoped_lock lock(c.settings_mutex);
        c.game_settings = c.settings;
    }
    const auto& s = c.game_settings;
    // Count the interval from the moment the option is ticked; never clean right away.
    if (s.clean_heap && (!old.clean_heap || s.heap_interval_minutes != old.heap_interval_minutes))
        c.next_heap_clean = now + std::chrono::minutes(s.heap_interval_minutes);

    const auto allow_retry = [](std::atomic<Lookup>& state) {
        if (state.load() == Lookup::Missing) state.store(Lookup::Untried);
    };
    if (!s.enabled && !s.track_stats) allow_retry(c.time_lookup);
    if (!s.tune_shadows) allow_retry(c.shadows_lookup);
    if (!s.tune_logs) allow_retry(c.logs_lookup);
    if (!s.clean_heap) allow_retry(c.heap_lookup);

    // Each on/off phase of the frame limit gets its own counters so the two can be compared.
    if (old.track_stats && (!s.track_stats || s.enabled != old.enabled)) {
        LogStats(c, old.enabled ? "on" : "off");
        if (s.track_stats) {
            std::scoped_lock lock(c.stats_mutex);
            c.stats = {};
        }
    }
    if (s.track_stats && !old.track_stats) {
        c.tick_known = false;
        c.next_stats_log = now + kStatsLogInterval;
    }
}

bool NeedsRuntime(const Context& c) noexcept {
    const auto& s = c.game_settings;
    return s.enabled || s.tune_shadows || s.tune_logs || c.clean_requested || HoldsAnything(c);
}

void CABBIRD_CALL Update(void* raw, double) noexcept {
    auto& c = *static_cast<Context*>(raw);
    try {
        const bool changed = c.settings_dirty.load(std::memory_order_relaxed) && c.settings_dirty.exchange(false);
        const bool forced = c.force_heap_clean.load(std::memory_order_relaxed) && c.force_heap_clean.exchange(false);
        if (!c.live && !changed && !forced) return;

        const auto now = Clock::now();
        if (changed) TakeSettings(c, now);
        const auto& s = c.game_settings;
        if (s.track_stats) TrackFrame(c, now);

        // Re-applied on a cadence: the game rewrites quality settings on its own quality change
        // and on some scene loads.
        if (!changed && !forced && now < c.next_sync) return;
        c.next_sync = now + kSyncInterval;
        if (forced || (s.clean_heap && now >= c.next_heap_clean)) {
            c.clean_requested = true;
            c.next_heap_clean = now + std::chrono::minutes(s.heap_interval_minutes);
        }
        if (NeedsRuntime(c) && !Succeeded(c.il2cpp->with_runtime(c.il2cpp->user, Sync, &c)))
            LogOnce(c, c.apply_failure_logged, "log.apply_failed", "Performance Tuning could not change a game setting.");
        c.live = NeedsRuntime(c) || s.clean_heap || s.track_stats;
    } catch (...) {
        LogOnce(c, c.apply_failure_logged, "log.apply_failed", "Performance Tuning could not change a game setting.");
    }
}

std::string Decimal(double value, int digits) {
    if (value < 0.0) return "--";
    char buffer[32];
    std::snprintf(buffer, sizeof buffer, "%.*f", digits, value);
    return buffer;
}

std::string Formatted(Context& c, const char* key, const char* fallback, std::initializer_list<std::string> arguments) {
    std::array<std::string_view, 8> views{};
    std::size_t count = 0;
    for (const auto& argument : arguments) {
        if (count >= views.size()) break;
        views[count++] = argument;
    }
    return c.text.Format(key, fallback, std::span<const std::string_view>(views.data(), count));
}

bool DrawUnsupported(Context& c, const std::atomic<Lookup>& lookup) {
    if (lookup.load() != Lookup::Missing) return false;
    c.ui->text(c.ui->user, StringView(c.text.Text("status.unsupported", "Not supported by this game version")));
    return true;
}

void DrawMinutes(Context& c, const std::string& label, int& minutes, int minimum, int maximum) {
    float value = static_cast<float>(minutes);
    if (c.ui->slider_float(c.ui->user, StringView(label), &value, static_cast<float>(minimum),
            static_cast<float>(maximum)))
        minutes = std::clamp(static_cast<int>(std::lround(value)), minimum, maximum);
}

void DrawHitches(Context& c, Settings& s) {
    const auto* ui = c.ui;
    ui->checkbox(ui->user, StringView(c.text.Text("settings.enabled",
        "Limit catch-up after a hitch (game slows down instead)")), &s.enabled);
    ui->slider_float(ui->user, StringView(c.text.Text("settings.maximum_delta_time", "Longest frame (seconds)")),
        &s.maximum_delta_time, kMinimumDelta, kMaximumDelta);
    if (!s.enabled || DrawUnsupported(c, c.time_lookup)) return;
    const double current = c.shown_delta.load();
    const double fixed = c.shown_fixed.load();
    ui->text(ui->user, StringView(Formatted(c, "text.current", "Now {0} s, game default {1} s",
        {Decimal(current, 4), Decimal(c.shown_original_delta.load(), 4)})));
    ui->text(ui->user, StringView(Formatted(c, "text.steps", "Catch-up steps per hitch: up to {0}",
        {Decimal(current > 0.0 && fixed > 0.0001 ? std::floor(current / fixed + 0.01) : -1.0, 0)})));
}

void DrawShadows(Context& c, Settings& s) {
    const auto* ui = c.ui;
    ui->checkbox(ui->user, StringView(c.text.Text("settings.tune_shadows", "Adjust shadows and detail")), &s.tune_shadows);
    ui->slider_float(ui->user, StringView(c.text.Text("settings.shadow_distance", "Shadow distance (m)")),
        &s.shadow_distance, kMinimumShadowDistance, kMaximumShadowDistance);
    if (ui->slider_float(ui->user, StringView(c.text.Text("settings.shadow_cascades", "Shadow cascades (1/2/4)")),
            &s.shadow_cascades, 1.0f, 4.0f))
        s.shadow_cascades = static_cast<float>(Cascades(s.shadow_cascades));
    if (ui->slider_float(ui->user, StringView(c.text.Text("settings.shadow_resolution", "Shadow resolution (0-3)")),
            &s.shadow_resolution, 0.0f, 3.0f))
        s.shadow_resolution = std::clamp(std::round(s.shadow_resolution), 0.0f, 3.0f);
    ui->slider_float(ui->user, StringView(c.text.Text("settings.lod_bias", "Distant detail")),
        &s.lod_bias, kMinimumLodBias, kMaximumLodBias);
    ui->checkbox(ui->user, StringView(c.text.Text("settings.disable_shadows", "Turn shadows off")), &s.disable_shadows);
    if (!s.tune_shadows || DrawUnsupported(c, c.shadows_lookup)) return;
    ui->text(ui->user, StringView(Formatted(c, "text.shadow_now", "Now: shadows {0} m, detail {1}",
        {Decimal(c.shown_shadow_distance.load(), 0), Decimal(c.shown_lod_bias.load(), 2)})));
}

void DrawLogs(Context& c, Settings& s) {
    const auto* ui = c.ui;
    ui->checkbox(ui->user, StringView(c.text.Text("settings.tune_logs", "Reduce the game's logging")), &s.tune_logs);
    ui->checkbox(ui->user, StringView(c.text.Text("settings.strip_stack", "Leave out call stacks")), &s.strip_stack);
    ui->checkbox(ui->user, StringView(c.text.Text("settings.mute_logs", "Stop logging entirely")), &s.mute_logs);
    if (!s.tune_logs || DrawUnsupported(c, c.logs_lookup)) return;
    ui->text(ui->user, StringView(Formatted(c, "text.logs_now", "Game log: {0}",
        {c.shown_logs_muted.load() ? c.text.Text("text.muted", "off") : c.text.Text("text.active", "on")})));
}

void DrawMemory(Context& c, Settings& s) {
    const auto* ui = c.ui;
    ui->checkbox(ui->user, StringView(c.text.Text("settings.clean_heap", "Clean up on a timer (brief hitch)")), &s.clean_heap);
    DrawMinutes(c, c.text.Text("settings.heap_interval", "Cleanup interval (minutes)"),
        s.heap_interval_minutes, kMinimumHeapMinutes, kMaximumHeapMinutes);
    if (ui->button(ui->user, StringView(c.text.Text("settings.clean_now", "Clean up now")), 0.0f, 0.0f))
        c.force_heap_clean.store(true);
    DrawUnsupported(c, c.heap_lookup);
    DrawMinutes(c, c.text.Text("settings.reminder", "Restart reminder (minutes, 0 = off)"),
        s.reminder_minutes, 0, kMaximumReminderMinutes);
}

void DrawStats(Context& c, Settings& s) {
    const auto* ui = c.ui;
    ui->checkbox(ui->user, StringView(c.text.Text("settings.track_stats", "Record hitches")), &s.track_stats);
    StallStats stats;
    {
        std::scoped_lock lock(c.stats_mutex);
        stats = c.stats;
    }
    if (stats.frames == 0) return;
    ui->text(ui->user, StringView(Formatted(c, "stats.frames", "Frames: {0}", {std::to_string(stats.frames)})));
    ui->text(ui->user, StringView(Formatted(c, "stats.stalls",
        "Hitches over 50 ms: {0} (over 100 ms: {1}, over 200 ms: {2})",
        {std::to_string(stats.stalls), std::to_string(stats.stalls_100), std::to_string(stats.stalls_200)})));
    if (stats.stalls != 0) {
        ui->text(ui->user, StringView(Formatted(c, "stats.clamped", "Cut short by the frame limit: {0} frames, {1} ms",
            {std::to_string(stats.clamped_frames), Decimal(stats.truncated_ms, 0)})));
        ui->text(ui->user, StringView(Formatted(c, "stats.last", "Last hitch: {0} ms (game counted {1} ms)",
            {Decimal(stats.last_wall_ms, 0), Decimal(stats.last_unity_ms, 0)})));
        ui->text(ui->user, StringView(Formatted(c, "stats.max", "Longest hitch: {0} ms (game counted {1} ms)",
            {Decimal(stats.max_wall_ms, 0), Decimal(stats.max_unity_ms, 0)})));
    }
    if (ui->button(ui->user, StringView(c.text.Text("stats.reset", "Reset")), 0.0f, 0.0f)) {
        std::scoped_lock lock(c.stats_mutex);
        c.stats = {};
    }
    std::string log_name;
    {
        std::scoped_lock lock(c.log_mutex);
        log_name = c.log_name;
    }
    if (!log_name.empty())
        ui->text(ui->user, StringView(Formatted(c, "stats.logfile", "Log file: {0}", {log_name})));
}

void DrawContent(Context& c, Settings& s) {
    const auto* ui = c.ui;
    if (s.reminder_minutes > 0) {
        const auto minutes = UptimeMinutes(c.process_start);
        if (minutes >= s.reminder_minutes)
            ui->text(ui->user, StringView(Formatted(c, "text.restart_hint",
                "Running for {0} min: restart the game to free memory", {std::to_string(minutes)})));
    }
    const auto tab = [&](const char* locale_key, const char* fallback, const char* stable_id) {
        std::string label = c.text.Text(locale_key, fallback);
        label.append("###").append(stable_id);
        return ui->begin_tab_item(ui->user, StringView(label), nullptr, 0, 1) != 0;
    };
    if (!ui->begin_tab_bar(ui->user, StringView("##performance-tabs"), 0)) return;
    if (tab("tabs.hitches", "Hitches", "hitches")) {
        DrawHitches(c, s);
        ui->end_tab_item(ui->user);
    }
    if (tab("tabs.shadows", "Shadows and detail", "shadows")) {
        DrawShadows(c, s);
        ui->end_tab_item(ui->user);
    }
    if (tab("tabs.logs", "Logs", "logs")) {
        DrawLogs(c, s);
        ui->end_tab_item(ui->user);
    }
    if (tab("tabs.memory", "Memory", "memory")) {
        DrawMemory(c, s);
        ui->end_tab_item(ui->user);
    }
    if (tab("tabs.stats", "Stats", "stats")) {
        DrawStats(c, s);
        ui->end_tab_item(ui->user);
    }
    ui->end_tab_bar(ui->user);
}

void CABBIRD_CALL Draw(void* raw, const CabbirdUiServiceV1*) noexcept {
    auto& c = *static_cast<Context*>(raw);
    try {
        CabbirdWindowStateV1 state{sizeof(state)};
        if (!c.window.id || !Succeeded(c.windows->state(c.windows->user, c.window, &state)) || !state.open) return;
        std::int32_t visible{};
        if (!Succeeded(c.windows->begin(c.windows->user, c.window, 0, &visible))) return;
        struct EndWindow {
            Context& c;
            ~EndWindow() { static_cast<void>(c.windows->end(c.windows->user, c.window)); }
        } end{c};
        if (!visible) return;
        // Render is the only writer once loaded, so editing a copy cannot lose a change.
        Settings before;
        {
            std::scoped_lock lock(c.settings_mutex);
            before = c.settings;
        }
        Settings edited = before;
        DrawContent(c, edited);
        if (edited != before && Valid(edited)) {
            {
                std::scoped_lock lock(c.settings_mutex);
                c.settings = edited;
            }
            c.settings_dirty.store(true);
            if (!c.queue.Queue(Serialize(edited)))
                LogOnce(c, c.save_failure_logged, "log.save_failed", "Performance Tuning settings could not be queued for saving.");
        }
    } catch (...) {
        LogOnce(c, c.draw_failure_logged, "log.draw_failed", "Performance Tuning window update failed.");
    }
}

CabbirdStatusV1 CABBIRD_CALL Load(const CabbirdHostApiV1* host, void** output) noexcept {
    if (!host || !output) return Status(CABBIRD_STATUS_V1_INVALID_ARGUMENT);
    *output = nullptr;
    try {
        auto c = std::make_unique<Context>(host);
        c->core = Query<CabbirdCoreServiceV1>(host, CABBIRD_CORE_SERVICE_V1_ID);
        c->ui = Query<CabbirdUiServiceV1>(host, CABBIRD_UI_SERVICE_V1_ID);
        c->il2cpp = Query<CabbirdIl2CppServiceV1>(host, CABBIRD_IL2CPP_SERVICE_V1_ID);
        c->windows = Query<CabbirdWindowServiceV1>(host, CABBIRD_WINDOW_SERVICE_V1_ID);
        c->lifecycle = Query<CabbirdGameLifecycleServiceV1>(host, CABBIRD_GAME_LIFECYCLE_SERVICE_V1_ID);
        c->config = Query<CabbirdConfigServiceV1>(host, CABBIRD_CONFIG_SERVICE_V1_ID);
        c->plugin_state = Query<CabbirdPluginStateServiceV1>(host, CABBIRD_PLUGIN_STATE_SERVICE_V1_ID);
        c->scheduler = Query<CabbirdSchedulerServiceV1>(host, CABBIRD_SCHEDULER_SERVICE_V1_ID);
        if (!c->ui || !c->ui->text || !c->ui->checkbox || !c->ui->slider_float || !c->ui->button ||
            !c->ui->begin_tab_bar || !c->ui->begin_tab_item || !c->ui->end_tab_item || !c->ui->end_tab_bar ||
            !c->il2cpp || !c->il2cpp->with_runtime || !c->windows || !c->windows->register_window ||
            !c->windows->release_window || !c->windows->state || !c->windows->begin || !c->windows->end ||
            !c->lifecycle || !c->lifecycle->register_stop_cleanup || !c->lifecycle->unregister_stop_cleanup ||
            !c->config || !c->config->register_schema || !c->config->read || !c->config->write_atomic)
            return Status(CABBIRD_STATUS_V1_UNAVAILABLE);

        const auto schema_text = std::string_view(kSchemaJson);
        CabbirdGenerationHandleV1 schema_handle{};
        const auto registered = c->config->register_schema(c->config->user, StringView(kSchemaId), kSchemaVersion,
            {reinterpret_cast<const std::uint8_t*>(schema_text.data()), schema_text.size()}, &schema_handle);
        if (!Succeeded(registered)) return registered;
        c->queue.Bind(host, c->config, kSchemaId, kSchemaVersion);

        std::size_t size{};
        std::uint32_t version{};
        const auto sized = c->config->read(c->config->user, StringView(kSchemaId), &version, {nullptr, 0}, &size);
        if (Succeeded(sized) && size > 0 && size <= 4096) {
            std::string document(size, '\0');
            const auto read = c->config->read(c->config->user, StringView(kSchemaId), &version,
                {reinterpret_cast<std::uint8_t*>(document.data()), document.size()}, &size);
            if (Succeeded(read) && size <= document.size()) {
                document.resize(size);
                Settings loaded;
                if (Parse(document, loaded)) c->settings = loaded;
            }
        }
        c->process_start = ProcessStartTicks();
        if (c->plugin_state && c->plugin_state->directory) {
            char buffer[1024]{};
            std::size_t length = sizeof buffer;
            if (Succeeded(c->plugin_state->directory(c->plugin_state->user, buffer, &length)) && buffer[0] != '\0')
                c->log_directory = std::filesystem::path(Utf8ToWide(buffer)) / L"logs";
        }

        const auto cleanup = c->lifecycle->register_stop_cleanup(c->lifecycle->user, Cleanup, c.get(), &c->cleanup);
        if (!Succeeded(cleanup)) return cleanup;
        *output = c.release();
        return Ok();
    } catch (...) { return Status(CABBIRD_STATUS_V1_FAILED); }
}

CabbirdStatusV1 CABBIRD_CALL Start(void* raw) noexcept {
    try {
        auto& c = *static_cast<Context*>(raw);
        const auto title = c.text.Text("window.title", "Performance Tuning");
        CabbirdWindowSpecV1 spec{};
        spec.struct_size = sizeof(spec);
        spec.id = StringView("performance-tuning");
        spec.title = StringView(title);
        spec.initial_width = 460;
        spec.initial_height = 320;
        spec.minimum_width = 360;
        spec.minimum_height = 200;
        spec.maximum_width = 8192;
        spec.maximum_height = 8192;
        spec.default_open = 1;
        return c.windows->register_window(c.windows->user, &spec, &c.window);
    } catch (...) { return Status(CABBIRD_STATUS_V1_FAILED); }
}

CabbirdStatusV1 CABBIRD_CALL Stop(void* raw, std::uint32_t) noexcept {
    try {
        auto& c = *static_cast<Context*>(raw);
        if (c.settings.track_stats) LogStats(c, "stop");
        static_cast<void>(WritePendingLog(c));
        const bool saved = c.queue.Flush();
        auto result = saved ? Ok() : Status(CABBIRD_STATUS_V1_FAILED);
        if (c.window.id) {
            const auto status = c.windows->release_window(c.windows->user, c.window);
            if (Succeeded(status) || status.code == CABBIRD_STATUS_V1_NOT_FOUND) c.window = {};
            else if (Succeeded(result)) result = status;
        }
        if (c.cleanup.id) {
            const auto status = c.lifecycle->unregister_stop_cleanup(c.lifecycle->user, c.cleanup);
            if (Succeeded(status) || status.code == CABBIRD_STATUS_V1_NOT_FOUND) c.cleanup = {};
            else if (Succeeded(result)) result = status;
        }
        return result;
    } catch (...) { return Status(CABBIRD_STATUS_V1_FAILED); }
}

void CABBIRD_CALL Unload(void* raw) noexcept {
    try { delete static_cast<Context*>(raw); } catch (...) {}
}

}  // namespace

CABBIRD_SDK_EXPORT CabbirdStatusV1 CABBIRD_CALL CabbirdPluginEntryV1(CabbirdPluginDescriptorV1* d) {
    if (!d || d->struct_size < sizeof(*d) || d->api_major != CABBIRD_PLUGIN_API_V1_MAJOR)
        return {CABBIRD_STATUS_V1_INVALID_ARGUMENT, 0, {}};
    *d = {sizeof(*d), CABBIRD_PLUGIN_API_V1_MAJOR, CABBIRD_PLUGIN_API_V1_MINOR,
          StringView("laoyb114514.performance-tuning"), StringView("Performance Tuning"), StringView("laoyb114514"),
          StringView(kPluginVersion), Load, Start, Stop, Unload, Update, Draw};
    return Ok();
}
