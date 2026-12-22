#pragma once

#include <optional>

#include <raylib.h>

#include "engine/Assets.hpp"
#include "engine/Facades.hpp"
#include "logic/world/WorldView.hpp"

namespace game::engine {

struct Clearing {
    float left = 0.0F;
    float back = 0.0F;
    float right = 0.0F;
    float front = 0.0F;
};

void drawOutdoors(const logic::WorldView& view, const Assets& assets, const Facades& facades, Vector3 focus,
                  float time, const std::optional<Clearing>& clearing = std::nullopt);

}
