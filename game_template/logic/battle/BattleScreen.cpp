#include "logic/battle/BattleScreen.hpp"

#include <algorithm>
#include <cmath>

namespace game::logic {
namespace {

constexpr float kSkipAfterSeconds = 0.15F;
constexpr float kLevelsPerSecond = 0.35F;
constexpr float kHoldAfterExperience = 0.6F;

FighterView viewOf(pokelib::IGameContext& context, const pokelib::BattleFighter& fighter) {
    const auto species = context.data().findSpecies(fighter.species);
    const auto hasType = [&](const char* id) {
        const auto type = context.data().types().indexOf(id);
        return species && type && std::ranges::find(species->get().types, *type) != species->get().types.end();
    };
    return {fighter.side, fighter.slot, fighter.species, fighter.name, fighter.level, fighter.hp, fighter.maxHp,
            fighter.status, fighter.fainted, 0.0F, hasType("flying"), -1.0F, -1.0F, 0.0F, hasType("water")};
}

}

BattleScreen::BattleScreen(pokelib::IGameContext& context, float messageSeconds, SoundCues& cues,
                           const pokelib::Player& player, std::string introText,
                           bool wild, std::unique_ptr<pokelib::IBattleSession> session)
    : context_(context), cues_(cues), player_(player), messageSeconds_(messageSeconds), session_(std::move(session)) {
    view_.levelLabel = text("ui.level");
    view_.hpLabel = text("ui.hp");
    view_.expLabel = text("ui.exp");
    view_.introText = std::move(introText);
    view_.wild = wild;
}

std::string BattleScreen::text(const std::string& key, const pokelib::TextParams& params) const {
    return context_.localization().text(key, params);
}

void BattleScreen::update(float seconds, Command command) {
    if (view_.introAge < kIntroSeconds) {
        view_.introAge += seconds;
        return;
    }
    const auto age = [seconds](std::optional<PulseView>& pulse) {
        if (pulse && (pulse->age += seconds) > 0.7F) pulse.reset();
    };
    age(view_.attack);
    age(view_.hit);
    for (auto& fighter : view_.fighters) {
        const bool flying = fighter.onField < kBallThrowSeconds;
        fighter.onField += seconds;
        if (flying && fighter.onField >= kBallThrowSeconds && !fighter.fainted && view_.fromBall(fighter.side)) {
            cues_.push_back({"ball_open", {}});
            cues_.push_back({"cry", fighter.species});
        }
        if (fighter.fainted) fighter.faintedFor += seconds;
    }
    fill(seconds);

    if (prompt_) {
        if (command == Command::Confirm) confirm();
        else if (command == Command::Back) back();
        else navigate(command);
        return;
    }
    advance(seconds, command);
}

void BattleScreen::advance(float seconds, Command command) {
    if (wait_ > 0.0F) {
        wait_ -= seconds;
        const bool skip = (command == Command::Confirm || command == Command::Back) && wait_ < messageSeconds_ - kSkipAfterSeconds;
        if (wait_ > 0.0F && !skip) return;
        if (skip) cues_.push_back({"text", {}});
        wait_ = 0.0F;
    }
    if (finished_) {
        if (filling()) {
            wait_ = kHoldAfterExperience;
            return;
        }
        result_ = finished_;
        return;
    }
    auto item = session_->poll();
    if (!item) return;
    if (std::holds_alternative<pokelib::BattleStep>(*item)) {
        const auto& step = std::get<pokelib::BattleStep>(*item);
        fleeing_ = false;
        if (ran_ && !step.change && step.message == view_.message) return;
        view_.message = step.message;
        if (step.change) apply(*step.change);
        wait_ = messageSeconds_;
    } else if (std::holds_alternative<pokelib::BattlePrompt>(*item)) {
        prompt_ = std::get<pokelib::BattlePrompt>(std::move(*item));
        measure();
        const auto shown = std::move(view_.fighters);
        view_.fighters.clear();
        for (const auto& fighter : prompt_->fighters) {
            view_.fighters.push_back(viewOf(context_, fighter));
            const bool known = std::ranges::any_of(shown, [&](const FighterView& old) {
                return old.side == fighter.side && old.slot == fighter.slot && old.species == fighter.species;
            });
            if (!known && !fighter.fainted && !view_.fromBall(fighter.side)) cues_.push_back({"cry", fighter.species});
            track(view_.fighters.back());
            for (const auto& old : shown)
                if (old.side == fighter.side && old.slot == fighter.slot && old.species == fighter.species)
                    view_.fighters.back().onField = old.onField;
            for (const auto& old : shown)
                if (old.side == fighter.side && old.species == fighter.species && old.name == fighter.name &&
                    old.experience >= 0.0F)
                    view_.fighters.back().experience = old.experience;
        }
        const auto slot = static_cast<std::size_t>(prompt_->menu.slot);
        const bool forced = prompt_->menu.forcedSwitch;
        if (forced && fleeAfterSwitch_ && !prompt_->menu.bench.empty()) {
            submit(pokelib::BattleAction::switchTo(prompt_->menu.bench.front().index).from(slot));
            return;
        }
        if (!forced && prompt_->menu.canRun && (fleeing_ || fleeAfterSwitch_)) {
            fleeAfterSwitch_ = false;
            fleeing_ = true;
            ran_ = true;
            submit(pokelib::BattleAction::run().from(slot));
            return;
        }
        ran_ = false;
        const bool ask = askFlee_ && (forced ? !prompt_->menu.bench.empty() : prompt_->menu.canRun);
        askFlee_ = false;
        open(ask ? Page::Flee : forced ? Page::Members : Page::Root);
    } else {
        finished_ = std::get<pokelib::BattleFinished>(*item);
        measure();
        for (auto& fighter : view_.fighters) {
            const float shown = fighter.experience;
            track(fighter);
            if (shown >= 0.0F) fighter.experience = shown;
            if (fighter.experienceGoal >= 0.0F) fighter.level = static_cast<int>(fighter.experienceGoal);
        }
        if (finished_->outcome == pokelib::BattleOutcome::Caught) cues_.push_back({"caught", {}});
        if (!finished_->error.empty()) {
            view_.message = text("ui.battle_error", {{"error", finished_->error}});
            wait_ = 4.0F;
        }
    }
}

void BattleScreen::apply(const pokelib::BattleChange& change) {
    const auto same = [&](const FighterView& fighter) {
        return fighter.side == change.fighter.side && fighter.slot == change.fighter.slot;
    };
    const auto found = std::ranges::find_if(view_.fighters, same);
    const PulseView pulse{change.fighter.side, change.fighter.slot, change.typeId, 0.0F};
    switch (change.kind) {
    case pokelib::BattleChange::Kind::Enter:
        if (found == view_.fighters.end()) {
            view_.fighters.push_back(viewOf(context_, change.fighter));
            track(view_.fighters.back());
        } else {
            *found = viewOf(context_, change.fighter);
            track(*found);
        }
        if (!view_.fromBall(change.fighter.side)) cues_.push_back({"cry", change.fighter.species});
        break;
    case pokelib::BattleChange::Kind::Leave:
        std::erase_if(view_.fighters, same);
        break;
    case pokelib::BattleChange::Kind::Health:
        if (found == view_.fighters.end()) break;
        if (change.fighter.hp < found->hp) {
            view_.hit = pulse;
            cues_.push_back({"hit", {}});
        }
        found->hp = change.fighter.hp;
        found->maxHp = change.fighter.maxHp;
        found->fainted = change.fighter.hp == 0;
        break;
    case pokelib::BattleChange::Kind::Faint:
        if (found == view_.fighters.end()) break;
        found->hp = 0;
        found->fainted = true;
        cues_.push_back({"faint", found->species});
        if (view_.wild && found->side == 0) askFlee_ = true;
        break;
    case pokelib::BattleChange::Kind::Attack:
        view_.attack = pulse;
        cues_.push_back({change.typeId.empty() ? "attack" : "attack_" + change.typeId, {}});
        break;
    }
}

void BattleScreen::measure() {
    for (const auto& member : player_.party()) {
        const std::string name =
            member.nickname().empty() ? text("species." + member.species().id) : member.nickname();
        const auto& growth = context_.data().growthRate(member.baseSpecies().growthRateId);
        const int level = member.level();
        float within = 0.0F;
        if (level < member.maxLevel()) {
            const int from = growth.expForLevel(level);
            const int to = growth.expForLevel(level + 1);
            within = std::clamp(static_cast<float>(member.experience() - from) / static_cast<float>(std::max(1, to - from)),
                                0.0F, 0.999F);
        }
        progress_[member.species().id + "/" + name] = {level, static_cast<float>(level) + within};
    }
}

void BattleScreen::track(FighterView& fighter) const {
    if (fighter.side != 0) return;
    const auto found = progress_.find(fighter.species + "/" + fighter.name);
    if (found == progress_.end()) return;
    fighter.experienceGoal = found->second.second;
    fighter.experience = found->second.second;
}

void BattleScreen::fill(float seconds) {
    const bool gaining = filling();
    if (gaining && !gaining_) cues_.push_back({"exp", {}});
    gaining_ = gaining;
    bool levelled = false;
    for (auto& fighter : view_.fighters) {
        if (fighter.experience >= fighter.experienceGoal) continue;
        const float before = std::floor(fighter.experience);
        fighter.experience = std::min(fighter.experienceGoal, fighter.experience + kLevelsPerSecond * seconds);
        levelled = levelled || std::floor(fighter.experience) > before;
    }
    if (levelled) cues_.push_back({"levelup", {}});
}

bool BattleScreen::filling() const {
    return std::ranges::any_of(view_.fighters, [](const FighterView& fighter) {
        return fighter.experience < fighter.experienceGoal;
    });
}

std::vector<std::reference_wrapper<const FighterView>> BattleScreen::foes() const {
    std::vector<std::reference_wrapper<const FighterView>> result;
    for (const auto& fighter : view_.fighters)
        if (fighter.side == 1 && !fighter.fainted) result.emplace_back(fighter);
    return result;
}

void BattleScreen::open(Page page) {
    page_ = page;
    MenuView menu;
    view_.acting = PulseView{0, prompt_->menu.slot, {}, 0.0F};
    view_.target.reset();
    switch (page) {
    case Page::Flee:
        menu.title = text("ui.ask_run");
        menu.entries = {{text("ui.yes"), {}, {}, true}, {text("ui.no"), {}, {}, true}};
        menu.cursor = 1;
        break;
    case Page::Root: {
        const auto actor = std::ranges::find_if(view_.fighters, [this](const FighterView& fighter) {
            return fighter.side == 0 && fighter.slot == prompt_->menu.slot;
        });
        menu.title = text("ui.choose_action", {{"name", actor != view_.fighters.end() ? actor->name : ""}});
        menu.entries = {{text("ui.fight"), {}, {}, true},
                        {text("ui.items"), {}, {}, !prompt_->menu.items.empty()},
                        {text("ui.pokemon"), {}, {}, prompt_->menu.canSwitch && !prompt_->menu.bench.empty()},
                        {text("ui.run"), {}, {}, prompt_->menu.canRun}};
        break;
    }
    case Page::Moves: {
        menu.title = text("ui.choose_move");
        const bool exhausted = std::ranges::all_of(prompt_->menu.moves, [](const pokelib::BattleMoveOption& move) { return move.pp == 0; });
        for (const auto& move : prompt_->menu.moves)
            menu.entries.push_back({move.name,
                                    move.typeName + "  " + text("ui.pp") + " " + std::to_string(move.pp) + "/" +
                                        std::to_string(move.maxPp),
                                    move.typeId, exhausted || move.pp > 0});
        break;
    }
    case Page::Targets:
        menu.title = text("ui.choose_target");
        for (const FighterView& foe : foes()) menu.entries.push_back({foe.name, {}, {}, true});
        break;
    case Page::Items:
        menu.title = text("ui.choose_item");
        for (const auto& item : prompt_->menu.items)
            menu.entries.push_back({item.name, "x" + std::to_string(item.count), {}, true});
        break;
    case Page::ItemTargets:
        menu.title = text("ui.choose_on");
        for (const auto& member : prompt_->menu.items[chosenItem_].targets)
            menu.entries.push_back({member.label, member.detail, {}, true});
        break;
    case Page::Members:
        menu.title = text("ui.choose_member");
        for (const auto& member : prompt_->menu.bench)
            menu.entries.push_back({member.label, member.detail, {}, true});
        break;
    }
    view_.menu = std::move(menu);
    navigate(Command::None);
}

void BattleScreen::navigate(Command command) {
    auto& menu = *view_.menu;
    const int count = static_cast<int>(menu.entries.size());
    if (count == 0) return;
    int step = 0;
    if (command == Command::Left) step = -1;
    if (command == Command::Right) step = 1;
    if (command == Command::Up) step = -2;
    if (command == Command::Down) step = 2;
    menu.cursor = ((menu.cursor + step) % count + count) % count;
    if (step != 0) cues_.push_back({"cursor", {}});
    if (page_ == Page::Targets) view_.target = PulseView{1, foes()[static_cast<std::size_t>(menu.cursor)].get().slot, {}, 0.0F};
}

void BattleScreen::confirm() {
    const auto& menu = *view_.menu;
    const auto cursor = static_cast<std::size_t>(menu.cursor);
    if (cursor >= menu.entries.size() || !menu.entries[cursor].enabled) return;
    const auto slot = static_cast<std::size_t>(prompt_->menu.slot);
    cues_.push_back({"select", {}});
    switch (page_) {
    case Page::Flee:
        if (cursor != 0) {
            open(prompt_->menu.forcedSwitch ? Page::Members : Page::Root);
        } else if (prompt_->menu.forcedSwitch) {
            fleeAfterSwitch_ = true;
            submit(pokelib::BattleAction::switchTo(prompt_->menu.bench.front().index).from(slot));
        } else {
            fleeing_ = true;
            ran_ = true;
            submit(pokelib::BattleAction::run().from(slot));
        }
        break;
    case Page::Root:
        if (cursor == 0) open(Page::Moves);
        else if (cursor == 1) open(Page::Items);
        else if (cursor == 2) open(Page::Members);
        else {
            fleeing_ = true;
            ran_ = true;
            submit(pokelib::BattleAction::run().from(slot));
        }
        break;
    case Page::Moves:
        chosenMove_ = cursor;
        if (prompt_->menu.moves[cursor].needsTarget && foes().size() > 1) open(Page::Targets);
        else submit(pokelib::BattleAction::fight(prompt_->menu.moves[cursor].index).from(slot));
        break;
    case Page::Targets:
        submit(pokelib::BattleAction::fight(prompt_->menu.moves[chosenMove_].index)
                   .from(slot)
                   .at(1, static_cast<std::size_t>(foes()[cursor].get().slot)));
        break;
    case Page::Items:
        chosenItem_ = cursor;
        if (prompt_->menu.items[cursor].ball) {
            cues_.push_back({"ball", {}});
            submit(pokelib::BattleAction::throwBall(prompt_->menu.items[cursor].id).from(slot));
        } else {
            open(Page::ItemTargets);
        }
        break;
    case Page::ItemTargets: {
        const auto& item = prompt_->menu.items[chosenItem_];
        submit(pokelib::BattleAction::useItem(item.id, item.targets[cursor].index).from(slot));
        break;
    }
    case Page::Members:
        submit(pokelib::BattleAction::switchTo(prompt_->menu.bench[cursor].index).from(slot));
        break;
    }
}

void BattleScreen::back() {
    if (page_ == Page::Root || prompt_->menu.forcedSwitch) return;
    cues_.push_back({"back", {}});
    if (page_ == Page::Targets) open(Page::Moves);
    else if (page_ == Page::ItemTargets) open(Page::Items);
    else open(Page::Root);
}

void BattleScreen::submit(pokelib::BattleAction action) {
    prompt_.reset();
    view_.menu.reset();
    view_.acting.reset();
    view_.target.reset();
    session_->answer(std::move(action));
}

}
