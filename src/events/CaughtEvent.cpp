#include "pokelib/events/CaughtEvent.hpp"

#include "PostBattle.hpp"

namespace pokelib {

void CaughtEvent::run(EventContext& context) { evolvePending(context.game, context.player); }

}
