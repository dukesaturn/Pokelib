#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class CenterHealedEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "center_healed";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
