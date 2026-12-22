#include "pokelib/events/PcWithdrawEvent.hpp"

#include "pokelib/interfaces/IGameContext.hpp"

namespace pokelib {

void PcWithdrawEvent::run(EventContext& context) {
    context.game.center().fetch(context.player, context.index, static_cast<std::size_t>(context.amount));
}

}
