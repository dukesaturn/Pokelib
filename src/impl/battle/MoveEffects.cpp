#include "battle/MoveEffects.hpp"

#include <algorithm>
#include <array>
#include <memory>
#include <stdexcept>

#include "battle/Abilities.hpp"
#include "battle/BattleAccess.hpp"
#include "battle/Damage.hpp"
#include "battle/BattleEvents.hpp"
#include "pokelib/core/BoundedValue.hpp"

namespace pokelib {
namespace {

BattlePosition sideFor(EffectTarget target, const EffectContext& c) {
    return target == EffectTarget::Self ? c.user : c.target;
}

bool rollsChance(int percent, IRandom& random) { return percent >= 100 || random.chance(percent); }

}

void changeStatStage(const IDataRepository& data, Battle& battle, std::vector<BattleEvent>& events,
                     BattlePosition side, StageStat stat, int delta) {
    if (delta == 0) return;
    int& stage = BattleAccess::slot(battle, side).stages[static_cast<std::size_t>(stat)];
    const int limit = data.battleConfig().statStageLimit;
    std::string key;
    if (!core::applyBounded(stage, delta, -limit, limit).changed()) {
        key = delta > 0 ? "stat_cant_go_higher" : "stat_cant_go_lower";
    } else if (delta > 0) {
        key = delta >= 2 ? "stat_rose_sharply" : "stat_rose";
    } else {
        key = delta <= -2 ? "stat_fell_sharply" : "stat_fell";
    }
    events.push_back(subjectEvent(key, battle, side).with("stat", std::string(stageStatId(stat))));
}

namespace {

void changeStage(EffectContext& c, BattlePosition side, StageStat stat, int delta) {
    changeStatStage(c.data, c.battle, c.events, side, stat, delta);
}

class InflictStatusHandler final : public IMoveEffectHandler {
public:
    void apply(const MoveEffect& effect, EffectContext& c) const override {
        const auto& e = std::get<InflictStatusEffect>(effect);
        const BattlePosition side = sideFor(e.target, c);
        Pokemon& pokemon = BattleAccess::active(c.battle, side);
        if (pokemon.isFainted()) return;
        if (!rollsChance(e.chancePercent, c.random)) return;
        for (const StatusImmunityAbility& immunity : abilityEffects<StatusImmunityAbility>(c.data, pokemon))
            if (std::find(immunity.statuses.begin(), immunity.statuses.end(), e.status) != immunity.statuses.end()) {
                c.events.push_back(subjectEvent("ability_blocked", c.battle, side).with("ability", pokemon.abilityId()));
                return;
            }
        const BattleConfig& config = c.data.battleConfig();
        if (const auto terrain = config.findTerrain(BattleAccess::terrain(c.battle));
            terrain && isGrounded(c.data, pokemon) &&
            std::find(terrain->get().blockedStatuses.begin(), terrain->get().blockedStatuses.end(), e.status) !=
                terrain->get().blockedStatuses.end()) {
            c.events.push_back(subjectEvent("terrain_blocked", c.battle, side).with("terrain", terrain->get().id));
            return;
        }
        const int counter = c.data.statusEffects().effect(e.status).initialCounter(c.random, config);
        if (!pokemon.setStatus(e.status, counter)) {
            if (!c.damagingMove) c.events.push_back(BattleEvent("status_failed"));
            return;
        }
        c.events.push_back(
            subjectEvent("status_inflicted", c.battle, side).with("status", std::string(statusId(e.status))));
        reflect(c, side, e.status, counter);
    }

