#include "pokelib/events/QuestStartedEvent.hpp"

#include "pokelib/interfaces/IGameContext.hpp"

namespace pokelib {

void QuestStartedEvent::run(EventContext& context) {
    context.game.quests().markStarted(context.player, context.subject);
}

}
