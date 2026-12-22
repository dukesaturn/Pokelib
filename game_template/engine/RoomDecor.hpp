#pragma once

#include <string>

#include <raylib.h>

#include "logic/world/WorldView.hpp"

namespace game::engine {

bool drawRoom(const logic::WorldView& view, float time);
void drawGymStage(const std::string& mapId, float time);

}
