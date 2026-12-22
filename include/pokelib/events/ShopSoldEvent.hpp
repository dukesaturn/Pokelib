#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class ShopSoldEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "shop_sold";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
