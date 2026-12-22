#include <cstdlib>
#include <exception>
#include <filesystem>
#include <iostream>

#include "engine/Renderer.hpp"
#include "logic/app/Game.hpp"

namespace {

std::filesystem::path saveDirectory() {
    if (const char* data = std::getenv("XDG_DATA_HOME"); data && *data)
        return std::filesystem::path(data) / "pokemon-demo";
    if (const char* home = std::getenv("HOME"); home && *home)
        return std::filesystem::path(home) / ".local" / "share" / "pokemon-demo";
    return {};
}

}

int main() {
    try {
        game::logic::Game game(GAME_DATA_DIR, GAME_ASSET_DIR, saveDirectory());
        game::engine::Renderer renderer(GAME_ASSET_DIR, "Pokemon Demo");
        while (renderer.running()) {
            const auto input = renderer.input(game);
            game.update(renderer.frameSeconds(), input);
            renderer.draw(game);
        }
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
