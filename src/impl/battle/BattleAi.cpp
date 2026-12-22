#include <algorithm>
#include <limits>
#include <map>
#include <optional>

#include "Components.hpp"
#include "battle/Damage.hpp"
#include "pokelib/core/Registry.hpp"

namespace pokelib {
namespace impl {
namespace {

std::vector<std::size_t> usableSlots(const Pokemon& pokemon) {
    std::vector<std::size_t> slots;
    for (std::size_t i = 0; i < pokemon.moves().size(); ++i)
        if (pokemon.moves()[i].pp > 0) slots.push_back(i);
    return slots;
}

std::size_t firstAbleOther(const Battle& battle, std::size_t side) {
    const auto bench = benchIndexes(battle, side);
    return bench.empty() ? battle.activeIndex(side) : bench.front();
}

std::optional<BattlePosition> weakestFoe(const Battle& battle, std::size_t side) {
    std::optional<BattlePosition> best;
    int bestHp = 0;
    for (std::size_t slot = 0; slot < battle.activeCount(1 - side); ++slot) {
        const Pokemon& foe = battle.active(1 - side, slot);
        if (foe.isFainted()) continue;
        if (!best || foe.hp() < bestHp) {
            best = BattlePosition{1 - side, slot};
            bestHp = foe.hp();
        }
    }
    return best;
}

class RandomAi final : public IBattleAI {
public:
    explicit RandomAi(IRandom& random) : random_(random) {}

    BattleAction chooseAction(const Battle& battle, std::size_t side, std::size_t slot) override {
        const auto slots = usableSlots(battle.active(side, slot));
        if (slots.empty()) return BattleAction::fight(0).from(slot);
        return BattleAction::fight(
                   slots[static_cast<std::size_t>(random_.nextInt(0, static_cast<int>(slots.size()) - 1))])
            .from(slot);
    }

    std::size_t chooseSwitch(const Battle& battle, std::size_t side) override {
        return firstAbleOther(battle, side);
    }

private:
    IRandom& random_;
};

class GreedyAi final : public IBattleAI {
public:
    GreedyAi(const IDataRepository& data, IRandom& random) : data_(data), random_(random) {}

    BattleAction chooseAction(const Battle& battle, std::size_t side, std::size_t slot) override {
        const BattlePosition self{side, slot};
        const Pokemon& user = battle.active(side, slot);
        const BattleConfig& config = data_.battleConfig();
        const auto moveSlots = usableSlots(user);
        if (moveSlots.empty()) return BattleAction::fight(0).from(slot);

        struct Choice {
            std::size_t moveSlot;
            std::optional<BattlePosition> aim;
        };
        std::vector<Choice> best;
        long long bestScore = std::numeric_limits<long long>::min();
        for (std::size_t moveSlot : moveSlots) {
            const MoveData& move = data_.move(user.moves()[moveSlot].moveId);
            std::vector<std::optional<BattlePosition>> aims;
            if (move.target == MoveTarget::Selected) {
                for (std::size_t foe = 0; foe < battle.activeCount(1 - side); ++foe)
                    if (!battle.active(1 - side, foe).isFainted()) aims.push_back(BattlePosition{1 - side, foe});
            }
            if (aims.empty()) aims.push_back(std::nullopt);
            for (const auto& aim : aims) {
                long long score = 0;
                if (isDamaging(move)) {
                    const auto targets = moveTargets(battle, self, move, aim);
                    const bool spread = targets.size() > 1;
                    const int roll = (config.randomDamageMinPercent + config.randomDamageMaxPercent) / 2;
                    for (BattlePosition target : targets) {
                        const int damage = std::min(
                            computeDamage(data_, battle, self, target, move, {false, roll, spread}),
                            battle.active(target.side, target.slot).hp());
                        const long long value =
                            static_cast<long long>(damage) * (move.neverMisses() ? 100 : move.accuracy);
                        score += target.side == side ? -value : value;
                    }
                }
                if (score > bestScore) {
                    bestScore = score;
                    best = {Choice{moveSlot, aim}};
                } else if (score == bestScore) {
                    best.push_back(Choice{moveSlot, aim});
                }
            }
        }
        const Choice& pick = best[static_cast<std::size_t>(random_.nextInt(0, static_cast<int>(best.size()) - 1))];
        BattleAction action = BattleAction::fight(pick.moveSlot).from(slot);
        if (pick.aim) action = std::move(action).at(pick.aim->side, pick.aim->slot);
        return action;
    }

    std::size_t chooseSwitch(const Battle& battle, std::size_t side) override {
        return firstAbleOther(battle, side);
    }

private:
    const IDataRepository& data_;
    IRandom& random_;
};

class SmartAi final : public IBattleAI {
public:
    SmartAi(const IDataRepository& data, IRandom& random) : data_(data), random_(random), greedy_(data, random) {}

