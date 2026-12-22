#include "logic/world/WorldViewBuilder.hpp"

#include <algorithm>

#include "logic/world/Layout.hpp"

namespace game::logic {
namespace {

ActorView actorOf(const pokelib::ViewActor& actor) { return {actor.id, actor.at.x, actor.at.y, actor.facing}; }

WorldView neighborOf(pokelib::IGameContext& context, const pokelib::MapData& map) {
    WorldView view;
    view.mapId = map.id;
    view.width = map.width;
    view.height = map.height;
    view.tiles = map.tiles;
    for (const auto& placed : map.buildings)
        view.buildings.push_back({placed.buildingId, context.data().building(placed.buildingId).kind, placed.origin.x,
                                  placed.origin.y, placed.width, placed.height, placed.door.x, placed.door.y});
    return view;
}

void connect(pokelib::IGameContext& context, const pokelib::MapData& map, WorldView& view) {
    for (const auto& exit : map.exits) {
        const auto& other = context.data().map(exit.toMap);
        const int towardX = exit.at.x == 0 ? -1 : exit.at.x == map.width - 1 ? 1 : 0;
        const int towardY = towardX != 0 ? 0 : exit.at.y == 0 ? -1 : exit.at.y == map.height - 1 ? 1 : 0;
        const auto x = static_cast<float>(exit.at.x);
        const auto y = static_cast<float>(exit.at.y);
        const std::string name = context.localization().text(other.nameKey);
        const auto same = std::ranges::find(view.ways, name, &WayView::name);
        if (same != view.ways.end()) {
            same->x = (same->x + x) / 2.0F;
            same->y = (same->y + y) / 2.0F;
            continue;
        }
        view.ways.push_back({x, y, towardX, towardY, name});
        if (towardX == 0 && towardY == 0) continue;
        const auto offset = offsetOf(map, other, exit);
        if (!offset) continue;
        WorldView neighbor = neighborOf(context, other);
        neighbor.originX = offset->x;
        neighbor.originY = offset->y;
        view.neighbors.push_back(std::move(neighbor));
    }
}

}

WorldView buildWorldView(pokelib::IGameContext& context, const pokelib::WorldView& world,
                         const pokelib::Player& player, std::string message) {
    const auto& texts = context.localization();
    WorldView view;
    view.message = std::move(message);
    view.mapId = world.mapId;
    view.mapName = texts.text(world.nameKey);
    view.width = world.width;
    view.height = world.height;
    view.money = texts.text("ui.money") + " " + std::to_string(player.money());
    view.tiles = world.tiles;
    view.interior = world.interior;
    view.roomKind = world.roomKind;
    view.exitX = world.exit.x;
    view.exitY = world.exit.y;
    for (const auto& building : world.buildings)
        view.buildings.push_back({building.id, building.kind, building.origin.x, building.origin.y, building.width,
                                  building.height, building.door.x, building.door.y});
    for (const auto& actor : world.trainers) view.trainers.push_back(actorOf(actor));
    for (const auto& actor : world.talkers) view.talkers.push_back(actorOf(actor));
    for (const auto& actor : world.pickups) view.pickups.push_back(actorOf(actor));
    view.player = actorOf(world.player);
    if (!world.interior) connect(context, context.data().map(world.mapId), view);
    if (world.canEnter) view.hint = texts.text("ui.hint_enter");
    else if (world.canLeave) view.hint = texts.text("ui.hint_leave");
    else if (world.canHeal) view.hint = texts.text("ui.hint_heal");
    return view;
}

}
