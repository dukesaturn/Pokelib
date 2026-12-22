#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class BuildingExitEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "building_exit";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
