#pragma once

#include <filesystem>
#include <memory>
#include <span>

#include <raylib.h>

namespace game::engine {

enum class Action { Idle, Walk, Attack, Hit, Faint };

struct FreeAnimations {
    int count = 0;
    void operator()(ModelAnimation animations[]) const { UnloadModelAnimations(animations, count); }
};

class RiggedModel {
public:
    RiggedModel(const std::filesystem::path& file, const Shader& shader);
    RiggedModel(const RiggedModel&) = delete;
    RiggedModel& operator=(const RiggedModel&) = delete;
    ~RiggedModel();

    void pose(Action action, float seconds) const;
    bool animates(Action action) const { return clip(action) >= 0; }
    bool animated() const noexcept { return animations_ && animations_.get_deleter().count > 0 && clip(Action::Idle) >= 0; }
    const Model& get() const noexcept { return model_; }
    Vector3 anchor() const noexcept { return anchor_; }
    float extent() const noexcept { return extent_; }

private:
    int clip(Action action) const;
    void measure();

    Model model_{};
    std::unique_ptr<ModelAnimation[], FreeAnimations> animations_;
    Vector3 anchor_{};
    float extent_ = 1.0F;
};

}
