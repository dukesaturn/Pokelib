#pragma once

#include <string>
#include <vector>

#include "engine/Assets.hpp"
#include "logic/world/WorldView.hpp"

namespace game::engine {

std::vector<std::string> furnitureFor(const std::string& kind);
void drawInterior(const logic::WorldView& view, const Assets& assets, float time, float night);

}
