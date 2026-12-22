#pragma once

#include <optional>
#include <string>
#include <vector>

#include "pokelib/model/Gender.hpp"
#include "pokelib/model/Stats.hpp"
#include "pokelib/model/TrainerId.hpp"

namespace pokelib {

struct PokemonSpec {
    std::string speciesId;
    int level = 1;
    std::optional<std::string> natureId;
    std::optional<StatArray<int>> ivs;
    std::optional<std::string> nickname;
    std::optional<std::vector<std::string>> moves;
    std::optional<std::string> heldItemId;
    std::optional<Gender> gender;
    std::optional<std::string> abilityId;
    std::optional<bool> shiny;
    int eggSteps = 0;
    TrainerId ownerId;
    TrainerId originalTrainerId;
    std::string originalTrainerName;
    std::string originalTrainerNumber;
};

}
