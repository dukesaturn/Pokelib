#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class BuildingEnterEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "building_enter";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
