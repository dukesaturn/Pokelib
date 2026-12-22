#include "engine/Renderer.hpp"

#include "engine/BattleIntro.hpp"

#include <algorithm>
#include <initializer_list>
#include <string_view>

#include <raylib.h>


namespace game::engine {
namespace {

constexpr float kMapFadeSeconds = 0.7F;

bool pressed(std::initializer_list<int> keys) {
    return std::ranges::any_of(keys, [](int key) { return IsKeyPressed(key) || IsKeyPressedRepeat(key); });
}

bool held(std::initializer_list<int> keys) {
    return std::ranges::any_of(keys, [](int key) { return IsKeyDown(key); });
}

void gloom(Vector2 light) {
    BeginBlendMode(BLEND_MULTIPLIED);
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), {168, 160, 205, 255});
    EndBlendMode();
    BeginBlendMode(BLEND_ADDITIVE);
    DrawCircleGradient(light, static_cast<float>(GetScreenHeight()) * 0.45F, {74, 62, 40, 255}, {0, 0, 0, 255});
    EndBlendMode();
}

}

Window::Window(int width, int height, const std::string& title, bool visible) {
    SetTraceLogLevel(LOG_ERROR);
    SetConfigFlags(FLAG_VSYNC_HINT | (visible ? 0 : static_cast<int>(FLAG_WINDOW_HIDDEN)));
    InitWindow(width, height, title.c_str());
    if (!IsWindowReady()) throw std::runtime_error("cannot open the game window");
    SetExitKey(KEY_NULL);
    SetTargetFPS(120);
}

Window::~Window() { CloseWindow(); }

Renderer::Renderer(const std::filesystem::path& assetDirectory, const std::string& title, bool visible)
    : assetDirectory_(assetDirectory), window_(1280, 720, title, visible),
      music_(assetDirectory, visible),
      sounds_(assetDirectory, visible),
      assets_(std::make_unique<Assets>(assetDirectory)),
      canvases_{{{1280, 720, 1.5F, TEXTURE_FILTER_BILINEAR}, {1280, 720, 1.5F, TEXTURE_FILTER_BILINEAR}}},
      sprites_(std::make_unique<Sprites>(assetDirectory)),
      characters_(std::make_unique<Characters>(assetDirectory, *assets_)),
      facades_(std::make_unique<Facades>(assetDirectory)),
      atmosphere_(std::make_unique<Atmosphere>(assetDirectory)), hud_(assetDirectory) {}

bool Renderer::running() const { return !WindowShouldClose(); }

float Renderer::frameSeconds() const { return std::min(GetFrameTime(), 0.1F); }

logic::Input Renderer::input(const logic::Game& game) {
    using logic::Command;
    logic::Input input;
    input.fast = held({KEY_LEFT_SHIFT, KEY_RIGHT_SHIFT});
    for (int codepoint = GetCharPressed(); codepoint > 0; codepoint = GetCharPressed()) {
        int size = 0;
        const std::string_view bytes = CodepointToUTF8(codepoint, &size);
        input.typed.append(bytes.substr(0, static_cast<std::size_t>(size)));
    }
    if (game.debugging()) {
        input.action = debugPanel_.input(game.debug());
        input.erase = pressed({KEY_BACKSPACE});
        if (pressed({KEY_F1})) input.command = Command::Debug;
        else if (pressed({KEY_F5})) input.command = Command::NewGame;
        else if (pressed({KEY_ENTER})) input.command = Command::Confirm;
        else if (pressed({KEY_ESCAPE})) input.command = Command::Back;
        else if (pressed({KEY_UP})) input.command = Command::Up;
        else if (pressed({KEY_DOWN})) input.command = Command::Down;
        return input;
    }
    input.typed.clear();
    const bool walking = game.mode() == logic::Mode::Overworld && !game.pauseOpen() && !game.mapOpen() &&
                         !game.evolving();
    const auto active = [walking](std::initializer_list<int> keys) { return walking ? held(keys) : pressed(keys); };
    if (pressed({KEY_F1})) input.command = Command::Debug;
    else if (pressed({KEY_F5})) input.command = Command::NewGame;
    else if (pressed({KEY_INSERT, KEY_F2})) input.command = Command::Insert;
    else if (pressed({KEY_DELETE})) input.command = Command::Remove;
    else if (pressed({KEY_ENTER, KEY_KP_ENTER})) input.command = Command::Confirm;
    else if (pressed({KEY_SPACE}) || (game.debugging() && pressed({KEY_ESCAPE}))) input.command = Command::Back;
    else if (pressed({KEY_ESCAPE})) input.command = Command::Menu;
    else if (pressed({KEY_H})) input.command = Command::Heal;
    else if (pressed({KEY_Q, KEY_TAB})) input.command = Command::Journal;
    else if (pressed({KEY_C})) input.command = Command::Map;
    else if (active({KEY_UP})) input.command = Command::Up;
    else if (active({KEY_DOWN})) input.command = Command::Down;
    else if (active({KEY_LEFT})) input.command = Command::Left;
    else if (active({KEY_RIGHT})) input.command = Command::Right;
    return input;
}

