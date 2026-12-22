#include "pokelib/status/FreezeStatusEffect.hpp"


namespace pokelib {

StatusTurn FreezeStatusEffect::beforeAction(int&, IRandom& random, const BattleConfig& config) const {
    if (!random.chance(config.thawPercent)) return {false, false, "frozen_solid"};
    return {true, true, "thawed"};
}

}
