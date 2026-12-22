#pragma once

#include <string>

#include <raylib.h>

#include "engine/Assets.hpp"
#include "logic/world/EvolutionView.hpp"

namespace game::engine {

class EvolutionScene {
public:
    EvolutionScene();
    EvolutionScene(const EvolutionScene&) = delete;
    EvolutionScene& operator=(const EvolutionScene&) = delete;
    ~EvolutionScene();

    void draw(const logic::EvolutionView& view, const Assets& assets, float time);

private:
    void pose(const std::string& species, const Assets& assets, float scale, float yaw, float time) const;

    RenderTexture2D figure_{};
    Shader silhouette_{};
    int whitenLocation_ = -1;
};

}
