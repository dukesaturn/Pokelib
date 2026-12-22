#pragma once

#include <string>

#include "pokelib/model/Trainer.hpp"

namespace pokelib {

class IGameContext;
class IDescriptiveEventService;

struct DescriptiveContext {
    IGameContext& game;
    Player& player;
    IDescriptiveEventService& events;
};

class IDescriptiveEvent {
public:
    virtual ~IDescriptiveEvent() = default;

    virtual std::string id() const = 0;
    virtual void prepare(DescriptiveContext&) {}
    virtual void run(DescriptiveContext& context) = 0;
    virtual void finish(DescriptiveContext&) {}
};

}
