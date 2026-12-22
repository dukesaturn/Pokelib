#pragma once

#include <filesystem>
#include <map>
#include <string>
#include <vector>

#include <raylib.h>

namespace game::engine {

class Sprites {
public:
    explicit Sprites(const std::filesystem::path& root);
    Sprites(const Sprites&) = delete;
    Sprites& operator=(const Sprites&) = delete;
    ~Sprites();

    bool addCreature(const std::string& speciesId, bool back, Vector3 feet, float squash = 1.0F,
                     Color tint = WHITE);
    void flush(const Camera3D& camera);

private:
    struct Sheet {
        Texture2D texture{};
        float width = 1.0F;
        float height = 1.0F;
        float size = 1.0F;
    };
    struct Queued {
        Texture2D texture{};
        Vector3 feet{};
        Rectangle source{};
        Vector2 size{};
        Color tint = WHITE;
    };

    std::map<std::string, Sheet> creatures_;
    std::vector<Queued> queue_;
    Shader cutout_{};
};

}
