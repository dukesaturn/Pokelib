#include <iostream>

#include "ExampleWorld.hpp"
#include "pokelib/Services.hpp"

int main() {
    using namespace pokelib;

    GameOptions options;
    options.randomSeed = 3;
    auto game = createGameContext(withExampleWorld(options));
    ILocalizationService& loc = game->localization();
    ITrainerFactory& trainers = game->trainerFactory();

    Player player = trainers.createPlayer("player", "Red");
    player.addMoney(3000);
    player.receivePokemon(game->pokemonFactory().create("charmander", 7));
    player.bag().add("poke_ball", 5);

    Npc rival = trainers.createNpc("rival_blue");
    std::cout << loc.text(rival.nameKey()) << " the " << loc.text("trainer_class." + rival.trainerClass())
              << " (AI " << rival.aiId() << ", reward " << rival.reward() << ")\n";
    std::cout << '"' << loc.text(*rival.dialogueKey("intro")) << "\"\n";
    for (const auto& pokemon : rival.party())
        std::cout << "  " << loc.text("species." + pokemon.species().id) << " L" << pokemon.level()
                  << " owned by " << pokemon.ownerId() << '\n';

    Pokemon wild = game->pokemonFactory().create("pidgey", 4);
    player.pokedex().markSeen(wild.species().id);
    const auto destination = player.receivePokemon(std::move(wild));
    std::cout << "caught pidgey, sent to " << (destination == ReceiveDestination::Party ? "party" : "pc")
              << '\n';

    for (int i = 0; i < 6; ++i) player.receivePokemon(game->pokemonFactory().create("rattata", 3));
    std::cout << "party " << player.party().size() << ", pc " << player.pc().count() << '\n';

    player.depositToPc(0);
    std::cout << "after deposit: party " << player.party().size() << ", pc " << player.pc().count()
              << '\n';

    std::cout << "pokedex: seen " << player.pokedex().seenCount() << ", caught "
              << player.pokedex().caughtCount() << " of " << player.pokedex().totalSpecies() << '\n';
    return 0;
}
