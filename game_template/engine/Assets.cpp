#include "engine/Assets.hpp"

#include <algorithm>
#include <array>
#include <fstream>
#include <stdexcept>
#include <string_view>
#include <utility>

#include <nlohmann/json.hpp>
#include <raymath.h>
#include <rlgl.h>

namespace game::engine {
namespace {

constexpr char kVertex[] = R"(#version 330
in vec3 vertexPosition;
in vec3 vertexNormal;
in vec2 vertexTexCoord;
in vec4 vertexColor;
uniform mat4 mvp;
uniform mat4 matModel;
uniform mat4 matNormal;
uniform vec4 motion;
uniform vec4 pivot;
uniform float flow;
uniform float outline;
out vec3 normal;
out vec3 world;
out vec2 uv;
out vec4 shade;
void main() {
    normal = normalize(vec3(matNormal * vec4(vertexNormal, 0.0)));
    vec3 position = vertexPosition;
    if (pivot.w > 0.0) {
        float size = pivot.w;
        float time = motion.x;
        vec3 offset = position - pivot.xyz;
        float height = clamp(offset.y / size, 0.0, 1.5);
        float breath = sin(time * 2.6) * motion.y;
        position.xz += offset.xz * breath * smoothstep(0.0, 0.6, height);
        position.y -= offset.y * breath * 0.7;
        position.x += sin(time * 1.5) * size * 0.03 * height * height;
        position.z += sin(time * 1.1 + 1.7) * size * 0.022 * height * height;
        float out_ = max(abs(offset.x) / size - 0.2, 0.0);
        position.y += sin(time * motion.w - out_ * 2.5) * out_ * size * motion.z;
    }
    if (outline > 0.0) position += normalize(vertexNormal) * outline;
    world = vec3(matModel * vec4(position, 1.0));
    if (flow > 0.0 && position.y > -0.25) {
        float rise = sin(world.x * 2.2 + flow * 1.6) * 0.028 + sin(world.z * 2.9 - flow * 1.9) * 0.024;
        position.y += rise;
        world.y += rise;
    }
    uv = vertexTexCoord;
    shade = vertexColor;
    gl_Position = mvp * vec4(position, 1.0);
})";

constexpr char kFragment[] = R"(#version 330
in vec3 normal;
in vec3 world;
in vec2 uv;
in vec4 shade;
uniform sampler2D texture0;
uniform vec4 colDiffuse;
uniform int linearColor;
uniform vec4 recolor;
uniform float flow;
uniform vec4 shore;
uniform vec4 corner;
uniform int painted;
uniform float snow;
uniform vec4 fringeBox;
uniform vec4 fringeColor[4];
uniform vec4 fringeSnow;
uniform float outline;
out vec4 finalColor;

vec2 scatter(vec2 cell) {
    return fract(sin(vec2(dot(cell, vec2(127.1, 311.7)), dot(cell, vec2(269.5, 183.3)))) * 43758.5453);
}

float foam(vec2 at) {
    vec2 bent = at * 1.25 + vec2(flow * 0.09, flow * 0.05);
    bent += 0.07 * vec2(sin(bent.y * 4.3 + flow * 1.3), sin(bent.x * 4.9 - flow * 1.1));
    vec2 home = floor(bent - 0.5);
    float cover = 0.0;
    for (int y = 0; y <= 1; ++y)
        for (int x = 0; x <= 1; ++x) {
            vec2 cell = home + vec2(x, y);
            vec2 seed = scatter(cell);
            vec2 from = bent - (cell + 0.2 + seed * 0.6);
            from.y *= 1.35;
            float angle = atan(from.y, from.x);
            float turn = seed.x * 6.2832 + sin(flow * 0.5 + seed.y * 6.2832) * 0.9;
            float arc = smoothstep(-0.1, 0.9, cos(angle - turn));
            float life = 0.75 + 0.25 * sin(flow * 1.2 + seed.x * 17.0);
            float width = 0.05 * arc * life;
            float radius = 0.22 + seed.y * 0.2 + sin(angle * 3.0 + seed.x * 9.0 + flow) * 0.022;
            float off = abs(length(from) - radius);
            cover = max(cover, step(0.004, width) * (1.0 - smoothstep(width - 0.008, width + 0.008, off)));
        }
    return cover;
}

vec3 paint(vec3 colour, vec2 at) {
    float patches = sin(at.x * 0.62 + sin(at.y * 0.81) * 1.7) + sin(at.y * 0.74 + sin(at.x * 0.53) * 1.3);
    colour = mix(colour, colour * vec3(1.07, 1.06, 1.02), smoothstep(0.55, 0.6, patches));
    colour = mix(colour, colour * vec3(0.93, 0.9, 0.9), smoothstep(0.95, 1.0, -patches));
    vec2 bent = at * 0.9;
    vec2 cell = floor(bent);
    vec2 seed = scatter(cell);
    if (seed.x > 0.45) {
        vec2 from = bent - (cell + 0.3 + scatter(cell + 17.0) * 0.4);
        from.y *= 1.9;
        float arc = smoothstep(0.2, 0.9, -from.y / max(length(from), 0.001));
        float width = 0.035 * arc;
        float stroke = step(0.004, width) *
                       (1.0 - smoothstep(width - 0.008, width + 0.008, abs(length(from) - 0.16 - seed.y * 0.1)));
        colour = mix(colour, colour * 1.1 + vec3(0.03), stroke);
    }
    return colour;
}

float landDistance(vec2 inside) {
    float near = 9.0;
    if (shore.x > 0.5) near = min(near, inside.x);
    if (shore.y > 0.5) near = min(near, 1.0 - inside.x);
    if (shore.z > 0.5) near = min(near, inside.y);
    if (shore.w > 0.5) near = min(near, 1.0 - inside.y);
    if (corner.x > 0.5) near = min(near, length(inside));
    if (corner.y > 0.5) near = min(near, length(inside - vec2(1.0, 0.0)));
    if (corner.z > 0.5) near = min(near, length(inside - vec2(0.0, 1.0)));
    if (corner.w > 0.5) near = min(near, length(inside - vec2(1.0, 1.0)));
    return near;
}
void main() {
    if (outline > 0.0) {
        finalColor = vec4(0.07, 0.05, 0.09, 1.0);
        return;
    }
    vec4 material = colDiffuse;
    if (linearColor == 1) material.rgb = pow(material.rgb, vec3(1.0 / 2.2));
    vec4 texel = texture(texture0, uv);
    if (texel.a < 0.5) discard;
    vec4 base = vec4(texel.rgb * material.rgb * shade.rgb, material.a);
    float high = max(base.r, max(base.g, base.b));
    float low = min(base.r, min(base.g, base.b));
    if (recolor.a > 0.0 && high > 0.15 && (high - low) / high > 0.2)
        base.rgb = mix(base.rgb, recolor.rgb * clamp(0.55 + high * 0.8, 0.0, 1.05), recolor.a);
    float sun = max(dot(normalize(normal), normalize(vec3(0.5, 0.8, 0.35))), 0.0);
    float band = smoothstep(0.34, 0.38, sun);
    vec3 light = mix(vec3(0.66, 0.66, 0.86), vec3(1.0, 0.98, 0.93), band);
    float cold = snow;
    if (painted == 1 && normal.y > 0.5) {
        vec4 reach = vec4(world.x - fringeBox.x, fringeBox.z - world.x, world.z - fringeBox.y, fringeBox.w - world.z);
        float ragged = sin(world.x * 2.3 + sin(world.z * 1.7) * 1.5) * 0.6 + sin(world.z * 2.9 + sin(world.x * 1.9)) * 0.6;
        for (int side = 0; side < 4; ++side) {
            float near = fringeColor[side].a * 0.5 * clamp(1.0 - max(reach[side] + ragged, 0.0) / 6.0, 0.0, 1.0);
            if (world.y < 0.07) base.rgb = mix(base.rgb, fringeColor[side].rgb, near);
            cold = mix(cold, fringeSnow[side], near);
        }
    }
    if (painted == 1 && normal.y > 0.9 && world.y < 0.07) base.rgb = paint(base.rgb, world.xz);
    if (cold > 0.0 && painted == 1 && normal.y > 0.5) {
        float drift = sin(world.x * 1.7 + sin(world.z * 1.3) * 1.8) + sin(world.z * 2.1 + sin(world.x * 0.9) * 1.4);
        vec3 cover = mix(vec3(0.76, 0.82, 0.94), vec3(0.87, 0.9, 0.97), smoothstep(-0.3, 0.3, drift));
        base.rgb = mix(base.rgb, cover, cold * (0.9 + 0.08 * smoothstep(-1.2, 0.2, drift)));
    }
    vec3 tone = base.rgb * light;
    if (flow > 0.0 && normal.y > 0.5) {
        vec2 at = world.xz;
        float patches = sin(at.x * 1.3 + sin(at.y * 1.1 + flow * 0.4) * 1.6) + sin(at.y * 1.7 - flow * 0.35);
        tone = mix(base.rgb, base.rgb * 1.14 + vec3(0.0, 0.03, 0.02), smoothstep(0.5, 0.56, patches));
        tone = mix(tone, base.rgb * vec3(0.62, 0.72, 0.86), foam(at + vec2(0.09, -0.11)) * 0.85);
        tone = mix(tone, vec3(0.94, 0.99, 1.0), foam(at));
        float near = landDistance(fract(at + 0.5));
        float ripple = sin((at.x + at.y) * 9.0 + flow * 2.2) * 0.022 + sin((at.x - at.y) * 13.0 - flow * 1.7) * 0.012;
        float edge = 1.0 - smoothstep(0.1, 0.12, near + ripple);
        float pulse = 0.25 + sin(flow * 1.5) * 0.04;
        float ring = 1.0 - smoothstep(0.02, 0.035, abs(near - ripple * 1.5 - pulse));
        ring *= smoothstep(-0.2, 0.2, sin((at.x - at.y) * 6.0 + flow));
        tone = mix(tone, vec3(0.94, 0.99, 1.0), max(edge, ring));
    }
    float haze = clamp((length(world.xz) - 60.0) / 80.0, 0.0, 0.25);
    finalColor = vec4(mix(tone, vec3(0.72, 0.88, 0.97), haze), base.a);
})";

