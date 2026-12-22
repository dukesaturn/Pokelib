#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class GameLoadedEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "game_loaded";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
