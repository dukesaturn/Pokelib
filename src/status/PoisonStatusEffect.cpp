#include "pokelib/status/PoisonStatusEffect.hpp"

#include <algorithm>

namespace pokelib {

int PoisonStatusEffect::residualDamage(int&, int maxHp, const BattleConfig& config) const {
    return std::max(1, maxHp / config.poisonDamageDenominator);
}

}
