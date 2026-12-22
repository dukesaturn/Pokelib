#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class NewGameEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "new_game";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
