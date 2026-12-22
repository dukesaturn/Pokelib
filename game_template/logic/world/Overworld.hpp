#pragma once

#include <deque>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "logic/battle/BattleScreen.hpp"
#include "logic/core/Command.hpp"
#include "logic/core/Settings.hpp"
#include "logic/core/SoundCue.hpp"
#include "logic/map/WorldMap.hpp"
#include "logic/menu/PauseMenu.hpp"
#include "logic/quests/QuestJournal.hpp"
#include "logic/world/EvolutionView.hpp"
#include "logic/world/WorldView.hpp"
#include "pokelib/Services.hpp"

namespace game::logic {

class Overworld {
public:
    Overworld(pokelib::IGameContext& context, Settings settings, SoundCues& cues);
    Overworld(pokelib::IGameContext& context, Settings settings, SoundCues& cues, pokelib::GameState state);

    std::unique_ptr<BattleScreen> update(float seconds, Command command);
    void finish(const pokelib::BattleFinished& result);

    const pokelib::GameState& state() const noexcept { return state_; }
    const WorldView& view() const noexcept { return view_; }
    const JournalView& journal() const noexcept { return quests_.view(); }
    bool journalOpen() const noexcept { return quests_.isOpen(); }
    const PauseView& pause() const noexcept { return pause_.view(); }
    bool pauseOpen() const noexcept { return pause_.isOpen(); }
    const MapView& map() const noexcept { return map_.view(); }
    bool mapOpen() const noexcept { return map_.isOpen(); }
    bool evolving() const noexcept { return !evolutions_.empty(); }
    const EvolutionView& evolution() const { return evolutions_.front(); }
    int level(const std::string& key) const;

private:
    std::unique_ptr<BattleScreen> walk(pokelib::Direction direction);
    std::unique_ptr<BattleScreen> battle(std::string introText, bool wild,
                                         std::unique_ptr<pokelib::IBattleSession> session);
    std::unique_ptr<BattleScreen> confirm();
    std::unique_ptr<BattleScreen> challenge(const std::string& trainerId);
    bool waitsToBeAsked(const std::string& trainerId) const;
    std::optional<std::string> leaderAhead() const;
    void save();
    void cue(std::string id);
    void refresh(std::string message);
    void turnToPlayer();
    void fly(float seconds);
    void evolve(const Evolved& evolved);
    void watch(float seconds, Command command);

    pokelib::IGameContext& context_;
    Settings settings_;
    pokelib::GameState state_;
    QuestJournal quests_;
    SoundCues& cues_;
    PauseMenu pause_;
    WorldMap map_;
    WorldView view_;
    float cooldown_ = 0.0F;
    FlightView flight_;
    float flightAge_ = 0.0F;
    std::string flightTarget_;
    std::string flyer_;
    std::deque<EvolutionView> evolutions_;
    std::vector<std::pair<std::string, int>> before_;
    std::string facedMap_;
    std::map<std::string, pokelib::Direction> faced_;
};

}
