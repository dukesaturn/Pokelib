#pragma once

#include <variant>
#include <vector>

#include "pokelib/interfaces/IDataRepository.hpp"
#include "pokelib/model/Pokemon.hpp"

namespace pokelib {

template <typename Effect>
std::vector<Effect> abilityEffects(const IDataRepository& data, const Pokemon& pokemon) {
    std::vector<Effect> found;
    const auto ability = data.findAbility(pokemon.abilityId());
    if (!ability) return found;
    for (const AbilityEffect& effect : ability->get().effects)
        if (std::holds_alternative<Effect>(effect)) found.push_back(std::get<Effect>(effect));
    return found;
}

}
