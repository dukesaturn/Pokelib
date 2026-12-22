#include "engine/EvolutionScene.hpp"

#include <algorithm>
#include <cmath>

#include <rlgl.h>

namespace game::engine {
namespace {

constexpr char kSilhouette[] = R"(#version 330
in vec2 fragTexCoord;
in vec4 fragColor;
uniform sampler2D texture0;
uniform float whiten;
out vec4 finalColor;
void main() {
    vec4 texel = texture(texture0, fragTexCoord);
    float solid = step(0.5, texel.a);
    finalColor = vec4(mix(texel.rgb, vec3(1.0), whiten), solid * fragColor.a);
})";

}

EvolutionScene::EvolutionScene()
    : figure_(LoadRenderTexture(GetScreenWidth(), GetScreenHeight())),
      silhouette_(LoadShaderFromMemory(nullptr, kSilhouette)) {
    whitenLocation_ = GetShaderLocation(silhouette_, "whiten");
}

EvolutionScene::~EvolutionScene() {
    UnloadShader(silhouette_);
    UnloadRenderTexture(figure_);
}

void EvolutionScene::pose(const std::string& species, const Assets& assets, float scale, float yaw,
                          float time) const {
    const Camera3D camera{{0.0F, 1.7F, 4.6F}, {0.0F, 0.7F, 0.0F}, {0.0F, 1.0F, 0.0F}, 40.0F, CAMERA_PERSPECTIVE};
    BeginTextureMode(figure_);
    ClearBackground(BLANK);
    BeginMode3D(camera);
    assets.draw("species", species, {0.0F, 0.0F, 0.0F}, yaw, {scale, scale, scale}, WHITE, {Action::Idle, time, true});
    EndMode3D();
    EndTextureMode();
}

void EvolutionScene::draw(const logic::EvolutionView& view, const Assets& assets, float time) {
    const float age = view.stopped ? 0.0F : view.age;
    const float morph = std::clamp((age - logic::kEvolutionMorph) /
                                       (logic::kEvolutionReveal - logic::kEvolutionMorph),
                                   0.0F, 1.0F);
    const bool revealed = age >= logic::kEvolutionReveal;
    const bool changing = age >= logic::kEvolutionMorph && !revealed;
    const float beat = std::sin(morph * morph * 62.0F);
    const bool next = revealed || (changing && (morph > 0.9F || beat > 0.0F));
    const float whiten = revealed ? std::clamp(1.0F - (age - logic::kEvolutionReveal) / 0.8F, 0.0F, 1.0F)
                                  : std::clamp(morph * 5.0F, 0.0F, 1.0F);
    const float scale = 1.5F * (changing ? 0.85F + 0.15F * std::abs(beat) : 1.0F);
    pose(next ? view.to : view.from, assets, scale, revealed ? 20.0F * std::sin(time) : 20.0F, time);

    const auto width = static_cast<float>(GetScreenWidth());
    const auto height = static_cast<float>(GetScreenHeight());
    const Vector2 centre{width / 2.0F, height * 0.46F};
    DrawRectangleGradientV(0, 0, GetScreenWidth(), GetScreenHeight(), Color{14, 12, 42, 255}, Color{52, 36, 92, 255});
    const float glow = revealed ? 0.55F : 0.25F + 0.5F * morph;
    DrawCircleGradient(centre, height * (0.38F + 0.2F * morph), Fade(Color{150, 200, 255, 255}, glow),
                       Color{150, 200, 255, 0});
    for (int i = 0; i < 16; ++i) {
        const float angle = static_cast<float>(i) / 16.0F * 360.0F + view.age * (12.0F + 60.0F * morph);
        DrawCircleSector(centre, width, angle, angle + 6.0F, 4, Fade(WHITE, 0.03F + 0.06F * morph));
    }
    for (int i = 0; i < 70; ++i) {
        const float lane = std::fmod(static_cast<float>(i) * 0.6180339F, 1.0F);
        const float rise = std::fmod(static_cast<float>(i) * 0.3819660F + view.age * (0.12F + 0.25F * morph), 1.0F);
        const float x = centre.x + (lane - 0.5F) * height * 0.9F;
        const float y = height * (0.82F - rise * 0.7F);
        DrawCircleV({x, y}, 2.0F + 2.5F * lane, Fade(Color{255, 244, 190, 255}, (1.0F - rise) * (0.3F + 0.6F * morph)));
    }
    DrawEllipse(static_cast<int>(centre.x), static_cast<int>(height * 0.68F), height * 0.24F, height * 0.045F,
                Fade(Color{190, 220, 255, 255}, 0.35F));

    BeginShaderMode(silhouette_);
    SetShaderValue(silhouette_, whitenLocation_, &whiten, SHADER_UNIFORM_FLOAT);
    DrawTextureRec(figure_.texture, {0.0F, 0.0F, width, -height}, {0.0F, 0.0F}, WHITE);
    EndShaderMode();

    const float flash = std::clamp(1.0F - std::abs(age - logic::kEvolutionReveal) / 0.4F, 0.0F, 1.0F);
    if (flash > 0.0F) DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(WHITE, flash));
}

}
