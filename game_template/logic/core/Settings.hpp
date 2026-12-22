#pragma once

#include <filesystem>
#include <string>

namespace game::logic {

struct WorldCamera {
    float height = 9.5F;
    float distance = 8.5F;
    float fov = 45.0F;
};

struct ArenaCamera {
    float x = 5.2F;
    float y = 4.6F;
    float z = 10.2F;
    float fov = 45.0F;
    float sway = 1.0F;
};

struct Settings {
    std::string language;
    std::string playerName;
    float messageSeconds = 1.1F;
    float stepSeconds = 0.16F;
    WorldCamera worldCamera;
    ArenaCamera arenaCamera;
    std::filesystem::path saveDirectory;
};

Settings loadSettings(const std::filesystem::path& file);

}
