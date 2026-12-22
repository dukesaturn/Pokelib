#include "pokelib/events/WildVictoryEvent.hpp"

#include "PostBattle.hpp"

namespace pokelib {

void WildVictoryEvent::run(EventContext& context) { evolvePending(context.game, context.player); }

}
