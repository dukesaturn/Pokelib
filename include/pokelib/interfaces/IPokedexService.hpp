#pragma once

#include <string_view>

#include "pokelib/model/Trainer.hpp"

namespace pokelib {

class IPokedexService {
public:
    virtual ~IPokedexService() = default;

    virtual void registerSeen(Player& player, std::string_view speciesId) const = 0;
    virtual void registerCaught(Player& player, std::string_view speciesId) const = 0;
    virtual int seenCount(const Player& player) const = 0;
    virtual int caughtCount(const Player& player) const = 0;
};

}
