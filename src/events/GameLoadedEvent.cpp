#include "pokelib/events/GameLoadedEvent.hpp"

#include "pokelib/interfaces/IGameContext.hpp"

namespace pokelib {

void GameLoadedEvent::run(EventContext& context) {
    if (!context.game.world().locationExists(context.player)) context.game.world().moveToStart(context.player);
}

}
