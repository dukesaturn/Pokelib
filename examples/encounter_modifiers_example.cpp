#include <iostream>

#include "ExampleWorld.hpp"
#include "pokelib/Services.hpp"

int main() {
    using namespace pokelib;

    GameOptions options;
    options.randomSeed = 21;
    auto game = createGameContext(withExampleWorld(options));
    auto& encounters = game->encounters();
    const MapData& route = game->data().map("route_1");

    Position grass{0, 0};
    Position shore{0, 0};
    Direction toWater = Direction::Down;
    for (int y = 0; y < route.height; ++y)
        for (int x = 0; x < route.width; ++x) {
            const TileData& tile = game->data().worldConfig().findTile(route.tileIdAt({x, y}))->get();
            if (grass == Position{0, 0} && tile.encounter == "grass") grass = {x, y};
            if (shore == Position{0, 0} && tile.kind == TileKind::Water && x > 0 &&
                game->data().worldConfig().findTile(route.tileIdAt({x - 1, y}))->get().kind == TileKind::Walkable) {
                shore = {x - 1, y};
                toWater = Direction::Right;
            }
        }

    Player player = game->trainerFactory().createPlayer("player", "Red");
    player.receivePokemon(game->pokemonFactory().create("charmander", 30));
    player.bag().add("repel", 2);
    player.bag().add("old_rod");

    player.setLocation(Location{"route_1", grass, {}, {}, {}});
    int plain = 0;
    for (int i = 0; i < 200; ++i)
        if (encounters.onStep(player, 12)) ++plain;
    std::cout << "200 steps on the grass: " << plain << " wild Pokémon\n";

    encounters.useRepel(player, "repel");
    int repelled = 0;
    for (int i = 0; i < 100; ++i)
        if (encounters.onStep(player, 12)) ++repelled;
    std::cout << "100 steps with a repel: " << repelled << " wild Pokémon, repel steps left " << player.repelSteps() << '\n';

    player.setLocation(Location{"route_1", shore, {}, {}, {}});
    player.setFacing(toWater);
    std::cout << "can fish: " << (encounters.canFish(player, "old_rod") ? "yes" : "no") << '\n';
    for (int cast = 1; cast <= 10; ++cast)
        if (auto fish = encounters.fish(player, "old_rod", 12)) {
            std::cout << "cast " << cast << ": a " << game->localization().text("species." + fish->species().id) << " L"
                      << fish->level() << " bites\n";
            break;
        }
    return 0;
}
