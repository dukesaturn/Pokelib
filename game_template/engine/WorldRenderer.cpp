#include "engine/WorldRenderer.hpp"

#include <algorithm>
#include <cmath>

#include <raymath.h>

#include "engine/InteriorRenderer.hpp"
#include "engine/Shapes.hpp"
#include "engine/Terrain.hpp"

namespace game::engine {
namespace {

Vector3 cell(int x, int y) { return {static_cast<float>(x), 0.0F, static_cast<float>(y)}; }

float yawOf(pokelib::Direction facing) {
    switch (facing) {
    case pokelib::Direction::Left: return -90.0F;
    case pokelib::Direction::Right: return 90.0F;
    case pokelib::Direction::Up: return 180.0F;
    default: return 0.0F;
    }
}

}

void WorldRenderer::flight(const logic::WorldView& view, const Assets& assets, const Characters& characters,
                           float time) const {
    const float progress = view.flight.progress;
    const bool leaving = view.flight.phase == logic::FlightPhase::Takeoff;
    const auto ease = [](float t) { return t * t * (3.0F - 2.0F * t); };
    Vector3 bird = focus_;
    bool riding = false;
    if (leaving && progress < 0.35F) {
        const float away = 1.0F - ease(progress / 0.35F);
        bird = Vector3Add(focus_, {-8.0F * away, 5.0F * away, away});
    } else if (leaving) {
        const float gone = (progress - 0.35F) / 0.65F;
        bird = Vector3Add(focus_, {11.0F * gone * gone, 0.6F * ease(std::min(1.0F, gone * 4.0F)) + 9.0F * gone * gone,
                                   -3.0F * gone});
        riding = true;
    } else if (progress < 0.7F) {
        const float left = 1.0F - progress / 0.7F;
        bird = Vector3Add(focus_, {-10.0F * left * left, 9.0F * left * left, 0.0F});
        riding = true;
    } else {
        const float gone = (progress - 0.7F) / 0.3F;
        bird = Vector3Add(focus_, {9.0F * gone * gone, 7.0F * gone * gone, 0.0F});
    }
    const float beat = std::sin(time * 12.0F) * 0.08F;
    drawShadow({bird.x, 0.02F, bird.z}, 0.7F);
    assets.draw("species", view.flight.species, {bird.x, bird.y + 0.15F + beat, bird.z}, 90.0F, {1.7F, 1.7F, 1.7F},
                WHITE, {Action::Idle, time * 2.0F, true});
    if (riding) {
        characters.draw("player", {bird.x, bird.y + 0.75F + beat, bird.z}, 90.0F, 0.0F, assets);
    } else {
        drawShadow(focus_, 0.34F);
        characters.draw("player", focus_, leaving ? heading_ : 0.0F, 0.0F, assets);
    }
}

void WorldRenderer::people(const logic::WorldView& view, const Assets& assets, const Characters& characters,
                           float time) const {
    for (const auto& pickup : view.pickups) {
        drawShadow(cell(pickup.x, pickup.y), 0.22F);
        assets.draw("props", "pickup",
                    {static_cast<float>(pickup.x), 0.18F + 0.08F * std::sin(time * 3.0F),
                     static_cast<float>(pickup.y)},
                    time * 60.0F);
    }
    for (const auto& talker : view.talkers) {
        drawShadow(cell(talker.x, talker.y), 0.34F);
        characters.draw(talker.id, cell(talker.x, talker.y), yawOf(talker.facing), 0.0F, assets);
    }
    for (const auto& trainer : view.trainers) {
        drawShadow(cell(trainer.x, trainer.y), 0.34F);
        characters.draw(trainer.id, cell(trainer.x, trainer.y), yawOf(trainer.facing), 0.0F, assets);
    }
    if (view.flight.phase != logic::FlightPhase::None) {
        flight(view, assets, characters, time);
        return;
    }
    const bool walking = resting_ < 0.05F;
    const auto column = static_cast<int>(std::lround(focus_.x));
    const auto row = static_cast<int>(std::lround(focus_.z));
    if (!view.interior && column >= 0 && row >= 0 && column < view.width && row < view.height &&
        view.tiles[static_cast<std::size_t>(row * view.width + column)] == "water") {
        const float bob = std::sin(time * 3.0F) * 0.03F;
        assets.draw("species", "squirtle", {focus_.x, bob - 0.18F, focus_.z}, heading_, {1.35F, 1.35F, 1.35F}, WHITE,
                    {Action::Idle, time});
        characters.draw("player", {focus_.x, bob + 0.3F, focus_.z}, heading_, 0.0F, assets);
        return;
    }
    drawShadow(focus_, 0.34F);
    characters.draw("player", focus_, heading_, walking ? time * 11.0F : 0.0F, assets);
}

Camera3D WorldRenderer::draw(const logic::WorldView& view, const logic::WorldCamera& settings, const Assets& assets,
                         const Facades& facades, const Characters& characters, float seconds, float time,
                         float stepSeconds, float night) {
    const Vector3 goal = cell(view.player.x, view.player.y);
    if (mapId_ != view.mapId) {
        mapId_ = view.mapId;
        focus_ = goal;
        heading_ = yawOf(view.player.facing);
    }
    const float turn = std::remainder(yawOf(view.player.facing) - heading_, 360.0F);
    heading_ += turn * std::min(1.0F, seconds * 18.0F);
    const float away = Vector3Distance(focus_, goal);
    resting_ = away > 0.001F ? 0.0F : resting_ + seconds;
    if (away > 2.0F) focus_ = goal;
    else focus_ = Vector3MoveTowards(focus_, goal, std::max(1.0F, away) * seconds / stepSeconds);

    Vector3 target = Vector3Add(focus_, {0.0F, 0.6F, -0.8F});
    float height = settings.height;
    float distance = settings.distance;
    if (view.interior) {
        const Vector3 room{static_cast<float>(view.width - 1) / 2.0F, 0.0F,
                           static_cast<float>(view.height - 1) / 2.0F};
        target = Vector3Lerp(room, focus_, 0.35F);
        const float reach = std::clamp(static_cast<float>(view.width) / 13.0F, 0.85F, 1.35F);
        height = settings.height * 1.25F * reach;
        distance = settings.distance * 0.95F * reach;
    }
    const Camera3D camera{Vector3Add(target, {0.0F, height, distance}), target, {0.0F, 1.0F, 0.0F}, settings.fov,
                          CAMERA_PERSPECTIVE};
    BeginMode3D(camera);
    if (view.interior) drawInterior(view, assets, time, night);
    else drawOutdoors(view, assets, facades, focus_, time);
    people(view, assets, characters, time);
    EndMode3D();
    return camera;
}

}
