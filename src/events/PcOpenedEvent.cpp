#include "pokelib/events/PcOpenedEvent.hpp"

#include "pokelib/interfaces/IGameContext.hpp"

namespace pokelib {

void PcOpenedEvent::run(EventContext& context) {
    context.game.center().openStorage(context.player);
}

}
