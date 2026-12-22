#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class FriendshipChangedEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "friendship_changed";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
