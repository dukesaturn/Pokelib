#include "pokelib/status/BadPoisonStatusEffect.hpp"

#include <algorithm>

namespace pokelib {

int BadPoisonStatusEffect::initialCounter(IRandom&, const BattleConfig&) const { return 1; }

int BadPoisonStatusEffect::residualDamage(int& counter, int maxHp, const BattleConfig& config) const {
    const int step = std::max(1, counter);
    counter = step + 1;
    return std::max(1, maxHp * step / config.badPoisonDamageDenominator);
}

bool BadPoisonStatusEffect::curedBy(const Status& cure) const {
    return cure == Status::Poison || cure == Status::BadPoison;
}

}
