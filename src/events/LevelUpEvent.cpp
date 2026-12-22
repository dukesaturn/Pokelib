#include "pokelib/events/LevelUpEvent.hpp"

#include "pokelib/interfaces/IGameContext.hpp"

namespace pokelib {

void LevelUpEvent::run(EventContext& context) {
    if (context.index >= context.player.party().size()) return;
    const int friendship = context.player.party()[context.index].friendship();
    const GameConfig& config = context.game.data().gameConfig();
    int gain = config.friendshipOnLevelUpOtherwise;
    for (const FriendshipTier& tier : config.friendshipOnLevelUp)
        if (friendship < tier.below) {
            gain = tier.gain;
            break;
        }
    context.game.friendship().change(context.player, context.index, gain);
}

}
