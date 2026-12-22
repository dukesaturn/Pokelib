#include "pokelib/events/BuildingEnterEvent.hpp"

#include "pokelib/interfaces/IGameContext.hpp"

namespace pokelib {

void BuildingEnterEvent::run(EventContext& context) {
    context.game.world().turn(context.player, Direction::Up);
}

}
