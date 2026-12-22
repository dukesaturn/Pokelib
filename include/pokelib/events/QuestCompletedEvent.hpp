#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class QuestCompletedEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "quest_completed";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
