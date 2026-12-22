#include <iostream>

#include "ExampleWorld.hpp"
#include "pokelib/Services.hpp"

namespace {

using namespace pokelib;

const char* outcomeName(MoveOutcome outcome) {
    switch (outcome) {
        case MoveOutcome::Moved: return "moved";
        case MoveOutcome::Warped: return "warped to another map";
        case MoveOutcome::Blocked: return "blocked";
        case MoveOutcome::NeedsMove: return "needs a field move";
    }
    return "";
}

void draw(IGameContext& game, const Player& player) {
    const MapData& map = game.world().currentMap(player);
    std::cout << game.localization().text(map.nameKey) << " (" << map.width << "x" << map.height << ")\n";
    for (int y = 0; y < map.height; ++y) {
        for (int x = 0; x < map.width; ++x) {
            const Position position{x, y};
            char symbol = game.world().tileAt(player, position).symbol;
            if (const auto building = map.buildingCovering(position))
                symbol = building->get().door == position ? 'D' : '#';
            if (player.location().position == position) symbol = '@';
            std::cout << symbol;
        }
        std::cout << '\n';
    }
}

void walk(IGameContext& game, Player& player, Direction direction, int steps) {
    for (int i = 0; i < steps; ++i) {
        const MoveCheck result = game.world().move(player, direction);
        if (result.outcome == MoveOutcome::NeedsMove)
            std::cout << "cannot go: " << game.localization().text("move." + result.requiredMove) << " needed\n";
        else if (!result.allowed())
            std::cout << "cannot go: " << outcomeName(result.outcome) << '\n';
    }
}

}

int main() {
    GameOptions options;
    options.randomSeed = 3;
    auto game = createGameContext(withExampleWorld(options));
    IWorldService& world = game->world();

    Player player = game->trainerFactory().createPlayer("player", "Red");
    draw(*game, player);

    walk(*game, player, Direction::Right, 10);
    walk(*game, player, Direction::Up, 3);
    if (world.canEnter(player)) {
        world.enter(player);
        std::cout << "inside " << game->localization().text(world.currentBuilding(player)->get().nameKey) << '\n';
        draw(*game, player);
        walk(*game, player, Direction::Up, 3);
        std::cout << "can leave from here? " << (world.canLeave(player) ? "yes" : "no") << '\n';
        walk(*game, player, Direction::Down, 3);
        world.leave(player);
    }

    walk(*game, player, Direction::Down, 3);
    walk(*game, player, Direction::Left, 12);
    walk(*game, player, Direction::Down, 2);
    std::cout << "bush ahead, can cut it? " << (world.canDestroy(player, Direction::Down) ? "yes" : "no") << '\n';

    Pokemon helper = game->pokemonFactory().create("charmander", 10);
    helper.learnMove("cut");
    player.receivePokemon(std::move(helper));
    std::cout << "with Cut in the party? " << (world.canDestroy(player, Direction::Down) ? "yes" : "no") << '\n';
    world.destroy(player, Direction::Down);
    walk(*game, player, Direction::Down, 1);

    walk(*game, player, Direction::Right, 8);
    walk(*game, player, Direction::Down, 1);
    walk(*game, player, Direction::Up, 3);
    walk(*game, player, Direction::Right, 9);
    draw(*game, player);

    std::cout << "\nplaces to fly to:";
    for (const auto& id : world.flyDestinations(player)) std::cout << ' ' << id;
    std::cout << "\ncan fly now: " << (world.canFly(player) ? "yes" : "no") << '\n';
    Pokemon bird = game->pokemonFactory().create("pidgey", 3);
    bird.learnMove("fly");
    player.receivePokemon(std::move(bird));
    std::cout << "with Fly in the party: " << (world.canFly(player) ? "yes" : "no") << '\n';
    if (world.canFly(player) && !world.flyDestinations(player).empty()) {
        world.flyTo(player, world.flyDestinations(player).front());
        std::cout << "flew to " << player.location().mapId << '\n';
    }
    return 0;
}
