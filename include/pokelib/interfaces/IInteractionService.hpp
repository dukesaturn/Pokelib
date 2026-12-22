#pragma once

#include <string>

#include "pokelib/model/Trainer.hpp"
#include "pokelib/model/WorldData.hpp"

namespace pokelib {

enum class InteractionKind { Nothing, Talk, Pickup, PickupToPc, PickupBagFull, Event };

struct InteractionResult {
    InteractionKind kind = InteractionKind::Nothing;
    std::string id;
    std::string textKey;
    std::string itemId;
    int quantity = 0;
    std::string eventId;
};

class IInteractionService {
public:
    virtual ~IInteractionService() = default;

    virtual InteractionResult interact(Player& player, Direction direction) const = 0;
    InteractionResult interact(Player& player) const { return interact(player, player.facing()); }
};

}
