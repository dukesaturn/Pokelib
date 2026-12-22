#include "pokelib/events/MapEnterEvent.hpp"

#include "pokelib/interfaces/IGameContext.hpp"

namespace pokelib {

void MapEnterEvent::run(EventContext& context) {
    context.game.world().markVisited(context.player, context.subject);
}

}
