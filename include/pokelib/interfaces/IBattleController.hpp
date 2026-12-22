#pragma once

#include <cstddef>
#include <memory>

#include "pokelib/interfaces/IBattleAI.hpp"
#include "pokelib/model/Battle.hpp"
#include "pokelib/model/BattleAction.hpp"
#include "pokelib/model/BattleEvent.hpp"

namespace pokelib {

class IBattleController {
public:
    virtual ~IBattleController() = default;

    virtual BattleAction chooseAction(const Battle& battle) = 0;
    virtual std::size_t chooseSwitch(const Battle& battle) = 0;
};

class IBattleObserver {
public:
    virtual ~IBattleObserver() = default;

    virtual void onEvent(const BattleEvent& event) = 0;
};

std::unique_ptr<IBattleController> createAiController(std::unique_ptr<IBattleAI> ai);

}
