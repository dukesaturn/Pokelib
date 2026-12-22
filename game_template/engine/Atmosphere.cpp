#include "engine/Atmosphere.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <ctime>
#include <fstream>
#include <stdexcept>
#include <utility>

#include <nlohmann/json.hpp>

#include "engine/Hud.hpp"

namespace game::engine {
namespace {

std::tm localNow() {
    const std::time_t now = std::time(nullptr);
    return *std::localtime(&now);
}

struct Key {
    float hour;
    Color tint;
};

constexpr std::array<Key, 10> kDay{{{0.0F, {78, 92, 160, 255}},
                                   {5.0F, {78, 92, 160, 255}},
                                   {6.0F, {118, 152, 232, 255}},
                                   {7.5F, {170, 204, 255, 255}},
                                   {9.0F, {255, 255, 255, 255}},
                                   {16.0F, {255, 255, 255, 255}},
                                   {17.5F, {255, 178, 130, 255}},
                                   {19.0F, {132, 122, 182, 255}},
                                   {20.0F, {78, 92, 160, 255}},
                                   {24.0F, {78, 92, 160, 255}}}};

Color tintAt(float hour) {
    for (std::size_t i = 1; i < kDay.size(); ++i) {
        if (hour > kDay[i].hour) continue;
        const Key& from = kDay[i - 1];
        const Key& to = kDay[i];
        return ColorLerp(from.tint, to.tint, (hour - from.hour) / (to.hour - from.hour));
    }
    return WHITE;
}

void multiply(Color tint) {
    BeginBlendMode(BLEND_MULTIPLIED);
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), tint);
    EndBlendMode();
}

float wrap(float value, float span) {
    const float rest = std::fmod(value, span);
    return rest < 0.0F ? rest + span : rest;
}

constexpr float kRoofHeight = 2.6F;
constexpr float kRainSpacing = 1.35F;
constexpr float kSnowSpacing = 0.85F;
constexpr float kRainTop = 6.0F;
constexpr float kFallShare = 0.72F;

float noise(int x, int y, int salt) {
    auto n = static_cast<unsigned>(x) * 374761393U + static_cast<unsigned>(y) * 668265263U +
             static_cast<unsigned>(salt) * 2246822519U;
    n = (n ^ (n >> 13U)) * 1274126177U;
    return static_cast<float>((n ^ (n >> 16U)) & 0xFFFFU) / 65535.0F;
}

float groundAt(const Sky& sky, float x, float z) {
    for (const Rectangle& roof : sky.roofs)
        if (CheckCollisionPointRec({x, z}, roof)) return kRoofHeight;
    return 0.05F;
}

}

Atmosphere::Atmosphere(const std::filesystem::path& assetDirectory) {
    std::ifstream stream(assetDirectory / "bindings" / "sky.json");
    if (!stream) throw std::runtime_error("cannot open sky.json");
    const auto document = nlohmann::json::parse(stream);
    fixedHour_ = document.at("hour").get<float>();
    fixedWeather_ = document.at("weather").get<std::string>();
}

float Atmosphere::hour() const {
    if (fixedHour_ >= 0.0F) return std::min(fixedHour_, 24.0F);
    const std::tm now = localNow();
    return static_cast<float>(now.tm_hour) + static_cast<float>(now.tm_min) / 60.0F;
}

Weather Atmosphere::weather() const {
    constexpr std::array<std::pair<const char*, Weather>, 5> kNames{{{"clear", Weather::Clear},
                                                                     {"cloudy", Weather::Cloudy},
                                                                     {"rain", Weather::Rain},
                                                                     {"snow", Weather::Snow},
                                                                     {"fog", Weather::Fog}}};
    for (const auto& [name, kind] : kNames)
        if (fixedWeather_ == name) return kind;
    const std::tm now = localNow();
    const auto slot = static_cast<unsigned>(now.tm_yday * 8 + now.tm_hour / 3 + now.tm_year * 2920);
    const unsigned roll = ((slot * 2654435761U) >> 16U) % 100U;
    const bool winter = now.tm_mon == 11 || now.tm_mon <= 1;
    if (roll < 50U) return Weather::Clear;
    if (roll < 68U) return Weather::Cloudy;
    if (roll < 90U) return winter && roll >= 79U ? Weather::Snow : Weather::Rain;
    return Weather::Fog;
}

