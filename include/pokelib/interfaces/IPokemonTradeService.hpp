#pragma once

#include <cstddef>
#include <optional>
#include <string>

#include "pokelib/model/Trainer.hpp"
#include "pokelib/model/WorldError.hpp"

namespace pokelib {

struct PokemonTradeResult {
    std::optional<std::string> firstEvolvedInto;
    std::optional<std::string> secondEvolvedInto;
};

class IPokemonTradeService {
public:
    virtual ~IPokemonTradeService() = default;

    virtual bool canTrade(const Player& first, std::size_t firstIndex, const Player& second,
                          std::size_t secondIndex) const = 0;
    virtual PokemonTradeResult trade(Player& first, std::size_t firstIndex, Player& second,
                              std::size_t secondIndex) const = 0;
};

}