nlohmann::json readJson(const std::filesystem::path& file) {
    std::ifstream stream(file);
    if (!stream) throw std::runtime_error("cannot open " + file.string());
    return nlohmann::json::parse(stream);
}

Color parseColor(const std::string& hex) {
    const auto value = static_cast<unsigned int>(std::stoul(hex.substr(1), nullptr, 16));
    return GetColor((value << 8U) | 0xFFU);
}

}

MeshModel::MeshModel(const std::filesystem::path& file, const Shader& shader) {
    if (!std::filesystem::exists(file)) throw std::runtime_error("missing model " + file.string());
    model_ = LoadModel(file.string().c_str());
    for (int i = 0; i < model_.materialCount; ++i) model_.materials[i].shader = shader;
}

MeshModel::MeshModel(MeshModel&& other) noexcept : model_(std::exchange(other.model_, Model{})) {}

MeshModel::~MeshModel() {
    if (model_.meshCount == 0) return;
    for (int i = 0; i < model_.materialCount; ++i)
        model_.materials[i].shader = Shader{rlGetShaderIdDefault(), rlGetShaderLocsDefault()};
    UnloadModel(model_);
}

Assets::Assets(const std::filesystem::path& root) : root_(root) {
    shader_ = LoadShaderFromMemory(kVertex, kFragment);
    linearLocation_ = GetShaderLocation(shader_, "linearColor");
    recolorLocation_ = GetShaderLocation(shader_, "recolor");
    motionLocation_ = GetShaderLocation(shader_, "motion");
    pivotLocation_ = GetShaderLocation(shader_, "pivot");
    flowLocation_ = GetShaderLocation(shader_, "flow");
    shoreLocation_ = GetShaderLocation(shader_, "shore");
    cornerLocation_ = GetShaderLocation(shader_, "corner");
    paintedLocation_ = GetShaderLocation(shader_, "painted");
    snowLocation_ = GetShaderLocation(shader_, "snow");
    fringeBoxLocation_ = GetShaderLocation(shader_, "fringeBox");
    fringeColorLocation_ = GetShaderLocation(shader_, "fringeColor");
    fringeSnowLocation_ = GetShaderLocation(shader_, "fringeSnow");
    outlineLocation_ = GetShaderLocation(shader_, "outline");
    for (const std::string group : {"species", "tiles", "props"}) {
        const auto document = readJson(root / "bindings" / (group + ".json"));
        const auto& templates = document.value("templates", nlohmann::json::object());
        for (const auto& [id, entry] : document.at("bindings").items()) {
            Visual visual;
            visual.scale = entry.value("scale", 1.0F);
            if (!entry.contains("model") && !entry.contains("parts") && !entry.contains("template")) {
                visual.animated = Animated{{}, entry.at("height").get<float>(), std::nullopt};
                groups_[group].emplace(id, std::move(visual));
                continue;
            }
            if (entry.contains("model")) {
                Animated animated{entry.at("model").get<std::string>(), entry.value("height", 1.0F), std::nullopt};
                if (entry.contains("color")) animated.color = parseColor(entry.at("color").get<std::string>());
                rigged(animated.file);
                visual.animated = std::move(animated);
                groups_[group].emplace(id, std::move(visual));
                continue;
            }
            const auto& parts = entry.contains("template")
                                    ? templates.at(entry.at("template").get<std::string>())
                                    : entry.at("parts");
            const auto& colors = entry.value("colors", nlohmann::json::object());
            for (const auto& part : parts) {
                Part loaded;
                loaded.file = part.at("model").get<std::string>();
                std::string color = part.value("color", std::string("#ffffff"));
                if (color.front() != '#') color = colors.at(color).get<std::string>();
                loaded.color = parseColor(color);
                if (!models_.contains(loaded.file))
                    models_.emplace(loaded.file, MeshModel(root / loaded.file, shader_));
                visual.parts.push_back(std::move(loaded));
            }
            groups_[group].emplace(id, std::move(visual));
        }
        if (group == "species") {
            loadUserModels(root);
            std::erase_if(groups_[group], [](const auto& entry) {
                return entry.second.animated && entry.second.animated->file.empty();
            });
        }
        if (!groups_[group].contains("default"))
            throw std::runtime_error(group + ".json needs a \"default\" binding");
    }
    const auto typeDocument = readJson(root / "bindings" / "types.json");
    for (const auto& [id, color] : typeDocument.at("bindings").items())
        types_.emplace(id, parseColor(color.get<std::string>()));
    for (const auto& [id, entry] : readJson(root / "themes.json").items()) {
        Theme theme;
        theme.tree = entry.value("tree", theme.tree);
        theme.fringe = entry.value("fringe", theme.fringe);
        theme.backdrop = entry.value("backdrop", theme.backdrop);
        theme.surround = entry.value("surround", theme.surround);
        theme.base = entry.value("base", theme.base);
        theme.tiles = entry.value("tiles", theme.tiles);
        theme.dark = entry.value("dark", theme.dark);
        theme.snow = entry.value("snow", theme.snow);
        theme.frozen = entry.value("frozen", theme.frozen);
        themes_.emplace(id, std::move(theme));
    }
    if (!themes_.contains("default")) throw std::runtime_error("themes.json needs a \"default\" theme");
}

