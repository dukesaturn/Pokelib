#pragma once

#include <filesystem>
#include <map>
#include <string>

#include <raylib.h>

#include "logic/world/WorldView.hpp"

namespace game::engine {

class Facades {
public:
    explicit Facades(const std::filesystem::path& root);
    Facades(const Facades&) = delete;
    Facades& operator=(const Facades&) = delete;
    ~Facades();

    void draw(const logic::BuildingView& building) const;

private:
    struct Style {
        Color wall = WHITE;
        Color roof = WHITE;
        std::string design;
        Texture2D emblem{};
        Texture2D wallSkin{};
        Texture2D roofSkin{};
        float storey = 2.0F;
        float rise = 1.0F;
    };

    const Style& styleOf(const logic::BuildingView& building) const;
    void house(const logic::BuildingView& building, const Style& style) const;
    void pavilion(const logic::BuildingView& building, const Style& style) const;

    Texture2D texture(const std::filesystem::path& file, bool repeats = true);

    std::map<std::string, Texture2D> textures_;
    std::map<std::string, Style> styles_;
    Texture2D stone_{};
    Texture2D wood_{};
    Texture2D glass_{};
};

}
