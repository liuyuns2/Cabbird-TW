#pragma once

// Feeding round for the homestead. Crafting Kibo pay satiety per product and keep their refund
// traits at zero satiety, while gatherers slow down without it, so the dining table is left empty
// and filled only for a short round: the crafting Kibo go to the warehouse, the table is filled for
// the rest, whatever is left is taken back, and the crafting Kibo return to the same stations.
#include "home_data.hpp"
#include "home_dispatch.hpp"

#include "cabbird/sdk/services/il2cpp.h"

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <memory>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace home_kibo {

inline constexpr int kFullSatiety = 100;

struct FeedFood {
    int id{};
    int count{};
    // What the table still takes of this food (bag) or gives back (table).
    int limit{};
};
struct FeedPet {
    std::string guid;
    int satiety{-1};  // -1: the game did not report it
    bool hungry{};
    bool eating{};
};
struct FeedTable {
    unsigned guid{};
    long long current{};
    long long maximum{};
    std::vector<FeedFood> bag;
    std::vector<FeedFood> served;
    std::vector<FeedPet> pets;
};

bool ParseFeedTable(const std::string& json, FeedTable& table, std::string& error);
// Game domain only: the dining table, the edible items in the bag and the stationed Kibo.
bool ReadFeedTable(const CabbirdIl2CppApiV1& api, FeedTable& table, std::string& error);
// Game domain only: puts food on the table, or takes it back.
bool MoveFood(const CabbirdIl2CppApiV1& api, unsigned table, bool add,
              const std::vector<FeedFood>& items, std::string& error);

// Satiety one unit of a food restores; 0 for anything a Kibo does not eat.
int FoodScore(int id);

inline int FeedPortions(long long missing, const FeedFood& food) {
    const int score = FoodScore(food.id);
    if (missing <= 0 || score <= 0) return 0;
    const long long wanted = (missing + score - 1) / score;
    return static_cast<int>(std::min<long long>(wanted, std::max(0, std::min(food.count, food.limit))));
}

enum class FeedStage { Idle, Scanning, Withdrawing, Serving, Eating, Clearing, Restoring, Verifying };

// Everything the round needs from the plugin. Ready() is false while a scan or a dispatch runs.
class FeedHost {
public:
    virtual ~FeedHost() = default;
    virtual bool Ready() = 0;
    virtual void Rescan() = 0;
    // Null unless the last scan succeeded.
    virtual std::shared_ptr<const Snapshot> Current() = 0;
    virtual void Run(std::vector<DispatchStep> steps) = 0;
    virtual bool Read(FeedTable& table, std::string& error) = 0;
    virtual bool Move(unsigned table, bool add, const std::vector<FeedFood>& items, std::string& error) = 0;
    // The Kibo still to be put back, kept across a restart. Empty clears it.
    virtual void Save(const std::vector<DispatchStep>& steps) = 0;
};

class FeedRound {
public:
    using Time = std::chrono::steady_clock::time_point;

    [[nodiscard]] FeedStage Stage() const { return stage_; }
    [[nodiscard]] bool Active() const { return stage_ != FeedStage::Idle; }
    // Text key of the last result, empty when there is none.
    [[nodiscard]] const std::string& Result() const { return result_; }
    [[nodiscard]] std::size_t Waiting() const { return restore_.size(); }
    [[nodiscard]] const FeedTable& Table() const { return table_; }

    void Resume(std::vector<DispatchStep> steps) { restore_ = std::move(steps); }

    void Begin() { if (!Active()) start_ = true; }
    void Forget() { if (!Active()) restore_.clear(); }
    void PutBack() { if (!Active() && !restore_.empty()) returnOnly_ = true; }
    void Cancel() { if (Active()) cancel_ = true; start_ = false; }

    void Tick(FeedHost& host, bool automatic, int food, Time now) {
        if (!host.Ready() || now < next_) {
            if (start_ || returnOnly_ || cancel_) next_ = std::min(next_, now);
            return;
        }
        switch (stage_) {
        case FeedStage::Idle: Idle(host, automatic, food, now); break;
        case FeedStage::Scanning: Plan(host, now); break;
        case FeedStage::Withdrawing: Withdrawn(host, now); break;
        case FeedStage::Serving: Serve(host, food, now); break;
        case FeedStage::Eating: Eat(host, now); break;
        case FeedStage::Clearing: Clear(host, now); break;
        case FeedStage::Restoring: Restore(host, now); break;
        case FeedStage::Verifying: Verify(host, now); break;
        }
    }

private:
    using Seconds = std::chrono::seconds;
    using Minutes = std::chrono::minutes;

    void To(FeedStage stage, Time next) {
        stage_ = stage;
        next_ = next;
        tries_ = 0;
    }
    void Finish(Time now, std::string result) {
        result_ = std::move(result);
        cancel_ = start_ = false;
        workers_.clear();
        cooldown_ = now + Minutes(30);
        To(FeedStage::Idle, now + Seconds(5));
    }
    void Idle(FeedHost& host, bool automatic, int food, Time now) {
        cancel_ = false;
        if (returnOnly_ || (start_ && !restore_.empty())) {
            // Kibo from an interrupted round go back before anything else is withdrawn.
            returnOnly_ = start_ = false;
            result_.clear();
            To(FeedStage::Restoring, now);
            return;
        }
        if (!start_ && (!automatic || now < cooldown_ || !restore_.empty())) return;
        const bool manual = std::exchange(start_, false);
        next_ = now + Minutes(1);
        const auto snapshot = host.Current();
        if (!snapshot || !snapshot->ok || !snapshot->hubMembers) {
            if (manual) result_ = "scan";
            return;
        }
        std::string error;
        FeedTable table;
        if (!host.Read(table, error)) {
            result_ = error;
            return;
        }
        table_ = table;
        if (!FoodIn(table.bag, food)) {
            result_ = "food";
            return;
        }
        const auto crafters = CrafterGuids(*snapshot);
        const bool hungry = std::any_of(table.pets.begin(), table.pets.end(), [&](const FeedPet& pet) {
            return (pet.hungry || pet.satiety == 0) && !crafters.contains(pet.guid);
        });
        if (!manual && !hungry) return;
        long long missing = 0;
        bool known = false;
        for (const auto& pet : table.pets) {
            if (crafters.contains(pet.guid) || pet.satiety < 0) continue;
            known = true;
            missing += std::max(0, kFullSatiety - pet.satiety);
        }
        if (!known || missing == 0) {
            // Nothing is withdrawn for Kibo that cannot eat.
            result_ = known ? "full" : "nobody";
            return;
        }
        result_.clear();
        // The player may have moved Kibo since the last scan.
        host.Rescan();
        To(FeedStage::Scanning, now + Seconds(1));
    }
    void Plan(FeedHost& host, Time now) {
        const auto snapshot = host.Current();
        if (cancel_ || !snapshot || !snapshot->ok || !snapshot->hubMembers) {
            Finish(now, cancel_ ? "cancelled" : "scan");
            return;
        }
        std::vector<DispatchStep> withdraw;
        std::set<std::string> crafters;
        const std::set<std::string> hub(snapshot->hubMembers->begin(), snapshot->hubMembers->end());
        for (const auto& post : CraftingPosts(*snapshot)) {
            if (!hub.contains(post.petGuid) || !crafters.insert(post.petGuid).second) continue;
            DispatchStep exit;
            exit.petGuid = post.petGuid;
            exit.petName = post.petName;
            exit.slot = "station";
            exit.buildGuid = post.buildGuid;
            exit.buildGuidValue = post.buildGuidValue;
            exit.exitHubOnly = true;
            exit.placementIndex = kIndependentWithdrawal;
            withdraw.push_back(exit);
            DispatchStep back;
            back.petGuid = post.petGuid;
            back.petName = post.petName;
            back.homeLimit = snapshot->limit;
            back.buildGuid = post.buildGuid;
            back.buildGuidValue = post.buildGuidValue;
            back.buildName = post.buildName;
            back.labor = post.labor;
            back.petStatus = 0;
            back.slot = "station";
            restore_.push_back(std::move(back));
        }
        for (const auto& guid : hub)
            if (!crafters.contains(guid)) workers_.insert(guid);
        if (workers_.empty() || snapshot->limit <= 0) {
            restore_.clear();
            Finish(now, "nobody");
            return;
        }
        if (withdraw.empty()) {
            To(FeedStage::Serving, now);
            return;
        }
        host.Save(restore_);
        host.Run(std::move(withdraw));
        To(FeedStage::Withdrawing, now + Seconds(1));
    }
    void Withdrawn(FeedHost& host, Time now) {
        if (cancel_) {
            To(FeedStage::Restoring, now);
            return;
        }
        const auto snapshot = host.Current();
        if (!snapshot || !snapshot->ok || !snapshot->hubMembers) {
            if (++tries_ > 3) Abort("scan", now);
            else { host.Rescan(); next_ = now + Seconds(10); }
            return;
        }
        const std::set<std::string> hub(snapshot->hubMembers->begin(), snapshot->hubMembers->end());
        if (std::any_of(restore_.begin(), restore_.end(),
                        [&](const DispatchStep& step) { return hub.contains(step.petGuid); })) {
            // A crafting Kibo that stayed would eat the food: put the others back instead.
            Abort("withdraw", now);
            return;
        }
        To(FeedStage::Serving, now);
    }
    void Serve(FeedHost& host, int food, Time now) {
        std::string error;
        if (cancel_ || !host.Read(table_, error)) {
            Abort(cancel_ ? "cancelled" : error, now);
            return;
        }
        long long missing = 0;
        for (const auto& pet : table_.pets)
            if (workers_.contains(pet.guid) && pet.satiety >= 0)
                missing += std::max(0, kFullSatiety - pet.satiety);
        missing -= table_.current;
        const auto* stock = FoodIn(table_.bag, food);
        const FeedFood portion{food, stock ? FeedPortions(missing, *stock) : 0, 0};
        if (portion.count <= 0 && table_.current <= 0) {
            Abort(stock ? "full" : "food", now);
            return;
        }
        if (portion.count > 0 && !host.Move(table_.guid, true, {portion}, error)) {
            Abort(error, now);
            return;
        }
        minimum_ = now + Seconds(30);
        deadline_ = now + Minutes(15);
        To(FeedStage::Eating, now + Seconds(10));
    }
    void Eat(FeedHost& host, Time now) {
        next_ = now + Seconds(10);
        if (cancel_ || now >= deadline_) {
            if (!cancel_) result_ = "timeout";
            To(FeedStage::Clearing, now);
            return;
        }
        std::string error;
        if (!host.Read(table_, error)) {
            if (++tries_ >= 6) {
                result_ = error;
                To(FeedStage::Clearing, now);
            }
            return;
        }
        tries_ = 0;
        if (now < minimum_) return;
        bool full = true, eating = false;
        for (const auto& pet : table_.pets) {
            if (!workers_.contains(pet.guid)) continue;
            eating = eating || pet.eating;
            if (pet.hungry || (pet.satiety >= 0 && pet.satiety < kFullSatiety * 9 / 10)) full = false;
        }
        if (eating || (!full && table_.current > 0)) return;
        if (!full) result_ = "short";
        To(FeedStage::Clearing, now);
    }
    void Clear(FeedHost& host, Time now) {
        std::string error;
        if (host.Read(table_, error)) {
            std::vector<FeedFood> left;
            for (const auto& item : table_.served)
                if (const int count = std::min(item.count, item.limit); count > 0)
                    left.push_back({item.id, count, 0});
            if (left.empty()) {
                To(FeedStage::Restoring, now);
                return;
            }
            // One request, then a read-back. The round never waits here for the table.
            if (tries_++ < 2) {
                static_cast<void>(host.Move(table_.guid, false, left, error));
                next_ = now + Seconds(3);
                return;
            }
        } else if (tries_++ < 2) {
            next_ = now + Seconds(3);
            return;
        }
        result_ = "leftover";
        To(FeedStage::Restoring, now);
    }
    void Restore(FeedHost& host, Time now) {
        if (restore_.empty()) {
            Finish(now, !result_.empty() ? result_ : cancel_ ? "cancelled" : "done");
            return;
        }
        host.Run(restore_);
        const auto tries = tries_;
        To(FeedStage::Verifying, now + Seconds(1));
        tries_ = tries;
    }
    void Verify(FeedHost& host, Time now) {
        const auto snapshot = host.Current();
        if (snapshot && snapshot->ok) {
            const auto posts = CraftingPosts(*snapshot);
            std::erase_if(restore_, [&](const DispatchStep& step) {
                return std::any_of(posts.begin(), posts.end(), [&](const CraftingPost& post) {
                    return post.petGuid == step.petGuid && post.buildGuidValue == step.buildGuidValue;
                });
            });
            host.Save(restore_);
            if (restore_.empty()) {
                Restore(host, now);
                return;
            }
        }
        if (++tries_ < 3) {
            const auto tries = tries_;
            stage_ = FeedStage::Restoring;
            next_ = now + Seconds(5);
            tries_ = tries;
            return;
        }
        Finish(now, "restore");
    }
    void Abort(std::string result, Time now) {
        result_ = std::move(result);
        // Nothing was served yet, so only the withdrawn Kibo need to go back.
        To(FeedStage::Restoring, now);
    }
    static const FeedFood* FoodIn(const std::vector<FeedFood>& list, int id) {
        const auto found = std::find_if(list.begin(), list.end(),
            [id](const FeedFood& food) { return id > 0 && food.id == id && food.count > 0; });
        return found == list.end() ? nullptr : &*found;
    }
    static std::set<std::string> CrafterGuids(const Snapshot& snapshot) {
        std::set<std::string> result;
        for (const auto& post : CraftingPosts(snapshot)) result.insert(post.petGuid);
        return result;
    }

    FeedStage stage_{FeedStage::Idle};
    bool start_{}, returnOnly_{}, cancel_{};
    int tries_{};
    Time next_{}, cooldown_{}, minimum_{}, deadline_{};
    std::string result_;
    FeedTable table_;
    std::set<std::string> workers_;
    std::vector<DispatchStep> restore_;
};

}  // namespace home_kibo
