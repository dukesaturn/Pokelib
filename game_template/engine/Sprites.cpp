#include "engine/Sprites.hpp"

#include <stdexcept>

namespace game::engine {
namespace {

constexpr char kCutout[] = R"(#version 330
in vec2 fragTexCoord;
in vec4 fragColor;
uniform sampler2D texture0;
out vec4 finalColor;
void main() {
    vec4 texel = texture(texture0, fragTexCoord) * fragColor;
    if (texel.a < 0.5) discard;
    finalColor = texel;
})";

constexpr float kCreatureUnitsPerPixel = 0.042F;

Texture2D loadKeyed(const std::filesystem::path& file) {
    Image image = LoadImage(file.string().c_str());
    if (!IsImageValid(image)) throw std::runtime_error("cannot load sprite " + file.string());
    ImageFormat(&image, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
    const Color corner = GetImageColor(image, 0, 0);
    if (corner.a == 255) ImageColorReplace(&image, corner, BLANK);
    const Texture2D texture = LoadTextureFromImage(image);
    UnloadImage(image);
    SetTextureFilter(texture, TEXTURE_FILTER_POINT);
    return texture;
}

}

Sprites::Sprites(const std::filesystem::path& root) {
    const auto creatures = root / "pokemon";
    if (std::filesystem::is_directory(creatures))
        for (const auto& entry : std::filesystem::directory_iterator(creatures))
            for (const std::string side : {"front", "back"}) {
                const auto file = entry.path() / (side + ".png");
                if (!std::filesystem::exists(file)) continue;
                Sheet sheet;
                sheet.texture = loadKeyed(file);
                sheet.width = static_cast<float>(sheet.texture.width);
                sheet.height = static_cast<float>(sheet.texture.height);
                sheet.size = sheet.height * kCreatureUnitsPerPixel;
                creatures_.emplace(entry.path().filename().string() + "/" + side, sheet);
            }
    cutout_ = LoadShaderFromMemory(nullptr, kCutout);
}

Sprites::~Sprites() {
    for (const auto& [id, sheet] : creatures_) UnloadTexture(sheet.texture);
    UnloadShader(cutout_);
}

bool Sprites::addCreature(const std::string& speciesId, bool back, Vector3 feet, float squash, Color tint) {
    auto found = creatures_.find(speciesId + (back ? "/back" : "/front"));
    if (found == creatures_.end()) return false;
    const Sheet& sheet = found->second;
    queue_.push_back({sheet.texture, feet, {0.0F, 0.0F, sheet.width, sheet.height},
                      {sheet.size * sheet.width / sheet.height, sheet.size * squash}, tint});
    return true;
}

void Sprites::flush(const Camera3D& camera) {
    BeginShaderMode(cutout_);
    for (const Queued& sprite : queue_)
        DrawBillboardPro(camera, sprite.texture, sprite.source, sprite.feet, {0.0F, 1.0F, 0.0F}, sprite.size,
                         {sprite.size.x / 2.0F, 0.0F}, 0.0F, sprite.tint);
    EndShaderMode();
    queue_.clear();
}

}
