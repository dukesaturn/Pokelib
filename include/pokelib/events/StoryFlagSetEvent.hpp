#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class StoryFlagSetEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "story_flag_set";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
