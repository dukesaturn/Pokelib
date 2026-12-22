#include "engine/Facades.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <utility>
#include <fstream>
#include <stdexcept>

#include <nlohmann/json.hpp>
#include <raymath.h>
#include <rlgl.h>

namespace game::engine {
namespace {

struct Corner {
    Vector3 at;
    float u;
    float v;
};

Color parse(const std::string& hex) {
    if (hex.size() != 7 || hex.front() != '#') throw std::runtime_error("invalid color " + hex);
    const auto channel = [&](std::size_t at) {
        return static_cast<unsigned char>(std::stoi(hex.substr(at, 2), nullptr, 16));
    };
    return {channel(1), channel(3), channel(5), 255};
}

void face(const Texture2D& texture, const std::array<Corner, 4>& corners, Color color, float light = 1.0F) {
    Color lit = ColorBrightness(color, light >= 0.9F ? light - 1.0F : -0.12F);
    if (light < 0.9F) lit = ColorTint(lit, Color{206, 204, 255, 255});
    rlSetTexture(texture.id);
    rlBegin(RL_QUADS);
    rlColor4ub(lit.r, lit.g, lit.b, lit.a);
    for (const Corner& corner : corners) {
        rlTexCoord2f(corner.u, corner.v);
        rlVertex3f(corner.at.x, corner.at.y, corner.at.z);
    }
    rlEnd();
    rlSetTexture(0);
}

void upright(const Texture2D& texture, float x, float y, float z, float width, float height) {
    face(texture,
         {{{{x - width / 2, y, z}, 0, 1}, {{x + width / 2, y, z}, 1, 1},
           {{x + width / 2, y + height, z}, 1, 0}, {{x - width / 2, y + height, z}, 0, 0}}},
         WHITE);
}

struct Skin {
    const Texture2D* texture = nullptr;
    float tile = 1.0F;
};

void quad(Vector3 a, Vector3 b, Vector3 c, Vector3 d, Color color, float light, Skin skin = {}) {
    if (skin.texture) {
        const Vector3 along = Vector3Normalize(Vector3Subtract(b, a));
        const Vector3 side = Vector3Subtract(d, a);
        const Vector3 up = Vector3Normalize(Vector3Subtract(side, Vector3Scale(along, Vector3DotProduct(side, along))));
        const auto corner = [&](Vector3 at) {
            const Vector3 offset = Vector3Subtract(at, a);
            return Corner{at, Vector3DotProduct(offset, along) / skin.tile,
                          -Vector3DotProduct(offset, up) / skin.tile};
        };
        face(*skin.texture, {{corner(a), corner(b), corner(c), corner(d)}}, color, light);
        return;
    }
    Texture2D plain{};
    plain.id = rlGetTextureIdDefault();
    face(plain, {{{a, 0, 0}, {b, 1, 0}, {c, 1, 1}, {d, 0, 1}}}, color, light);
}

void block(Vector3 low, Vector3 high, Color color, Skin skin = {}) {
    quad({low.x, low.y, high.z}, {high.x, low.y, high.z}, {high.x, high.y, high.z}, {low.x, high.y, high.z}, color, 1.0F, skin);
    quad({low.x, low.y, low.z}, {high.x, low.y, low.z}, {high.x, high.y, low.z}, {low.x, high.y, low.z}, color, 0.68F, skin);
    quad({low.x, low.y, low.z}, {low.x, low.y, high.z}, {low.x, high.y, high.z}, {low.x, high.y, low.z}, color, 0.74F, skin);
    quad({high.x, low.y, low.z}, {high.x, low.y, high.z}, {high.x, high.y, high.z}, {high.x, high.y, low.z}, color, 0.84F, skin);
    quad({low.x, high.y, low.z}, {high.x, high.y, low.z}, {high.x, high.y, high.z}, {low.x, high.y, high.z}, color, 1.12F, skin);
}

constexpr Color kPane{255, 255, 255, 128};

void factors(int sourceColor, int targetColor, int sourceAlpha, int targetAlpha) {
    rlDrawRenderBatchActive();
    rlSetBlendFactorsSeparate(sourceColor, targetColor, sourceAlpha, targetAlpha, RL_FUNC_ADD, RL_FUNC_ADD);
    BeginBlendMode(BLEND_CUSTOM_SEPARATE);
}

void solid() { factors(RL_SRC_ALPHA, RL_ONE_MINUS_SRC_ALPHA, RL_ZERO, RL_ZERO); }

void glowing() { factors(RL_ONE, RL_ZERO, RL_ONE, RL_ZERO); }

constexpr Color kInk{26, 18, 32, 255};
constexpr float kLine = 0.01F;

void rim(Vector3 low, Vector3 high) {
    block({low.x - kLine, low.y - kLine, low.z}, {high.x + kLine, high.y + kLine, high.z - 0.012F}, kInk);
}

void window(float x, float z, Color frame, Color sill, Skin wood, Skin glass) {
    rim({x - 0.42F, 0.6F, z - 0.02F}, {x + 0.42F, 1.42F, z + 0.07F});
    rim({x - 0.5F, 0.52F, z}, {x + 0.5F, 0.61F, z + 0.17F});
    block({x - 0.42F, 0.6F, z - 0.02F}, {x + 0.42F, 1.42F, z + 0.07F}, frame, wood);
    glowing();
    quad({x - 0.34F, 0.68F, z + 0.087F}, {x + 0.34F, 0.68F, z + 0.087F}, {x + 0.34F, 1.34F, z + 0.087F},
         {x - 0.34F, 1.34F, z + 0.087F}, kPane, 1.0F, glass);
    solid();
    block({x - 0.018F, 0.68F, z}, {x + 0.018F, 1.34F, z + 0.11F}, frame, wood);
    block({x - 0.34F, 1.0F, z}, {x + 0.34F, 1.035F, z + 0.11F}, frame, wood);
    block({x - 0.48F, 1.43F, z}, {x + 0.48F, 1.5F, z + 0.13F}, sill);
    block({x - 0.5F, 0.52F, z}, {x + 0.5F, 0.61F, z + 0.17F}, sill);
    block({x - 0.4F, 0.37F, z}, {x + 0.4F, 0.52F, z + 0.15F}, frame, wood);
    constexpr std::array<Color, 3> kPetals{{{240, 90, 110, 255}, {255, 214, 90, 255}, {250, 244, 250, 255}}};
    for (int i = 0; i < 7; ++i) {
        const float at = x - 0.36F + static_cast<float>(i) * 0.11F;
        const float high = 0.56F + (i % 2 == 0 ? 0.02F : 0.0F);
        block({at, 0.5F, z + 0.16F}, {at + 0.07F, high, z + 0.2F}, {74, 148, 82, 255});
        block({at + 0.012F, high, z + 0.172F}, {at + 0.058F, high + 0.045F, z + 0.212F},
              kPetals[static_cast<std::size_t>(i % 3)]);
    }
}

void door(float x, float z, Color frame, Color trim, Skin wood, Skin glass, Skin stone) {
    rim({x - 0.52F, 0.0F, z - 0.02F}, {x + 0.52F, 1.42F, z + 0.09F});
    rim({x - 0.4F, 0.0F, z}, {x + 0.4F, 1.3F, z + 0.11F});
    block({x - 0.52F, 0.0F, z - 0.02F}, {x + 0.52F, 1.42F, z + 0.09F}, trim, stone);
    block({x - 0.4F, 0.0F, z}, {x + 0.4F, 1.3F, z + 0.11F}, frame, wood);
    rim({x - 0.29F, 0.14F, z}, {x + 0.29F, 0.59F, z + 0.135F});
    block({x - 0.29F, 0.14F, z}, {x + 0.29F, 0.59F, z + 0.135F}, ColorBrightness(frame, 0.12F), wood);
    rim({x - 0.27F, 0.76F, z}, {x + 0.27F, 1.17F, z + 0.135F});
    glowing();
    quad({x - 0.27F, 0.76F, z + 0.137F}, {x + 0.27F, 0.76F, z + 0.137F}, {x + 0.27F, 1.17F, z + 0.137F},
         {x - 0.27F, 1.17F, z + 0.137F}, kPane, 1.0F, glass);
    solid();
    block({x - 0.014F, 0.76F, z}, {x + 0.014F, 1.17F, z + 0.15F}, frame, wood);
    for (const float low : {0.24F, 1.02F})
        block({x - 0.4F, low, z}, {x - 0.32F, low + 0.06F, z + 0.13F}, {86, 80, 92, 255});
    block({x + 0.22F, 0.62F, z}, {x + 0.31F, 0.71F, z + 0.19F}, {240, 196, 72, 255});
    block({x - 0.62F, 0.0F, z}, {x + 0.62F, 0.07F, z + 0.42F}, {196, 182, 176, 255}, stone);
}

void lantern(float x, float z) {
    constexpr Color kIron{52, 46, 62, 255};
    block({x - 0.02F, 1.22F, z}, {x + 0.02F, 1.26F, z + 0.16F}, kIron);
    block({x - 0.08F, 1.2F, z + 0.1F}, {x + 0.08F, 1.23F, z + 0.24F}, kIron);
    glowing();
    block({x - 0.06F, 1.02F, z + 0.12F}, {x + 0.06F, 1.2F, z + 0.22F}, {255, 222, 130, 128});
    solid();
    block({x - 0.07F, 0.99F, z + 0.11F}, {x + 0.07F, 1.02F, z + 0.23F}, kIron);
}

void slope(float left, float right, float eaveY, float eaveZ, float ridgeY, float ridgeZ, Color color, float light,
           Skin tiles) {
    constexpr float kLip = 0.07F;
    const auto at = [&](float x, float amount, float lift) {
        return Vector3{x, eaveY + (ridgeY - eaveY) * amount + lift, eaveZ + (ridgeZ - eaveZ) * amount};
    };
    quad(at(left, 0.0F, kLip), at(right, 0.0F, kLip), at(right, 1.0F, 0.0F), at(left, 1.0F, 0.0F), color, light, tiles);
    quad(at(left, 0.0F, 0.0F), at(right, 0.0F, 0.0F), at(right, 0.0F, kLip), at(left, 0.0F, kLip), color, light * 0.72F);
    const Color beam = ColorBrightness(color, -0.3F);
    for (const float x : {left, right})
        quad(at(x, 0.0F, -0.1F), at(x, 0.0F, kLip), at(x, 1.0F, kLip), at(x, 1.0F, -0.1F), beam, 1.0F);
    quad(at(left, 0.0F, -0.1F), at(right, 0.0F, -0.1F), at(right, 0.0F, 0.0F), at(left, 0.0F, 0.0F), beam, 1.0F);
}

void hipRoof(Vector3 low, Vector3 high, float inset, Color color, Skin tiles) {
    const Vector3 a{low.x, low.y, high.z};
    const Vector3 b{high.x, low.y, high.z};
    const Vector3 c{high.x, low.y, low.z};
    const Vector3 d{low.x, low.y, low.z};
    const Vector3 e{low.x + inset, high.y, high.z - inset};
    const Vector3 f{high.x - inset, high.y, high.z - inset};
    const Vector3 g{high.x - inset, high.y, low.z + inset};
    const Vector3 h{low.x + inset, high.y, low.z + inset};
    quad(a, b, f, e, color, 1.02F, tiles);
    quad(b, c, g, f, color, 0.84F, tiles);
    quad(c, d, h, g, color, 0.7F, tiles);
    quad(d, a, e, h, color, 0.76F, tiles);
    quad(e, f, g, h, color, 1.12F, tiles);
    constexpr float kEdge = 0.04F;
    for (const auto& [from, to] : {std::pair{a, e}, std::pair{b, f}}) {
        quad(from, {from.x + kEdge, from.y + kEdge, from.z}, {to.x + kEdge, to.y + kEdge, to.z}, to, kInk, 1.0F);
    }
    block({e.x, high.y, e.z - 0.05F}, {f.x, high.y + 0.06F, e.z + 0.02F}, ColorBrightness(color, 0.3F));
}

void vault(float centre, float half, float base, float rise, float back, float front, Color shell, Color cap) {
    constexpr int kSteps = 14;
    const auto at = [&](int step, float z, float grow) {
        const float angle = PI * (1.0F - static_cast<float>(step) / kSteps);
        return Vector3{centre + std::cos(angle) * (half + grow), base + std::sin(angle) * (rise + grow), z};
    };
    for (int step = 0; step < kSteps; ++step) {
        const float light = 0.82F + 0.34F * std::sin(PI * (static_cast<float>(step) + 0.5F) / kSteps);
        quad(at(step, front, 0.0F), at(step + 1, front, 0.0F), at(step + 1, back, 0.0F), at(step, back, 0.0F), shell, light);
        const Vector3 foot{centre, base, front - 0.01F};
        quad(foot, at(step, front - 0.01F, 0.0F), at(step + 1, front - 0.01F, 0.0F), foot, cap, 1.0F);
        quad(at(step, front + 0.02F, -0.12F), at(step + 1, front + 0.02F, -0.12F), at(step + 1, front + 0.02F, 0.02F),
             at(step, front + 0.02F, 0.02F), shell, 1.1F);
        quad(at(step, front + 0.03F, 0.02F), at(step + 1, front + 0.03F, 0.02F), at(step + 1, front + 0.03F, 0.07F),
             at(step, front + 0.03F, 0.07F), kInk, 1.0F);
    }
}

void pane(Vector3 low, float width, float height, Color frame, Skin glass) {
    const float right = low.x + width;
    const float top = low.y + height;
    rim({low.x - 0.07F, low.y - 0.07F, low.z - 0.02F}, {right + 0.07F, top + 0.07F, low.z + 0.05F});
    block({low.x - 0.07F, low.y - 0.07F, low.z - 0.02F}, {right + 0.07F, top + 0.07F, low.z + 0.05F}, frame);
    glowing();
    quad({low.x, low.y, low.z + 0.055F}, {right, low.y, low.z + 0.055F}, {right, top, low.z + 0.055F},
         {low.x, top, low.z + 0.055F}, kPane, 1.0F, glass);
    solid();
    const int bars = static_cast<int>(width / 0.6F);
    for (int i = 1; i <= bars; ++i) {
        const float x = low.x + width * static_cast<float>(i) / static_cast<float>(bars + 1);
        block({x - 0.018F, low.y, low.z}, {x + 0.018F, top, low.z + 0.075F}, frame);
    }
}

}

Facades::Facades(const std::filesystem::path& root) {
    std::ifstream stream(root / "bindings" / "facades.json");
    if (!stream) throw std::runtime_error("cannot open facades.json");
    const auto document = nlohmann::json::parse(stream);
    const auto& bindings = document.at("bindings");
    if (!bindings.contains("default")) throw std::runtime_error("facades.json needs a \"default\" binding");
    stone_ = texture(root / "facades" / "wall_stone.png");
    wood_ = texture(root / "facades" / "wood.png");
    glass_ = texture(root / "facades" / "glass.png");
    for (const auto& [id, entry] : bindings.items()) {
        Style style;
        style.wall = parse(entry.at("wall").get<std::string>());
        style.roof = parse(entry.at("roof").get<std::string>());
        style.storey = entry.at("storey").get<float>();
        style.rise = entry.at("rise").get<float>();
        style.design = entry.value("design", std::string("house"));
        if (style.design != "house") style.emblem = texture(root / entry.at("emblem").get<std::string>(), false);
        style.wallSkin = texture(root / entry.at("wallTexture").get<std::string>());
        style.roofSkin = texture(root / entry.at("roofTexture").get<std::string>());
        styles_.emplace(id, style);
    }
}

Facades::~Facades() {
    for (const auto& [file, loaded] : textures_) UnloadTexture(loaded);
}

Texture2D Facades::texture(const std::filesystem::path& file, bool repeats) {
    const std::string key = file.string();
    if (const auto found = textures_.find(key); found != textures_.end()) return found->second;
    if (!std::filesystem::exists(file)) throw std::runtime_error("missing texture " + key);
    Texture2D loaded = LoadTexture(key.c_str());
    GenTextureMipmaps(&loaded);
    SetTextureFilter(loaded, TEXTURE_FILTER_TRILINEAR);
    SetTextureFilter(loaded, TEXTURE_FILTER_ANISOTROPIC_8X);
    SetTextureWrap(loaded, repeats ? TEXTURE_WRAP_REPEAT : TEXTURE_WRAP_CLAMP);
    textures_.emplace(key, loaded);
    return loaded;
}

const Facades::Style& Facades::styleOf(const logic::BuildingView& building) const {
    for (const std::string& id : {building.id, building.kind})
        if (const auto found = styles_.find(id); found != styles_.end()) return found->second;
    return styles_.at("default");
}

void Facades::house(const logic::BuildingView& building, const Style& style) const {
    const auto width = static_cast<float>(building.width);
    const float left = static_cast<float>(building.x) - 0.5F;
    const float right = left + width;
    const float back = static_cast<float>(building.y) - 0.5F;
    const float front = back + static_cast<float>(building.height) - 0.2F;
    const float middle = (back + front) / 2;
    const float top = style.storey;
    const float ridge = top + style.rise;
    constexpr float kEave = 0.3F;
    const Color stone = ColorBrightness(style.wall, -0.32F);
    const Color trim = ColorBrightness(style.wall, 0.35F);
    const Color wood{156, 98, 82, 255};
    const Skin wallSkin{&style.wallSkin, 2.0F};
    const Skin roofSkin{&style.roofSkin, 1.6F};
    const Skin stoneSkin{&stone_, 1.4F};
    const Skin woodSkin{&wood_, 1.0F};
    const Skin glassSkin{&glass_, 0.9F};

    block({left, 0.0F, back}, {right, top, front}, style.wall, wallSkin);
    block({left - 0.06F, 0.0F, back - 0.06F}, {right + 0.06F, 0.26F, front + 0.06F}, stone, stoneSkin);
    block({left - 0.05F, top - 0.14F, back - 0.05F}, {right + 0.05F, top, front + 0.05F}, trim);
    for (const float x : {left, right})
        for (const float z : {back, front})
            block({x - 0.09F, 0.0F, z - 0.09F}, {x + 0.09F, top, z + 0.09F}, trim);
    const float face = front + 0.095F;
    for (const float x : {left, right})
        for (const float edge : {x - 0.09F - kLine, x + 0.09F})
            block({edge, 0.0F, front}, {edge + kLine, top - 0.14F, face}, kInk);
    block({left - 0.05F, top - 0.14F - kLine, front}, {right + 0.05F, top - 0.14F, front + 0.06F}, kInk);
    block({left - 0.06F, 0.26F, front}, {right + 0.06F, 0.26F + kLine, front + 0.065F}, kInk);

    for (const float x : {left, right})
        quad({x, top, front}, {x, top, back}, {x, ridge, middle}, {x, ridge, middle}, style.wall, 0.78F, wallSkin);
    slope(left - kEave, right + kEave, top - 0.06F, front + kEave, ridge, middle, style.roof, 1.02F, roofSkin);
    slope(left - kEave, right + kEave, top - 0.06F, back - kEave, ridge, middle, style.roof, 0.74F, roofSkin);
    block({left - kEave - 0.05F, ridge - 0.03F, middle - 0.09F}, {right + kEave + 0.05F, ridge + 0.11F, middle + 0.09F},
          ColorBrightness(style.roof, -0.25F));
    const float chimney = right - 0.75F;
    block({chimney, top, middle - 0.75F}, {chimney + 0.38F, ridge + 0.35F, middle - 0.37F}, stone, stoneSkin);
    block({chimney - 0.05F, ridge + 0.35F, middle - 0.8F}, {chimney + 0.43F, ridge + 0.46F, middle - 0.32F}, trim);

    for (int column = 0; column < building.width; ++column) {
        const int x = building.x + column;
        if (x == building.doorX || (column + building.x - building.doorX) % 2 != 0) continue;
        window(static_cast<float>(x), front, wood, trim, woodSkin, glassSkin);
    }
    const auto entrance = static_cast<float>(building.doorX);
    door(entrance, front, wood, trim, woodSkin, glassSkin, stoneSkin);
    for (const float x : {entrance - 0.72F, entrance + 0.72F})
        if (x > left + 0.15F && x < right - 0.15F) lantern(x, front);

    block({entrance - 0.72F, 1.45F, front}, {entrance + 0.72F, 1.55F, front + 0.45F}, style.roof, roofSkin);
    rim({entrance - 0.72F, 1.45F, front}, {entrance + 0.72F, 1.55F, front + 0.45F});
}

void Facades::pavilion(const logic::BuildingView& building, const Style& style) const {
    const bool mart = style.design == "mart";
    const float left = static_cast<float>(building.x) - 0.5F;
    const float right = left + static_cast<float>(building.width);
    const float back = static_cast<float>(building.y) - 0.5F;
    const float front = back + static_cast<float>(building.height) - 0.2F;
    const float door = static_cast<float>(building.doorX);
    const float top = style.storey;
    const float ridge = top + style.rise;
    const Color stone = ColorBrightness(style.wall, -0.36F);
    const Color white{244, 244, 248, 255};
    const Color metal{150, 158, 178, 255};
    const Color accent = ColorBrightness(style.roof, 0.12F);
    const Skin wallSkin{&style.wallSkin, 2.0F};
    const Skin roofSkin{&style.roofSkin, 1.6F};
    const Skin stoneSkin{&stone_, 1.4F};
    const Skin glassSkin{&glass_, 1.3F};

    block({left, 0.0F, back}, {right, top, front}, style.wall, wallSkin);
    block({left - 0.06F, 0.0F, back - 0.06F}, {right + 0.06F, 0.24F, front + 0.06F}, stone, stoneSkin);
    for (const float x : {left, right}) {
        block({x - 0.16F, 0.0F, front - 0.16F}, {x + 0.16F, top, front + 0.12F}, metal);
        rim({x - 0.16F, 0.0F, front - 0.16F}, {x + 0.16F, top, front + 0.12F});
    }

    const float porch = 1.45F;
    for (const auto& [from, to] : {std::pair{left + 0.45F, door - porch - 0.3F}, std::pair{door + porch + 0.3F, right - 0.45F}})
        if (to - from > 0.6F) pane({from, 0.55F, front}, to - from, 0.95F, metal, glassSkin);

    hipRoof({left - 0.45F, top, back - 0.45F}, {right + 0.45F, ridge, front + 0.45F}, 1.25F, style.roof, roofSkin);
    block({left - 0.47F, top - 0.22F, back - 0.47F}, {right + 0.47F, top + 0.04F, front + 0.47F}, white);
    block({left - 0.48F, top - 0.14F, back - 0.48F}, {right + 0.48F, top - 0.07F, front + 0.48F}, accent);
    rim({left - 0.47F, top - 0.22F, back - 0.47F}, {right + 0.47F, top + 0.04F, front + 0.47F});

    const float face = front + 0.62F;
    block({door - porch, 0.0F, front}, {door - porch + 0.3F, top - 0.2F, face}, metal);
    block({door + porch - 0.3F, 0.0F, front}, {door + porch, top - 0.2F, face}, metal);
    for (const float x : {door - porch, door + porch - 0.3F})
        rim({x, 0.0F, front}, {x + 0.3F, top - 0.2F, face});
    block({door - porch - 0.08F, top - 0.46F, front}, {door + porch + 0.08F, top - 0.2F, face + 0.08F}, accent);
    rim({door - porch - 0.08F, top - 0.46F, front}, {door + porch + 0.08F, top - 0.2F, face + 0.08F});
    pane({door - 1.0F, 0.09F, front + 0.1F}, 2.0F, top - 0.66F, metal, glassSkin);
    block({door - 0.03F, 0.09F, front + 0.1F}, {door + 0.03F, top - 0.57F, front + 0.19F}, kInk);
    for (const float x : {door - 0.16F, door + 0.11F})
        block({x, 0.62F, front + 0.16F}, {x + 0.05F, 0.94F, front + 0.21F}, white);
    block({door - porch, 0.0F, front}, {door + porch, 0.08F, face + 0.3F}, {196, 182, 176, 255}, stoneSkin);

    if (mart) {
        const float low = top + 0.02F;
        const float sign = front + 0.52F;
        block({door - 1.7F, low, front - 0.6F}, {door + 1.7F, low + 1.12F, sign - 0.02F}, style.roof, roofSkin);
        block({door - 1.8F, low + 1.12F, front - 0.7F}, {door + 1.8F, low + 1.26F, sign + 0.06F}, white);
        rim({door - 1.8F, low + 1.12F, front - 0.7F}, {door + 1.8F, low + 1.26F, sign + 0.06F});
        rim({door - 1.7F, low, front - 0.6F}, {door + 1.7F, low + 1.12F, sign - 0.02F});
        rlDrawRenderBatchActive();
        upright(style.emblem, door, low + 0.06F, sign, 3.0F, 1.0F);
        for (const auto& [from, to] : {std::pair{left + 0.3F, door - porch - 0.15F}, std::pair{door + porch + 0.15F, right - 0.3F}})
            for (float x = from, i = 0.0F; x < to - 0.05F; x += 0.4F, i += 1.0F) {
                const float end = std::min(x + 0.4F, to);
                const Color stripe = static_cast<int>(i) % 2 == 0 ? style.roof : white;
                quad({x, 1.6F, front + 0.42F}, {end, 1.6F, front + 0.42F}, {end, 1.78F, front}, {x, 1.78F, front}, stripe, 1.05F);
                quad({x, 1.5F, front + 0.42F}, {end, 1.5F, front + 0.42F}, {end, 1.6F, front + 0.42F}, {x, 1.6F, front + 0.42F}, stripe, 0.95F);
            }
    } else {
        vault(door, 1.75F, top + 0.02F, style.rise + 0.55F, back + 0.8F, front + 0.5F,
              ColorBrightness(style.roof, 0.22F), white);
        block({door - 1.75F, top + 0.02F, front + 0.49F}, {door + 1.75F, top + 0.2F, front + 0.54F}, accent);
        rlDrawRenderBatchActive();
        upright(style.emblem, door, top + 0.16F, front + 0.56F, 1.2F, 1.2F);
    }
}

void Facades::draw(const logic::BuildingView& building) const {
    const Style& style = styleOf(building);
    const float width = static_cast<float>(building.width);
    const float depth = static_cast<float>(building.height) - 0.2F;
    const float x = static_cast<float>(building.x) - 0.5F;
    const float z = static_cast<float>(building.y) - 0.5F;
    DrawCube({x + width / 2 + 0.35F, 0.012F, z + depth / 2 + 0.3F}, width, 0.008F, depth, Fade(BLACK, 0.25F));
    rlDrawRenderBatchActive();
    rlDisableBackfaceCulling();
    solid();
    if (style.design == "house") house(building, style);
    else pavilion(building, style);
    rlDrawRenderBatchActive();
    EndBlendMode();
    rlEnableBackfaceCulling();
}

}
