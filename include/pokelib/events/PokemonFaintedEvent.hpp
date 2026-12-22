#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class PokemonFaintedEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "pokemon_fainted";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
