#include <iomanip>
#include <iostream>

#include "ExampleWorld.hpp"
#include "pokelib/Services.hpp"

namespace {

void show(pokelib::IGameContext& game, const pokelib::GameState& state) {
    auto& clock = game.clock();
    std::cout << "day " << clock.day(state) << " " << std::setfill('0') << std::setw(2) << clock.hour(state) << ":"
              << std::setw(2) << clock.minute(state) << " (" << game.localization().text("time_of_day." + clock.period(state).id)
              << "), play time " << state.playTimeSeconds() << " s\n";
}

}

int main() {
    using namespace pokelib;

    auto game = createGameContext(withExampleWorld());
    const ClockConfig& config = game->data().worldConfig().clock;
    std::cout << "a new game starts at " << config.startHour << ":00, " << config.gameSecondsPerSecond
              << " game seconds pass every real second\n";

    GameState state = game->newGame("player", "Red");
    show(*game, state);

    for (int i = 0; i < 3; ++i) {
        game->clock().advance(state, 600);
        show(*game, state);
    }

    game->clock().setTime(state, 23, 45);
    show(*game, state);
    game->clock().skipMinutes(state, 30);
    show(*game, state);

    state.player().setLocation(Location{"route_1", {10, 3}, {}, {}, {}});
    int wild = 0;
    for (int step = 0; step < 300; ++step)
        if (game->encounters().onStep(state)) ++wild;
    std::cout << "wild encounters in 300 steps at this hour: " << wild << '\n';
    return 0;
}
