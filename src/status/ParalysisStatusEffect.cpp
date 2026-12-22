#include "pokelib/status/ParalysisStatusEffect.hpp"


namespace pokelib {

StatusTurn ParalysisStatusEffect::beforeAction(int&, IRandom& random, const BattleConfig& config) const {
    if (random.chance(config.paralysisFullParalysisPercent)) return {false, false, "full_paralysis"};
    return {};
}

}
