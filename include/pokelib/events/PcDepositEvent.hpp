#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class PcDepositEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "pc_deposit";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
