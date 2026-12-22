#include "pokelib/events/FlyToEvent.hpp"

#include "pokelib/interfaces/IGameContext.hpp"

namespace pokelib {

void FlyToEvent::run(EventContext& context) {
    context.game.world().flyTo(context.player, context.subject);
    context.game.world().turn(context.player, Direction::Down);
}

}
