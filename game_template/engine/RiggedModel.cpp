#include "engine/RiggedModel.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <string_view>
#include <vector>

#include <rlgl.h>

namespace game::engine {
namespace {

constexpr float kFramesPerSecond = 60.0F;

std::vector<std::string_view> candidates(Action action) {
    switch (action) {
    case Action::Idle: return {"Idle", "Flying_Idle", "Flying", "Swimming_Normal"};
    case Action::Walk: return {"Walking_A", "Walk", "Run"};
    case Action::Attack: return {"Attack", "Punch", "Headbutt", "Bite_Front", "Attack_Headbutt", "Jump"};
    case Action::Hit: return {"HitReact", "HitRecieve", "Hit", "Idle_HitReact_Left"};
    case Action::Faint: return {"Death"};
    }
    return {};
}

}

RiggedModel::RiggedModel(const std::filesystem::path& file, const Shader& shader) {
    if (!std::filesystem::exists(file)) throw std::runtime_error("missing model " + file.string());
    model_ = LoadModel(file.string().c_str());
    if (model_.meshCount == 0) throw std::runtime_error("cannot load model " + file.string());
    for (int i = 0; i < model_.materialCount; ++i) model_.materials[i].shader = shader;
    int count = 0;
    auto* loaded = LoadModelAnimations(file.string().c_str(), &count);
    animations_ = {loaded, FreeAnimations{count}};
    measure();
}

RiggedModel::~RiggedModel() {
    animations_.reset();
    for (int i = 0; i < model_.materialCount; ++i)
        model_.materials[i].shader = Shader{rlGetShaderIdDefault(), rlGetShaderLocsDefault()};
    UnloadModel(model_);
}

int RiggedModel::clip(Action action) const {
    if (!animations_) return -1;
    const std::span all(animations_.get(), static_cast<std::size_t>(animations_.get_deleter().count));
    const auto wanted = candidates(action);
    for (const bool exact : {true, false})
        for (const auto name : wanted)
            for (std::size_t i = 0; i < all.size(); ++i) {
                std::string_view found = all[i].name;
                found.remove_prefix(found.find('|') == std::string_view::npos ? 0 : found.find('|') + 1);
                if (exact ? found == name : found.ends_with(name)) return static_cast<int>(i);
            }
    return -1;
}

void RiggedModel::pose(Action action, float seconds) const {
    int index = clip(action);
    if (index < 0) index = clip(Action::Idle);
    if (index < 0) return;
    const ModelAnimation& animation = animations_[static_cast<std::size_t>(index)];
    if (animation.keyframeCount <= 0 || !IsModelAnimationValid(model_, animation)) return;
    const float last = static_cast<float>(animation.keyframeCount - 1);
    const float frame = seconds * kFramesPerSecond;
    const bool once = action == Action::Attack || action == Action::Hit || action == Action::Faint;
    UpdateModelAnimation(model_, animation, once ? std::min(frame, last) : std::fmod(frame, std::max(1.0F, last)));
}

void RiggedModel::measure() {
    pose(Action::Idle, 0.0F);
    constexpr float kFar = std::numeric_limits<float>::max();
    Vector3 low{kFar, kFar, kFar};
    Vector3 high{-kFar, -kFar, -kFar};
    for (const Mesh& mesh : std::span(model_.meshes, static_cast<std::size_t>(model_.meshCount))) {
        const float* data = mesh.animVertices != nullptr ? mesh.animVertices : mesh.vertices;
        const std::span vertices(data, static_cast<std::size_t>(mesh.vertexCount) * 3);
        for (std::size_t i = 0; i < vertices.size(); i += 3) {
            low = {std::min(low.x, vertices[i]), std::min(low.y, vertices[i + 1]), std::min(low.z, vertices[i + 2])};
            high = {std::max(high.x, vertices[i]), std::max(high.y, vertices[i + 1]),
                    std::max(high.z, vertices[i + 2])};
        }
    }
    const float height = high.y - low.y;
    extent_ = std::max({height, (high.x - low.x) * 0.65F, (high.z - low.z) * 0.6F, 0.001F});
    const float hover = low.y > height * 0.15F ? extent_ * 0.18F : 0.0F;
    anchor_ = {(low.x + high.x) / 2.0F, low.y - hover, (low.z + high.z) / 2.0F};
}

}
