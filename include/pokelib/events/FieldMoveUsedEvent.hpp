#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class FieldMoveUsedEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "field_move_used";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
