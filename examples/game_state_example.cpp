#include <filesystem>
#include <iostream>

#include "ExampleWorld.hpp"
#include "pokelib/Services.hpp"

int main() {
    using namespace pokelib;

    auto game = createGameContext(withExampleWorld());
    GameState state = game->newGame("player", "Red");
    state.player().receivePokemon(game->pokemonFactory().create("charmander", 5));
    state.setSetting("textSpeed", "fast");
    state.setSetting("battleScene", "off");

    game->world().move(state.player(), Direction::Left);
    std::cout << "facing after moving left: " << directionId(state.player().facing()) << '\n';
    std::cout << "the tile in front: " << state.player().front().x << "," << state.player().front().y << '\n';

    game->clock().advance(state, 90);
    const auto file = std::filesystem::temp_directory_path() / "pokelib_game_state_example.json";
    game->saveService().save(state, file);

    const GameState loaded = game->saveService().loadState(file);
    std::cout << "play time: " << loaded.playTimeSeconds() << " s\n";
    std::cout << "text speed: " << loaded.setting("textSpeed", "normal") << '\n';
    std::cout << "volume: " << loaded.setting("volume", "default") << '\n';
    std::cout << "facing: " << directionId(loaded.player().facing()) << '\n';
    std::cout << "party: " << loaded.player().party().size() << '\n';
    std::filesystem::remove(file);
    return 0;
}
