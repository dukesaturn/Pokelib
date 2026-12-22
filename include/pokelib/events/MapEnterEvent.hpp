#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class MapEnterEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "map_enter";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
