#include "pokelib/status/SleepStatusEffect.hpp"


namespace pokelib {

int SleepStatusEffect::initialCounter(IRandom& random, const BattleConfig& config) const {
    return random.nextInt(config.sleepMinTurns, config.sleepMaxTurns);
}

StatusTurn SleepStatusEffect::beforeAction(int& counter, IRandom&, const BattleConfig&) const {
    if (counter > 0) {
        --counter;
        return {false, false, "asleep"};
    }
    return {true, true, "woke_up"};
}

}
