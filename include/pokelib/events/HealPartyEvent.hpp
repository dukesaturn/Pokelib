#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class HealPartyEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "heal_party";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
