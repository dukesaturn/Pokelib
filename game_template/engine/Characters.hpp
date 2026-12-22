#pragma once

#include <filesystem>
#include <map>
#include <optional>
#include <string>

#include <raylib.h>

#include "engine/Assets.hpp"

namespace game::engine {

class Characters {
public:
    Characters(const std::filesystem::path& root, const Assets& assets);

    void draw(const std::string& id, Vector3 feet, float yaw, float stride, const Assets& assets) const;

private:
    struct Look {
        std::string hair;
        Color skin = WHITE;
        Color hairColor = WHITE;
        Color shirt = WHITE;
        Color sleeves = WHITE;
        Color pants = WHITE;
        Color shoes = WHITE;
        std::optional<Color> cap;
        std::optional<Color> capFront;
        std::optional<Color> emblem;
        std::optional<Color> vest;
        std::optional<Color> coat;
        std::optional<Color> collar;
        std::optional<Color> bag;
    };

    void body(const Look& look, float stride) const;
    void load(const std::filesystem::path& file);
    void part(const std::string& name, Color color) const;

    std::map<std::string, Look> looks_;
    std::map<std::string, MeshModel> parts_;
};

}
