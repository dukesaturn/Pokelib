#include "engine/Characters.hpp"

#include <cmath>
#include <fstream>
#include <stdexcept>

#include <nlohmann/json.hpp>
#include <rlgl.h>

namespace game::engine {
namespace {

constexpr float kScale = 1.38F;
constexpr float kHip = 0.19F;
constexpr float kShoulder = 0.35F;
constexpr float kLegSwing = 34.0F;
constexpr float kArmSwing = 42.0F;
constexpr float kOutline = 0.017F;
constexpr float kNeck = 0.41F;
constexpr float kHeadDrop = 0.31F;
constexpr float kChinUp = -13.0F;
constexpr Color kEyes{34, 28, 40, 255};

Color parse(const std::string& hex) {
    if (hex.size() != 7 || hex.front() != '#') throw std::runtime_error("invalid color " + hex);
    const auto value = static_cast<unsigned int>(std::stoul(hex.substr(1), nullptr, 16));
    return GetColor((value << 8U) | 0xFFU);
}

std::optional<Color> optionalColor(const nlohmann::json& entry, const char* key) {
    if (!entry.contains(key)) return std::nullopt;
    return parse(entry.at(key).get<std::string>());
}

}

Characters::Characters(const std::filesystem::path& root, const Assets& assets) {
    for (const std::string name :
         {"head", "eyes", "glints", "hair_short", "hair_long", "hair_bun", "hair_bald", "hair_cap", "cap",
          "cap_front", "cap_emblem", "torso", "vest", "collar", "belt", "coat", "backpack", "straps", "sleeve",
          "hand", "leg", "shoe"})
        parts_.emplace(name, MeshModel(root / "models" / "characters" / (name + ".obj"), assets.meshShader()));
    load(root / "bindings" / "characters.json");
    if (!looks_.contains("default")) throw std::runtime_error("characters.json needs a \"default\" binding");
}

void Characters::load(const std::filesystem::path& file) {
    std::ifstream stream(file);
    if (!stream) throw std::runtime_error("cannot open " + file.string());
    const auto document = nlohmann::json::parse(stream);
    for (const auto& [id, entry] : document.at("bindings").items()) {
        const auto color = [&](const char* key) { return parse(entry.at(key).get<std::string>()); };
        Look look;
        look.hair = "hair_" + entry.at("hair").get<std::string>();
        if (!parts_.contains(look.hair)) throw std::runtime_error("unknown hair style of " + id);
        look.skin = color("skin");
        look.hairColor = color("hairColor");
        look.shirt = color("shirt");
        look.sleeves = color("sleeves");
        look.pants = color("pants");
        look.shoes = color("shoes");
        look.cap = optionalColor(entry, "cap");
        look.capFront = optionalColor(entry, "capFront");
        look.emblem = optionalColor(entry, "emblem");
        look.vest = optionalColor(entry, "vest");
        look.coat = optionalColor(entry, "coat");
        look.collar = optionalColor(entry, "collar");
        look.bag = optionalColor(entry, "bag");
        looks_.insert_or_assign(id, std::move(look));
    }
}

void Characters::part(const std::string& name, Color color) const {
    DrawModel(parts_.at(name).get(), {0.0F, 0.0F, 0.0F}, 1.0F, color);
}

void Characters::body(const Look& look, float stride) const {
    const float swing = std::sin(stride);
    const float bob = std::abs(std::cos(stride)) * std::abs(swing) * 0.08F;

    rlPushMatrix();
    for (const float side : {-1.0F, 1.0F}) {
        rlPushMatrix();
        rlTranslatef(side * 0.1F, kHip, 0.0F);
        rlRotatef(side * swing * kLegSwing, 1.0F, 0.0F, 0.0F);
        part("leg", look.pants);
        part("shoe", look.shoes);
        rlPopMatrix();
    }

    rlTranslatef(0.0F, bob, 0.0F);
    for (const float side : {-1.0F, 1.0F}) {
        rlPushMatrix();
        rlTranslatef(side * 0.23F, kShoulder, 0.0F);
        rlRotatef(side * 34.0F, 0.0F, 0.0F, 1.0F);
        rlRotatef(-side * swing * kArmSwing, 1.0F, 0.0F, 0.0F);
        part("sleeve", look.sleeves);
        part("hand", look.skin);
        rlPopMatrix();
    }

    part("torso", look.shirt);
    if (look.coat) part("coat", *look.coat);
    else part("belt", look.pants);
    if (look.vest) part("vest", *look.vest);
    if (look.collar) part("collar", *look.collar);
    if (look.bag) {
        part("backpack", *look.bag);
        part("straps", *look.bag);
    }
    rlTranslatef(0.0F, kNeck, 0.0F);
    rlRotatef(kChinUp, 1.0F, 0.0F, 0.0F);
    rlTranslatef(0.0F, -kNeck - kHeadDrop, 0.0F);
    part("head", look.skin);
    part("eyes", kEyes);
    part("glints", WHITE);
    part(look.hair, look.hairColor);
    if (look.cap) {
        part("cap", *look.cap);
        if (look.capFront) part("cap_front", *look.capFront);
        if (look.emblem) part("cap_emblem", *look.emblem);
    }
    rlPopMatrix();
}

void Characters::draw(const std::string& id, Vector3 feet, float yaw, float stride, const Assets& assets) const {
    const auto found = looks_.find(id);
    const Look& look = found != looks_.end() ? found->second : looks_.at("default");
    assets.prepareMeshes();

    rlPushMatrix();
    rlTranslatef(feet.x, feet.y, feet.z);
    rlRotatef(yaw, 0.0F, 1.0F, 0.0F);
    rlScalef(kScale, kScale, kScale);

    rlSetCullFace(RL_CULL_FACE_FRONT);
    assets.outlined(kOutline);
    body(look, stride);
    assets.outlined(0.0F);
    rlSetCullFace(RL_CULL_FACE_BACK);
    body(look, stride);
    rlPopMatrix();
}

}
