#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class MapExitEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "map_exit";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
