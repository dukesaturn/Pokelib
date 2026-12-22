#include <iostream>

#include "ExampleWorld.hpp"
#include "pokelib/Services.hpp"

int main() {
    using namespace pokelib;

    auto game = createGameContext(withExampleWorld());
    IStoryService& story = game->story();
    Player player = game->trainerFactory().createPlayer("player", "Red");

    const std::vector<std::string> townHallOpen{"beat_flint"};
    std::cout << "town hall open: " << (story.satisfied(player, townHallOpen) ? "yes" : "no") << '\n';
    std::cout << "not yet beaten Flint: " << (story.satisfied(player, {"!beat_flint"}) ? "yes" : "no") << '\n';

    story.set(player, "beat_flint");
    std::cout << "town hall open: " << (story.satisfied(player, townHallOpen) ? "yes" : "no") << '\n';

    story.set(player, story.defeatedFlag("rival_blue"));
    std::cout << "flags:";
    for (const auto& flag : player.flags()) std::cout << ' ' << flag;
    std::cout << '\n';

    try {
        story.set(player, "not_declared");
    } catch (const WorldError& e) {
        std::cout << "expected error: " << e.what() << '\n';
    }
    return 0;
}
