#pragma once

#include <optional>
#include <string>
#include <vector>

#include "pokelib/model/Bag.hpp"
#include "pokelib/model/PokemonSpec.hpp"
#include "pokelib/model/WorldData.hpp"

namespace pokelib {

struct NewGameConfig {
    std::vector<PokemonSpec> party;
    std::vector<BagEntry> bag;
    int money = 0;
    std::vector<std::string> flags;
    std::optional<Location> start;
    Direction facing = Direction::Down;
};

}