void Atmosphere::sky(float time) const {
    struct Shade {
        float hour;
        Color top;
        Color bottom;
    };
    constexpr Color kNightTop{22, 28, 74, 255};
    constexpr Color kNightLow{66, 80, 150, 255};
    constexpr Color kDayTop{52, 142, 232, 255};
    constexpr Color kDayLow{178, 228, 252, 255};
    constexpr std::array<Shade, 9> kSky{{{0.0F, kNightTop, kNightLow},
                                         {5.0F, kNightTop, kNightLow},
                                         {6.5F, {90, 120, 220, 255}, {255, 196, 196, 255}},
                                         {9.0F, kDayTop, kDayLow},
                                         {16.0F, kDayTop, kDayLow},
                                         {17.8F, {110, 112, 204, 255}, {255, 172, 108, 255}},
                                         {19.0F, {64, 62, 140, 255}, {196, 120, 150, 255}},
                                         {20.0F, kNightTop, kNightLow},
                                         {24.0F, kNightTop, kNightLow}}};
    const float now = hour();
    Color top = kDayTop;
    Color bottom = kDayLow;
    for (std::size_t i = 1; i < kSky.size(); ++i) {
        if (now > kSky[i].hour) continue;
        const float share = (now - kSky[i - 1].hour) / (kSky[i].hour - kSky[i - 1].hour);
        top = ColorLerp(kSky[i - 1].top, kSky[i].top, share);
        bottom = ColorLerp(kSky[i - 1].bottom, kSky[i].bottom, share);
        break;
    }
    const float darkness = std::clamp((255.0F - static_cast<float>(tintAt(now).r)) / 177.0F, 0.0F, 1.0F);
    const Weather kind = weather();
    if (kind != Weather::Clear) {
        const float cover = kind == Weather::Cloudy ? 0.55F : 0.85F;
        top = ColorLerp(top, ColorLerp({136, 148, 168, 255}, kNightTop, darkness), cover);
        bottom = ColorLerp(bottom, ColorLerp({200, 206, 216, 255}, kNightLow, darkness), cover);
    }
    drawSky(top, bottom);

    const float night = std::clamp((darkness - 0.55F) / 0.45F, 0.0F, 1.0F);
    if (night <= 0.0F || (kind != Weather::Clear && kind != Weather::Cloudy)) {
        if (darkness < 0.55F && (kind == Weather::Clear || kind == Weather::Cloudy)) drawClouds(time);
        return;
    }
    const float shown = kind == Weather::Cloudy ? night * 0.35F : night;
    const auto width = static_cast<float>(GetScreenWidth());
    for (int i = 0; i < 220; ++i) {
        const float x = noise(i, 1, 41) * width;
        const float y = noise(i, 2, 42) * 260.0F;
        const float size = 0.9F + noise(i, 3, 43) * 1.5F;
        const float twinkle = 0.7F + 0.3F * std::sin(time * (1.0F + noise(i, 4, 44) * 3.0F) + static_cast<float>(i));
        DrawCircleV({x, y}, size, Fade(WHITE, shown * twinkle));
    }
    const Vector2 moon{width * 0.7F, 46.0F};
    DrawCircleGradient(moon, 58.0F, Fade(WHITE, 0.35F * shown), Fade(WHITE, 0.0F));
    DrawCircleV(moon, 24.0F, Fade(WHITE, shown));
    DrawCircleV({moon.x + 9.0F, moon.y - 6.0F}, 21.0F, ColorAlpha(top, shown));
}

