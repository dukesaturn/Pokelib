#include <iostream>

#include "ExampleWorld.hpp"
#include "pokelib/Services.hpp"

int main() {
    using namespace pokelib;

    GameOptions options;
    options.randomSeed = 7;
    auto game = createGameContext(withExampleWorld(options));
    IPokemonFactory& factory = game->pokemonFactory();
    ILocalizationService& loc = game->localization();

    Pokemon starter = factory.create("bulbasaur", 5);
    std::cout << loc.text("species." + starter.species().id) << " L" << starter.level()
              << ", nature " << loc.text("nature." + starter.nature().id) << ", hp "
              << starter.hp() << '/' << starter.maxHp() << '\n';
    std::cout << "gender " << loc.text("gender." + std::string(genderId(starter.gender()))) << ", ability "
              << loc.text("ability." + starter.abilityId()) << " ("
              << loc.text("ability_description." + starter.abilityId()) << ")\n";
    std::cout << "moves:";
    for (const auto& slot : starter.moves())
        std::cout << ' ' << loc.text("move." + slot.moveId) << '(' << slot.pp << ')';
    std::cout << '\n';

    PokemonSpec spec;
    spec.speciesId = "charmander";
    spec.level = 15;
    spec.natureId = "adamant";
    spec.ivs = StatArray<int>{31, 31, 31, 31, 31, 31};
    spec.nickname = "Blaze";
    spec.gender = Gender::Female;
    spec.abilityId = "blaze";
    spec.moves = std::vector<std::string>{"ember", "scratch", "growl"};
    Pokemon custom = factory.create(spec);
    std::cout << custom.nickname() << " is " << genderId(custom.gender()) << " with " << custom.abilityId() << " and "
              << custom.moves().size() << " custom moves\n";
    std::cout << custom.nickname() << " attack " << custom.stat(Stat::Attack) << '\n';

    const int needed = custom.experienceForNextLevel();
    LevelUpResult result = custom.gainExperience(needed * 20);
    std::cout << "gained " << result.levelsGained << " levels, now L" << result.newLevel << '\n';
    for (const auto& move : result.learnedMoves) std::cout << "learned " << loc.text("move." + move) << '\n';
    for (const auto& move : result.pendingMoves) std::cout << "wants to learn " << loc.text("move." + move) << '\n';
    if (auto evolution = custom.levelEvolution()) {
        custom.evolveTo(*evolution);
        std::cout << "evolved into " << loc.text("species." + custom.species().id) << '\n';
    }

    PokemonState saved = custom.snapshot();
    Pokemon restored = factory.restore(saved);
    std::cout << "restored " << restored.species().id << " L" << restored.level() << " hp "
              << restored.hp() << '\n';
    return 0;
}
