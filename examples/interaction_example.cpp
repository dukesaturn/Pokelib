#include <iostream>

#include "ExampleWorld.hpp"
#include "pokelib/Services.hpp"

int main() {
    using namespace pokelib;

    auto game = createGameContext(withExampleWorld());
    auto& text = game->localization();
    Player player = game->trainerFactory().createPlayer("player", "Red");
    const MapData& route = game->data().map("route_1");
    const TalkerPlacement& hiker = route.talkers.front();
    const PickupPlacement& pickup = route.pickups.front();

    player.setLocation(Location{"route_1", {hiker.at.x - 1, hiker.at.y}, {}, {}, {}});
    game->world().move(player, Direction::Right);
    std::cout << "facing the " << hiker.id << ", the way is "
              << (game->world().check(player, Direction::Right).allowed() ? "open" : "blocked") << '\n';
    auto talk = game->interactions().interact(player);
    std::cout << "talk: \"" << text.text(talk.textKey) << "\"\n";

    player.setLocation(Location{"route_1", {pickup.at.x + 1, pickup.at.y}, {}, {}, {}});
    game->world().move(player, Direction::Left);
    auto found = game->interactions().interact(player);
    std::cout << "pickup: " << found.quantity << " x " << text.text("item." + found.itemId) << ", bag now "
              << player.bag().count(found.itemId) << '\n';
    found = game->interactions().interact(player);
    std::cout << "again: " << (found.kind == InteractionKind::Nothing ? "nothing left" : "something") << '\n';
    return 0;
}
