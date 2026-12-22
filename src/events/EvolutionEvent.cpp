#include "pokelib/events/EvolutionEvent.hpp"

#include "pokelib/interfaces/IGameContext.hpp"

namespace pokelib {

void EvolutionEvent::run(EventContext& context) {
    context.game.pokedex().registerCaught(context.player, context.subject);
}

}
