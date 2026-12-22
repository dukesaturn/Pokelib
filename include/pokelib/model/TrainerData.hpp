#pragma once

#include <map>
#include <optional>
#include <string>
#include <vector>

#include "pokelib/model/Bag.hpp"
#include "pokelib/model/PokemonSpec.hpp"
#include "pokelib/model/TrainerId.hpp"

namespace pokelib {

struct TrainerData {
    TrainerId id;
    std::string nameKey;
    std::string trainerClass;
    Gender gender = Gender::Male;
    std::vector<PokemonSpec> party;
    std::vector<BagEntry> bag;
    int reward = 0;
    int obedienceLevel = 0;
    std::optional<int> activePerSide;
    std::string aiId;
    std::map<std::string, std::string> dialogue;
};

}
