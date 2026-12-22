#pragma once

#include <string>

#include "pokelib/model/Pokemon.hpp"
#include "pokelib/model/PokemonSpec.hpp"

namespace pokelib {

class IPokemonFactory {
public:
    virtual ~IPokemonFactory() = default;

    virtual Pokemon create(const PokemonSpec& spec) const = 0;
    virtual Pokemon restore(const PokemonState& state) const = 0;

    Pokemon create(std::string speciesId, int level) const {
        PokemonSpec spec;
        spec.speciesId = std::move(speciesId);
        spec.level = level;
        return create(spec);
    }
};

}
