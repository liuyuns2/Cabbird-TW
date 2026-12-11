// Automatic purchasing from the NPC shops (home coin and Uni shops).
// Catalog: the game's C# configuration tables (shop groups, shops, goods).
// Purchasing: the game's own Lua shop store, exactly as the shop page sends it
// (CSProtoShopBuyItems with one goods line per request). Game objects are only
// touched inside the Game runtime callback; Render reads a locked snapshot.
#include "cabbird/plugin_support/automation.hpp"
#include "cabbird/plugin_support/xlua_values.hpp"
#include "cabbird/sdk/cpp.hpp"

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <deque>
#include <memory>
#include <mutex>
#include <optional>
#include <set>
#include <string>
#include <vector>

namespace {
using namespace cabbird::sdk;
using namespace cabbird::plugins;
using Object = native::Object;
using Clock = std::chrono::steady_clock;

// Game currency ids (TDCurrency rows) that select the two shop tabs.
constexpr std::int32_t kHomeCoin = 103;  // home shop coin
constexpr std::int32_t kUni = 2;         // Uni
constexpr std::int32_t kCurrencyCost = 10; // TDGoods.costId entry type for currencies
constexpr std::int32_t kNpcShopType = 2;   // TDShopGroup.shopType of NPC shops
constexpr auto kReplyTimeout = std::chrono::seconds(6);
constexpr auto kListSettle = std::chrono::seconds(2);   // a refreshed list already cached shows no arrival
constexpr auto kSentHold = std::chrono::minutes(2);     // an unseen purchase counts as spent at least this long
constexpr auto kErrorBackoff = std::chrono::seconds(5);
constexpr auto kTick = std::chrono::milliseconds(200);
constexpr auto kBalanceRefresh = std::chrono::seconds(1);
constexpr auto kDrawnRecently = std::chrono::seconds(2);  // window counts as visible
constexpr std::size_t kMaxSelected = 2000;
constexpr std::size_t kMaxTableRows = 100000;
constexpr std::uint32_t kDefaultKeep = 10000;
constexpr std::uint32_t kMaxKeep = 2000000000;

enum Tab : int { Home = 0, Uni = 1 };
constexpr std::int32_t Currency(Tab tab) { return tab == Home ? kHomeCoin : kUni; }

struct Goods final { std::int32_t id{}, price{}, currency{}, limit{}; std::string name; };
struct Shop final { std::int32_t id{}; Tab tab{}; std::string name; std::vector<Goods> goods; };

struct Settings final {
    int tab{Home};
    std::vector<std::int32_t> goods;
    std::uint32_t keep_home{kDefaultKeep}, keep_uni{kDefaultKeep};  // currency reserve per tab
    bool operator==(const Settings&) const = default;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(Settings, tab, goods, keep_home, keep_uni)
Json Schema() {
    return ObjectSchema({{"tab", {{"type", "integer"}, {"minimum", 0}, {"maximum", 1}}},
        {"goods", {{"type", "array"}, {"maxItems", kMaxSelected}, {"uniqueItems", true},
            {"items", {{"type", "integer"}, {"minimum", 1}}}}},
        {"keep_home", {{"type", "integer"}, {"minimum", 0}, {"maximum", kMaxKeep}}},
        {"keep_uni", {{"type", "integer"}, {"minimum", 0}, {"maximum", kMaxKeep}}}});
}

struct Job final { std::int32_t shop{}, goods{}, price{}, currency{}, limit{}; double keep{}; };

// A purchase request, kept across runs until the game shows its outcome: whatever happened to
// the reply, it may have been spent.
struct Sent final {
    std::int32_t shop{}, goods{}, currency{};
    double stock_before{};
    std::optional<double> balance_after;  // expected balance once it lands; none for free goods
    Clock::time_point at{};
    bool confirmed{};  // the stock went down; the balance may sync later
};

// Game-thread run state.
struct Run final {
    std::deque<Job> jobs;
    std::set<std::int32_t> listed;
    enum class Wait { None, List, Purchase } wait{Wait::None};
    std::uint32_t player{};  // the character the run was started for
    Clock::time_point deadline{}, settle{};
};

struct Counters final { std::uint32_t purchased{}, pending{}, skipped{}; };

struct Context final {
    explicit Context(const CabbirdHostApiV1* host) : text(host) {}
    Localizer text;
    ConfigStore config;
    const CabbirdCoreServiceV1* core{};
    const CabbirdUiServiceV1* ui{};
    const CabbirdWindowServiceV1* windows{};
    const CabbirdIl2CppServiceV2* il2cpp{};
    CabbirdGenerationHandleV1 window{};
    native::Cache metadata;
    std::atomic<bool> running{}, start{}, stop{}, scan{true};
    std::atomic<Clock::rep> drawn_at{};  // last Draw, steady clock ticks
    std::mutex mutex;  // guards everything below
    Settings settings;
    std::vector<Shop> catalog;
    bool buying{};
    Counters counters;
    std::array<std::string, 2> currency_names;          // per Tab, from TDCurrencyTable
    std::array<std::optional<double>, 2> balances;      // per Tab, from the Lua player store
    // Game thread only.
    Run run;
    std::vector<Sent> sent;         // in Wait::Purchase the last entry is the one in flight
    std::uint32_t sent_player{};    // the character the entries belong to
    Clock::time_point quiet_until{};  // no purchase before: a reloaded plugin does not know what it just sent
    Clock::time_point next_tick{}, next_balance{};
    std::string last_diagnostic;
};

void Log(Context& c, std::string_view detail, CabbirdCoreLogLevelV1 level = CABBIRD_CORE_LOG_LEVEL_V1_WARNING) noexcept {
    try {
        if (c.core && c.core->log)
            c.core->log(c.core->user, level, StringView(std::string("AutoShop: ").append(detail)));
    } catch (...) {}
}
void Diagnostic(Context& c, std::string_view detail) noexcept {
    try { if (detail != c.last_diagnostic) { c.last_diagnostic.assign(detail); Log(c, detail); } } catch (...) {}
}

// ---- C# configuration tables --------------------------------------------------------------
class Tables final {
public:
    explicit Tables(native::Runtime& runtime) : r(runtime) {}
    // Keys of a configuration table. TDShopGroupTable.GetAllShopGroupIds returns an empty cached list in
    // the live game, so the ids come from the table's own key enumerator.
    std::vector<std::int32_t> Keys(std::string_view table) {
        bool create = false;
        auto* instance = r.Invoke(r.Method(table, "GetInstance", "@ref", {"System.Boolean"}, true), nullptr, {&create});
        native::Require(instance != nullptr, "Configuration table is not loaded");
        auto* keys = r.Invoke(r.Method(Class(instance), "GetKeysEnumerator", "@value"), instance);
        native::Require(keys != nullptr, "Configuration table keys are unavailable");
        const auto* next = r.Method(Class(keys), "MoveNext", "System.Boolean");
        const auto* current = r.Method(Class(keys), "get_Current", "System.Int32");
        std::vector<std::int32_t> ids;
        while (ids.size() < kMaxTableRows && r.Value<bool>(r.Invoke(next, keys)))
            ids.push_back(r.Value<std::int32_t>(r.Invoke(current, keys)));
        return ids;
    }
    Object* Row(std::string_view table, std::int32_t id) {
        const auto* get = r.Method(table, "GetData", "@value", {"System.Int32", "System.Boolean"}, true);
        bool create = false;
        return r.Invoke(get, nullptr, {&id, &create});
    }
    std::int32_t Int(Object* row, std::string_view getter) { return r.Value<std::int32_t>(r.Invoke(Getter(row, getter, "System.Int32"), row)); }
    bool Bool(Object* row, std::string_view getter) { return r.Value<bool>(r.Invoke(Getter(row, getter, "System.Boolean"), row)); }
    std::vector<std::int32_t> Ints(Object* row, std::string_view getter) { return r.Ints(r.Invoke(Getter(row, getter, "@ref"), row)); }
    std::vector<std::vector<std::int32_t>> Pairs(Object* row, std::string_view getter) {
        std::vector<std::vector<std::int32_t>> result;
        for (auto* inner : r.Items(r.Invoke(Getter(row, getter, "@ref"), row))) result.push_back(r.Ints(inner));
        return result;
    }
    std::string Lang(Object* row, std::string_view getter) {
        auto* lang = r.Invoke(Getter(row, getter, "@ref"), row);
        if (!lang) return {};
        auto* value = r.Invoke(r.Method(r.Api().v1.il2cpp_object_get_class(lang), "get_value", "System.String"), lang);
        return value ? r.View().ReadString(value).value_or(std::string{}) : std::string{};
    }
private:
    native::ClassInfo* Class(Object* object) { return r.Api().v1.il2cpp_object_get_class(object); }
    const native::MethodInfo* Getter(Object* row, std::string_view name, std::string_view result) {
        native::Require(row != nullptr, "Configuration row is missing");
        return r.Method(r.Api().v1.il2cpp_object_get_class(row), name, result);
    }
    native::Runtime& r;
};

// Row counts at each filter stage, logged after every scan.
struct CatalogStats final { std::size_t groups{}, npc_groups{}, shops{}, goods{}, kept{}, bad{}; std::string error; };

std::vector<Shop> LoadCatalog(native::Runtime& runtime, CatalogStats& stats) {
    Tables t(runtime);
    std::vector<Shop> shops;
    const auto group_ids = t.Keys("Azur.Gameplay.Table.TDShopGroupTable");
    stats.groups = group_ids.size();
    std::set<std::int32_t> seen_shops;
    // One broken row costs only itself.
    const auto guarded = [&](auto&& read) {
        try { read(); } catch (const std::exception& error) { if (!stats.bad++) stats.error = error.what(); }
    };
    for (const auto group_id : group_ids) guarded([&] {
        auto* group = t.Row("Azur.Gameplay.Table.TDShopGroupTable", group_id);
        if (t.Bool(group, "get_isMall") || t.Int(group, "get_shopType") != kNpcShopType) return;
        ++stats.npc_groups;
        for (const auto shop_id : t.Ints(group, "get_shopList")) guarded([&] {
            if (!seen_shops.insert(shop_id).second) return;  // listed by several groups
            ++stats.shops;
            auto* shop = t.Row("Azur.Gameplay.Table.TDShopTable", shop_id);
            const auto name = t.Lang(shop, "get_shopName");
            Shop home{shop_id, Home, name, {}}, uni{shop_id, Uni, name, {}};
            std::set<std::int32_t> seen_goods;
            for (const auto goods_id : t.Ints(shop, "get_goodsList")) guarded([&] {
                if (!seen_goods.insert(goods_id).second) return;
                auto* goods = t.Row("Azur.Gameplay.Table.TDGoodsTable", goods_id);
                ++stats.goods;
                if (t.Bool(goods, "get_isDelete")) return;
                const auto cost = t.Pairs(goods, "get_costId");
                // Only a single plain currency cost is purchasable here; item exchanges are excluded.
                if (cost.size() != 1 || cost[0].size() != 3 || cost[0][0] != kCurrencyCost || cost[0][2] < 0) return;
                const auto limit = t.Int(goods, "get_goodsNum");
                if (limit <= 0) return;
                Goods entry{goods_id, cost[0][2], cost[0][1], limit, t.Lang(goods, "get_goodsName")};
                if (entry.currency == kHomeCoin) { home.goods.push_back(std::move(entry)); ++stats.kept; }
                else if (entry.currency == kUni) { uni.goods.push_back(std::move(entry)); ++stats.kept; }
            });
            if (!home.goods.empty()) shops.push_back(std::move(home));
            if (!uni.goods.empty()) shops.push_back(std::move(uni));
        });
    });
    return shops;
}

// ---- Lua shop store -----------------------------------------------------------------------
class Store final {
public:
    explicit Store(xlua::Values& values) : v(values) {
        auto* stores = v.Get(v.GetGlobal("L_StoreManager"), "_stores");
        shop_ = v.Get(stores, "L_ShopStore");
        player_ = v.Get(stores, "L_PlayerStore");
        native::Require(v.IsTable(shop_) && v.IsTable(player_), "Game shop or player store is unavailable");
    }
    bool Cached(std::int32_t shop) { return v.Get(v.Path(shop_, {"data", "shopList"}), v.Box<std::int32_t>(shop)) != nullptr; }
    void List(std::int32_t shop) { v.CallMethod(shop_, "req_listShopItems", {v.Box<std::int32_t>(shop)}); }
    double Stock(std::int32_t shop, std::int32_t goods) {
        return First(v.CallMethod(shop_, "getStock", {v.Box<std::int32_t>(shop), v.Box<std::int32_t>(goods)}));
    }
    double Balance(std::int32_t currency) { return First(v.CallMethod(player_, "getCurrencyNum", {v.Box<std::int32_t>(currency)})); }
    void Purchase(std::int32_t shop, std::int32_t goods, std::int32_t times) {
        auto* line = v.NewTable();
        v.Set(line, "goods_id", v.Box<std::int32_t>(goods));
        v.Set(line, "slot_id", v.Box<std::int32_t>(goods));  // the shop slot id is the goods id
        v.Set(line, "times", v.Box<std::int32_t>(times));
        auto* items = v.NewTable();
        v.Set(items, v.Box<std::int32_t>(1), line);
        auto* param = v.NewTable();
        v.Set(param, "shop_id", v.Box<std::int32_t>(shop));
        v.Set(param, "items", items);
        v.Set(param, "sign", v.Box<std::int32_t>(0));
        v.CallMethod(shop_, "req_purchaseShopItem", {param});
    }
private:
    double First(const std::vector<Object*>& values) {
        const double value = values.empty() || !values.front() ? 0.0 : v.Number(values.front());
        native::Require(std::isfinite(value), "Game returned a non-finite number");
        return value;
    }
    xlua::Values& v;
    Object* shop_{};
    Object* player_{};
};

void Resolve(Context& c, bool purchased) {
    std::scoped_lock lock(c.mutex);
    if (purchased) ++c.counters.purchased; else ++c.counters.skipped;
    if (c.counters.pending) --c.counters.pending;
}
bool Visible(const Context& c, Clock::time_point now) {
    return now - Clock::time_point(Clock::duration(c.drawn_at.load())) < kDrawnRecently;
}
void Skip(Context& c, const Job& job, std::string_view reason) {
    Log(c, "skipped goods " + std::to_string(job.goods) + " in shop " + std::to_string(job.shop) + ": " + std::string(reason),
        CABBIRD_CORE_LOG_LEVEL_V1_INFO);
    Resolve(c, false);
}
void Finish(Context& c) {
    c.run = {};
    std::scoped_lock lock(c.mutex);
    c.buying = false;
    c.counters.pending = 0;
}

void Fail(Context& c, std::string_view detail) {
    Diagnostic(c, detail);
    c.next_balance = Clock::now() + kErrorBackoff;
    Finish(c);
    std::scoped_lock lock(c.mutex);
    c.balances = {};
}

// The character in the world; 0 while loading or logged out.
std::uint32_t Player(native::Runtime& r) {
    if (r.Value<bool>(r.Invoke(r.Method("Azur.Gameplay.Flows.GameFlow", "get_inLoading", "System.Boolean", {}, true)))) return 0;
    auto* manager = r.Invoke(r.Method("Lens.Gameplay.Modules.Azur.AzurWorld", "get_playerMgr",
        "Azur.Gameplay.PlayerModule.PlayerManager", {}, true));
    return manager ? r.Value<std::uint32_t>(r.Invoke(r.Method(r.Api().v1.il2cpp_object_get_class(manager),
        "get_myPlayerId", "System.UInt32"), manager)) : 0;
}

void BeginRun(Context& c, std::uint32_t player, Clock::time_point now) {
    Finish(c);
    if (!player) { Log(c, "not started: no character in the world"); return; }
    if (player != c.sent_player) c.sent.clear();
    c.sent_player = player;
    // Only here, on the user's own start: a purchase unseen for this long did not land.
    std::erase_if(c.sent, [&](const Sent& sent) { return now - sent.at >= kSentHold; });
    std::vector<Job> jobs;
    {
        std::scoped_lock lock(c.mutex);
        const std::set<std::int32_t> selected(c.settings.goods.begin(), c.settings.goods.end());
        for (const auto& shop : c.catalog)
            for (const auto& goods : shop.goods)
                if (selected.contains(goods.id))
                    jobs.push_back({shop.id, goods.id, goods.price, goods.currency, goods.limit,
                        static_cast<double>(shop.tab == Home ? c.settings.keep_home : c.settings.keep_uni)});
        c.counters = {0, static_cast<std::uint32_t>(jobs.size()), 0};
        c.buying = !jobs.empty();
    }
    c.run.player = player;
    c.run.jobs.assign(jobs.begin(), jobs.end());
}

// Drops the requests whose outcome the game has shown.
void Settle(Context& c, Store& store) {
    for (auto& sent : c.sent)
        if (!sent.confirmed && store.Cached(sent.shop)) sent.confirmed = store.Stock(sent.shop, sent.goods) < sent.stock_before;
    std::erase_if(c.sent, [&](const Sent& sent) {
        if (!sent.balance_after) return sent.confirmed;
        const double balance = store.Balance(sent.currency);
        return balance > 0 && balance <= *sent.balance_after;  // 0 may also be a balance not synced yet
    });
}

// One step of the purchase loop; at most one request is in flight.
void Step(Context& c, Store& store, Clock::time_point now) {
    auto& run = c.run;
    if (run.wait == Run::Wait::Purchase) {
        const auto job = run.jobs.front();
        auto& sent = c.sent.back();
        // A shop gone from the cache reads as no stock, which confirms nothing.
        sent.confirmed = store.Cached(job.shop) && store.Stock(job.shop, job.goods) < sent.stock_before;
        if (!sent.confirmed && now < run.deadline) return;
        run.wait = Run::Wait::None; run.jobs.pop_front();
        if (sent.confirmed) Resolve(c, true);
        else Skip(c, job, "purchase not confirmed within the reply timeout");
        return;
    }
    if (run.jobs.empty()) { Finish(c); return; }
    const auto job = run.jobs.front();
    const bool cached = store.Cached(job.shop);
    if (run.listed.insert(job.shop).second) {  // once per run even when cached: the cache misses a restock
        store.List(job.shop);
        run.wait = Run::Wait::List; run.deadline = now + kReplyTimeout; run.settle = now + kListSettle;
        return;
    }
    if (run.wait == Run::Wait::List && now < (cached ? run.settle : run.deadline)) return;
    run.wait = Run::Wait::None;
    if (!cached) {
        while (!run.jobs.empty() && run.jobs.front().shop == job.shop) {
            const auto skipped = run.jobs.front();
            run.jobs.pop_front();
            Skip(c, skipped, "shop stock did not arrive");
        }
        return;
    }
    // The latest ticks and reserve. During a run the reserve only goes up: a number being typed
    // passes through lower ones.
    bool ticked;
    double keep = job.keep;
    {
        std::scoped_lock lock(c.mutex);
        ticked = std::ranges::find(c.settings.goods, job.goods) != c.settings.goods.end();
        keep = std::max(keep, static_cast<double>(job.currency == kHomeCoin ? c.settings.keep_home : c.settings.keep_uni));
    }
    if (!ticked) { run.jobs.pop_front(); Skip(c, job, "no longer selected"); return; }
    Settle(c, store);
    if (std::ranges::any_of(c.sent, [&](const Sent& sent) { return !sent.confirmed && sent.shop == job.shop && sent.goods == job.goods; })) {
        run.jobs.pop_front(); Skip(c, job, "an earlier purchase of it is still unconfirmed"); return;
    }
    const double stock_before = store.Stock(job.shop, job.goods);
    const double stock = std::min(stock_before, static_cast<double>(job.limit));
    if (stock < 1) { run.jobs.pop_front(); Skip(c, job, "sold out or not restocked yet"); return; }
    auto times = static_cast<std::int32_t>(stock);
    std::optional<double> balance_after;
    if (job.price != 0) {
        double balance = store.Balance(job.currency);
        for (const auto& sent : c.sent)
            if (sent.currency == job.currency && sent.balance_after) balance = std::min(balance, *sent.balance_after);
        times = static_cast<std::int32_t>(std::min(stock, std::floor(std::max(0.0, balance - keep) / job.price)));
        if (times < 1) { run.jobs.pop_front(); Skip(c, job, "not enough currency above the reserve"); return; }
        balance_after = balance - static_cast<double>(times) * job.price;
    }
    // Recorded first: a call that throws may still have sent it.
    c.sent.push_back({job.shop, job.goods, job.currency, stock_before, balance_after, now, false});
    run.wait = Run::Wait::Purchase; run.deadline = now + kReplyTimeout;
    store.Purchase(job.shop, job.goods, times);
}

CabbirdStatusV1 CABBIRD_CALL GameTick(void* raw, const CabbirdIl2CppApiV2* api) noexcept {
    auto& c = *static_cast<Context*>(raw);
    try {
        const bool start = c.start.exchange(false);  // taken first: a tick that fails must not start a run later
        if (!api) return Status(CABBIRD_STATUS_V1_UNAVAILABLE);
        native::Runtime runtime(*api, &c.metadata);
        const auto now = Clock::now();
        if (c.scan.exchange(false)) {
            CatalogStats stats;
            auto catalog = LoadCatalog(runtime, stats);
            Tables tables(runtime);
            std::array<std::string, 2> names;
            try {
                for (const auto tab : {Home, Uni})
                    names[tab] = tables.Lang(tables.Row("Azur.Gameplay.Table.TDCurrencyTable", Currency(tab)), "get_name");
            } catch (const std::exception& error) { Log(c, error.what()); }
            Log(c, "catalog groups=" + std::to_string(stats.groups) + " npc_groups=" + std::to_string(stats.npc_groups) +
                " shops=" + std::to_string(stats.shops) + " goods=" + std::to_string(stats.goods) +
                " kept=" + std::to_string(stats.kept), CABBIRD_CORE_LOG_LEVEL_V1_INFO);
            if (stats.bad) Log(c, "skipped " + std::to_string(stats.bad) + " unreadable catalog rows, first: " + stats.error);
            std::scoped_lock lock(c.mutex);
            c.catalog = std::move(catalog);
            c.currency_names = std::move(names);
        }
        if (c.stop.exchange(false)) Finish(c);
        if (start) BeginRun(c, Player(runtime), now);
        bool buying;
        { std::scoped_lock lock(c.mutex); buying = c.buying; }
        // A run never outlives the session it was started in.
        if (buying && Player(runtime) != c.run.player) {
            Log(c, "stopped: the character left the world");
            Finish(c);
            return Ok();
        }
        const bool refresh = now >= c.next_balance && (buying || Visible(c, now));
        if (!buying && !refresh) return Ok();
        xlua::Values values(runtime);
        Store store(values);
        if (refresh) {
            c.next_balance = now + kBalanceRefresh;
            const std::array<std::optional<double>, 2> balances{store.Balance(Currency(Home)), store.Balance(Currency(Uni))};
            std::scoped_lock lock(c.mutex);
            c.balances = balances;
        }
        if (buying && now >= c.quiet_until) Step(c, store, now);
        return Ok();
    } catch (const std::exception& error) {
        Fail(c, error.what());
        return Status(CABBIRD_STATUS_V1_FAILED);
    } catch (...) {
        Fail(c, "Game update failed");
        return Status(CABBIRD_STATUS_V1_FAILED);
    }
}

void CABBIRD_CALL Update(void* raw, double) noexcept {
    try {
        auto& c = *static_cast<Context*>(raw);
        if (!c.running.load()) return;
        const auto now = Clock::now();
        if (now < c.next_tick) return;
        c.next_tick = now + kTick;
        bool idle;
        { std::scoped_lock lock(c.mutex); idle = !c.buying; }
        const bool balance_due = now >= c.next_balance && Visible(c, now);
        if (idle && !c.start.load() && !c.stop.load() && !c.scan.load() && !balance_due) return;
        // Without the game there is nothing to wait for: a run must not pick itself up later.
        if (!Succeeded(c.il2cpp->with_runtime_v2(c.il2cpp->user, GameTick, &c))) { c.start.store(false); Finish(c); }
    } catch (...) {}
}

void SaveSettings(Context& c) {
    if (!c.config.Queue(Json(c.settings))) Log(c, "settings could not be queued for saving");
}

void CABBIRD_CALL Draw(void* raw, const CabbirdUiServiceV1*) noexcept {
    try {
        auto& c = *static_cast<Context*>(raw);
        if (!c.window.id) return;
        const automation::WindowFrame frame(c.windows, c.window);
        if (!frame) return;
        c.drawn_at.store(Clock::now().time_since_epoch().count());
        const auto* ui = c.ui;
        std::scoped_lock lock(c.mutex);
        // Start / stop with run counters.
        if (c.buying) {
            if (ui->button(ui->user, StringView(c.text.Text("action.stop", "Stop")), 0, 0)) c.stop.store(true);
            ui->same_line(ui->user, 0, -1);
            const auto purchased = std::to_string(c.counters.purchased), pending = std::to_string(c.counters.pending),
                skipped = std::to_string(c.counters.skipped);
            const std::array<std::string_view, 3> args{purchased, pending, skipped};
            ui->text(ui->user, StringView(c.text.Format("run.counters", "Purchased {0}  Pending {1}  Skipped {2}", args)));
        } else {
            if (ui->button_enabled(ui->user, StringView(c.text.Text("action.start", "Start")), 0, 0,
                    !c.catalog.empty() && !c.settings.goods.empty() && !c.start.load()))
                c.start.store(true);
            // Rescan when the shop tables could not be read.
            if (c.catalog.empty()) {
                ui->same_line(ui->user, 0, -1);
                if (ui->button_enabled(ui->user, StringView(c.text.Text("action.scan", "Scan")), 0, 0, !c.scan.load()))
                    c.scan.store(true);
            }
        }
        // Shop tab switch.
        const auto tab_button = [&](Tab tab, std::string label) {
            if (ui->button_selected(ui->user, StringView(label), 0, 0, c.settings.tab == tab, 1) && c.settings.tab != tab) {
                c.settings.tab = tab; SaveSettings(c);
            }
        };
        tab_button(Home, c.text.Text("tab.home", "Home"));
        ui->same_line(ui->user, 0, -1);
        tab_button(Uni, c.text.Text("tab.uni", "Uni shops"));
        // Currency reserve of the active tab.
        auto& keep = c.settings.tab == Home ? c.settings.keep_home : c.settings.keep_uni;
        ui->set_next_item_width(ui->user, 140);
        if (ui->input_uint32(ui->user, StringView("##keep"), &keep, 1000, 10000)) {
            keep = std::min(keep, kMaxKeep);
            SaveSettings(c);
        }
        ui->same_line(ui->user, 0, -1);
        const auto& balance = c.balances[c.settings.tab];
        const auto amount = balance ? std::to_string(static_cast<std::int64_t>(*balance)) : std::string("-");
        auto currency = c.currency_names[c.settings.tab];
        if (currency.empty()) currency = c.settings.tab == Home ? c.text.Text("tab.home", "Home") : c.text.Text("tab.uni", "Uni shops");
        const std::array<std::string_view, 2> keep_args{currency, amount};
        ui->text(ui->user, StringView(c.text.Format("settings.keep", "{0} reserve, balance {1}", keep_args)));
        // Goods list grouped by shop.
        if (!ui->begin_child(ui->user, StringView("auto-shop.goods"), 0, 0, 0)) { ui->end_child(ui->user); return; }
        bool first = true;
        for (const auto& shop : c.catalog) {
            if (shop.tab != c.settings.tab) continue;
            if (!first) ui->separator(ui->user);
            first = false;
            ui->text(ui->user, StringView(shop.name));  // game data
            if (!ui->begin_table(ui->user, StringView("##shop-" + std::to_string(shop.id) + '-' + std::to_string(shop.tab)), 2,
                    CABBIRD_UI_TABLE_V1_SIZING_FIXED_FIT, 0, 0)) continue;
            for (const auto& goods : shop.goods) {
                ui->table_next_row(ui->user);
                ui->table_next_column(ui->user);
                ui->text(ui->user, StringView(goods.name));  // game data
                ui->table_next_column(ui->user);
                auto& selected = c.settings.goods;
                const auto found = std::find(selected.begin(), selected.end(), goods.id);
                int value = found != selected.end();
                if (ui->checkbox(ui->user, StringView("##goods-" + std::to_string(goods.id)), &value)) {
                    if (value && found == selected.end() && selected.size() < kMaxSelected) selected.push_back(goods.id);
                    else if (!value && found != selected.end()) selected.erase(found);
                    SaveSettings(c);
                }
            }
            ui->end_table(ui->user);
        }
        ui->end_child(ui->user);
    } catch (...) {}
}

CabbirdStatusV1 CABBIRD_CALL Load(const CabbirdHostApiV1* host, void** output) noexcept {
    if (!host || !output) return Status(CABBIRD_STATUS_V1_INVALID_ARGUMENT);
    *output = nullptr;
    try {
        auto c = std::make_unique<Context>(host);
        c->core = Query<CabbirdCoreServiceV1>(host, CABBIRD_CORE_SERVICE_V1_ID);
        c->ui = Query<CabbirdUiServiceV1>(host, CABBIRD_UI_SERVICE_V1_ID);
        c->windows = Query<CabbirdWindowServiceV1>(host, CABBIRD_WINDOW_SERVICE_V1_ID);
        const auto runtime = Host(host).Query<CabbirdIl2CppServiceV2>(CABBIRD_IL2CPP_SERVICE_V2_ID, 2);
        if (runtime && runtime->struct_size >= sizeof(CabbirdIl2CppServiceV2)) c->il2cpp = runtime.get();
        if (!c->core || !c->ui || !c->ui->text || !c->ui->button || !c->ui->button_enabled || !c->ui->button_selected ||
            !c->ui->checkbox || !c->ui->input_uint32 || !c->ui->set_next_item_width || !c->ui->same_line || !c->ui->separator || !c->ui->begin_child || !c->ui->end_child ||
            !c->ui->begin_table || !c->ui->table_next_row || !c->ui->table_next_column || !c->ui->end_table ||
            !c->windows || !c->windows->register_window || !c->windows->release_window || !c->windows->begin ||
            !c->windows->end || !c->windows->state || !c->il2cpp || !c->il2cpp->with_runtime_v2)
            return Status(CABBIRD_STATUS_V1_UNAVAILABLE);
        const auto config_status = c->config.Bind(host, "auto-shop-settings", Schema());
        if (!Succeeded(config_status)) return config_status;
        try {
            if (const auto value = c->config.Read()) {
                auto saved = value->get<Settings>();
                native::Require((saved.tab == Home || saved.tab == Uni) && saved.keep_home <= kMaxKeep && saved.keep_uni <= kMaxKeep,
                    "saved settings are out of range");
                std::set<std::int32_t> seen;  // the schema refuses to save ids that repeat or are not positive
                std::erase_if(saved.goods, [&](std::int32_t id) { return id <= 0 || !seen.insert(id).second; });
                native::Require(saved.goods.size() <= kMaxSelected, "too many saved goods");
                c->settings = std::move(saved);
            }
        } catch (const std::exception& error) {
            Log(*c, std::string("invalid saved settings, using defaults: ") + error.what());
        }
        *output = c.release();
        return Ok();
    } catch (...) { return Status(CABBIRD_STATUS_V1_FAILED); }
}
CabbirdStatusV1 CABBIRD_CALL Start(void* raw) noexcept {
    try {
        auto& c = *static_cast<Context*>(raw);
        const auto title = c.text.Text("window.title", "Auto Shop");
        CabbirdWindowSpecV1 spec{};
        spec.struct_size = sizeof(spec); spec.id = StringView("auto-shop"); spec.title = StringView(title);
        spec.initial_width = 380; spec.initial_height = 560;
        spec.minimum_width = 100; spec.minimum_height = 100;
        spec.maximum_width = 8192; spec.maximum_height = 8192; spec.default_open = 1;
        const auto status = c.windows->register_window(c.windows->user, &spec, &c.window);
        c.quiet_until = Clock::now() + kReplyTimeout;
        if (Succeeded(status)) c.running.store(true);
        return status;
    } catch (...) { return Status(CABBIRD_STATUS_V1_FAILED); }
}
CabbirdStatusV1 CABBIRD_CALL Stop(void* raw, std::uint32_t) noexcept {
    try {
        auto& c = *static_cast<Context*>(raw);
        c.running.store(false);
        // The host has drained Game and Render callbacks; nothing of this run may carry over to the next start.
        Finish(c);
        c.start.store(false); c.stop.store(false);
        { std::scoped_lock lock(c.mutex); c.counters = {}; c.balances = {}; }
        auto result = c.config.Stop() ? Ok() : Status(CABBIRD_STATUS_V1_FAILED);
        if (c.window.id) {
            const auto status = c.windows->release_window(c.windows->user, c.window);
            if (Succeeded(status) || status.code == CABBIRD_STATUS_V1_NOT_FOUND) c.window = {};
            else if (Succeeded(result)) result = status;
        }
        return result;
    } catch (...) { return Status(CABBIRD_STATUS_V1_FAILED); }
}
void CABBIRD_CALL Unload(void* raw) noexcept { try { delete static_cast<Context*>(raw); } catch (...) {} }
} // namespace

CABBIRD_SDK_EXPORT CabbirdStatusV1 CABBIRD_CALL CabbirdPluginEntryV1(CabbirdPluginDescriptorV1* d) {
    if (!d || d->struct_size < sizeof(*d) || d->api_major != CABBIRD_PLUGIN_API_V1_MAJOR)
        return {CABBIRD_STATUS_V1_INVALID_ARGUMENT, 0, {}};
    *d = {sizeof(*d), CABBIRD_PLUGIN_API_V1_MAJOR, CABBIRD_PLUGIN_API_V1_MINOR,
        StringView("cabbird.auto-shop"), StringView("Auto Shop"), StringView("Cabbird / Compeador"),
        StringView("1.0.0"), Load, Start, Stop, Unload, Update, Draw};
    return Ok();
}
