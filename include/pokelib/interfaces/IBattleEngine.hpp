#pragma once

#include "pokelib/interfaces/IBattleController.hpp"
#include "pokelib/model/Battle.hpp"

namespace pokelib {

class IBattleEngine {
public:
    virtual ~IBattleEngine() = default;

    virtual BattleOutcome run(BattleSetup setup, IBattleController& controller,
                              IBattleObserver& observer) const = 0;

    BattleOutcome run(BattleSetup setup, IBattleController& controller) const {
        class Silent final : public IBattleObserver {
        public:
            void onEvent(const BattleEvent&) override {}
        } silent;
        return run(std::move(setup), controller, silent);
    }
};

}
