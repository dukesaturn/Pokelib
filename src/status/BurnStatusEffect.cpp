#include "pokelib/status/BurnStatusEffect.hpp"

#include <algorithm>

namespace pokelib {

int BurnStatusEffect::residualDamage(int&, int maxHp, const BattleConfig& config) const {
    return std::max(1, maxHp / config.burnDamageDenominator);
}

}
