#include "pokelib/events/HealPartyEvent.hpp"

namespace pokelib {

void HealPartyEvent::run(EventContext& context) { context.player.healAll(); }

}
