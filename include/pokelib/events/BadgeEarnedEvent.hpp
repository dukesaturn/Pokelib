#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class BadgeEarnedEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "badge_earned";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