void Renderer::mascot(float time) const {
    if (!assets_->hasUserModel("pikachu")) return;
    constexpr float kPixels = 265.0F;
    constexpr float kFeet = 540.0F;
    const float height = assets_->heightOf("species", "pikachu");
    const float view = height * static_cast<float>(GetScreenHeight()) / kPixels;
    const float middle = view * (kFeet / static_cast<float>(GetScreenHeight()) - 0.5F);
    BeginMode3D({{0.0F, middle, 10.0F}, {0.0F, middle, 0.0F}, {0.0F, 1.0F, 0.0F}, view, CAMERA_ORTHOGRAPHIC});
    assets_->draw("species", "pikachu", {0.0F, 0.0F, 0.0F}, 32.0F, {1.0F, 1.0F, 1.0F}, BLACK,
                  {Action::Idle, time});
    EndMode3D();
}

void Renderer::portrait(const std::string& species, Vector2 feet, float pixels, float time) const {
    const float height = assets_->heightOf("species", species);
    const float view = height * static_cast<float>(GetScreenHeight()) / pixels;
    const float unit = view / static_cast<float>(GetScreenHeight());
    const float middle = unit * (feet.y - static_cast<float>(GetScreenHeight()) / 2.0F);
    const float aside = unit * (static_cast<float>(GetScreenWidth()) / 2.0F - feet.x);
    BeginMode3D({{aside, middle, 10.0F}, {aside, middle, 0.0F}, {0.0F, 1.0F, 0.0F}, view, CAMERA_ORTHOGRAPHIC});
    assets_->draw("species", species, {0.0F, 0.0F, 0.0F}, 24.0F, {1.0F, 1.0F, 1.0F}, WHITE, {Action::Idle, time});
    EndMode3D();
}

void Renderer::overworld(logic::Game& game, float seconds, float time) {
    if (shownMap_ != game.world().mapId) {
        if (!shownMap_.empty()) {
            shown_ = 1 - shown_;
            fadeAge_ = 0.0F;
        }
        shownMap_ = game.world().mapId;
    }
    const Canvas& canvas = canvases_[shown_];
    canvas.begin();
    const Theme& theme = assets_->theme(game.world().mapId);
    if (game.world().interior) drawSky({30, 20, 40, 255}, {62, 40, 56, 255});
    else if (theme.dark) drawSky({12, 10, 22, 255}, {30, 24, 46, 255});
    else {
        atmosphere_->sky(static_cast<float>(GetTime()));
    }
    const Camera3D camera = world_.draw(game.world(), game.settings().worldCamera, *assets_, *facades_, *characters_,
                                        seconds, time, game.settings().stepSeconds, atmosphere_->night());
    canvas.present();
    if (fadeAge_ < kMapFadeSeconds) {
        fadeAge_ += seconds;
        const float left = std::clamp(1.0F - fadeAge_ / kMapFadeSeconds, 0.0F, 1.0F);
        canvases_[1 - shown_].present(left * left * (3.0F - 2.0F * left));
    }
    if (game.world().interior) {
        const auto width = static_cast<float>(game.world().width - 1);
        const auto depth = static_cast<float>(game.world().height - 1);
        std::vector<Vector2> lamps;
        for (const float x : {0.25F, 0.75F})
            for (const float z : {0.3F, 0.72F})
                lamps.push_back(GetWorldToScreen({width * x, 0.8F, depth * z}, camera));
        atmosphere_->indoor(lamps);
        return;
    }
    const auto signposts = [&] {
        if (game.mode() != logic::Mode::Overworld || game.mapOpen() ||
            game.world().flight.phase != logic::FlightPhase::None)
            return;
        const auto& player = game.world().player;
        for (const auto& way : game.world().ways)
            if (std::abs(way.x - static_cast<float>(player.x)) + std::abs(way.y - static_cast<float>(player.y)) <= 9.0F)
                hud_.signpost(way, GetWorldToScreen({way.x, 1.7F, way.y}, camera));
    };
    if (theme.dark) {
        const auto& player = game.world().player;
        gloom(GetWorldToScreen({static_cast<float>(player.x), 0.6F, static_cast<float>(player.y)}, camera));
        signposts();
        return;
    }
    Sky sky{camera, {}, {}, !theme.snow, theme.frozen};
    for (const auto& building : game.world().buildings) {
        sky.lamps.push_back(GetWorldToScreen(
            {static_cast<float>(building.doorX), 0.6F, static_cast<float>(building.doorY)}, camera));
        sky.roofs.push_back({static_cast<float>(building.x) - 0.5F, static_cast<float>(building.y) - 0.5F,
                             static_cast<float>(building.width), static_cast<float>(building.height)});
    }
    constexpr float kBleed = 3.0F;
    const auto snowfall = [&](const logic::WorldView& map) {
        if (!assets_->theme(map.mapId).frozen) return;
        sky.snowfall.push_back({static_cast<float>(map.originX) - kBleed, static_cast<float>(map.originY) - kBleed,
                                static_cast<float>(map.width) + 2.0F * kBleed,
                                static_cast<float>(map.height) + 2.0F * kBleed});
    };
    snowfall(game.world());
    for (const auto& neighbor : game.world().neighbors) snowfall(neighbor);
    atmosphere_->draw(time, sky);
    canvas.glow(atmosphere_->night());
    signposts();
}

