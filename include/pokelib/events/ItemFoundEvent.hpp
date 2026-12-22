#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class ItemFoundEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "item_found";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
