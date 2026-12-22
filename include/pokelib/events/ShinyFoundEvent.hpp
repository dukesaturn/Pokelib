#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class ShinyFoundEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "shiny_found";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
