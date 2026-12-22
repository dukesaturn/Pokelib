#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class CaughtEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "caught";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
