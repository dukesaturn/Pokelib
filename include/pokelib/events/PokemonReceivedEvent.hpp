#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class PokemonReceivedEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "pokemon_received";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