void Renderer::draw(logic::Game& game) {
    if (assetRevision_ != game.assetRevision()) {
        assetRevision_ = game.assetRevision();
        try {
            auto assets = std::make_unique<Assets>(assetDirectory_);
            auto facades = std::make_unique<Facades>(assetDirectory_);
            auto characters = std::make_unique<Characters>(assetDirectory_, *assets);
            auto atmosphere = std::make_unique<Atmosphere>(assetDirectory_);
            sprites_ = std::make_unique<Sprites>(assetDirectory_);
            atmosphere_ = std::move(atmosphere);
            characters_ = std::move(characters);
            facades_ = std::move(facades);
            assets_ = std::move(assets);
        } catch (const std::exception& error) {
            game.rejectAssets(error.what());
        }
    }
    const float time = static_cast<float>(GetTime());
    const float seconds = frameSeconds();
    const Theme& place = assets_->theme(game.world().mapId);
    assets_->snow(!game.world().interior && place.snow && !place.dark && (place.frozen || atmosphere_->snowing()) ? 1.0F : 0.0F);
    if (game.mode() != logic::Mode::Battle) arena_.reset();
    const int music = game.musicLevel();
    if (game.mode() == logic::Mode::Title) music_.play("title", music);
    else if (game.mode() == logic::Mode::Battle)
        music_.play(game.battle().introAge < logic::kIntroSeconds ? "encounter" : "battle", music);
    else music_.play(game.world().interior ? "indoor" : "town", music);
    sounds_.queue(game.takeSounds());
    sounds_.update(seconds, game.soundLevel());
    BeginDrawing();
    ClearBackground(BLACK);
    switch (game.mode()) {
    case logic::Mode::Title:
        hud_.backdrop();
        mascot(time);
        hud_.title(game.title(), time);
        break;
    case logic::Mode::Overworld:
        if (game.evolving()) {
            evolution_.draw(game.evolution(), *assets_, time);
            hud_.evolution(game.evolution());
            break;
        }
        overworld(game, seconds, time);
        if (!game.pauseOpen() && !game.mapOpen()) hud_.world(game.world());
        if (game.journalOpen()) hud_.journal(game.journal());
        if (game.mapOpen()) cartography_.draw(game.map(), hud_.bold(), hud_.plain(), time);
        else if (game.pauseOpen()) {
            hud_.pause(game.pause(), *assets_);
            if (const auto& pause = game.pause(); !pause.portrait.empty()) {
                if (pause.dex) portrait(pause.portrait, {330.0F, 440.0F}, 220.0F, time);
                else portrait(pause.portrait, {1110.0F, 420.0F}, 190.0F, time);
            }
        }
        break;
    case logic::Mode::Battle:
        if (game.battle().introAge < kIntroCover) {
            overworld(game, seconds, time);
            drawIntroCover(game.battle().introAge);
            break;
        }
        canvases_[shown_].begin();
        if (game.world().interior) drawSky({22, 14, 52, 255}, {150, 78, 104, 255});
        else if (assets_->theme(game.world().mapId).dark) drawSky({12, 10, 22, 255}, {30, 24, 46, 255});
        else {
            atmosphere_->sky(static_cast<float>(GetTime()));
        }
        const Camera3D stage = arena_.draw(game.battle(), game.settings().arenaCamera, game.world(), *assets_, *facades_, *sprites_, seconds, time);
        canvases_[shown_].present();
        if (const Theme& field = assets_->theme(game.world().mapId); !game.world().interior) {
            if (field.dark) gloom({static_cast<float>(GetScreenWidth()) / 2.0F, static_cast<float>(GetScreenHeight()) / 2.0F});
            else {
                atmosphere_->draw(time, {stage, {}, {}, !field.snow, field.frozen});
                canvases_[shown_].glow(atmosphere_->night());
            }
        } else {
            const auto width = static_cast<float>(GetScreenWidth());
            const auto height = static_cast<float>(GetScreenHeight());
            atmosphere_->indoor({{width * 0.28F, height * 0.42F}, {width * 0.7F, height * 0.3F}});
        }
        hud_.battle(game.battle(), *assets_, time);
        if (game.battle().introAge < logic::kIntroSeconds) {
            drawIntroReveal(game.battle().introAge);
            hud_.banner(game.battle().introText, game.battle().introAge);
        }
        break;
    }
    if (game.debugging()) debugPanel_.draw(game.debug(), hud_.bold(), hud_.plain());
    EndDrawing();
}

}
