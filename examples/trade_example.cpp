#include <iostream>

#include "ExampleWorld.hpp"
#include "pokelib/Services.hpp"

int main() {
    using namespace pokelib;

    auto game = createGameContext(withExampleWorld());
    Player red = game->trainerFactory().createPlayer("red", "Red");
    Player blue = game->trainerFactory().createPlayer("blue", "Blue");
    red.receivePokemon(game->pokemonFactory().create("kadabra", 25));
    blue.receivePokemon(game->pokemonFactory().create("pikachu", 12));

    auto& loc = game->localization();
    std::cout << "can trade: " << std::boolalpha << game->pokemonTrade().canTrade(red, 0, blue, 0) << "\n";
    const PokemonTradeResult result = game->pokemonTrade().trade(red, 0, blue, 0);
    std::cout << "Red now has " << loc.text("species." + red.party()[0].species().id) << "\n";
    std::cout << "Blue now has " << loc.text("species." + blue.party()[0].species().id);
    if (result.secondEvolvedInto) std::cout << " (it evolved by trade)";
    std::cout << "\n";

    Pokemon golbat = game->pokemonFactory().create("golbat", 30);
    const std::string period = game->data().worldConfig().timeOfDay.front().id;
    std::cout << "golbat with friendship " << golbat.friendship() << " evolves: "
              << golbat.friendshipEvolution(period).has_value() << "\n";
    golbat.changeFriendship(255);
    std::cout << "golbat with friendship " << golbat.friendship() << " evolves into "
              << *golbat.friendshipEvolution(period) << "\n";
    return 0;
}
