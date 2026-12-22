#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class TrainerChallengedEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "trainer_challenged";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
