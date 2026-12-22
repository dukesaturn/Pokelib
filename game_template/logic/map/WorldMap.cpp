#include "logic/map/WorldMap.hpp"

#include <algorithm>
#include <cmath>
#include <deque>
#include <set>

#include "logic/world/Layout.hpp"

namespace game::logic {
namespace {

struct Placed {
    const pokelib::MapData* map = nullptr;
    pokelib::Position origin;
};

float middleX(const MapAreaView& area) { return area.x + static_cast<float>(area.width) / 2.0F; }

float middleY(const MapAreaView& area) { return area.y + static_cast<float>(area.height) / 2.0F; }

}

WorldMap::WorldMap(pokelib::IGameContext& context, SoundCues& cues) : context_(context), cues_(cues) {}

void WorldMap::open(const pokelib::Player& player, bool flying) {
    open_ = true;
    view_ = {};
    view_.flying = flying;
    view_.title = context_.localization().text(flying ? "ui.map_fly_title" : "ui.map_title");
    view_.help = context_.localization().text(flying ? "ui.map_fly_help" : "ui.map_help");
    lay(player);
    const auto found = std::ranges::find(view_.areas, here_, &MapAreaView::mapId);
    view_.cursor = found == view_.areas.end() ? 0 : static_cast<int>(found - view_.areas.begin());
    if (flying && !view_.areas.empty() && !view_.areas[static_cast<std::size_t>(view_.cursor)].destination) {
        const auto first = std::ranges::find(view_.areas, true, &MapAreaView::destination);
        if (first != view_.areas.end()) view_.cursor = static_cast<int>(first - view_.areas.begin());
    }
    describe();
    cues_.push_back({"open", {}});
}

void WorldMap::lay(const pokelib::Player& player) {
    const auto& data = context_.data();
    const auto destinations = context_.world().flyDestinations(player);
    const auto& location = player.location();
    here_ = location.inBuilding() && !location.returnMapId.empty() ? location.returnMapId : location.mapId;
    const auto spot = location.inBuilding() && !location.returnMapId.empty() ? location.returnPosition
                                                                             : location.position;

    const auto areaOf = [&](const pokelib::MapData& map, float x, float y) {
        MapAreaView area;
        area.mapId = map.id;
        area.name = context_.localization().text(map.nameKey);
        area.x = x;
        area.y = y;
        area.visited = map.id == here_ || player.hasVisited(map.id);
        area.destination = std::ranges::find(destinations, map.id) != destinations.end();
        return area;
    };

    const auto& start = data.map(data.worldConfig().startMap);
    std::deque<Placed> queue{{&start, {0, 0}}};
    std::set<std::string> placed{start.id};
    std::vector<std::pair<const pokelib::MapData*, pokelib::Position>> caves;
    while (!queue.empty()) {
        const Placed current = queue.front();
        queue.pop_front();
        const pokelib::MapData& map = *current.map;
        MapAreaView area = areaOf(map, static_cast<float>(current.origin.x), static_cast<float>(current.origin.y));
        area.width = map.width;
        area.height = map.height;
        area.tiles = map.tiles;
        for (const auto& building : map.buildings)
            area.buildings.push_back({building.origin.x, building.origin.y, building.width, building.height,
                                      data.building(building.buildingId).kind});
        view_.areas.push_back(std::move(area));
        std::set<std::string> routed;
        for (const auto& exit : map.exits) {
            const auto& other = data.map(exit.toMap);
            const bool across = exit.at.x == 0 || exit.at.x == map.width - 1;
            if (routed.insert(exit.toMap).second) view_.roads.push_back({static_cast<float>(current.origin.x) + static_cast<float>(map.width) / 2.0F,
                                   static_cast<float>(current.origin.y) + static_cast<float>(map.height) / 2.0F,
                                   static_cast<float>(current.origin.x + exit.at.x),
                                   static_cast<float>(current.origin.y + exit.at.y), across});
            if (placed.contains(other.id)) continue;
            if (const auto offset = offsetOf(map, other, exit)) {
                placed.insert(other.id);
                queue.push_back({&other, {current.origin.x + offset->x, current.origin.y + offset->y}});
            } else {
                caves.push_back({&other, {current.origin.x + exit.at.x, current.origin.y + exit.at.y}});
            }
        }
    }
    for (const auto& [map, at] : caves)
        if (placed.insert(map->id).second)
            view_.areas.push_back(areaOf(*map, static_cast<float>(at.x), static_cast<float>(at.y)));

    const auto current = std::ranges::find(view_.areas, here_, &MapAreaView::mapId);
    if (current == view_.areas.end()) return;
    view_.playerX = current->x + (current->width > 0 ? static_cast<float>(spot.x) : 0.0F);
    view_.playerY = current->y + (current->height > 0 ? static_cast<float>(spot.y) : 0.0F);
}

std::optional<std::string> WorldMap::update(Command command) {
    if (command == Command::Back || command == Command::Menu || command == Command::Map) {
        open_ = false;
        cues_.push_back({"back", {}});
    } else if (command == Command::Left) {
        move(-1, 0);
    } else if (command == Command::Right) {
        move(1, 0);
    } else if (command == Command::Up) {
        move(0, -1);
    } else if (command == Command::Down) {
        move(0, 1);
    } else if (command == Command::Confirm && view_.flying && !view_.areas.empty()) {
        const auto& area = view_.areas[static_cast<std::size_t>(view_.cursor)];
        if (!area.destination) return std::nullopt;
        open_ = false;
        cues_.push_back({"select", {}});
        return area.mapId;
    }
    return std::nullopt;
}

void WorldMap::move(int stepX, int stepY) {
    if (view_.areas.empty()) return;
    const auto& from = view_.areas[static_cast<std::size_t>(view_.cursor)];
    int best = -1;
    float score = 0.0F;
    for (int i = 0; i < static_cast<int>(view_.areas.size()); ++i) {
        const auto& area = view_.areas[static_cast<std::size_t>(i)];
        if (i == view_.cursor || (view_.flying && !area.destination)) continue;
        const float dx = middleX(area) - middleX(from);
        const float dy = middleY(area) - middleY(from);
        const float along = dx * static_cast<float>(stepX) + dy * static_cast<float>(stepY);
        if (along <= 0.0F) continue;
        const float across = std::abs(dx * static_cast<float>(stepY)) + std::abs(dy * static_cast<float>(stepX));
        const float value = along + across * 2.0F;
        if (best < 0 || value < score) {
            best = i;
            score = value;
        }
    }
    if (best < 0) return;
    view_.cursor = best;
    cues_.push_back({"cursor", {}});
    describe();
}

void WorldMap::describe() {
    if (view_.areas.empty()) return;
    const auto& area = view_.areas[static_cast<std::size_t>(view_.cursor)];
    const auto& texts = context_.localization();
    std::string key;
    if (area.mapId == here_) key = "ui.map_here";
    else if (!area.visited) key = "ui.map_unvisited";
    else if (area.destination) key = "ui.map_landing";
    else key = "ui.map_visited";
    view_.note = area.name + "  -  " + texts.text(key);
}

}
