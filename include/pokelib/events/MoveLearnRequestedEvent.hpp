#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class MoveLearnRequestedEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "move_learn_requested";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
