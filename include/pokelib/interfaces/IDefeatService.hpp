#pragma once

#include <optional>

#include "pokelib/model/Battle.hpp"
#include "pokelib/model/Trainer.hpp"

namespace pokelib {

struct DefeatResult {
    int moneyLost = 0;
    Location destination;
    bool atLastCenter = false;
};

class IDefeatService {
public:
    virtual ~IDefeatService() = default;

    virtual DefeatResult handleDefeat(Player& player) const = 0;
    virtual std::optional<DefeatResult> resolve(Player& player, BattleOutcome outcome) const = 0;
};

}
