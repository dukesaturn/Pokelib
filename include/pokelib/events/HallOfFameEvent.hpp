#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class HallOfFameEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "hall_of_fame";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
