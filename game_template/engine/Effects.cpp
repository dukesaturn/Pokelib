#include "engine/Effects.hpp"

#include <algorithm>
#include <cmath>

#include <raymath.h>
#include <rlgl.h>

#include "engine/Shapes.hpp"

namespace game::engine {
namespace {

Vector3 jitter(int index, int salt, float spread) {
    return {(scatter(index, salt, 1) - 0.5F) * spread, (scatter(index, salt, 2) - 0.5F) * spread,
            (scatter(index, salt, 3) - 0.5F) * spread};
}

void bolt(Vector3 from, Vector3 to, int salt, Color color) {
    Vector3 previous = from;
    for (int i = 1; i <= 8; ++i) {
        Vector3 next = Vector3Lerp(from, to, static_cast<float>(i) / 8.0F);
        if (i < 8) next = Vector3Add(next, jitter(i, salt, 0.7F));
        DrawCylinderEx(previous, next, 0.06F, 0.06F, 5, color);
        previous = next;
    }
}

}

void drawBall(Vector3 at, float spin) {
    constexpr float kRadius = 0.32F;
    constexpr int kBands = 10;
    rlPushMatrix();
    rlTranslatef(at.x, at.y, at.z);
    rlRotatef(spin, 1.0F, 0.0F, 0.0F);
    for (int i = 0; i < kBands; ++i) {
        const float low = -PI / 2.0F + PI * static_cast<float>(i) / kBands;
        const float high = low + PI / kBands;
        const Color color = i < kBands / 2 ? RAYWHITE : Color{214, 40, 52, 255};
        DrawCylinderEx({0.0F, std::sin(low) * kRadius, 0.0F}, {0.0F, std::sin(high) * kRadius, 0.0F},
                       std::cos(low) * kRadius, std::cos(high) * kRadius, 16, color);
    }
    const Color ink{30, 22, 42, 255};
    DrawCylinder({0.0F, -0.03F, 0.0F}, kRadius * 1.03F, kRadius * 1.03F, 0.06F, 16, ink);
    DrawSphere({0.0F, 0.0F, kRadius}, 0.1F, ink);
    DrawSphere({0.0F, 0.0F, kRadius + 0.06F}, 0.06F, RAYWHITE);
    rlPopMatrix();
}

void drawBurst(Vector3 at, float progress) {
    const float fade = 1.0F - progress;
    DrawSphereEx(at, 0.3F + progress * 1.1F, 12, 16, Fade(WHITE, 0.8F * fade));
    for (int i = 0; i < 12; ++i) {
        const float angle = static_cast<float>(i) / 12.0F * 2.0F * PI;
        const float reach = 0.4F + progress * 1.8F;
        const Vector3 spark{at.x + std::cos(angle) * reach, at.y + std::sin(angle) * reach, at.z};
        const float size = 0.16F * fade;
        DrawCube(spark, size, size, size, i % 2 == 0 ? GOLD : WHITE);
    }
}

void drawProjectile(const std::string& typeId, Color color, Vector3 from, Vector3 to, float age) {
    const float progress = age * 2.0F;
    if (progress >= 1.0F) return;
    BeginBlendMode(BLEND_ADDITIVE);
    if (typeId == "electric") {
        bolt(from, Vector3Lerp(from, to, std::min(1.0F, progress * 1.6F)), static_cast<int>(age * 30.0F), color);
    } else if (typeId == "psychic" || typeId == "ghost" || typeId == "dark") {
        for (int i = 0; i < 4; ++i) {
            const float t = progress - static_cast<float>(i) * 0.12F;
            if (t <= 0.0F) continue;
            const Vector3 at = Vector3Lerp(from, to, t);
            DrawCircle3D(at, 0.25F + t * 0.5F, {0.0F, 1.0F, 0.0F}, 0.0F, color);
            DrawSphere(at, 0.12F, Fade(color, 0.6F));
        }
    } else {
        for (int i = 0; i < 18; ++i) {
            const float t = progress - static_cast<float>(i) * 0.022F;
            if (t <= 0.0F) continue;
            Vector3 at = Vector3Add(Vector3Lerp(from, to, t), jitter(i, 7, 0.12F + static_cast<float>(i) * 0.03F));
            if (typeId == "water") at.y += std::sin(t * PI) * 1.2F;
            const float size = 0.2F - static_cast<float>(i) * 0.008F;
            if (typeId == "grass" || typeId == "bug" || typeId == "rock" || typeId == "ice")
                DrawCube(at, size, size * 0.45F, size * 1.6F, color);
            else
                DrawSphereEx(at, size, 6, 8, Fade(color, 0.75F));
        }
    }
    EndBlendMode();
}

void drawImpact(const std::string& typeId, Color color, Vector3 at, float age) {
    const float life = age / 0.6F;
    if (life >= 1.0F) return;
    BeginBlendMode(BLEND_ADDITIVE);
    DrawSphere(at, 0.25F + life * 0.7F, Fade(color, 0.35F * (1.0F - life)));
    for (int i = 0; i < 16; ++i) {
        const Vector3 direction = Vector3Normalize(jitter(i, 11, 2.0F));
        const float reach = 0.4F + life * 1.5F;
        Vector3 spark = Vector3Add(at, Vector3Scale(direction, reach));
        if (typeId == "fire") spark.y += life * 0.9F;
        if (typeId == "water" || typeId == "rock" || typeId == "ground") spark.y -= life * life * 1.2F;
        DrawCylinderEx(Vector3Lerp(at, spark, 0.65F), spark, 0.05F * (1.0F - life), 0.01F, 5,
                       Fade(color, 1.0F - life));
    }
    EndBlendMode();
}

}
