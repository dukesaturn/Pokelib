#pragma once

#include <string>

#include "pokelib/interfaces/IGameEvent.hpp"

namespace pokelib {

class TimeOfDayChangedEvent final : public IGameEvent {
public:
    static constexpr const char* kId = "time_of_day_changed";

    std::string id() const override { return kId; }
    void run(EventContext& context) override;
};

}
