#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class ItemUsedEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "item_used";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
