#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class StatusCuredEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "status_cured";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
