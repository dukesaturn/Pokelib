#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class EggHatchedEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "egg_hatched";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