const Theme& Assets::theme(const std::string& mapId) const {
    const auto found = themes_.find(mapId);
    return found == themes_.end() ? themes_.at("default") : found->second;
}

void Assets::loadUserModels(const std::filesystem::path& root) {
    const auto directory = root / "models" / "pokemon";
    if (!std::filesystem::is_directory(directory)) return;
    constexpr std::array<std::string_view, 5> kFormats{".glb", ".gltf", ".iqm", ".m3d", ".obj"};
    auto& species = groups_["species"];
    for (const auto& entry : std::filesystem::directory_iterator(directory)) {
        const std::string extension = entry.path().extension().string();
        if (std::ranges::find(kFormats, extension) == kFormats.end()) continue;
        const std::string id = entry.path().stem().string();
        const auto bound = species.find(id);
        const float height =
            bound != species.end() && bound->second.animated ? bound->second.animated->height : 1.0F;
        Visual visual;
        visual.animated = Animated{entry.path().lexically_relative(root).generic_string(), height, std::nullopt};
        visual.user = true;
        species.insert_or_assign(id, std::move(visual));
    }
}

const RiggedModel& Assets::rigged(const std::string& file) const {
    auto found = rigged_.find(file);
    if (found == rigged_.end())
        found = rigged_.emplace(file, std::make_unique<RiggedModel>(root_ / file, shader_)).first;
    return *found->second;
}

