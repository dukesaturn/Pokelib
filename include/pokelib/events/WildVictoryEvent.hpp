#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class WildVictoryEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "wild_victory";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
