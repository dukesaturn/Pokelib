#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class VictoryEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "victory";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
