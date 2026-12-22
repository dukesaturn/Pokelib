#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class EvolutionEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "evolution";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
