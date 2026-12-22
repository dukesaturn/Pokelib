#include "pokelib/events/QuestCompletedEvent.hpp"

#include "pokelib/interfaces/IGameContext.hpp"

namespace pokelib {

void QuestCompletedEvent::run(EventContext& context) {
    context.game.quests().grantRewards(context.player, context.subject);
}

}
