#include "pokelib/events/NewGameEvent.hpp"

#include "pokelib/interfaces/IGameContext.hpp"

namespace pokelib {

void NewGameEvent::run(EventContext& context) {
    IGameContext& game = context.game;
    Player& player = context.player;
    const NewGameConfig& config = game.data().newGameConfig();
    for (PokemonSpec spec : config.party) {
        spec.ownerId = player.id();
        player.receivePokemon(game.pokemonFactory().create(spec));
    }
    for (const BagEntry& entry : config.bag) player.bag().add(entry.itemId, entry.quantity);
    player.addMoney(config.money);
    if (config.start) player.setLocation(*config.start);
    player.setFacing(config.facing);
    for (const auto& flag : config.flags) game.story().set(player, flag);
}

}
