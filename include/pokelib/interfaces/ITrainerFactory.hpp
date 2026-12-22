#pragma once

#include <string>
#include <string_view>

#include "pokelib/model/Trainer.hpp"

namespace pokelib {

class ITrainerFactory {
public:
    virtual ~ITrainerFactory() = default;

    virtual Player createPlayer(TrainerId id, std::string name) const = 0;
    virtual Npc createNpc(std::string_view trainerId) const = 0;
};

}