    BattleAction chooseAction(const Battle& battle, std::size_t side, std::size_t slot) override {
        const Pokemon& user = battle.active(side, slot);
        const auto focus = weakestFoe(battle, side);
        if (!focus) return greedy_.chooseAction(battle, side, slot);
        const Pokemon& target = battle.active(focus->side, focus->slot);
        const BattleConfig& config = data_.battleConfig();
        if (const auto item = healingItem(battle, side, slot, config))
            return BattleAction::useItem(*item, battle.activeIndex(side, slot)).from(slot);
        const double threat = bestMultiplier(target, user);
        const double offense = bestMultiplier(user, target);
        if (threat >= config.aiSwitchThreatMultiplier && threat > offense) {
            const auto candidate = bestCandidate(battle, side);
            if (candidate && candidate->score > offense - threat &&
                random_.chance(config.aiSwitchChancePercent))
                return BattleAction::switchTo(candidate->index).from(slot);
        }
        return greedy_.chooseAction(battle, side, slot);
    }

    std::size_t chooseSwitch(const Battle& battle, std::size_t side) override {
        const auto candidate = bestCandidate(battle, side);
        return candidate ? candidate->index : firstAbleOther(battle, side);
    }

private:
    struct Candidate {
        std::size_t index;
        double score;
    };

    std::optional<std::string> healingItem(const Battle& battle, std::size_t side, std::size_t slot,
                                           const BattleConfig& config) const {
        const Pokemon& user = battle.active(side, slot);
        if (user.hp() * 100 >= user.maxHp() * config.aiHealBelowPercent) return std::nullopt;
        const Bag& bag = battle.trainer(side).bag();
        const int missing = user.maxHp() - user.hp();
        std::optional<std::string> best;
        int bestHeal = 0;
        for (const ItemData& item : data_.allItems()) {
            if (!bag.has(item.id)) continue;
            int heal = 0;
            for (const ItemEffect& effect : item.effects) {
                if (std::holds_alternative<HealHpEffect>(effect)) {
                    const HealHpEffect& h = std::get<HealHpEffect>(effect);
                    heal = std::max(heal, h.full ? missing : h.amount);
                }
                else if (std::holds_alternative<ReviveEffect>(effect) ||
                         std::holds_alternative<CatchEffect>(effect))
                    heal = 0;
            }
            heal = std::min(heal, missing);
            const bool covers = heal >= missing;
            const bool bestCovers = bestHeal >= missing;
            const bool better = !best || (covers && !bestCovers) ||
                                (covers == bestCovers && (covers ? heal < bestHeal : heal > bestHeal));
            if (heal > 0 && better) {
                best = item.id;
                bestHeal = heal;
            }
        }
        return best;
    }

    double bestMultiplier(const Pokemon& attacker, const Pokemon& defender) const {
        double best = 0.0;
        for (const MoveSlot& slot : attacker.moves()) {
            if (slot.pp <= 0) continue;
            const MoveData& move = data_.move(slot.moveId);
            if (isDamaging(move)) best = std::max(best, typeMultiplier(data_, move, defender));
        }
        return best;
    }

    std::optional<Candidate> bestCandidate(const Battle& battle, std::size_t side) const {
        const auto& party = battle.trainer(side).party();
        const auto focus = weakestFoe(battle, side);
        if (!focus) return std::nullopt;
        const Pokemon& target = battle.active(focus->side, focus->slot);
        std::optional<Candidate> best;
        for (std::size_t i : benchIndexes(battle, side)) {
            const double score = bestMultiplier(party[i], target) - bestMultiplier(target, party[i]);
            if (!best || score > best->score) best = Candidate{i, score};
        }
        return best;
    }

    const IDataRepository& data_;
    IRandom& random_;
    GreedyAi greedy_;
};

class BattleAIRegistry final : public IBattleAIRegistry {
public:
    BattleAIRegistry(const IDataRepository& data, IRandom& random) : data_(data), random_(random) {
        add("random", [](const IDataRepository&, IRandom& r) { return std::make_unique<RandomAi>(r); });
        add("greedy", [](const IDataRepository& d, IRandom& r) { return std::make_unique<GreedyAi>(d, r); });
        add("smart", [](const IDataRepository& d, IRandom& r) { return std::make_unique<SmartAi>(d, r); });
    }

    void add(std::string id, BattleAiFactory factory) override {
        registry_.add(std::move(id), std::move(factory));
    }

    bool has(std::string_view id) const override { return registry_.has(id); }

    std::vector<std::string> ids() const override { return registry_.ids(); }

    std::unique_ptr<IBattleAI> create(std::string_view id) const override {
        if (!registry_.has(id)) throw DataError("unknown battle AI: " + std::string(id));
        return registry_.create(id, data_, random_);
    }

private:
    const IDataRepository& data_;
    IRandom& random_;
    core::Registry<IBattleAI, const IDataRepository&, IRandom&> registry_;
};

}
}

std::unique_ptr<IBattleAIRegistry> createBattleAIRegistry(const IDataRepository& data, IRandom& random) {
    return std::make_unique<impl::BattleAIRegistry>(data, random);
}

}
