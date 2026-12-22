#include "engine/ArenaRenderer.hpp"

#include <algorithm>
#include <array>
#include <cmath>

#include <raymath.h>
#include <rlgl.h>

#include "engine/Effects.hpp"
#include "engine/InteriorRenderer.hpp"
#include "engine/RoomDecor.hpp"
#include "engine/Shapes.hpp"
#include "engine/Terrain.hpp"

namespace game::engine {
namespace {

constexpr float kIntroSeconds = 2.4F;
constexpr float kGrowSeconds = 0.35F;

bool indoorArena(const logic::WorldView& place) {
    return place.interior && (place.roomKind == "gym" || place.roomKind == "hall");
}

Vector3 placeOf(int side, int slot) {
    const float x = (static_cast<float>(slot) - 0.5F) * 3.4F + (side == 0 ? -0.9F : 0.9F);
    return {x, 0.07F, side == 0 ? 2.6F : -2.8F};
}

Vector3 foeOf(const logic::BattleView& view, int side, int slot) {
    Vector3 sum{};
    int count = 0;
    for (const auto& fighter : view.fighters) {
        if (fighter.side == side || fighter.fainted) continue;
        sum = Vector3Add(sum, placeOf(fighter.side, fighter.slot));
        ++count;
    }
    if (count == 0) return placeOf(1 - side, slot);
    return Vector3Scale(sum, 1.0F / static_cast<float>(count));
}

bool matches(const std::optional<logic::PulseView>& pulse, const logic::FighterView& fighter) {
    return pulse && pulse->side == fighter.side && pulse->slot == fighter.slot;
}

Vector3 ballFlight(Vector3 to, int side, float progress) {
    const float away = side == 0 ? 1.0F : -1.0F;
    const Vector3 from{to.x - away * 2.5F, 1.2F, to.z + away * 2.5F};
    Vector3 at = Vector3Lerp(from, {to.x, 0.35F, to.z}, progress);
    at.y += std::sin(progress * PI) * 1.8F;
    return at;
}

void crowd(float time) {
    constexpr std::array<Color, 7> kShirts{{{236, 108, 76, 255}, {96, 160, 220, 255}, {244, 204, 92, 255},
                                            {140, 200, 120, 255}, {214, 120, 190, 255}, {230, 224, 210, 255},
                                            {120, 110, 170, 255}}};
    constexpr std::array<std::pair<float, float>, 3> kRows{{{12.3F, 1.7F}, {14.1F, 2.8F}, {15.9F, 3.9F}}};
    for (int row = 0; row < static_cast<int>(kRows.size()); ++row) {
        const auto [radius, height] = kRows[static_cast<std::size_t>(row)];
        const int seats = 110 + row * 14;
        for (int seat = 0; seat < seats; ++seat) {
            const float angle = static_cast<float>(seat) / static_cast<float>(seats) * 2.0F * PI;
            const Vector3 at{std::cos(angle) * radius, height - 0.3F, std::sin(angle) * radius};
            if (at.z > 6.0F || scatter(seat, row, 5) < 0.12F) continue;
            const float jump = std::max(0.0F, std::sin(time * 3.0F + scatter(seat, row, 6) * 20.0F) - 0.6F) * 0.35F;
            const Color shirt =
                kShirts[static_cast<std::size_t>(scatter(seat, row, 7) * static_cast<float>(kShirts.size()))];
            DrawCube({at.x, at.y + 0.25F + jump, at.z}, 0.34F, 0.5F, 0.34F, shirt);
            DrawCube({at.x, at.y + 0.65F + jump, at.z}, 0.24F, 0.24F, 0.24F,
                     ColorLerp(Color{240, 190, 150, 255}, Color{120, 80, 60, 255}, scatter(seat, row, 8)));
        }
    }
}

}

Camera3D ArenaRenderer::direct(const logic::BattleView& view, const logic::ArenaCamera& settings, float seconds,
                               float time) {
    const float sway = std::sin(time * 0.3F) * settings.sway;
    Vector3 eye{settings.x + sway, settings.y, settings.z};
    Vector3 focus{0.0F, 0.5F, -0.5F};
    if (view.attack && view.attack->age < 0.7F) {
        const Vector3 actor = placeOf(view.attack->side, view.attack->slot);
        if (view.attack->side == 0) {
            eye = {actor.x * 0.5F + 3.4F, settings.y * 0.66F, settings.z * 0.82F};
            focus = {actor.x * 0.4F, 0.7F, -1.2F};
        } else {
            eye = {settings.x * 1.2F, settings.y * 0.72F, settings.z * 0.72F};
            focus = {actor.x * 0.4F, 0.7F, 0.2F};
        }
    }
    if (age_ == 0.0F) {
        eye_ = eye;
        focus_ = focus;
    }
    age_ += seconds;
    const float blend = std::min(1.0F, seconds * 3.5F);
    eye_ = Vector3Lerp(eye_, eye, blend);
    focus_ = Vector3Lerp(focus_, focus, blend);

    Vector3 position = eye_;
    if (age_ < kIntroSeconds) {
        const float left = 1.0F - age_ / kIntroSeconds;
        const float eased = left * left;
        position = Vector3RotateByAxisAngle(eye_, {0.0F, 1.0F, 0.0F}, -1.3F * eased);
        position.y += 4.0F * eased;
        position = Vector3Scale(position, 1.0F + 0.25F * eased);
    }
    return {position, focus_, {0.0F, 1.0F, 0.0F}, settings.fov, CAMERA_PERSPECTIVE};
}

void ArenaRenderer::stadium(const Assets& assets, float time) const {
    DrawPlane({0.0F, -0.35F, 0.0F}, {200.0F, 200.0F}, Color{120, 72, 72, 255});
    assets.draw("props", "arena_floor", {0.0F, -0.3F, 0.0F});
    assets.draw("props", "stands", {0.0F, -0.3F, 0.0F});
    for (int i = 0; i < 12; ++i) {
        const float angle = (static_cast<float>(i) + 0.5F) / 12.0F * 2.0F * PI;
        const Vector3 at{std::cos(angle) * 18.2F, -0.3F, std::sin(angle) * 18.2F};
        if (at.z > 6.0F) continue;
        assets.draw("props", "pillar", at);
    }
    for (int i = 0; i < 7; ++i) {
        const float angle = PI + static_cast<float>(i + 1) / 8.0F * PI;
        const Vector3 at{std::cos(angle) * 10.9F, 1.6F + std::sin(time * 1.6F + static_cast<float>(i)) * 0.05F,
                         std::sin(angle) * 10.9F};
        assets.draw("props", "banner", at, 90.0F - angle * RAD2DEG + 180.0F);
    }
    crowd(time);
}

void ArenaRenderer::room(const logic::WorldView& place, const Assets& assets) const {
    DrawPlane({0.0F, -0.35F, 0.0F}, {200.0F, 200.0F}, Color{52, 34, 44, 255});
    for (int z = -8; z <= 11; ++z)
        for (int x = -10; x <= 10; ++x) {
            const Vector3 at{static_cast<float>(x), 0.0F, static_cast<float>(z)};
            if (z == -8 || std::abs(x) == 10) {
                assets.draw("tiles", "wall", at);
                if (z == -8) assets.draw("tiles", "wall", {at.x, 1.0F, at.z});
                continue;
            }
            const Color tint = (x + z) % 2 == 0 ? WHITE : Color{232, 226, 222, 255};
            assets.draw("tiles", "floor", at, 0.0F, {1.0F, 1.0F, 1.0F}, tint);
        }
    for (int x = -7; x <= 7; x += 7) assets.draw("props", "window", {static_cast<float>(x), 0.4F, -7.47F});

    const auto pieces = furnitureFor(place.roomKind);
    for (int i = 0; i < 7; ++i) {
        const Vector3 at{-7.5F + static_cast<float>(i) * 2.5F, 0.0F, -6.4F};
        drawShadow(at, 0.8F);
        assets.draw("props", pieces[static_cast<std::size_t>(i) % pieces.size()], at, 0.0F, {1.6F, 1.3F, 1.2F});
    }
    for (int i = 0; i < 3; ++i)
        for (const float x : {-8.4F, 8.4F}) {
            const Vector3 at{x, 0.0F, -3.0F + static_cast<float>(i) * 3.5F};
            drawShadow(at, 0.7F);
            assets.draw("props", pieces[static_cast<std::size_t>(i + 1) % pieces.size()], at, x < 0 ? 90.0F : -90.0F,
                        {1.4F, 1.2F, 1.0F});
        }
}

bool atSea(const logic::WorldView& place) {
    if (place.interior || place.player.x < 0 || place.player.y < 0 || place.player.x >= place.width ||
        place.player.y >= place.height)
        return false;
    return place.tiles[static_cast<std::size_t>(place.player.y * place.width + place.player.x)] == "water";
}

logic::WorldView flooded(const logic::WorldView& place, const Clearing& area) {
    logic::WorldView sea = place;
    const auto within = [&area](int x, int y) {
        const auto column = static_cast<float>(x);
        const auto row = static_cast<float>(y);
        return column > area.left && column < area.right && row > area.back && row < area.front;
    };
    for (int y = 0; y < sea.height; ++y)
        for (int x = 0; x < sea.width; ++x)
            if (within(x, y)) sea.tiles[static_cast<std::size_t>(y * sea.width + x)] = "water";
    std::erase_if(sea.buildings, [&area](const logic::BuildingView& building) {
        return static_cast<float>(building.x + building.width) > area.left &&
               static_cast<float>(building.x) < area.right &&
               static_cast<float>(building.y + building.height) > area.back &&
               static_cast<float>(building.y) < area.front;
    });
    sea.neighbors.clear();
    return sea;
}

void ArenaRenderer::field(const logic::WorldView& place, const Assets& assets, const Facades& facades,
                          float time) const {
    const auto x = static_cast<float>(place.player.x);
    const auto y = static_cast<float>(place.player.y);
    const Clearing clearing{x - 5.5F, y - 5.5F, x + 8.5F, y + 14.0F};
    rlPushMatrix();
    rlTranslatef(-x, 0.04F, -y);
    if (atSea(place)) drawOutdoors(flooded(place, clearing), assets, facades, {x, 0.0F, y}, time);
    else drawOutdoors(place, assets, facades, {x, 0.0F, y}, time, clearing);
    rlPopMatrix();
}

void ArenaRenderer::fighters(const logic::BattleView& view, const Assets& assets, Sprites& sprites,
                             float time, bool sea) const {
    for (const auto& fighter : view.fighters) {
        Vector3 at = placeOf(fighter.side, fighter.slot);
        float ground = 0.0F;
        if (sea) {
            const float bob = std::sin(time * 1.8F + static_cast<float>(fighter.side * 2 + fighter.slot) * 1.3F) * 0.05F;
            if (fighter.aquatic) {
                at.y += bob - 0.22F;
            } else {
                DrawCylinder({at.x, bob - 0.14F, at.z}, 1.15F, 1.25F, 0.24F, 28, Color{34, 32, 42, 255});
                DrawCylinderWires({at.x, bob - 0.14F, at.z}, 1.15F, 1.25F, 0.24F, 28, Color{12, 10, 18, 255});
                ground = bob + 0.1F;
                at.y += ground;
            }
        }
        const float toFoe = fighter.side == 0 ? -1.0F : 1.0F;
        const Vector3 aim = Vector3Normalize(Vector3Subtract(foeOf(view, fighter.side, fighter.slot), at));
        const float yaw = std::atan2(aim.x, aim.z) * RAD2DEG;
        Color tint = WHITE;
        Vector3 scale{1.35F, 1.35F, 1.35F};
        const float offset = static_cast<float>(fighter.side * 2 + fighter.slot) * 0.37F;
        Pose pose{Action::Idle, time + offset, fighter.airborne};
        float attack = 0.0F;
        float hurt = 0.0F;
        if (matches(view.attack, fighter)) {
            attack = std::sin(std::min(1.0F, view.attack->age * 2.5F) * PI);
            at = Vector3Add(at, Vector3Scale(aim, attack));
            pose = {Action::Attack, view.attack->age * 1.5F, fighter.airborne};
        }
        if (matches(view.hit, fighter)) {
            hurt = std::max(0.0F, 1.0F - view.hit->age * 1.8F);
            at.x += std::sin(view.hit->age * 60.0F) * 0.15F;
            pose = {Action::Hit, view.hit->age, fighter.airborne};
            tint = static_cast<int>(view.hit->age * 16.0F) % 2 == 0 ? Color{255, 120, 120, 255} : WHITE;
        }
        if (fighter.fainted) {
            pose = {Action::Faint, fighter.faintedFor, false};
            tint = Color{150, 140, 160, 255};
        }
        const bool clips = assets.animates("species", fighter.species,
                                           fighter.fainted ? Action::Faint : Action::Attack);
        float lean = 0.0F;
        float roll = 0.0F;
        Vector3 lift{};
        if (!clips) {
            if (fighter.fainted) {
                const float fall = std::min(1.0F, fighter.faintedFor / 0.7F);
                roll = (fighter.slot == 0 ? 82.0F : -82.0F) * fall * fall;
                lift.y = 0.3F * fall;
            } else {
                if (fighter.airborne) lift.y = 0.45F + std::sin((time + offset) * 2.4F) * 0.14F;
                lift.y += attack * 0.55F;
                lean = toFoe * (attack * 24.0F - hurt * 20.0F);
                scale = {scale.x * (1.0F + hurt * 0.12F), scale.y * (1.0F - hurt * 0.16F),
                         scale.z * (1.0F + hurt * 0.12F)};
            }
        }
        const bool fromBall = view.fromBall(fighter.side);
        float grown = 1.0F;
        if (fromBall && !fighter.fainted) {
            if (fighter.onField < logic::kBallThrowSeconds) {
                const float progress = fighter.onField / logic::kBallThrowSeconds;
                drawBall(ballFlight(at, fighter.side, progress), progress * 720.0F);
                continue;
            }
            const float opened = std::min(1.0F, (fighter.onField - logic::kBallThrowSeconds) / kGrowSeconds);
            grown = std::max(0.05F, opened * opened * (3.0F - 2.0F * opened));
            if (opened < 1.0F) drawBurst({at.x, ground + 0.6F, at.z}, opened);
            scale = Vector3Scale(scale, grown);
        }
        if (!sea || !fighter.aquatic) drawShadow({at.x, ground + 0.06F, at.z}, 0.85F * grown);
        if (matches(view.acting, fighter) || matches(view.target, fighter)) {
            const Color ring = matches(view.target, fighter) ? Color{255, 70, 70, 255} : GOLD;
            const float radius = 1.05F + std::sin(time * 6.0F) * 0.08F;
            for (float inner = 0.0F; inner < 0.1F; inner += 0.025F)
                DrawCircle3D({at.x, ground + 0.09F, at.z}, radius - inner, {1.0F, 0.0F, 0.0F}, 90.0F, ring);
        }
        if (!assets.hasUserModel(fighter.species) &&
            sprites.addCreature(fighter.species, fighter.side == 0, at, fighter.fainted ? 0.2F : grown, tint))
            continue;
        const float arrived = fromBall ? 1.0F : std::min(1.0F, fighter.onField / 0.45F);
        const float missing = (1.0F - arrived) * (1.0F - arrived);
        at.z -= 9.0F * missing;
        rlPushMatrix();
        rlTranslatef(at.x + lift.x, at.y + lift.y, at.z + lift.z);
        rlRotatef(lean, 1.0F, 0.0F, 0.0F);
        rlRotatef(roll, 0.0F, 0.0F, 1.0F);
        assets.draw("species", fighter.species, {0.0F, 0.0F, 0.0F}, yaw, scale, tint,
                    pose);
        rlPopMatrix();
    }
}

Camera3D ArenaRenderer::draw(const logic::BattleView& view, const logic::ArenaCamera& settings, const logic::WorldView& place,
                         const Assets& assets, const Facades& facades, Sprites& sprites, float seconds, float time) {
    Camera3D camera = direct(view, settings, seconds, time);
    const float settling = std::clamp((logic::kIntroSeconds - view.introAge) / 1.6F, 0.0F, 1.0F);
    camera.fovy += 22.0F * settling * settling;
    if (!place.interior) camera.position.y = 0.5F + (camera.position.y - 0.5F) * 0.66F;
    BeginMode3D(camera);
    if (place.interior && place.roomKind == "gym") drawGymStage(place.mapId, time);
    else if (indoorArena(place)) stadium(assets, time);
    else if (place.interior) room(place, assets);
    else field(place, assets, facades, time);
    fighters(view, assets, sprites, time, atSea(place));
    sprites.flush(camera);

    if (view.attack) {
        lastType_ = view.attack->typeId;
        const Vector3 from = Vector3Add(placeOf(view.attack->side, view.attack->slot), {0.0F, 0.9F, 0.0F});
        const Vector3 to =
            Vector3Add(foeOf(view, view.attack->side, view.attack->slot), {0.0F, 0.9F, 0.0F});
        drawProjectile(lastType_, assets.typeColor(lastType_), from, to, view.attack->age);
    }
    if (view.hit)
        drawImpact(lastType_, assets.typeColor(lastType_),
                   Vector3Add(placeOf(view.hit->side, view.hit->slot), {0.0F, 0.8F, 0.0F}), view.hit->age);
    EndMode3D();
    return camera;
}

}
