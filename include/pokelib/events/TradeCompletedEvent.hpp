#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class TradeCompletedEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "trade_completed";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
