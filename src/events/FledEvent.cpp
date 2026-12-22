#include "pokelib/events/FledEvent.hpp"

#include "PostBattle.hpp"

namespace pokelib {

void FledEvent::run(EventContext& context) { evolvePending(context.game, context.player); }

}
