#include "pokelib/events/PokemonReceivedEvent.hpp"

#include "pokelib/interfaces/IGameContext.hpp"

namespace pokelib {

void PokemonReceivedEvent::run(EventContext& context) {
    context.game.pokedex().registerCaught(context.player, context.subject);
}

}