    static void reflect(EffectContext& c, BattlePosition holder, Status status, int counter) {
        if (holder == c.user || BattleAccess::active(c.battle, c.user).isFainted()) return;
        const Pokemon& source = BattleAccess::active(c.battle, holder);
        if (abilityEffects<ReflectStatusAbility>(c.data, source).empty()) return;
        Pokemon& origin = BattleAccess::active(c.battle, c.user);
        for (const StatusImmunityAbility& immunity : abilityEffects<StatusImmunityAbility>(c.data, origin))
            if (std::find(immunity.statuses.begin(), immunity.statuses.end(), status) != immunity.statuses.end()) return;
        c.events.push_back(subjectEvent("ability_activated", c.battle, holder).with("ability", source.abilityId()));
        if (origin.setStatus(status, counter))
            c.events.push_back(
                subjectEvent("status_inflicted", c.battle, c.user).with("status", std::string(statusId(status))));
    }
};

class StatStageHandler final : public IMoveEffectHandler {
public:
    void apply(const MoveEffect& effect, EffectContext& c) const override {
        const auto& e = std::get<StatStageEffect>(effect);
        const BattlePosition side = sideFor(e.target, c);
        if (BattleAccess::active(c.battle, side).isFainted()) return;
        if (!rollsChance(e.chancePercent, c.random)) return;
        changeStage(c, side, e.stat, e.stages);
    }
};

class DrainHandler final : public IMoveEffectHandler {
public:
    void apply(const MoveEffect& effect, EffectContext& c) const override {
        const auto& e = std::get<DrainEffect>(effect);
        if (c.damageDealt <= 0) return;
        Pokemon& user = BattleAccess::active(c.battle, c.user);
        const int amount = user.heal(std::max(1, c.damageDealt * e.percentOfDamage / 100));
        if (amount > 0)
            c.events.push_back(subjectEvent("drained", c.battle, c.user).with("amount", amount));
    }
};

class RecoilHandler final : public IMoveEffectHandler {
public:
    void apply(const MoveEffect& effect, EffectContext& c) const override {
        const auto& e = std::get<RecoilEffect>(effect);
        if (c.damageDealt <= 0) return;
        Pokemon& user = BattleAccess::active(c.battle, c.user);
        const int amount = user.takeDamage(std::max(1, c.damageDealt * e.percentOfDamage / 100));
        BattleEvent event = subjectEvent("recoil", c.battle, c.user);
        event.with("amount", amount);
        addHp(event, user);
        c.events.push_back(std::move(event));
    }
};

class RecoilMaxHpHandler final : public IMoveEffectHandler {
public:
    void apply(const MoveEffect& effect, EffectContext& c) const override {
        const auto& e = std::get<RecoilMaxHpEffect>(effect);
        if (c.damageDealt <= 0) return;
        Pokemon& user = BattleAccess::active(c.battle, c.user);
        const int amount = user.takeDamage(std::max(1, user.maxHp() * e.percentOfMaxHp / 100));
        BattleEvent event = subjectEvent("recoil", c.battle, c.user);
        event.with("amount", amount);
        addHp(event, user);
        c.events.push_back(std::move(event));
    }
};

class SetWeatherHandler final : public IMoveEffectHandler {
public:
    void apply(const MoveEffect& effect, EffectContext& c) const override {
        const auto& e = std::get<SetWeatherEffect>(effect);
        if (BattleAccess::weather(c.battle) == e.weatherId) {
            c.events.push_back(BattleEvent("status_failed"));
            return;
        }
        const auto weather = c.data.battleConfig().findWeather(e.weatherId);
        if (!weather) throw std::logic_error("unknown weather '" + e.weatherId + "'");
        BattleAccess::weather(c.battle) = e.weatherId;
        BattleAccess::weatherTurns(c.battle) = weather->get().turns;
        c.events.push_back(BattleEvent("weather_started").with("weather", e.weatherId));
    }
};

class HealHandler final : public IMoveEffectHandler {
public:
    void apply(const MoveEffect& effect, EffectContext& c) const override {
        const auto& e = std::get<HealEffect>(effect);
        Pokemon& user = BattleAccess::active(c.battle, c.user);
        const int amount = user.heal(std::max(1, user.maxHp() * e.percentOfMaxHp / 100));
        c.events.push_back(subjectEvent("hp_restored", c.battle, c.user).with("amount", amount));
    }
};

class MultiHitHandler final : public IMoveEffectHandler {
public:
    void plan(const MoveEffect& effect, HitPlan& plan) const override {
        const auto& e = std::get<MultiHitEffect>(effect);
        plan.minHits = e.minHits;
        plan.maxHits = e.maxHits;
    }
};

class CriticalStageHandler final : public IMoveEffectHandler {
public:
    void plan(const MoveEffect& effect, HitPlan& plan) const override {
        plan.criticalStage += std::get<CriticalStageEffect>(effect).stage;
    }
};

class FlinchHandler final : public IMoveEffectHandler {
public:
    void apply(const MoveEffect& effect, EffectContext& c) const override {
        const auto& e = std::get<FlinchEffect>(effect);
        if (!c.targetMovesLater || BattleAccess::active(c.battle, c.target).isFainted()) return;
        if (rollsChance(e.chancePercent, c.random))
            BattleAccess::slot(c.battle, c.target).flinched = true;
    }
};

class FixedDamageHandler final : public IMoveEffectHandler {
public:
    void plan(const MoveEffect& effect, HitPlan& plan) const override {
        const auto& e = std::get<FixedDamageEffect>(effect);
        plan.fixedDamage = e.amount;
        plan.fixedEqualsLevel = e.equalsLevel;
    }
};

class OneHitKoHandler final : public IMoveEffectHandler {
public:
    void plan(const MoveEffect&, HitPlan& plan) const override { plan.oneHitKo = true; }
};

class ProtectHandler final : public IMoveEffectHandler {
public:
    void apply(const MoveEffect&, EffectContext& c) const override {
        ActiveSlot& slot = BattleAccess::slot(c.battle, c.user);
        const int chance = slot.protectStreak >= 6 ? 1 : 100 >> slot.protectStreak;
        if (slot.protectStreak > 0 && !c.random.chance(chance)) {
            slot.protectStreak = 0;
            c.events.push_back(BattleEvent("protect_failed"));
            return;
        }
        slot.shielded = true;
        ++slot.protectStreak;
        c.events.push_back(subjectEvent("protect_up", c.battle, c.user));
    }
};

class InflictConfusionHandler final : public IMoveEffectHandler {
public:
    void apply(const MoveEffect& effect, EffectContext& c) const override {
        const auto& e = std::get<InflictConfusionEffect>(effect);
        const BattlePosition side = sideFor(e.target, c);
        if (BattleAccess::active(c.battle, side).isFainted()) return;
        if (!rollsChance(e.chancePercent, c.random)) return;
        ActiveSlot& slot = BattleAccess::slot(c.battle, side);
        if (slot.confusionTurns > 0) {
            if (!c.damagingMove) c.events.push_back(BattleEvent("status_failed"));
            return;
        }
        const BattleConfig& config = c.data.battleConfig();
        slot.confusionTurns = c.random.nextInt(config.confusionMinTurns, config.confusionMaxTurns);
        c.events.push_back(subjectEvent("confusion_inflicted", c.battle, side));
    }
};

class ChargeHandler final : public IMoveEffectHandler {};

class TrapHandler final : public IMoveEffectHandler {
public:
    void apply(const MoveEffect& effect, EffectContext& c) const override {
        const auto& e = std::get<TrapEffect>(effect);
        if (BattleAccess::active(c.battle, c.target).isFainted() || c.target == c.user) return;
        ActiveSlot& slot = BattleAccess::slot(c.battle, c.target);
        if (slot.trappedTurns > 0) return;
        slot.trappedTurns = c.random.nextInt(e.minTurns, e.maxTurns);
        c.events.push_back(subjectEvent("trapped", c.battle, c.target));
    }
};

class InfatuateHandler final : public IMoveEffectHandler {
public:
    void apply(const MoveEffect& effect, EffectContext& c) const override {
        const auto& e = std::get<InfatuateEffect>(effect);
        if (c.target == c.user || BattleAccess::active(c.battle, c.target).isFainted()) return;
        if (!rollsChance(e.chancePercent, c.random)) return;
        const Gender a = BattleAccess::active(c.battle, c.user).gender();
        const Gender b = BattleAccess::active(c.battle, c.target).gender();
        const bool opposite = (a == Gender::Male && b == Gender::Female) || (a == Gender::Female && b == Gender::Male);
        ActiveSlot& slot = BattleAccess::slot(c.battle, c.target);
        if (!opposite || slot.infatuatedWithUid != 0) {
            if (!c.damagingMove) c.events.push_back(BattleEvent("status_failed"));
            return;
        }
        slot.infatuatedWithUid = BattleAccess::slotUid(c.battle, c.user);
        c.events.push_back(subjectEvent("infatuated", c.battle, c.target));
    }
};

class SwitchOutHandler final : public IMoveEffectHandler {
public:
    void apply(const MoveEffect&, EffectContext& c) const override {
        if (BattleAccess::active(c.battle, c.user).isFainted()) return;
        if (benchIndexes(c.battle, c.user.side).empty()) return;
        BattleAccess::slot(c.battle, c.user).mustSwitch = true;
    }
};

class ScreenHandler final : public IMoveEffectHandler {
public:
    void apply(const MoveEffect& effect, EffectContext& c) const override {
        const auto& e = std::get<ScreenEffect>(effect);
        const std::size_t index = e.category == MoveCategory::Physical ? 0 : 1;
        BattleSideState& side = BattleAccess::sides(c.battle)[c.user.side];
        if (side.screenTurns[index] > 0) {
            c.events.push_back(BattleEvent("status_failed"));
            return;
        }
        side.screenTurns[index] = e.turns;
        side.screenMultiplier[index] = e.multiplier;
        c.events.push_back(BattleEvent("screen_up")
                               .with("side", static_cast<int>(c.user.side))
                               .with("category", e.category == MoveCategory::Physical ? "physical" : "special"));
    }
};

class TransformHandler final : public IMoveEffectHandler {
public:
    void apply(const MoveEffect&, EffectContext& c) const override {
        if (c.target == c.user) return;
        Pokemon& user = BattleAccess::active(c.battle, c.user);
        const Pokemon& target = BattleAccess::active(c.battle, c.target);
        if (user.isFainted() || target.isFainted() || user.isTransformed()) {
            c.events.push_back(BattleEvent("status_failed"));
            return;
        }
        BattleEvent event = subjectEvent("transformed", c.battle, c.user);
        event.with("newSpecies", target.species().id);
        user.transformInto(target, kTransformPp);
        BattleAccess::slot(c.battle, c.user).stages = BattleAccess::slot(c.battle, c.target).stages;
        c.events.push_back(std::move(event));
    }

private:
    static constexpr int kTransformPp = 5;
};

class CopyMoveHandler final : public IMoveEffectHandler {
public:
    void apply(const MoveEffect& effect, EffectContext& c) const override {
        const auto& e = std::get<CopyMoveEffect>(effect);
        if (c.target == c.user) return;
        Pokemon& user = BattleAccess::active(c.battle, c.user);
        const int slot = BattleAccess::slot(c.battle, c.user).lastMoveSlot;
        const auto last = c.battle.history().lastMoveBy(BattleAccess::slotUid(c.battle, c.target));
        const bool usable = last && slot >= 0 && static_cast<std::size_t>(slot) < user.moves().size() &&
                            last->moveId != c.data.battleConfig().struggleMove && last->moveId != c.move.id &&
                            std::none_of(user.moves().begin(), user.moves().end(),
                                         [&](const MoveSlot& s) { return s.moveId == last->moveId; });
        if (!usable) {
            c.events.push_back(BattleEvent("status_failed"));
            return;
        }
        user.overrideMove(static_cast<std::size_t>(slot), last->moveId, e.pp);
        c.events.push_back(subjectEvent("move_copied", c.battle, c.user).with("move", last->moveId));
    }
};

class SetTerrainHandler final : public IMoveEffectHandler {
public:
    void apply(const MoveEffect& effect, EffectContext& c) const override {
        const auto& e = std::get<SetTerrainEffect>(effect);
        if (BattleAccess::terrain(c.battle) == e.terrainId) {
            c.events.push_back(BattleEvent("status_failed"));
            return;
        }
        const auto terrain = c.data.battleConfig().findTerrain(e.terrainId);
        if (!terrain) throw std::logic_error("unknown terrain '" + e.terrainId + "'");
        BattleAccess::terrain(c.battle) = e.terrainId;
        BattleAccess::terrainTurns(c.battle) = terrain->get().turns;
        c.events.push_back(BattleEvent("terrain_started").with("terrain", e.terrainId));
    }
};

class CallMoveHandler final : public IMoveEffectHandler {
public:
    void apply(const MoveEffect& effect, EffectContext& c) const override {
        const auto& e = std::get<CallMoveEffect>(effect);
        const int targetUid = BattleAccess::slotUid(c.battle, c.target);
        const std::string& struggle = c.data.battleConfig().struggleMove;
        const auto& entries = c.battle.history().entries();
        for (auto it = entries.rbegin(); it != entries.rend(); ++it) {
            if (it->kind != HistoryKind::MoveUsed || (e.fromTarget && it->uid != targetUid)) continue;
            if (it->moveId == struggle) continue;
            const MoveData& called = c.data.move(it->moveId);
            const bool nested = std::any_of(called.effects.begin(), called.effects.end(), [](const MoveEffect& x) {
                return std::holds_alternative<CallMoveEffect>(x);
            });
            if (nested) continue;
            c.callMove(called);
            return;
        }
        c.events.push_back(BattleEvent("status_failed"));
    }
};

using HandlerTable = std::array<std::unique_ptr<IMoveEffectHandler>, std::variant_size_v<MoveEffect>>;

const HandlerTable& handlerTable() {
    static const HandlerTable table = [] {
        HandlerTable t;
        t[0] = std::make_unique<InflictStatusHandler>();
        t[1] = std::make_unique<StatStageHandler>();
        t[2] = std::make_unique<DrainHandler>();
        t[3] = std::make_unique<RecoilHandler>();
        t[4] = std::make_unique<HealHandler>();
        t[5] = std::make_unique<MultiHitHandler>();
        t[6] = std::make_unique<CriticalStageHandler>();
        t[7] = std::make_unique<FlinchHandler>();
        t[8] = std::make_unique<RecoilMaxHpHandler>();
        t[9] = std::make_unique<SetWeatherHandler>();
        t[10] = std::make_unique<FixedDamageHandler>();
        t[11] = std::make_unique<OneHitKoHandler>();
        t[12] = std::make_unique<ProtectHandler>();
        t[13] = std::make_unique<InflictConfusionHandler>();
        t[14] = std::make_unique<ChargeHandler>();
        t[15] = std::make_unique<TrapHandler>();
        t[16] = std::make_unique<InfatuateHandler>();
        t[17] = std::make_unique<SwitchOutHandler>();
        t[18] = std::make_unique<ScreenHandler>();
        t[19] = std::make_unique<TransformHandler>();
        t[20] = std::make_unique<CopyMoveHandler>();
        t[21] = std::make_unique<CallMoveHandler>();
        t[22] = std::make_unique<SetTerrainHandler>();
        return t;
    }();
    return table;
}

}

const IMoveEffectHandler& moveEffectHandler(const MoveEffect& effect) {
    const auto& handler = handlerTable()[effect.index()];
    if (!handler) throw std::logic_error("no battle handler for move effect type");
    return *handler;
}

}
