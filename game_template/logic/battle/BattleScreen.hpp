#pragma once

#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "logic/battle/BattleView.hpp"
#include "logic/core/Command.hpp"
#include "logic/core/SoundCue.hpp"
#include "pokelib/Services.hpp"

namespace game::logic {

class BattleScreen {
public:
    BattleScreen(pokelib::IGameContext& context, float messageSeconds, SoundCues& cues,
                 const pokelib::Player& player, std::string introText, bool wild,
                 std::unique_ptr<pokelib::IBattleSession> session);

    void update(float seconds, Command command);
    const BattleView& view() const noexcept { return view_; }
    const std::optional<pokelib::BattleFinished>& result() const noexcept { return result_; }

private:
    enum class Page { Flee, Root, Moves, Targets, Items, ItemTargets, Members };

    void advance(float seconds, Command command);
    void apply(const pokelib::BattleChange& change);
    void open(Page page);
    void navigate(Command command);
    void confirm();
    void back();
    void submit(pokelib::BattleAction action);
    void measure();
    void track(FighterView& fighter) const;
    bool filling() const;
    void fill(float seconds);
    std::vector<std::reference_wrapper<const FighterView>> foes() const;
    std::string text(const std::string& key, const pokelib::TextParams& params = {}) const;

    pokelib::IGameContext& context_;
    SoundCues& cues_;
    const pokelib::Player& player_;
    std::map<std::string, std::pair<int, float>> progress_;
    BattleView view_;
    std::optional<pokelib::BattlePrompt> prompt_;
    std::optional<pokelib::BattleFinished> finished_;
    std::optional<pokelib::BattleFinished> result_;
    Page page_ = Page::Root;
    std::size_t chosenMove_ = 0;
    std::size_t chosenItem_ = 0;
    float messageSeconds_ = 1.0F;
    float wait_ = 0.0F;
    bool gaining_ = false;
    bool askFlee_ = false;
    bool fleeing_ = false;
    bool fleeAfterSwitch_ = false;
    bool ran_ = false;
    std::unique_ptr<pokelib::IBattleSession> session_;
};

}