void Atmosphere::precipitation(float time, const Sky& sky, bool snow, bool zoned) const {
    const Camera3D& camera = sky.camera;
    const auto project = [&camera](float x, float y, float z) { return GetWorldToScreen({x, y, z}, camera); };
    const float spacing = snow ? kSnowSpacing : kRainSpacing;
    const int centreX = static_cast<int>(std::floor(camera.target.x / spacing));
    const int centreZ = static_cast<int>(std::floor(camera.target.z / spacing));
    const Color water{196, 220, 255, 255};
    for (int row = centreZ - 20; row <= centreZ + 9; ++row)
        for (int column = centreX - 18; column <= centreX + 18; ++column) {
            const float period = (snow ? 4.0F : 0.75F) + (snow ? 2.0F : 0.35F) * noise(column, row, 1);
            const float clock = time / period + noise(column, row, 2);
            const int cycle = static_cast<int>(clock);
            const float phase = clock - static_cast<float>(cycle);
            const float x = (static_cast<float>(column) + noise(column, row, cycle * 2 + 3)) * spacing;
            const float z = (static_cast<float>(row) + noise(column, row, cycle * 2 + 4)) * spacing;
            if (z > camera.position.z - 2.0F) continue;
            if (zoned && std::ranges::none_of(sky.snowfall, [x, z](const Rectangle& zone) {
                    return CheckCollisionPointRec({x, z}, zone);
                }))
                continue;
            const float floor = groundAt(sky, x, z);
            if (snow) {
                const float size = 1.6F + 2.0F * noise(column, row, 3);
                if (phase < kFallShare) {
                    const float left = 1.0F - phase / kFallShare;
                    const float sway = std::sin(time * 1.6F + static_cast<float>(column * 7 + row)) * 0.3F * left;
                    DrawCircleV(project(x + sway, floor + kRainTop * left, z), size, Fade(WHITE, 0.92F));
                } else {
                    const float age = (phase - kFallShare) / (1.0F - kFallShare);
                    const Vector2 hit = project(x, floor, z);
                    DrawEllipse(static_cast<int>(hit.x), static_cast<int>(hit.y), size * 1.3F, size * 0.7F,
                                Fade(WHITE, 0.92F * (1.0F - age)));
                }
                continue;
            }
            if (phase < kFallShare) {
                const float height = floor + kRainTop * (1.0F - phase / kFallShare);
                DrawLineEx(project(x + 0.14F, height + 0.6F, z), project(x, height, z), 1.0F, Fade(water, 0.36F));
                continue;
            }
            const float age = (phase - kFallShare) / (1.0F - kFallShare);
            const Vector2 hit = project(x, floor, z);
            const float unit = project(x + 1.0F, floor, z).x - hit.x;
            const float wide = unit * (0.05F + 0.24F * age);
            DrawEllipseLines(static_cast<int>(hit.x), static_cast<int>(hit.y), wide, wide * 0.55F,
                             Fade(water, 0.4F * (1.0F - age)));
            const float jump = 0.22F * std::sin(age * PI);
            for (const float side : {-1.0F, 1.0F})
                DrawCircleV(project(x + side * 0.2F * age, floor + jump, z), 1.0F, Fade(water, 0.45F * (1.0F - age)));
        }
}

float Atmosphere::night() const {
    const float darkness = (255.0F - static_cast<float>(tintAt(hour()).r)) / 177.0F;
    return std::clamp((darkness - 0.35F) / 0.4F, 0.0F, 1.0F);
}

void Atmosphere::indoor(const std::vector<Vector2>& lamps) const {
    multiply(ColorLerp(WHITE, tintAt(hour()), 0.62F));
    const float strength = night();
    if (strength <= 0.0F) return;
    const float reach = static_cast<float>(GetScreenHeight()) * 0.27F;
    BeginBlendMode(BLEND_ADDITIVE);
    for (const Vector2& lamp : lamps)
        DrawCircleGradient(lamp, reach, Fade(Color{255, 186, 96, 255}, 0.34F * strength), Color{255, 186, 96, 0});
    EndBlendMode();
}

void Atmosphere::draw(float time, const Sky& sky) const {
    const auto width = static_cast<float>(GetScreenWidth());
    const auto height = static_cast<float>(GetScreenHeight());
    const Weather picked = weather();
    const Weather kind = sky.warm && picked == Weather::Snow   ? Weather::Rain
                         : sky.cold && picked == Weather::Rain ? Weather::Snow
                                                               : picked;
    const Color tint = tintAt(hour());
    multiply(tint);
    const float dawn = std::clamp(1.0F - std::abs(hour() - 6.8F) / 2.0F, 0.0F, 1.0F);
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(Color{86, 138, 255, 255}, 0.26F * dawn));
    if (kind == Weather::Cloudy) multiply({202, 208, 220, 255});
    if (kind == Weather::Rain) multiply({200, 210, 230, 255});

    const float darkness = std::clamp((255.0F - static_cast<float>(tint.r)) / 177.0F, 0.0F, 1.0F);
    if (darkness > 0.2F) {
        BeginBlendMode(BLEND_ADDITIVE);
        for (const Vector2& lamp : sky.lamps)
            DrawCircleGradient(lamp, height * 0.14F,
                               Fade(Color{255, 190, 90, 255}, 0.55F * darkness), Color{255, 190, 90, 0});
        EndBlendMode();
    }

    if (kind == Weather::Rain || kind == Weather::Snow) precipitation(time, sky, kind == Weather::Snow);
    if (kind != Weather::Snow && !sky.snowfall.empty()) precipitation(time, sky, true, true);
    if (kind == Weather::Fog) {
        const Color mist = ColorTint({214, 220, 228, 255}, tint);
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(mist, 0.32F));
        for (int i = 0; i < 9; ++i) {
            const auto n = static_cast<float>(i);
            const float x = wrap(n * 290.0F + time * (12.0F + n), width + 500.0F) - 250.0F;
            DrawCircleGradient({x, wrap(n * 167.0F, height)}, 260.0F,
                               Fade(mist, 0.35F), Fade(mist, 0.0F));
        }
    }
}

}
