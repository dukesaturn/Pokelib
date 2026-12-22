#include "battle/Damage.hpp"

#include <algorithm>
#include <cmath>

#include "battle/Abilities.hpp"

namespace pokelib {

int stagedValue(int value, int stage) {
    if (stage >= 0) return value * (2 + stage) / 2;
    return value * 2 / (2 - stage);
}

int accuracyPercent(int baseAccuracy, int accuracyStage, int evasionStage, int stageLimit) {
    const int stage = std::clamp(accuracyStage - evasionStage, -stageLimit, stageLimit);
    if (stage >= 0) return baseAccuracy * (3 + stage) / 3;
    return baseAccuracy * 3 / (3 - stage);
}

double typeMultiplier(const IDataRepository& data, const MoveData& move, const Pokemon& defender) {
    double multiplier = 1.0;
    if (move.typeless) return multiplier;
    for (std::size_t type : defender.species().types)
        multiplier *= data.types().effectiveness(move.type, type);
    return multiplier;
}

bool isGrounded(const IDataRepository& data, const Pokemon& pokemon) {
    const auto flying = data.types().indexOf(data.battleConfig().groundedExceptType);
    if (!flying) return true;
    const auto& types = pokemon.species().types;
    return std::find(types.begin(), types.end(), *flying) == types.end();
}

int effectiveSpeed(const IDataRepository& data, const Battle& battle, BattlePosition position) {
    const Pokemon& pokemon = battle.active(position.side, position.slot);
    int speed = stagedValue(pokemon.stat(Stat::Speed), battle.stage(position.side, position.slot, StageStat::Speed));
    if (!pokemon.status().isNone()) speed = data.statusEffects().effect(pokemon.status()).modifySpeed(speed);
    return std::max(1, speed);
}

std::vector<BattlePosition> moveTargets(const Battle& battle, BattlePosition user, const MoveData& move,
                                        std::optional<BattlePosition> chosen) {
    auto able = [&](BattlePosition p) {
        return p.side < 2 && p.slot < battle.activeCount(p.side) && !battle.active(p.side, p.slot).isFainted();
    };
    std::vector<BattlePosition> result;
    const std::size_t opponent = 1 - user.side;
    switch (move.target) {
    case MoveTarget::Self:
        result.push_back(user);
        break;
    case MoveTarget::AllOpponents:
        for (std::size_t slot = 0; slot < battle.activeCount(opponent); ++slot)
            if (able({opponent, slot})) result.push_back({opponent, slot});
        break;
    case MoveTarget::AllOthers:
        for (std::size_t side = 0; side < 2; ++side)
            for (std::size_t slot = 0; slot < battle.activeCount(side); ++slot)
                if (BattlePosition{side, slot} != user && able({side, slot})) result.push_back({side, slot});
        break;
    case MoveTarget::Selected:
        if (chosen && *chosen != user && able(*chosen)) {
            result.push_back(*chosen);
            break;
        }
        for (std::size_t slot = 0; slot < battle.activeCount(opponent); ++slot)
            if (able({opponent, slot})) {
                result.push_back({opponent, slot});
                break;
            }
        break;
    }
    return result;
}

std::vector<std::size_t> benchIndexes(const Battle& battle, std::size_t side) {
    std::vector<std::size_t> result;
    const auto& party = battle.trainer(side).party();
    for (std::size_t i = 0; i < party.size(); ++i)
        if (!party[i].isFainted() && !battle.isActive(side, i)) result.push_back(i);
    return result;
}

int computeDamage(const IDataRepository& data, const Battle& battle, std::size_t attackerSide,
                  const MoveData& move, DamageOptions options) {
    return computeDamage(data, battle, BattlePosition{attackerSide, 0}, BattlePosition{1 - attackerSide, 0},
                         move, options);
}

int computeDamage(const IDataRepository& data, const Battle& battle, BattlePosition attackerPosition,
                  BattlePosition defenderPosition, const MoveData& move, DamageOptions options) {
    const Pokemon& attacker = battle.active(attackerPosition.side, attackerPosition.slot);
    const Pokemon& defender = battle.active(defenderPosition.side, defenderPosition.slot);
    const BattleConfig& config = data.battleConfig();

    const bool physical = move.category == MoveCategory::Physical;
    const Stat attackStat = physical ? Stat::Attack : Stat::SpAttack;
    const Stat defenseStat = physical ? Stat::Defense : Stat::SpDefense;
    int attackStage = battle.stage(attackerPosition.side, attackerPosition.slot,
                                 physical ? StageStat::Attack : StageStat::SpAttack);
    int defenseStage = battle.stage(defenderPosition.side, defenderPosition.slot,
                                  physical ? StageStat::Defense : StageStat::SpDefense);
    if (options.critical) {
        attackStage = std::max(attackStage, 0);
        defenseStage = std::min(defenseStage, 0);
    }

    long long attack = stagedValue(attacker.stat(attackStat), attackStage);
    const long long defense = std::max(1, stagedValue(defender.stat(defenseStat), defenseStage));
    if (physical && !attacker.status().isNone()) {
        const double multiplier = data.statusEffects().effect(attacker.status()).physicalAttackMultiplier(config);
        if (multiplier != 1.0) attack = static_cast<long long>(std::floor(static_cast<double>(attack) * multiplier));
    }

    const long long base =
        ((2LL * attacker.level() / 5 + 2) * move.power * attack / defense) / 50 + 2;
    double damage = static_cast<double>(base);
    if (options.critical) damage = std::floor(damage * config.criticalMultiplier);
    damage = std::floor(damage * options.rollPercent / 100.0);
    if (options.spread) damage = std::floor(damage * config.spreadDamageMultiplier);

    const auto& types = attacker.species().types;
    if (!move.typeless && std::find(types.begin(), types.end(), move.type) != types.end())
        damage = std::floor(damage * config.stabMultiplier);

    for (const LowHpBoostAbility& boost : abilityEffects<LowHpBoostAbility>(data, attacker))
        if (boost.moveType == move.type && attacker.hp() * 100 <= attacker.maxHp() * boost.hpBelowPercent)
            damage = std::floor(damage * boost.multiplier);

    if (!attacker.heldItemId().empty()) {
        if (const auto item = data.findItem(attacker.heldItemId()))
            if (item->get().held && item->get().held->boostType == move.type)
                damage = std::floor(damage * item->get().held->boostMultiplier);
    }

    if (!attacker.heldItemId().empty()) {
        if (const auto item = data.findItem(attacker.heldItemId()); item && item->get().held) {
            const HeldItemData& held = *item->get().held;
            if (!held.boostCategory.empty() &&
                (held.boostCategory == "physical") == (move.category == MoveCategory::Physical) &&
                move.category != MoveCategory::Status)
                damage = std::floor(damage * held.categoryMultiplier);
            damage = std::floor(damage * held.damageMultiplier);
        }
    }

    if (!battle.terrain().empty() && isGrounded(data, attacker)) {
        if (const auto terrain = config.findTerrain(battle.terrain())) {
            const auto it = terrain->get().damageMultipliers.find(move.type);
            if (it != terrain->get().damageMultipliers.end()) damage = std::floor(damage * it->second);
        }
    }

    if (!battle.weather().empty()) {
        if (const auto weather = config.findWeather(battle.weather())) {
            const auto it = weather->get().damageMultipliers.find(move.type);
            if (it != weather->get().damageMultipliers.end()) damage = std::floor(damage * it->second);
        }
    }

    if (battle.screenTurnsLeft(defenderPosition.side, physical) > 0 && !options.critical)
        damage = std::floor(damage * battle.screenMultiplier(defenderPosition.side, physical));

    const double effectiveness = typeMultiplier(data, move, defender);
    damage = std::floor(damage * effectiveness);
    int result = static_cast<int>(damage);
    if (effectiveness > 0.0 && result < 1) result = 1;
    return result;
}

}
