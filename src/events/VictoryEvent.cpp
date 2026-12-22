#include "pokelib/events/VictoryEvent.hpp"

#include "PostBattle.hpp"
#include "pokelib/interfaces/IGameContext.hpp"

namespace pokelib {

void VictoryEvent::run(EventContext& context) {
    IGameContext& game = context.game;
    Player& player = context.player;
    evolvePending(game, player);
    const auto placement = game.world().currentMap(player).findTrainer(context.subject);
    if (!placement) return;
    game.story().set(player, game.story().defeatedFlag(context.subject));
    for (const auto& flag : placement->get().setsFlags) game.story().set(player, flag);
    const std::string& badge = placement->get().badge;
    if (badge.empty() || player.hasBadge(badge)) return;
    player.addBadge(badge);
    game.events().run(player, "badge_earned",
                      EventPayload{badge, kNoPartyIndex, game.data().trainer(context.subject).obedienceLevel});
}

}
