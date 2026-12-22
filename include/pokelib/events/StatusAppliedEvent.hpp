#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class StatusAppliedEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "status_applied";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
