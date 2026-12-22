#include <iostream>

#include "ExampleWorld.hpp"
#include "pokelib/Services.hpp"

namespace {

pokelib::Pokemon make(pokelib::IGameContext& game, std::string_view species, pokelib::Gender gender) {
    pokelib::PokemonSpec spec;
    spec.speciesId = species;
    spec.level = 20;
    spec.gender = gender;
    return game.pokemonFactory().create(spec);
}

}

int main() {
    using namespace pokelib;

    GameOptions options;
    options.randomSeed = 7;
    auto game = createGameContext(withExampleWorld(options));
    auto& breeding = game->breeding();

    Player red = game->trainerFactory().createPlayer("red", "Red");
    red.receivePokemon(make(*game, "charmander", Gender::Male));
    red.receivePokemon(make(*game, "pikachu", Gender::Female));
    red.receivePokemon(make(*game, "vulpix", Gender::Male));

    std::cout << "compatible: " << std::boolalpha << breeding.compatible(red.party()[1], red.party()[2])
              << ", egg chance " << breeding.eggChancePercent(red.party()[1], red.party()[2]) << "%\n";
    breeding.deposit(red, 1);
    breeding.deposit(red, 1);

    int steps = 0;
    while (!breeding.hasEgg(red) && steps < 100000) {
        breeding.step(red, 1);
        ++steps;
    }
    std::cout << "an egg was found after " << steps << " steps\n";
    breeding.collectEgg(red);

    const int needed = red.party()[1].eggSteps();
    std::cout << "the egg needs " << needed << " steps to hatch\n";
    std::cout << "after " << needed - 1 << " steps hatched: " << breeding.stepEggs(red, needed - 1).size() << "\n";
    const auto hatched = breeding.stepEggs(red, 1);
    std::cout << "after one more: " << hatched.size() << " -> "
              << game->localization().text("species." + red.party()[hatched.front()].species().id) << "\n";
    return 0;
}
