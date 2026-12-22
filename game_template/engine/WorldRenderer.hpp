#pragma once

#include <string>

#include <raylib.h>

#include "engine/Assets.hpp"
#include "engine/Characters.hpp"
#include "engine/Facades.hpp"
#include "logic/core/Settings.hpp"
#include "logic/world/WorldView.hpp"

namespace game::engine {

class WorldRenderer {
public:
    Camera3D draw(const logic::WorldView& view, const logic::WorldCamera& settings, const Assets& assets, const Facades& facades,
              const Characters& characters, float seconds, float time,
              float stepSeconds, float night);

private:
    void flight(const logic::WorldView& view, const Assets& assets, const Characters& characters,
                float time) const;
    void people(const logic::WorldView& view, const Assets& assets, const Characters& characters, float time) const;

    std::string mapId_;
    Vector3 focus_{};
    float resting_ = 1.0F;
    float heading_ = 0.0F;
};

}
