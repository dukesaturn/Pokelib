#include "pokelib/events/CenterHealedEvent.hpp"

#include "pokelib/interfaces/IGameContext.hpp"

namespace pokelib {

void CenterHealedEvent::run(EventContext& context) {
    context.game.center().restore(context.player);
}

}
