#include "pokelib/events/EggHatchedEvent.hpp"

#include "pokelib/interfaces/IGameContext.hpp"

namespace pokelib {

void EggHatchedEvent::run(EventContext& context) {
    context.game.pokedex().registerCaught(context.player, context.subject);
    if (context.index >= context.player.party().size()) return;
    const int friendship = context.player.party()[context.index].friendship();
    const int target = context.game.data().gameConfig().friendshipOnHatch;
    if (friendship < target) context.game.friendship().change(context.player, context.index, target - friendship);
}

}
