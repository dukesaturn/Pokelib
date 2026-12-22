#include "pokelib/events/ShopBoughtEvent.hpp"

#include "pokelib/interfaces/IGameContext.hpp"

namespace pokelib {

void ShopBoughtEvent::run(EventContext& context) {
    context.game.shops().settlePurchase(context.player, context.subject, context.amount);
}

}
