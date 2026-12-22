#pragma once

#include <array>
#include <filesystem>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include <raylib.h>

#include "engine/RiggedModel.hpp"

namespace game::engine {

class MeshModel {
public:
    MeshModel(const std::filesystem::path& file, const Shader& shader);
    MeshModel(MeshModel&& other) noexcept;
    MeshModel(const MeshModel&) = delete;
    MeshModel& operator=(const MeshModel&) = delete;
    MeshModel& operator=(MeshModel&&) = delete;
    ~MeshModel();

    const Model& get() const noexcept { return model_; }

private:
    Model model_{};
};

struct Part {
    std::string file;
    Color color = WHITE;
};

struct Animated {
    std::string file;
    float height = 1.0F;
    std::optional<Color> color;
};

struct Visual {
    std::vector<Part> parts;
    float scale = 1.0F;
    std::optional<Animated> animated;
    bool user = false;
};

struct Pose {
    Action action = Action::Idle;
    float seconds = 0.0F;
    bool airborne = false;
};

struct Theme {
    std::string tree = "cactus";
    std::string fringe = "ground";
    std::string backdrop = "mesa";
    std::string surround = "desert";
    std::string base = "ground";
    std::map<std::string, std::string> tiles;
    bool dark = false;
    bool snow = true;
    bool frozen = false;

    std::string tile(const std::string& id) const {
        const auto found = tiles.find(id);
        return found == tiles.end() ? id : found->second;
    }
};

class Assets {
public:
    const Theme& theme(const std::string& mapId) const;
    explicit Assets(const std::filesystem::path& root);
    Assets(const Assets&) = delete;
    Assets& operator=(const Assets&) = delete;
    ~Assets();

    void draw(const std::string& group, const std::string& id, Vector3 position, float yaw = 0.0F,
              Vector3 scale = {1.0F, 1.0F, 1.0F}, Color tint = WHITE, Pose pose = {}) const;
    bool animates(const std::string& group, const std::string& id, Action action) const;
    bool hasUserModel(const std::string& speciesId) const;
    Color typeColor(const std::string& typeId) const;
    void flow(float seconds, const Vector4& shore, const Vector4& corner) const;
    void still() const;
    void outlined(float width) const;
    float heightOf(const std::string& group, const std::string& id) const;
    void painted(bool enabled) const;
    void snow(float amount) const;
    void fringe(const Vector4& box, const std::array<Vector4, 4>& colors, const Vector4& snow) const;
    Color colorOf(const std::string& group, const std::string& id) const;
    float snowAmount() const noexcept { return snow_; }
    const Shader& meshShader() const noexcept { return shader_; }
    void prepareMeshes() const { shade(false, std::nullopt); }

private:
    const Visual& visual(const std::string& group, const std::string& id) const;

    const RiggedModel& rigged(const std::string& file) const;
    void loadUserModels(const std::filesystem::path& root);
    void upload(int location, const Vector4& value, std::optional<Vector4>& last) const;
    void shade(bool linear, const std::optional<Color>& recolor) const;
    void wobble(const Vector4& motion, const Vector4& pivot) const;

    std::filesystem::path root_;
    Shader shader_{};
    int linearLocation_ = -1;
    int recolorLocation_ = -1;
    int motionLocation_ = -1;
    int pivotLocation_ = -1;
    int flowLocation_ = -1;
    int shoreLocation_ = -1;
    int cornerLocation_ = -1;
    int paintedLocation_ = -1;
    int snowLocation_ = -1;
    int fringeBoxLocation_ = -1;
    int fringeColorLocation_ = -1;
    int fringeSnowLocation_ = -1;
    int outlineLocation_ = -1;
    mutable float snow_ = 0.0F;
    mutable std::optional<int> linear_;
    mutable std::optional<Vector4> recolor_;
    mutable std::optional<Vector4> motion_;
    mutable std::optional<Vector4> pivot_;
    mutable std::map<std::string, std::unique_ptr<RiggedModel>> rigged_;
    std::map<std::string, std::map<std::string, Visual>> groups_;
    std::map<std::string, MeshModel> models_;
    std::map<std::string, Color> types_;
    std::map<std::string, Theme> themes_;
};

}
