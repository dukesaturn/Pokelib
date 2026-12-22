#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class GameWonEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "game_won";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
