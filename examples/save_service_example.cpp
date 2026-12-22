#include <filesystem>
#include <iostream>

#include "ExampleWorld.hpp"
#include "pokelib/Services.hpp"

int main() {
    using namespace pokelib;

    GameOptions options;
    options.randomSeed = 11;
    auto game = createGameContext(withExampleWorld(options));

    Player player = game->trainerFactory().createPlayer("player", "Red");
    player.addMoney(1500);
    player.addBadge("boulder");
    player.bag().add("poke_ball", 5);
    player.receivePokemon(game->pokemonFactory().create("charmander", 8));
    player.pokedex().markSeen("pidgey");

    const auto file = std::filesystem::temp_directory_path() / "pokelib_save_example.json";
    ISaveService& saves = game->saveService();
    saves.save(player, file);
    std::cout << "saved to " << file << " (format version " << kSaveFormatVersion << ")\n";

    Player loaded = saves.load(file);
    std::cout << loaded.name() << " has " << loaded.money() << " money, " << loaded.party().size()
              << " Pokemon and " << loaded.bag().count("poke_ball") << " Poke Balls\n";
    std::cout << "first Pokemon: " << loaded.party()[0].species().id << " L" << loaded.party()[0].level()
              << '\n';
    std::cout << "pokedex: seen " << loaded.pokedex().seenCount() << ", caught "
              << loaded.pokedex().caughtCount() << '\n';

    try {
        saves.deserialize("{\"version\": 99}");
    } catch (const SaveError& e) {
        std::cout << "expected error: " << e.what() << '\n';
    }

    std::filesystem::remove(file);
    return 0;
}