bool Assets::hasUserModel(const std::string& speciesId) const {
    const auto& species = groups_.at("species");
    const auto found = species.find(speciesId);
    return found != species.end() && found->second.user;
}

Assets::~Assets() {
    models_.clear();
    rigged_.clear();
    UnloadShader(shader_);
}

const Visual& Assets::visual(const std::string& group, const std::string& id) const {
    const auto& entries = groups_.at(group);
    const auto found = entries.find(id);
    return found != entries.end() ? found->second : entries.at("default");
}

void Assets::upload(int location, const Vector4& value, std::optional<Vector4>& last) const {
    if (last && last->x == value.x && last->y == value.y && last->z == value.z && last->w == value.w) return;
    SetShaderValue(shader_, location, &value, SHADER_UNIFORM_VEC4);
    last = value;
}

void Assets::shade(bool linear, const std::optional<Color>& recolor) const {
    const int flag = linear ? 1 : 0;
    const Color color = recolor.value_or(BLANK);
    const Vector4 value{color.r / 255.0F, color.g / 255.0F, color.b / 255.0F, recolor ? 0.85F : 0.0F};
    if (linear_ != flag) SetShaderValue(shader_, linearLocation_, &flag, SHADER_UNIFORM_INT);
    linear_ = flag;
    upload(recolorLocation_, value, recolor_);
    wobble({}, {});
}

