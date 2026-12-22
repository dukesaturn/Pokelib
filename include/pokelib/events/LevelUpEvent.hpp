#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class LevelUpEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "level_up";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
