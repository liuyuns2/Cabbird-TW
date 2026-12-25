#include "home_feed.hpp"

#include "home_foods.hpp"
#include "home_scan.hpp"

#include <algorithm>
#include <iterator>
#include <nlohmann/json.hpp>

namespace home_kibo {
namespace {
constexpr char kFeedHeadLua[] = R"LUA(
local function pget(f)
  local ok, v = pcall(f)
  if ok then return v end
  return nil
end
local function num(v)
  return math.floor(tonumber(v) or tonumber(tostring(v or "")) or 0)
end
local cs = pget(function() return L_HomeStore:getCsHomeStore() end)
if cs == nil then return '{"ok":false,"error":"no-store"}' end
local module = pget(function() return cs.satietyModule end)
if module == nil then return '{"ok":false,"error":"no-table"}' end
)LUA";

constexpr char kFeedReadLua[] = R"LUA(
local group = pget(function() return CS.Lens.Gameplay.Home.EHomeBuildGroupType.PET_DINING_TABLR end)
local canteen = pget(function() return module:GetBuildingByGroupType(group) end)
local guid = canteen and num(pget(function() return canteen.guid end)) or 0
if guid <= 0 then return '{"ok":false,"error":"no-table"}' end
local okCur, cur, max = pcall(function() return module:GetBuildingSatiety(guid, 0, 0) end)
if not okCur then return '{"ok":false,"error":"no-table"}' end
local function foods(list, id, count, limit)
  local out = {}
  local n = num(pget(function() return list.Count end))
  for i = 0, n - 1 do
    local item = pget(function() return list[i] end)
    if item ~= nil then
      local key = num(pget(function() return id(item) end))
      local have = num(pget(function() return count(item) end))
      if key > 0 and have > 0 then
        out[#out + 1] = string.format('{"i":%d,"n":%d,"m":%d}', key, have,
          num(pget(function() return limit(key) end)))
      end
    end
  end
  return table.concat(out, ",")
end
local bag = foods(pget(function() return module:GetBagFoodItemList() end),
  function(v) return v.itemId end, function(v) return v.itemNum end,
  function(id) return module:GetMaxFoodCanUseNum(guid, id) end)
local served = foods(pget(function() return module:GetPetCanteenFoods(guid) end),
  function(v) return v.itemid end, function(v) return v.itemnum end,
  function(id) return module:GetMaxFoodCanRemoveNum(guid, id) end)
local hub = {}
local hubList = pget(function() return cs:GetHomeHubStationedPetGuidList() end)
if hubList == nil then return '{"ok":false,"error":"no-store"}' end
pcall(function()
  for i = 0, hubList.Count - 1 do hub[tostring(hubList[i])] = true end
end)
local pets = {}
for _, p in pairs(pget(function() return L_PetStore:getPetList() end) or {}) do
  local id = tostring(pget(function() return p.guid end) or "")
  -- Some bindings only expose Contains.
  if hub[id] or pget(function() return hubList:Contains(p.guid) end) == true then
    local value = tonumber(pget(function() return p.satiety_val end))
    local hungry = pget(function() return p.work_hungry end)
    local eating = pget(function() return module:IsEating(CS.System.UInt64.Parse(id)) end)
    pets[#pets + 1] = string.format('{"g":"%s","s":%d,"h":%s,"e":%s}', id,
      value and math.floor(value) or -1, tostring(hungry == true or hungry == 1),
      tostring(eating == true))
  end
end
return string.format('{"ok":true,"t":%d,"c":%d,"x":%d,"bag":[%s],"served":[%s],"pets":[%s]}',
  guid, num(cur), num(max), bag, served, table.concat(pets, ","))
)LUA";

