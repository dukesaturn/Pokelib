#include <iostream>

#include "ExampleWorld.hpp"
#include "pokelib/Services.hpp"

int main() {
    using namespace pokelib;

    auto game = createGameContext(withExampleWorld());
    auto& loc = game->localization();
    Pokemon charmander = game->pokemonFactory().create("charmander", 20);

    Bag bag(game->data());
    bag.add("protein", 3);
    bag.add("pp_up", 2);

    for (const auto& message : game->itemService().useFromBag(bag, "protein", charmander).messages)
        std::cout << message << "\n";
    std::cout << "attack EVs: " << charmander.ev(Stat::Attack) << "\n";

    ItemUseContext context;
    context.moveSlot = 0;
    const int before = charmander.moves()[0].maxPp;
    for (const auto& message : game->itemService().useFromBag(bag, "pp_up", charmander, context).messages)
        std::cout << message << "\n";
    std::cout << loc.text("move." + charmander.moves()[0].moveId) << " PP: " << before << " -> "
              << charmander.moves()[0].maxPp << "\n";

    std::cout << "moves it could relearn:";
    for (const auto& move : charmander.relearnableMoves()) std::cout << " " << loc.text("move." + move);
    std::cout << "\n";

    PokemonSpec spec;
    spec.speciesId = "pikachu";
    spec.level = 5;
    spec.shiny = true;
    std::cout << "a shiny pikachu: " << std::boolalpha << game->pokemonFactory().create(spec).shiny()
              << " (a game sets shinyOdds in config/game.json for random ones, now "
              << game->data().gameConfig().shinyOdds << ")\n";
    return 0;
}
