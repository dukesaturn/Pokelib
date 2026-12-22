#pragma once

#include <cstddef>
#include <vector>

#include "pokelib/model/Trainer.hpp"
#include "pokelib/model/WorldError.hpp"

namespace pokelib {

class IBreedingService {
public:
    virtual ~IBreedingService() = default;

    virtual bool compatible(const Pokemon& first, const Pokemon& second) const = 0;
    virtual int eggChancePercent(const Pokemon& first, const Pokemon& second) const = 0;
    virtual Pokemon makeEgg(const Player& player, const Pokemon& first, const Pokemon& second) const = 0;

    virtual bool deposit(Player& player, std::size_t partyIndex) const = 0;
    virtual bool withdraw(Player& player, std::size_t slot) const = 0;
    virtual void step(Player& player, int steps) const = 0;
    virtual bool hasEgg(const Player& player) const = 0;
    virtual bool collectEgg(Player& player) const = 0;

    virtual std::vector<std::size_t> stepEggs(Player& player, int steps) const = 0;
};

}
