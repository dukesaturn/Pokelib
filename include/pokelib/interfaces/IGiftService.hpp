#pragma once

#include "pokelib/model/Pokemon.hpp"
#include "pokelib/model/Trainer.hpp"

namespace pokelib {

class IGiftService {
public:
    virtual ~IGiftService() = default;

    virtual ReceiveDestination give(Player& player, Pokemon pokemon) const = 0;
    virtual ReceiveDestination chooseStarter(Player& player, Pokemon pokemon) const = 0;
};

}
