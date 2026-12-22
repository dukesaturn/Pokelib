#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class LevelCapReachedEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "level_cap_reached";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
