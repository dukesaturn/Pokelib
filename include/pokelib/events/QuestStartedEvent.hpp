#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class QuestStartedEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "quest_started";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
