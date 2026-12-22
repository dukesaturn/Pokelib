#pragma once

#include <filesystem>
#include <memory>
#include <string>
#include <utility>

#include "logic/battle/BattleScreen.hpp"
#include "logic/core/Command.hpp"
#include "logic/debug/DebugEditor.hpp"
#include "logic/world/Overworld.hpp"
#include "logic/core/Settings.hpp"
#include "logic/core/SoundCue.hpp"
#include "logic/app/TitleView.hpp"
#include "logic/battle/BattleView.hpp"
#include "logic/debug/DebugView.hpp"
#include "logic/world/WorldView.hpp"
#include "pokelib/Services.hpp"

namespace game::logic {

enum class Mode { Title, Overworld, Battle };

class Game {
public:
    Game(std::filesystem::path dataDirectory, const std::filesystem::path& assetDirectory,
         std::filesystem::path saveDirectory = {});

    void update(float seconds, const Input& input);

    Mode mode() const noexcept;
    const Settings& settings() const noexcept { return settings_; }
    const TitleView& title() const noexcept { return title_; }
    const WorldView& world() const noexcept { return overworld_->view(); }
    const BattleView& battle() const { return battle_->view(); }

    bool pauseOpen() const noexcept { return overworld_->pauseOpen(); }
    const PauseView& pause() const noexcept { return overworld_->pause(); }
    int musicLevel() const { return overworld_->level("musicVolume"); }
    int soundLevel() const { return overworld_->level("soundVolume"); }
    SoundCues takeSounds() { return std::exchange(cues_, {}); }
    bool journalOpen() const noexcept { return overworld_->journalOpen(); }
    const JournalView& journal() const noexcept { return overworld_->journal(); }

    bool mapOpen() const noexcept { return overworld_->mapOpen(); }
    const MapView& map() const noexcept { return overworld_->map(); }

    bool evolving() const noexcept { return overworld_->evolving(); }
    const EvolutionView& evolution() const { return overworld_->evolution(); }

    bool debugging() const noexcept { return debugging_; }
    bool typing() const noexcept { return debugging_ && editor_.typing(); }
    const DebugView& debug() const noexcept { return editor_.view(); }
    int assetRevision() const noexcept { return assetRevision_; }
    void rejectAssets(const std::string& error);

private:
    void play(float seconds, Command command);
    void titleStep(Command command);
    void load();
    void debugStep(const Input& input);
    void reload();
    void restart();
    void relabel();
    std::string text(const std::string& key, const pokelib::TextParams& params = {}) const;

    std::filesystem::path dataDirectory_;
    std::filesystem::path saveDirectory_;
    Settings settings_;
    std::unique_ptr<pokelib::IGameContext> context_;
    SoundCues cues_;
    std::unique_ptr<Overworld> overworld_;
    std::unique_ptr<BattleScreen> battle_;
    DebugEditor editor_;
    TitleView title_;
    bool started_ = false;
    bool debugging_ = false;
    bool pendingReload_ = false;
    int assetRevision_ = 0;
};

}
