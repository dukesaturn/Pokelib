#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class StarterChosenEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "starter_chosen";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
