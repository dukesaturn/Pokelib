#include <iostream>

#include "ExampleWorld.hpp"
#include "pokelib/Services.hpp"

namespace {

const char* name(pokelib::StepOutcome outcome) {
    switch (outcome) {
        case pokelib::StepOutcome::Blocked: return "blocked";
        case pokelib::StepOutcome::NeedsMove: return "needs a field move";
        case pokelib::StepOutcome::Moved: return "moved";
        case pokelib::StepOutcome::EnteredBuilding: return "entered a building";
        case pokelib::StepOutcome::LeftBuilding: return "left a building";
    }
    return "";
}

}

int main() {
    using namespace pokelib;

    auto game = createGameContext(withExampleWorld(GameOptions{std::nullopt, "en", 7}));
    IExplorationService& explore = game->exploration();
    GameState state = game->newGame("player", "Red");
    state.player().receivePokemon(game->pokemonFactory().create("charizard", 30));

    const BuildingPlacement& house = game->data().map("dawnbrook").buildings[0];
    state.player().setLocation(Location{"dawnbrook", {house.door.x, house.door.y + 1}, {}, {}, {}});
    std::cout << "up to the door: " << name(explore.step(state, Direction::Up).outcome) << '\n';
    std::cout << "back out: " << name(explore.step(state, Direction::Down).outcome) << '\n';

    state.player().setLocation(Location{"route_1", {20, 10}, {}, {}, {}});
    const StepResult spotted = explore.step(state, Direction::Up);
    std::cout << "walking up the route: " << name(spotted.outcome);
    if (spotted.trainerId) std::cout << ", spotted by " << *spotted.trainerId;
    std::cout << '\n';

    state.player().setLocation(Location{"route_1", {10, 7}, {}, {}, {}});
    for (int i = 0; i < 400; ++i) {
        const StepResult result = explore.step(state, i % 2 == 0 ? Direction::Up : Direction::Down);
        if (!result.wildEncounter()) continue;
        std::cout << "after " << i + 1 << " steps, a group of " << result.wild.size() << " wild: "
                  << game->localization().text("species." + result.wild[0].species().id) << '\n';
        break;
    }

    const WorldView view = explore.view(state.player());
    std::cout << "view of " << game->localization().text(view.nameKey) << ": " << view.width << "x" << view.height
              << ", " << view.trainers.size() << " trainers, " << view.talkers.size() << " talkers, "
              << view.pickups.size() << " pickups\n";

    const MapData& route = game->data().map("route_1");
    state.player().setLocation(Location{"route_1", {route.talkers[0].at.x, route.talkers[0].at.y + 1}, {}, {}, {}});
    state.player().setFacing(Direction::Up);
    const ConfirmResult talk = explore.confirm(state);
    std::cout << "talking: " << game->localization().text(talk.textKey) << '\n';
    return 0;
}
