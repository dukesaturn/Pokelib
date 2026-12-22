#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class ShopBoughtEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "shop_bought";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
