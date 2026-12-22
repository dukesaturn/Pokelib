#include "pokelib/events/PokemonFaintedEvent.hpp"

#include "pokelib/interfaces/IGameContext.hpp"

namespace pokelib {

void PokemonFaintedEvent::run(EventContext& context) {
    if (context.index >= context.player.party().size()) return;
    context.game.friendship().change(context.player, context.index, context.game.data().gameConfig().friendshipOnFaint);
}

}
