#include "engine/Canvas.hpp"

#include <rlgl.h>

namespace game::engine {
namespace {

constexpr char kGrade[] = R"(#version 330
in vec2 fragTexCoord;
in vec4 fragColor;
uniform sampler2D texture0;
uniform sampler2D depthMap;
out vec4 finalColor;
float ink(vec2 step) {
    float centre = texture(depthMap, fragTexCoord).r;
    float left = texture(depthMap, fragTexCoord - vec2(step.x, 0.0)).r;
    float right = texture(depthMap, fragTexCoord + vec2(step.x, 0.0)).r;
    float below = texture(depthMap, fragTexCoord - vec2(0.0, step.y)).r;
    float above = texture(depthMap, fragTexCoord + vec2(0.0, step.y)).r;
    float nearest = min(min(left, right), min(below, above));
    float jump = max(2.0 * centre - left - right, 2.0 * centre - below - above);
    return smoothstep(0.014, 0.024, jump / max(1.0 - nearest, 0.00001));
}
float outline(vec2 pixel) {
    vec2 wide = pixel * 2.5;
    float open = min(min(texture(texture0, fragTexCoord - vec2(wide.x, 0.0)).a, texture(texture0, fragTexCoord + vec2(wide.x, 0.0)).a),
                     min(texture(texture0, fragTexCoord - vec2(0.0, wide.y)).a, texture(texture0, fragTexCoord + vec2(0.0, wide.y)).a));
    bool building = min(open, texture(texture0, fragTexCoord).a) < 0.6;
    return building ? ink(pixel * 1.1) * 0.85 : ink(wide) * 0.95;
}
void main() {
    vec2 pixel = 1.0 / vec2(textureSize(texture0, 0));
    vec3 color = texture(texture0, fragTexCoord).rgb;
    vec3 bloom = vec3(0.0);
    for (int i = 0; i < 24; ++i) {
        float angle = float(i) * 2.39996;
        float radius = 3.0 + float(i) * 0.9;
        vec3 near = texture(texture0, fragTexCoord + vec2(cos(angle), sin(angle)) * radius * pixel).rgb;
        bloom += max(near - vec3(0.86), vec3(0.0));
    }
    color += bloom / 24.0 * 1.2;
    color = mix(color, vec3(0.07, 0.05, 0.09), outline(pixel));
    float grey = dot(color, vec3(0.299, 0.587, 0.114));
    color = mix(vec3(grey), color, 1.12);
    color = (color - 0.5) * 1.03 + 0.5;
    vec2 centre = fragTexCoord - 0.5;
    color *= 1.0 - dot(centre, centre) * 0.22;
    finalColor = vec4(color, fragColor.a);
})";

constexpr char kGlow[] = R"(#version 330
in vec2 fragTexCoord;
in vec4 fragColor;
uniform sampler2D texture0;
out vec4 finalColor;
float pane(vec2 at) {
    return step(abs(texture(texture0, at).a - 128.0 / 255.0), 1.5 / 255.0);
}
void main() {
    vec2 pixel = 1.0 / vec2(textureSize(texture0, 0));
    float around = 0.0;
    for (int i = 0; i < 24; ++i) {
        float angle = float(i) * 2.39996;
        float radius = 3.0 + float(i) * 1.1;
        around += pane(fragTexCoord + vec2(cos(angle), sin(angle)) * radius * pixel);
    }
    float core = pane(fragTexCoord);
    float shade = dot(texture(texture0, fragTexCoord).rgb, vec3(0.299, 0.587, 0.114));
    vec3 warm = vec3(1.0, 0.8, 0.4) * (0.82 + 0.3 * shade);
    finalColor = vec4(warm, fragColor.a * max(core * 0.92, around / 24.0 * 0.8));
})";

}

Canvas::Canvas(int width, int height, float scale, int filter) {
    const int wide = static_cast<int>(static_cast<float>(width) * scale);
    const int tall = static_cast<int>(static_cast<float>(height) * scale);
    target_.id = rlLoadFramebuffer();
    target_.texture = {rlLoadTexture(nullptr, wide, tall, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8, 1), wide, tall, 1,
                       PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};
    target_.depth = {rlLoadTextureDepth(wide, tall, false), wide, tall, 1, PIXELFORMAT_UNCOMPRESSED_R32};
    rlFramebufferAttach(target_.id, target_.texture.id, RL_ATTACHMENT_COLOR_CHANNEL0, RL_ATTACHMENT_TEXTURE2D, 0);
    rlFramebufferAttach(target_.id, target_.depth.id, RL_ATTACHMENT_DEPTH, RL_ATTACHMENT_TEXTURE2D, 0);
    SetTextureFilter(target_.texture, filter);
    SetTextureWrap(target_.texture, TEXTURE_WRAP_CLAMP);
    grade_ = LoadShaderFromMemory(nullptr, kGrade);
    depthLocation_ = GetShaderLocation(grade_, "depthMap");
    glow_ = LoadShaderFromMemory(nullptr, kGlow);
}

Canvas::~Canvas() {
    UnloadShader(grade_);
    UnloadShader(glow_);
    UnloadRenderTexture(target_);
}

void Canvas::begin() const {
    BeginTextureMode(target_);
    ClearBackground(BLACK);
}

void Canvas::present(float opacity) const {
    EndTextureMode();
    const Rectangle source{0.0F, 0.0F, static_cast<float>(target_.texture.width),
                           -static_cast<float>(target_.texture.height)};
    const Rectangle screen{0.0F, 0.0F, static_cast<float>(GetScreenWidth()), static_cast<float>(GetScreenHeight())};
    BeginShaderMode(grade_);
    SetShaderValueTexture(grade_, depthLocation_, target_.depth);
    DrawTexturePro(target_.texture, source, screen, {0.0F, 0.0F}, 0.0F, Fade(WHITE, opacity));
    EndShaderMode();
}

void Canvas::glow(float strength) const {
    if (strength <= 0.0F) return;
    const Rectangle source{0.0F, 0.0F, static_cast<float>(target_.texture.width),
                           -static_cast<float>(target_.texture.height)};
    const Rectangle screen{0.0F, 0.0F, static_cast<float>(GetScreenWidth()), static_cast<float>(GetScreenHeight())};
    BeginShaderMode(glow_);
    DrawTexturePro(target_.texture, source, screen, {0.0F, 0.0F}, 0.0F, Fade(WHITE, strength));
    EndShaderMode();
}

}
