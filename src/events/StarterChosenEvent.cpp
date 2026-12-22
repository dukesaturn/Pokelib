#include "pokelib/events/StarterChosenEvent.hpp"

#include "pokelib/interfaces/IGameContext.hpp"

namespace pokelib {

void StarterChosenEvent::run(EventContext& context) {
    context.game.story().set(context.player, "has_starter");
}

}
