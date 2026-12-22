#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class StepTakenEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "step_taken";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
