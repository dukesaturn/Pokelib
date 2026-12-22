#include "pokelib/events/HallOfFameEvent.hpp"

#include "pokelib/interfaces/IGameContext.hpp"

namespace pokelib {

void HallOfFameEvent::run(EventContext& context) {
    const GameConfig& config = context.game.data().gameConfig();
    if (!context.player.hasBadge(config.hallOfFameBadge)) {
        context.player.addBadge(config.hallOfFameBadge);
        context.game.events().run(context.player, "badge_earned",
                                  EventPayload{config.hallOfFameBadge, kNoPartyIndex, config.maxLevel});
    }
    context.player.addMoney(config.hallOfFameMoney);
    context.player.setFlag("hall_of_fame");
    context.game.events().run(context.player, "game_won", config.hallOfFameBadge);
}

}