void Assets::flow(float seconds, const Vector4& shore, const Vector4& corner) const {
    const float value = seconds + 1.0F;
    SetShaderValue(shader_, shoreLocation_, &shore, SHADER_UNIFORM_VEC4);
    SetShaderValue(shader_, cornerLocation_, &corner, SHADER_UNIFORM_VEC4);
    SetShaderValue(shader_, flowLocation_, &value, SHADER_UNIFORM_FLOAT);
}

void Assets::painted(bool enabled) const {
    const int value = enabled ? 1 : 0;
    SetShaderValue(shader_, paintedLocation_, &value, SHADER_UNIFORM_INT);
}

void Assets::snow(float amount) const {
    snow_ = amount;
    SetShaderValue(shader_, snowLocation_, &amount, SHADER_UNIFORM_FLOAT);
}

void Assets::fringe(const Vector4& box, const std::array<Vector4, 4>& colors, const Vector4& snow) const {
    SetShaderValue(shader_, fringeBoxLocation_, &box, SHADER_UNIFORM_VEC4);
    SetShaderValueV(shader_, fringeColorLocation_, colors.data(), SHADER_UNIFORM_VEC4, 4);
    SetShaderValue(shader_, fringeSnowLocation_, &snow, SHADER_UNIFORM_VEC4);
}

Color Assets::colorOf(const std::string& group, const std::string& id) const {
    const Visual& found = visual(group, id);
    return found.parts.empty() ? WHITE : found.parts.front().color;
}

void Assets::outlined(float width) const {
    SetShaderValue(shader_, outlineLocation_, &width, SHADER_UNIFORM_FLOAT);
}

float Assets::heightOf(const std::string& group, const std::string& id) const {
    const Visual& found = visual(group, id);
    return found.animated ? found.animated->height : 1.0F;
}

void Assets::still() const {
    const float value = 0.0F;
    SetShaderValue(shader_, flowLocation_, &value, SHADER_UNIFORM_FLOAT);
}

void Assets::wobble(const Vector4& motion, const Vector4& pivot) const {
    upload(motionLocation_, motion, motion_);
    upload(pivotLocation_, pivot, pivot_);
}

bool Assets::animates(const std::string& group, const std::string& id, Action action) const {
    const Visual& found = visual(group, id);
    return found.animated && rigged(found.animated->file).animates(action);
}

void Assets::draw(const std::string& group, const std::string& id, Vector3 position, float yaw, Vector3 scale,
                  Color tint, Pose pose) const {
    const Visual& found = visual(group, id);
    if (found.animated) {
        const RiggedModel& model = rigged(found.animated->file);
        model.pose(pose.action, pose.seconds);
        const float size = found.animated->height / model.extent();
        const Vector3 factor = Vector3Scale(scale, size);
        const Vector3 shift = Vector3RotateByAxisAngle(Vector3Multiply(model.anchor(), factor), {0.0F, 1.0F, 0.0F},
                                                       yaw * DEG2RAD);
        shade(true, found.animated->color);
        if (!model.animated() && pose.action != Action::Faint) {
            const Vector4 motion{pose.seconds, pose.action == Action::Attack ? 0.06F : 0.028F,
                                 pose.airborne ? 0.42F : 0.05F, pose.airborne ? 9.0F : 2.6F};
            const Vector3 anchor = model.anchor();
            wobble(motion, {anchor.x, anchor.y, anchor.z, model.extent()});
        }
        DrawModelEx(model.get(), Vector3Subtract(position, shift), {0.0F, 1.0F, 0.0F}, yaw, factor, tint);
        return;
    }
    shade(false, std::nullopt);
    const Vector3 size = Vector3Scale(scale, found.scale);
    for (const Part& part : found.parts)
        DrawModelEx(models_.at(part.file).get(), position, {0.0F, 1.0F, 0.0F}, yaw, size,
                    ColorTint(part.color, tint));
}

Color Assets::typeColor(const std::string& typeId) const {
    const auto found = types_.find(typeId);
    return found != types_.end() ? found->second : LIGHTGRAY;
}

}
