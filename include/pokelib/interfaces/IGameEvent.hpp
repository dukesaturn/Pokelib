#pragma once

#include <string>

#include "pokelib/model/Trainer.hpp"

namespace pokelib {

class IGameContext;

inline constexpr std::size_t kNoPartyIndex = static_cast<std::size_t>(-1);

struct EventPayload {
    std::string subject;
    std::size_t index = kNoPartyIndex;
    int amount = 0;
};

struct EventContext {
    IGameContext& game;
    Player& player;
    std::string subject;
    std::size_t index = kNoPartyIndex;
    int amount = 0;
};

class IGameEvent {
public:
    virtual ~IGameEvent() = default;

    virtual std::string id() const = 0;
    virtual void run(EventContext& context) = 0;
};

}
