#include "logic/world/Overworld.hpp"

#include <algorithm>

#include <optional>

#include "logic/world/WorldViewBuilder.hpp"

namespace game::logic {
namespace {

constexpr float kTakeoffSeconds = 1.8F;
constexpr float kLandingSeconds = 1.8F;

std::optional<pokelib::Direction> directionOf(Command command) {
    switch (command) {
    case Command::Up: return pokelib::Direction::Up;
    case Command::Down: return pokelib::Direction::Down;
    case Command::Left: return pokelib::Direction::Left;
    case Command::Right: return pokelib::Direction::Right;
    default: return std::nullopt;
    }
}

}

Overworld::Overworld(pokelib::IGameContext& context, Settings settings, SoundCues& cues)
    : Overworld(context, settings, cues, context.newGame("player", settings.playerName)) {
    refresh(quests_.advance(state_.player()));
}

Overworld::Overworld(pokelib::IGameContext& context, Settings settings, SoundCues& cues, pokelib::GameState state)
    : context_(context), settings_(std::move(settings)), state_(std::move(state)), quests_(context), cues_(cues),
      pause_(context, state_, cues), map_(context, cues) {
    refresh({});
}

std::unique_ptr<BattleScreen> Overworld::update(float seconds, Command command) {
    context_.clock().advance(state_, seconds);
    cooldown_ -= seconds;

    if (evolving()) {
        watch(seconds, command);
        return nullptr;
    }
    if (flight_.phase != FlightPhase::None) {
        fly(seconds);
        return nullptr;
    }
    if (map_.isOpen()) {
        if (const auto target = map_.update(command)) {
            flightTarget_ = *target;
            flight_ = {FlightPhase::Takeoff, 0.0F, flyer_};
            flightAge_ = 0.0F;
            pause_.close();
            cue("attack_flying");
            refresh({});
        }
        return nullptr;
    }
    if (pause_.isOpen()) {
        const auto action = pause_.update(command);
        if (action == PauseAction::Save) save();
        if (action == PauseAction::Evolve) evolve(pause_.evolved());
        if (action == PauseAction::Map) map_.open(state_.player(), false);
        if (action == PauseAction::Fly) {
            flyer_ = pause_.memberSpecies();
            map_.open(state_.player(), true);
        }
        if (!pause_.isOpen()) refresh({});
        return nullptr;
    }
    if (quests_.isOpen()) {
        if (command == Command::Journal || command == Command::Back || command == Command::Menu) quests_.close();
        return nullptr;
    }
    if (command == Command::Menu) {
        pause_.open();
        return nullptr;
    }
    if (command == Command::Map) {
        map_.open(state_.player(), false);
        return nullptr;
    }
    if (command == Command::Journal) {
        quests_.open(state_.player());
        return nullptr;
    }
    if (const auto direction = directionOf(command)) {
        if (cooldown_ > 0.0F) return nullptr;
        cooldown_ = settings_.stepSeconds + std::max(cooldown_, -seconds);
        return walk(*direction);
    }
    if (command == Command::Confirm) return confirm();
    if (command == Command::Heal && context_.center().canHeal(state_.player())) {
        context_.center().heal(state_.player());
        cue("heal");
        refresh(context_.localization().text("ui.healed"));
    }
    return nullptr;
}

void Overworld::fly(float seconds) {
    flightAge_ += seconds;
    const bool leaving = flight_.phase == FlightPhase::Takeoff;
    flight_.progress = std::min(1.0F, flightAge_ / (leaving ? kTakeoffSeconds : kLandingSeconds));
    view_.flight = flight_;
    if (flight_.progress < 1.0F) return;
    if (leaving) {
        context_.exploration().flyTo(state_.player(), flightTarget_);
        flight_ = {FlightPhase::Landing, 0.0F, flyer_};
        flightAge_ = 0.0F;
        cue("attack_flying");
    } else {
        flight_ = {};
        cooldown_ = settings_.stepSeconds;
    }
    refresh({});
}

void Overworld::evolve(const Evolved& evolved) {
    const auto& texts = context_.localization();
    EvolutionView scene;
    scene.from = evolved.from;
    scene.to = evolved.to;
    scene.name = evolved.name;
    scene.index = evolved.index;
    scene.cancellable = evolved.cancellable;
    scene.message = texts.text("ui.evolving", {{"name", evolved.name}});
    if (scene.cancellable) scene.help = texts.text("ui.evolution_cancel");
    evolutions_.push_back(std::move(scene));
    if (evolutions_.size() == 1) cues_.push_back({"cry", evolved.from});
}

void Overworld::watch(float seconds, Command command) {
    const auto& texts = context_.localization();
    EvolutionView& scene = evolutions_.front();
    const float before = scene.age;
    scene.age += seconds;
    const auto passed = [&](float moment) { return before < moment && scene.age >= moment; };

    if (command == Command::Back && scene.cancellable && !scene.stopped && scene.age < kEvolutionReveal) {
        scene.stopped = true;
        scene.age = kEvolutionSettled;
        scene.message = texts.text("ui.evolution_stopped", {{"name", scene.name}});
        scene.help = texts.text("ui.evolution_continue");
        cue("back");
        return;
    }
    if (!scene.stopped) {
        if (passed(kEvolutionMorph)) cue("heal");
        if (passed(kEvolutionReveal)) {
            if (scene.cancellable) context_.evolutions().evolveTo(state_.player(), scene.index, scene.to);
            scene.message = texts.text("ui.evolved", {{"name", scene.name},
                                                      {"species", texts.text("species." + scene.to)}});
            scene.help.clear();
            cue("caught");
            cues_.push_back({"cry", scene.to});
        }
        if (passed(kEvolutionSettled)) scene.help = texts.text("ui.evolution_continue");
    }
    if (before < kEvolutionSettled || (command != Command::Confirm && command != Command::Back)) return;
    evolutions_.pop_front();
    cue("select");
    if (evolving()) cues_.push_back({"cry", evolutions_.front().from});
}

void Overworld::cue(std::string id) { cues_.push_back({std::move(id), {}}); }

int Overworld::level(const std::string& key) const { return std::stoi(state_.setting(key, "7")); }

void Overworld::save() {
    try {
        context_.saveSlots(settings_.saveDirectory)->save("slot1", state_);
        cue("save");
        pause_.say(context_.localization().text("ui.saved"));
    } catch (const std::exception& error) {
        pause_.say(context_.localization().text("ui.save_failed", {{"error", error.what()}}));
    }
}

std::unique_ptr<BattleScreen> Overworld::battle(std::string introText, bool wild,
                                               std::unique_ptr<pokelib::IBattleSession> session) {
    before_.clear();
    for (const auto& member : state_.player().party()) before_.emplace_back(member.baseSpecies().id, member.level());
    return std::make_unique<BattleScreen>(context_, settings_.messageSeconds, cues_, state_.player(),
                                          std::move(introText), wild, std::move(session));
}

std::unique_ptr<BattleScreen> Overworld::walk(pokelib::Direction direction) {
    auto result = context_.exploration().step(state_, direction);
    if (result.outcome == pokelib::StepOutcome::EnteredBuilding) cooldown_ = settings_.stepSeconds * 2.0F;
    using pokelib::StepOutcome;
    std::string message;
    if (result.event) message = context_.localization().text(result.event->textKey);
    else if (result.outcome == StepOutcome::NeedsMove)
        message = context_.localization().text(
            "ui.needs_move", {{"move", context_.localization().text("move." + result.requiredMove)}});
    refresh(std::move(message));
    if (result.outcome == StepOutcome::EnteredBuilding || result.outcome == StepOutcome::LeftBuilding) cue("door");
    else if (!result.moved()) cue("bump");
    else if (view_.tiles[static_cast<std::size_t>(view_.player.y * view_.width + view_.player.x)] == "grass")
        cue("grass");
    if (result.trainerId && !waitsToBeAsked(*result.trainerId)) return challenge(*result.trainerId);
    if (result.wildEncounter())
        return battle(context_.localization().text("ui.wild_intro"), true,
                      context_.battleSessions().wild(state_.player(), std::move(result.wild)));
    return nullptr;
}

std::unique_ptr<BattleScreen> Overworld::challenge(const std::string& trainerId) {
    const auto& texts = context_.localization();
    const auto opponent = context_.trainerFactory().createNpc(trainerId);
    const std::string intro = texts.text("ui.trainer_intro",
                                         {{"class", texts.text("trainer_class." + opponent.trainerClass())},
                                          {"name", texts.text(opponent.nameKey())}});
    return battle(intro, false, context_.battleSessions().trainer(state_.player(), trainerId));
}

bool Overworld::waitsToBeAsked(const std::string& trainerId) const {
    return context_.trainerFactory().createNpc(trainerId).trainerClass() == "gym_leader";
}

std::optional<std::string> Overworld::leaderAhead() const {
    const auto ahead = pokelib::Position{view_.player.x, view_.player.y}.step(view_.player.facing);
    for (const auto& trainer : view_.trainers)
        if (trainer.x == ahead.x && trainer.y == ahead.y && waitsToBeAsked(trainer.id) &&
            context_.trainerEncounters().canChallenge(state_.player(), trainer.id))
            return trainer.id;
    return std::nullopt;
}

std::unique_ptr<BattleScreen> Overworld::confirm() {
    turnToPlayer();
    const auto& texts = context_.localization();
    if (const auto leader = leaderAhead()) {
        cue("talk");
        return challenge(*leader);
    }
    const auto result = context_.exploration().confirm(state_);
    std::string message;
    using pokelib::ConfirmOutcome;
    if (result.outcome == ConfirmOutcome::EnteredBuilding || result.outcome == ConfirmOutcome::LeftBuilding)
        cue("door");
    else if (result.outcome == ConfirmOutcome::Pickup || result.outcome == ConfirmOutcome::PickupToPc) cue("pickup");
    else if (result.outcome != ConfirmOutcome::Nothing) cue("talk");
    else if (!view_.message.empty()) cue("text");
    switch (result.outcome) {
    case pokelib::ConfirmOutcome::Talk:
    case pokelib::ConfirmOutcome::Event:
        message = texts.text(result.textKey);
        break;
    case pokelib::ConfirmOutcome::Pickup:
        message = texts.text("ui.got_item", {{"item", texts.text("item." + result.itemId)},
                                             {"count", std::to_string(result.quantity)}});
        break;
    case pokelib::ConfirmOutcome::PickupToPc:
        message = texts.text("ui.item_sent_to_pc", {{"item", texts.text("item." + result.itemId)},
                                                    {"count", std::to_string(result.quantity)}});
        break;
    case pokelib::ConfirmOutcome::PickupBagFull:
        message = texts.text("ui.bag_full");
        break;
    default:
        break;
    }
    if (const auto progress = quests_.advance(state_.player()); !progress.empty()) message = progress;
    refresh(std::move(message));
    return nullptr;
}

void Overworld::finish(const pokelib::BattleFinished& result) {
    const auto& texts = context_.localization();
    auto& player = state_.player();
    std::string message;
    if (result.outcome == pokelib::BattleOutcome::Caught) message = texts.text("ui.caught_end");
    if (const auto defeat = context_.defeat().resolve(player, result.outcome))
        message = texts.text("ui.fainted_return", {{"money", std::to_string(defeat->moneyLost)}});
    if (const auto progress = quests_.advance(player); !progress.empty()) message = progress;
    const auto& party = player.party();
    for (std::size_t i = 0; i < before_.size() && i < party.size(); ++i) {
        const auto& [species, level] = before_[i];
        if (result.outcome == pokelib::BattleOutcome::Lost || party[i].level() <= level) continue;
        const auto target = context_.evolutions().pending(player, i);
        if (!target) continue;
        const std::string name = party[i].nickname().empty() ? texts.text("species." + species) : party[i].nickname();
        evolve({species, *target, name, i, true});
    }
    before_.clear();
    cooldown_ = settings_.stepSeconds;
    refresh(std::move(message));
}

void Overworld::refresh(std::string message) {
    view_ = buildWorldView(context_, context_.exploration().view(state_.player()), state_.player(), std::move(message));
    view_.flight = flight_;
    if (view_.mapId != facedMap_) {
        facedMap_ = view_.mapId;
        faced_.clear();
    }
    for (auto* actors : {&view_.talkers, &view_.trainers})
        for (auto& actor : *actors)
            if (const auto found = faced_.find(actor.id); found != faced_.end()) actor.facing = found->second;
}

void Overworld::turnToPlayer() {
    const auto ahead = pokelib::Position{view_.player.x, view_.player.y}.step(view_.player.facing);
    const auto back = pokelib::Position{}.step(view_.player.facing);
    const auto toward = back.x > 0   ? pokelib::Direction::Left
                        : back.x < 0 ? pokelib::Direction::Right
                        : back.y > 0 ? pokelib::Direction::Up
                                     : pokelib::Direction::Down;
    for (auto* actors : {&view_.talkers, &view_.trainers})
        for (auto& actor : *actors)
            if (actor.x == ahead.x && actor.y == ahead.y) {
                actor.facing = toward;
                faced_[actor.id] = toward;
            }
}

}
