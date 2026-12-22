#include "engine/RoomDecor.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <string_view>
#include <utility>

namespace game::engine {
namespace {

constexpr Color kWhite{244, 244, 240, 255};
constexpr Color kSteel{150, 160, 176, 255};
constexpr Color kDark{58, 56, 72, 255};
constexpr Color kWood{176, 122, 74, 255};
constexpr Color kLeaf{62, 156, 78, 255};
constexpr Color kGlass{112, 214, 232, 255};

Color shade(Color color, float amount) {
    const auto scale = [amount](unsigned char channel) {
        return static_cast<unsigned char>(std::clamp(static_cast<float>(channel) * amount, 0.0F, 255.0F));
    };
    return {scale(color.r), scale(color.g), scale(color.b), color.a};
}

void box(float x, float z, float width, float height, float depth, Color color, float base = 0.0F) {
    DrawCube({x, base + height / 2, z}, width, height, depth, shade(color, 0.74F));
    DrawCube({x, base + height, z}, width, 0.02F, depth, color);
}

void disc(float x, float z, float radius, float height, Color color, int sides = 32) {
    DrawCylinder({x, 0.0F, z}, radius, radius, height, sides, color);
}

void floorTiles(const logic::WorldView& view, Color even, Color odd) {
    for (int y = 1; y < view.height - 1; ++y)
        for (int x = 1; x < view.width - 1; ++x)
            box(static_cast<float>(x), static_cast<float>(y), 1.0F, 0.1F, 1.0F, (x + y) % 2 == 0 ? even : odd, -0.1F);
}

void plant(float x, float z) {
    box(x, z, 0.5F, 0.35F, 0.5F, kWood);
    DrawSphere({x, 0.65F, z}, 0.34F, shade(kLeaf, 0.85F));
    DrawSphere({x + 0.08F, 0.95F, z - 0.05F}, 0.24F, kLeaf);
}

void counter(float x, float z, float width, float depth, Color color) {
    box(x, z, width, 0.62F, depth, color);
    box(x, z, width + 0.08F, 0.1F, depth + 0.08F, kWhite, 0.62F);
}

void center(float time) {
    constexpr Color kRed{214, 62, 66, 255};
    disc(7.0F, 6.0F, 1.7F, 0.012F, kRed);
    disc(7.0F, 6.0F, 1.4F, 0.018F, kWhite);
    disc(7.0F, 6.0F, 0.85F, 0.024F, kRed, 4);

    for (const float x : {5.5F, 8.5F}) counter(x, 3.0F, 2.0F, 0.8F, kRed);
    for (const float x : {5.0F, 9.0F}) counter(x, 1.5F, 0.8F, 2.0F, kRed);
    box(7.0F, 1.0F, 2.2F, 0.9F, 0.7F, kWhite);
    box(7.0F, 0.72F, 1.6F, 0.7F, 0.1F, kDark, 1.0F);
    box(7.0F, 0.78F, 1.4F, 0.5F, 0.04F, kGlass, 1.1F);
    for (int i = 0; i < 6; ++i) {
        const float glow = 0.75F + 0.25F * std::sin(time * 3.0F + static_cast<float>(i));
        DrawSphere({6.3F + 0.28F * static_cast<float>(i), 1.0F, 1.1F}, 0.11F, shade(Color{255, 150, 150, 255}, glow));
    }

    box(11.5F, 1.0F, 1.6F, 0.75F, 0.7F, kSteel);
    box(11.5F, 0.85F, 0.9F, 0.65F, 0.2F, kDark, 0.75F);
    box(11.5F, 0.97F, 0.72F, 0.48F, 0.04F, kGlass, 0.84F);

    constexpr Color kSofa{66, 150, 118, 255};
    for (const float z : {5.0F, 7.0F}) {
        box(1.5F, z, 1.9F, 0.32F, 0.85F, kSofa);
        box(1.5F, z - 0.34F, 1.9F, 0.45F, 0.18F, shade(kSofa, 0.85F), 0.32F);
    }
    box(1.5F, 6.0F, 1.0F, 0.4F, 0.6F, kWood);

    box(11.5F, 5.5F, 1.7F, 1.25F, 0.8F, kWood);
    for (int i = 0; i < 4; ++i)
        box(10.9F + 0.4F * static_cast<float>(i), 5.95F, 0.28F, 0.4F, 0.12F,
            i % 2 == 0 ? Color{240, 196, 70, 255} : Color{92, 140, 230, 255}, 0.55F);

    for (const auto& [x, z] : {std::pair{1.0F, 1.0F}, {3.0F, 1.0F}, {12.0F, 8.0F}, {1.0F, 8.0F}}) plant(x, z);
}

void products(float x, float z, float width, float depth) {
    box(x, z, width, 0.95F, depth, kSteel);
    constexpr std::array<Color, 4> kGoods{
        {{232, 92, 92, 255}, {246, 196, 68, 255}, {104, 190, 110, 255}, {170, 120, 220, 255}}};
    const int rows = static_cast<int>(depth / 0.5F);
    for (int row = 0; row < rows; ++row)
        for (int column = 0; column < 3; ++column)
            box(x - 0.55F + 0.55F * static_cast<float>(column), z - depth / 2 + 0.3F + 0.5F * static_cast<float>(row),
                0.34F, 0.3F, 0.3F, kGoods[static_cast<std::size_t>(row + column) % kGoods.size()], 0.95F);
}

void mart() {
    constexpr Color kBlue{58, 112, 206, 255};
    counter(3.0F, 2.0F, 0.85F, 0.9F, kBlue);
    counter(3.0F, 4.0F, 0.85F, 0.9F, kBlue);
    counter(1.5F, 2.0F, 2.0F, 0.9F, kBlue);
    counter(1.5F, 4.0F, 2.0F, 0.9F, kBlue);
    box(3.0F, 1.95F, 0.4F, 0.28F, 0.4F, kDark, 0.72F);
    for (const float x : {6.5F, 10.5F}) products(x, 4.5F, 1.8F, 3.8F);
    for (int i = 0; i < 4; ++i) {
        const float x = 8.0F + 1.2F * static_cast<float>(i);
        box(x, 1.0F, 1.1F, 1.5F, 0.7F, kWhite);
        box(x, 1.36F, 0.85F, 1.05F, 0.04F, kGlass, 0.3F);
    }
    for (const auto& [x, z] : {std::pair{1.0F, 7.0F}, {1.0F, 8.0F}, {2.0F, 8.0F}}) box(x, z, 0.8F, 0.6F, 0.8F, kWood);
    disc(7.0F, 7.5F, 0.8F, 0.012F, kBlue, 4);
}

Color gymColor(std::string_view mapId) {
    constexpr std::array<std::pair<std::string_view, Color>, 7> kTypes{{{"fire", {224, 100, 52, 255}},
                                                                        {"water", {60, 138, 220, 255}},
                                                                        {"electric", {228, 188, 48, 255}},
                                                                        {"grass", {88, 170, 74, 255}},
                                                                        {"poison", {150, 84, 176, 255}},
                                                                        {"flying", {140, 170, 228, 255}},
                                                                        {"psychic", {222, 92, 150, 255}}}};
    for (const auto& [name, color] : kTypes)
        if (mapId.find(name) != std::string_view::npos) return color;
    return {168, 140, 104, 255};
}

void torch(float x, float z, Color color, float time) {
    box(x, z, 0.6F, 1.3F, 0.6F, kSteel);
    const float pulse = 0.24F + 0.03F * std::sin(time * 4.0F + x + z);
    DrawSphere({x, 1.6F, z}, pulse, color);
    DrawSphere({x, 1.6F, z}, pulse * 1.5F, Fade(color, 0.3F));
}

void frame(float x, float z, float width, float depth, float height) {
    for (const float side : {-1.0F, 1.0F}) {
        box(x, z + side * depth / 2, width, height, 0.08F, kWhite);
        box(x + side * width / 2, z, 0.08F, height, depth, kWhite);
    }
}

void gym(const logic::WorldView& view, float time) {
    const Color color = gymColor(view.mapId);
    box(8.0F, 7.5F, 2.6F, 0.012F, 6.0F, shade(color, 0.95F));
    frame(8.0F, 4.0F, 6.6F, 4.4F, 0.025F);
    disc(8.0F, 3.0F, 1.25F, 0.03F, kWhite);
    disc(8.0F, 3.0F, 1.05F, 0.04F, color);
    for (const float x : {2.0F, 13.0F})
        for (const float z : {4.0F, 7.0F}) {
            box(x, z, 2.9F, 0.55F, 0.7F, kDark);
            box(x, z, 2.9F, 0.14F, 0.76F, color, 0.55F);
        }
    for (const float x : {6.0F, 10.0F}) {
        box(x, 9.0F, 0.8F, 0.5F, 0.8F, kSteel);
        DrawCylinder({x, 0.5F, 9.0F}, 0.0F, 0.32F, 0.9F, 4, color);
        DrawSphere({x, 1.5F, 9.0F}, 0.16F, kWhite);
    }
    for (const float x : {1.0F, 14.0F})
        for (const float z : {1.0F, 10.0F}) torch(x, z, color, time);
}

}

bool drawRoom(const logic::WorldView& view, float time) {
    if (view.roomKind == "center") {
        floorTiles(view, {248, 232, 214, 255}, {238, 214, 198, 255});
        center(time);
    } else if (view.roomKind == "shop") {
        floorTiles(view, {222, 234, 244, 255}, {202, 218, 236, 255});
        mart();
    } else if (view.roomKind == "gym") {
        const Color color = gymColor(view.mapId);
        floorTiles(view, shade(color, 0.56F), shade(color, 0.48F));
        gym(view, time);
    } else {
        return false;
    }
    return true;
}

void drawGymStage(const std::string& mapId, float time) {
    const Color color = gymColor(mapId);
    DrawPlane({0.0F, -0.35F, 0.0F}, {200.0F, 200.0F}, shade(color, 0.22F));
    box(0.0F, -0.5F, 22.0F, 0.3F, 20.0F, shade(color, 0.5F), -0.3F);
    box(0.0F, -0.2F, 10.0F, 0.02F, 12.0F, shade(color, 0.78F));
    frame(0.0F, -0.2F, 10.0F, 12.0F, 0.035F);
    box(0.0F, -0.1F, 10.0F, 0.035F, 0.1F, kWhite);
    for (const float z : {2.6F, -2.8F}) {
        disc(0.0F, z, 2.7F, 0.04F, kWhite);
        disc(0.0F, z, 2.45F, 0.05F, shade(color, 0.95F));
    }
    box(0.0F, -10.5F, 24.0F, 4.2F, 0.6F, shade(color, 0.42F));
    for (int i = -4; i <= 4; ++i) {
        const float x = 2.6F * static_cast<float>(i);
        box(x, -10.1F, 0.3F, 4.2F, 0.2F, kDark);
        if (i != 0) box(x - 0.9F * (i < 0 ? -1.0F : 1.0F), -10.15F, 1.1F, 2.2F, 0.08F, color, 1.2F);
    }
    DrawCylinderEx({0.0F, 2.5F, -10.2F}, {0.0F, 2.5F, -10.0F}, 1.5F, 1.5F, 4, kWhite);
    DrawCylinderEx({0.0F, 2.5F, -10.1F}, {0.0F, 2.5F, -9.9F}, 1.1F, 1.1F, 4, color);
    for (const float x : {-11.0F, 11.0F}) {
        box(x, -2.0F, 0.6F, 1.1F, 17.0F, shade(color, 0.4F));
        for (const float z : {-8.0F, -3.0F, 2.0F}) torch(x * 0.86F, z, color, time);
    }
}

}
