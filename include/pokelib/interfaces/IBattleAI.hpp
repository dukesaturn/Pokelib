#pragma once

#include <cstddef>

#include "pokelib/model/BattleAction.hpp"

namespace pokelib {

class Battle;

class IBattleAI {
public:
    virtual ~IBattleAI() = default;

    virtual BattleAction chooseAction(const Battle& battle, std::size_t side, std::size_t slot) = 0;
    virtual std::size_t chooseSwitch(const Battle& battle, std::size_t side) = 0;
};

}
