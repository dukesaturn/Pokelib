#pragma once

#include <string>

#include <raylib.h>

#include "engine/Theme.hpp"
#include "logic/map/MapView.hpp"

namespace game::engine {

class Cartography {
public:
    Cartography() = default;
    Cartography(const Cartography&) = delete;
    Cartography& operator=(const Cartography&) = delete;
    ~Cartography();

    void draw(const logic::MapView& view, const Typeface& bold, const Typeface& plain, float time);

private:
    void print(const logic::MapView& view, int width, int height);

    Texture2D sheet_{};
    std::string printed_;
    float scale_ = 1.0F;
    Vector2 origin_{};
};

}
