#pragma once

#include <cstddef>
#include <optional>
#include <string>

#include "pokelib/model/Trainer.hpp"

namespace pokelib {

class IEvolutionService {
public:
    virtual ~IEvolutionService() = default;

    virtual std::optional<std::string> pending(const Player& player, std::size_t partyIndex) const = 0;
    virtual std::optional<std::string> evolve(Player& player, std::size_t partyIndex) const = 0;
    virtual void evolveTo(Player& player, std::size_t partyIndex, std::string_view speciesId) const = 0;
};

}
