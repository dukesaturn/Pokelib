#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class FlyToEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "fly_to";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