// The same message the dining table page sends: protocol 6540, operate type 1 puts food on the
// table and 0 takes it back, and every entry is an item of type 3.
constexpr char kFeedMoveLua[] = R"LUA(
local CB = pget(function() return CS.Azur.Gameplay.Core.Net.OnNetMsgCallback end)
if type(CB) ~= "table" then return '{"ok":false,"error":"no-callback-type"}' end
local okCb, cb = pcall(function() return CB(function(code, message) end) end)
if not okCb or cb == nil then return '{"ok":false,"error":"no-callback"}' end
local ok = pcall(function()
  local request = CS.Protocal.Cs.CSAddPetFood()
  request.buildGuid = {TABLE}
  request.operateType = {OPERATION}
  for _, entry in ipairs({{ITEMS}}) do
    local item = CS.Protocal.Cs.CommonItem()
    item.itemtype = 3
    item.itemid = entry[1]
    item.itemnum = entry[2]
    request.items:Add(item)
  end
  if request.items.Count < 1 then error("items") end
  CS.Azur.Gameplay.Core.Net.NetManager.SendMessage(
    CS.Protocal.ProtoID.CSProtoIDType.CSProtoAddPetFood, request, cb, false)
end)
return '{"ok":' .. tostring(ok) .. ',"error":"feed-send"}'
)LUA";

void Replace(std::string& text, std::string_view token, const std::string& value) {
    if (const auto at = text.find(token); at != std::string::npos) text.replace(at, token.size(), value);
}

bool Reply(const nlohmann::json& document, std::string& error) {
    if (document.is_object() && document.value("ok", false)) return true;
    error = document.is_object() ? document.value("error", std::string("lua")) : std::string("lua");
    return false;
}
}  // namespace

int FoodScore(int id) {
    const auto found = std::lower_bound(std::begin(kFoodScores), std::end(kFoodScores), id,
        [](const FoodEntry& entry, int value) { return entry.id < value; });
    return found != std::end(kFoodScores) && found->id == id ? found->score : 0;
}

bool ParseFeedTable(const std::string& text, FeedTable& table, std::string& error) {
    table = {};
    try {
        const auto document = nlohmann::json::parse(text);
        if (!Reply(document, error)) return false;
        table.guid = document.at("t").get<unsigned>();
        table.current = document.at("c").get<long long>();
        table.maximum = document.at("x").get<long long>();
        const auto foods = [](const nlohmann::json& list, std::vector<FeedFood>& out) {
            for (const auto& item : list) {
                const FeedFood food{item.at("i").get<int>(), item.at("n").get<int>(), item.at("m").get<int>()};
                const auto same = std::find_if(out.begin(), out.end(),
                    [&](const FeedFood& other) { return other.id == food.id; });
                if (same == out.end()) out.push_back(food);
                else same->count += food.count;
            }
        };
        foods(document.at("bag"), table.bag);
        foods(document.at("served"), table.served);
        // Only what a Kibo can eat, cheapest first.
        std::erase_if(table.bag, [](const FeedFood& food) { return FoodScore(food.id) <= 0; });
        std::sort(table.bag.begin(), table.bag.end(), [](const FeedFood& a, const FeedFood& b) {
            const int left = FoodScore(a.id), right = FoodScore(b.id);
            return left != right ? left < right : a.id < b.id;
        });
        for (const auto& item : document.at("pets"))
            table.pets.push_back({item.at("g").get<std::string>(), item.at("s").get<int>(),
                                  item.at("h").get<bool>(), item.at("e").get<bool>()});
        return true;
    } catch (...) {
        error = "lua";
        return false;
    }
}

bool ReadFeedTable(const CabbirdIl2CppApiV1& api, FeedTable& table, std::string& error) {
    std::string output;
    const std::string source = std::string(kFeedHeadLua) + kFeedReadLua;
    return RunScript(api, source.c_str(), output, error) && ParseFeedTable(output, table, error);
}

bool MoveFood(const CabbirdIl2CppApiV1& api, unsigned table, bool add,
              const std::vector<FeedFood>& items, std::string& error) {
    if (table == 0 || items.empty()) {
        error = "no-table";
        return false;
    }
    std::string list;
    for (const auto& item : items) {
        if (!list.empty()) list += ",";
        list += "{" + std::to_string(item.id) + "," + std::to_string(item.count) + "}";
    }
    std::string source = std::string(kFeedHeadLua) + kFeedMoveLua;
    Replace(source, "{TABLE}", std::to_string(table));
    Replace(source, "{OPERATION}", add ? "1" : "0");
    Replace(source, "{ITEMS}", list);
    std::string output;
    if (!RunScript(api, source.c_str(), output, error)) return false;
    return Reply(nlohmann::json::parse(output, nullptr, false), error);
}

}  // namespace home_kibo
