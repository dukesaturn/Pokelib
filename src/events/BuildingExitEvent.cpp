#include "pokelib/events/BuildingExitEvent.hpp"

#include "pokelib/interfaces/IGameContext.hpp"

namespace pokelib {

void BuildingExitEvent::run(EventContext& context) {
    context.game.world().turn(context.player, Direction::Down);
}

}
