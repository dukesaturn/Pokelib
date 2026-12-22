#pragma once

#include <filesystem>

#include <raylib.h>

#include "logic/world/EvolutionView.hpp"
#include "engine/Assets.hpp"
#include "engine/Theme.hpp"
#include "logic/app/TitleView.hpp"
#include "logic/battle/BattleView.hpp"
#include "logic/menu/PauseView.hpp"
#include "logic/quests/JournalView.hpp"
#include "logic/world/WorldView.hpp"

namespace game::engine {

class Hud {
public:
    explicit Hud(const std::filesystem::path& assetDirectory);
    Hud(const Hud&) = delete;
    Hud& operator=(const Hud&) = delete;
    ~Hud();

    void backdrop() const;
    void title(const logic::TitleView& view, float time) const;
    void world(const logic::WorldView& view) const;
    void evolution(const logic::EvolutionView& view) const;
    void signpost(const logic::WayView& way, Vector2 at) const;
    void battle(const logic::BattleView& view, const Assets& assets, float time) const;
    void banner(const std::string& text, float age) const;
    void journal(const logic::JournalView& view) const;
    void pause(const logic::PauseView& view, const Assets& assets) const;
    const Typeface& bold() const noexcept { return bold_; }
    const Typeface& plain() const noexcept { return plain_; }

private:
    void pokedex(const logic::PauseView& view, const Assets& assets) const;
    void health(const logic::BattleView& view, const logic::FighterView& fighter, float time) const;
    void menu(const logic::MenuView& view, const Assets& assets, float time) const;
    void message(const std::string& text) const;

    Typeface bold_;
    Typeface plain_;
    Texture2D logo_{};
};

void drawSky(Color top, Color bottom);
void drawClouds(float time);

}
