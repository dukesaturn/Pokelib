#pragma once

#include "pokelib/model/Pokemon.hpp"
#include "pokelib/model/Trainer.hpp"

namespace pokelib {

class IObedienceService {
public:
    virtual ~IObedienceService() = default;

    virtual int level(const Player& player) const = 0;
    virtual void raise(Player& player, int level) const = 0;
    virtual bool obeys(const Player& player, const Pokemon& pokemon) const = 0;
};

}
