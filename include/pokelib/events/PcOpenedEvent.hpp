#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class PcOpenedEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "pc_opened";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
