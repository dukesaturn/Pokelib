#include "engine/BattleIntro.hpp"

#include <algorithm>
#include <cmath>

namespace game::engine {
namespace {

constexpr float kFlashEnd = 0.54F;
constexpr float kFlash = 0.18F;
constexpr float kBars = 8.0F;
constexpr float kOpen = 0.45F;
constexpr Color kInk{30, 22, 42, 255};

float ease(float value) {
    const float t = std::clamp(value, 0.0F, 1.0F);
    return t * t * (3.0F - 2.0F * t);
}

void emblem(float x, float y, float radius) {
    const Vector2 centre{x, y};
    DrawCircleV(centre, radius + 9.0F, kInk);
    DrawCircleSector(centre, radius, 180.0F, 360.0F, 48, Color{214, 40, 52, 255});
    DrawCircleSector(centre, radius, 0.0F, 180.0F, 48, WHITE);
    DrawRectangleRec({x - radius, y - radius * 0.09F, radius * 2.0F, radius * 0.18F}, kInk);
    DrawCircleV(centre, radius * 0.32F, kInk);
    DrawCircleV(centre, radius * 0.2F, WHITE);
}

}

void drawIntroCover(float age) {
    const float width = static_cast<float>(GetScreenWidth());
    const float height = static_cast<float>(GetScreenHeight());
    if (age < kFlashEnd) {
        const float glow = std::sin(std::fmod(age, kFlash) / kFlash * PI);
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(WHITE, 0.85F * glow));
        return;
    }
    const float closing = (age - kFlashEnd) / (kIntroCover - kFlashEnd - 0.08F);
    const float bar = height / kBars;
    for (int i = 0; i < static_cast<int>(kBars); ++i) {
        const float reach = width * ease(closing * 1.35F - static_cast<float>(i) * 0.05F);
        const float x = i % 2 == 0 ? 0.0F : width - reach;
        DrawRectangleRec({x, static_cast<float>(i) * bar, reach, bar + 1.0F}, kInk);
    }
}

void drawIntroReveal(float age) {
    const float opening = ease((age - kIntroCover) / kOpen);
    if (opening >= 1.0F) return;
    const float width = static_cast<float>(GetScreenWidth());
    const float half = static_cast<float>(GetScreenHeight()) / 2.0F;
    const float shift = half * opening;
    DrawRectangleRec({0.0F, -shift, width, half + 1.0F}, kInk);
    DrawRectangleRec({0.0F, half + shift, width, half + 1.0F}, kInk);
    emblem(width / 2.0F, half, 90.0F * (1.0F - opening));
}

}
