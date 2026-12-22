#pragma once

#include <string>

#include <raylib.h>

#include "engine/Assets.hpp"
#include "engine/Facades.hpp"
#include "engine/Sprites.hpp"
#include "logic/battle/BattleView.hpp"
#include "logic/core/Settings.hpp"
#include "logic/world/WorldView.hpp"

namespace game::engine {

class ArenaRenderer {
public:
    void reset() noexcept { age_ = 0.0F; }
    Camera3D draw(const logic::BattleView& view, const logic::ArenaCamera& settings, const logic::WorldView& place,
              const Assets& assets, const Facades& facades, Sprites& sprites, float seconds, float time);

private:
    Camera3D direct(const logic::BattleView& view, const logic::ArenaCamera& settings, float seconds, float time);
    void stadium(const Assets& assets, float time) const;
    void room(const logic::WorldView& place, const Assets& assets) const;
    void field(const logic::WorldView& place, const Assets& assets, const Facades& facades, float time) const;
    void fighters(const logic::BattleView& view, const Assets& assets, Sprites& sprites, float time, bool sea) const;

    float age_ = 0.0F;
    std::string lastType_;
    Vector3 eye_{};
    Vector3 focus_{};
};

}
