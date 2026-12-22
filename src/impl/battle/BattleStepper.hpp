#pragma once

#include <vector>

#include "pokelib/model/Battle.hpp"
#include "pokelib/model/BattleAction.hpp"
#include "pokelib/model/BattleEvent.hpp"

namespace pokelib {

class IBattleStepper {
public:
    virtual ~IBattleStepper() = default;

    virtual Battle start(BattleSetup setup) const = 0;
    virtual std::vector<BattleEvent> submitAll(Battle& battle, const std::vector<BattleAction>& actions) const = 0;

    std::vector<BattleEvent> submit(Battle& battle, const BattleAction& action) const {
        return submitAll(battle, std::vector<BattleAction>{action});
    }
};

}
