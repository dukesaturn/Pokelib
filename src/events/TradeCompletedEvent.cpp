#include "pokelib/events/TradeCompletedEvent.hpp"

#include "pokelib/interfaces/IGameContext.hpp"

namespace pokelib {

void TradeCompletedEvent::run(EventContext& context) {
    context.game.pokedex().registerCaught(context.player, context.subject);
}

}
