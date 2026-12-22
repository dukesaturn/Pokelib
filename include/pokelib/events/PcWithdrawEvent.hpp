#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class PcWithdrawEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "pc_withdraw";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
