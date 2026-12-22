#include "pokelib/events/BadgeEarnedEvent.hpp"

#include "pokelib/interfaces/IGameContext.hpp"

namespace pokelib {

void BadgeEarnedEvent::run(EventContext& context) {
    context.game.obedience().raise(context.player, context.amount);
}

}
