#include "pokelib/events/StepTakenEvent.hpp"

#include "pokelib/interfaces/IGameContext.hpp"

namespace pokelib {

void StepTakenEvent::run(EventContext& context) {
    context.game.breeding().step(context.player, 1);
    context.game.breeding().stepEggs(context.player, 1);
}

}
