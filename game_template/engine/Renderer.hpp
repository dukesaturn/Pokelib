#pragma once

#include <array>
#include <filesystem>
#include <memory>
#include <stdexcept>
#include <string>

#include "engine/Cartography.hpp"
#include "engine/EvolutionScene.hpp"
#include "engine/ArenaRenderer.hpp"
#include "engine/Assets.hpp"
#include "engine/Atmosphere.hpp"
#include "engine/Canvas.hpp"
#include "engine/Characters.hpp"
#include "engine/DebugPanel.hpp"
#include "engine/Facades.hpp"
#include "engine/Hud.hpp"
#include "engine/MusicPlayer.hpp"
#include "engine/SoundPlayer.hpp"
#include "engine/Sprites.hpp"
#include "engine/WorldRenderer.hpp"
#include "logic/core/Command.hpp"
#include "logic/app/Game.hpp"

namespace game::engine {

class Window {
public:
    Window(int width, int height, const std::string& title, bool visible);
    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;
    ~Window();
};

class Renderer {
public:
    Renderer(const std::filesystem::path& assetDirectory, const std::string& title, bool visible = true);

    bool running() const;
    float frameSeconds() const;
    logic::Input input(const logic::Game& game);
    void draw(logic::Game& game);

private:
    void mascot(float time) const;
    void overworld(logic::Game& game, float seconds, float time);
    void portrait(const std::string& species, Vector2 feet, float pixels, float time) const;
    std::filesystem::path assetDirectory_;
    Window window_;
    MusicPlayer music_;
    SoundPlayer sounds_;
    std::unique_ptr<Assets> assets_;
    int assetRevision_ = 0;
    std::array<Canvas, 2> canvases_;
    std::size_t shown_ = 0;
    std::string shownMap_;
    float fadeAge_ = 1.0F;
    std::unique_ptr<Sprites> sprites_;
    std::unique_ptr<Characters> characters_;
    std::unique_ptr<Facades> facades_;
    std::unique_ptr<Atmosphere> atmosphere_;
    Hud hud_;
    DebugPanel debugPanel_;
    WorldRenderer world_;
    ArenaRenderer arena_;
    EvolutionScene evolution_;
    Cartography cartography_;
};

}
