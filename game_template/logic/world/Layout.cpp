#include "logic/world/Layout.hpp"

#include <algorithm>

namespace game::logic {

std::optional<pokelib::Position> offsetOf(const pokelib::MapData& map, const pokelib::MapData& other,
                                          const pokelib::MapExit& exit) {
    const int towardX = exit.at.x == 0 ? -1 : exit.at.x == map.width - 1 ? 1 : 0;
    const int towardY = towardX != 0 ? 0 : exit.at.y == 0 ? -1 : exit.at.y == map.height - 1 ? 1 : 0;
    if (towardX == 0 && towardY == 0) return std::nullopt;
    const auto back = std::ranges::find(other.exits, map.id, &pokelib::MapExit::toMap);
    if (back == other.exits.end()) return std::nullopt;
    return pokelib::Position{
        towardX > 0 ? map.width : towardX < 0 ? -other.width : exit.at.x - back->at.x,
        towardY > 0 ? map.height : towardY < 0 ? -other.height : exit.at.y - back->at.y};
}

}
