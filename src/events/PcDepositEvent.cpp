#include "pokelib/events/PcDepositEvent.hpp"

#include "pokelib/interfaces/IGameContext.hpp"

namespace pokelib {

void PcDepositEvent::run(EventContext& context) {
    context.game.center().store(context.player, context.index);
}

}
