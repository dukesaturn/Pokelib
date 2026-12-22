#include "pokelib/events/ShopSoldEvent.hpp"

#include "pokelib/interfaces/IGameContext.hpp"

namespace pokelib {

void ShopSoldEvent::run(EventContext& context) {
    context.game.shops().settleSale(context.player, context.subject, context.amount);
}

}
