#pragma once

#include <optional>

#include "pokelib/model/WorldData.hpp"

namespace game::logic {

std::optional<pokelib::Position> offsetOf(const pokelib::MapData& map, const pokelib::MapData& other,
                                          const pokelib::MapExit& exit);

}
