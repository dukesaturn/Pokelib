#include "pokelib/events/ItemFoundEvent.hpp"

#include "pokelib/interfaces/IGameContext.hpp"

namespace pokelib {

void ItemFoundEvent::run(EventContext& context) {
    context.game.center().receiveItem(context.player, context.subject, context.amount);
}

}
