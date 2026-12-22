#include <algorithm>
#include <condition_variable>
#include <deque>
#include <map>
#include <mutex>
#include <stop_token>
#include <thread>

#include "Components.hpp"

namespace pokelib {
namespace impl {
namespace {

struct RosterMember {
    int side = 0;
    std::string species;
    std::string nickname;
    std::string name;
    int level = 1;
    int hp = 0;
    int maxHp = 1;
};

struct Stopped {};

struct Services {
    const IDataRepository& data;
    const ILocalizationService& texts;
    const IItemService& items;
};

std::string statusLabel(const Pokemon& pokemon, const ILocalizationService& texts) {
    if (pokemon.status() == Status::None) return {};
    return texts.text("status." + std::string(statusId(pokemon.status())));
}

std::string nameOf(const Pokemon& pokemon, const ILocalizationService& texts) {
    return pokemon.nickname().empty() ? texts.text("species." + pokemon.species().id) : pokemon.nickname();
}

std::string healthOf(const Pokemon& pokemon) {
    return std::to_string(pokemon.hp()) + "/" + std::to_string(pokemon.maxHp());
}

std::vector<RosterMember> rosterOf(const std::vector<Pokemon>& party, int side, const ILocalizationService& texts) {
    std::vector<RosterMember> roster;
    for (const auto& pokemon : party)
        roster.push_back({side, pokemon.species().id, pokemon.nickname(), nameOf(pokemon, texts), pokemon.level(),
                          pokemon.hp(), pokemon.maxHp()});
    return roster;
}

BattleMenu buildMenu(const Services& services, const Battle& battle, int slot, bool forced,
                     const std::vector<std::size_t>& claimedMembers, std::map<std::string, int>& claimedItems) {
    BattleMenu menu;
    menu.forcedSwitch = forced;
    menu.slot = slot;
    const Player& player = battle.player();
    const auto& party = player.party();
    for (std::size_t i = 0; i < party.size(); ++i) {
        const bool claimed = std::ranges::find(claimedMembers, i) != claimedMembers.end();
        if (party[i].isFainted() || battle.isActive(0, i) || claimed) continue;
        menu.bench.push_back({i, nameOf(party[i], services.texts), healthOf(party[i])});
    }
    if (forced) return menu;

    menu.canRun = battle.kind() == BattleKind::Wild;
    menu.canSwitch = !battle.isTrapped(0, static_cast<std::size_t>(slot));

    const Pokemon& active = battle.active(0, static_cast<std::size_t>(slot));
    for (std::size_t i = 0; i < active.moves().size(); ++i) {
        const auto& known = active.moves()[i];
        const MoveData& move = services.data.move(known.moveId);
        const std::string typeId = services.data.types().id(move.type);
        menu.moves.push_back({i, services.texts.text("move." + move.id), typeId, services.texts.text("type." + typeId),
                              known.pp, known.maxPp, move.target == MoveTarget::Selected});
    }

    for (const auto& entry : player.bag().entries()) {
        const ItemData& item = services.data.item(entry.itemId);
        const int left = entry.quantity - claimedItems[entry.itemId];
        if (left <= 0) continue;
        BattleItemOption option{item.id, services.texts.text("item." + item.id), left, false, {}};
        option.ball = std::ranges::any_of(item.effects, [](const ItemEffect& effect) {
            return std::holds_alternative<CatchEffect>(effect);
        });
        if (option.ball) {
            const bool room = !player.partyFull() || !player.pc().isFull();
            if (menu.canRun && room) menu.items.push_back(std::move(option));
            continue;
        }
        for (std::size_t i = 0; i < party.size(); ++i)
            if (services.items.canUse(item, party[i]))
                option.targets.push_back({i, nameOf(party[i], services.texts), healthOf(party[i])});
        if (!option.targets.empty()) menu.items.push_back(std::move(option));
    }
    return menu;
}

class BattleSession final : public IBattleSession, public IBattleController, public IBattleObserver {
public:
    BattleSession(Services services, std::vector<RosterMember> roster, BattleFight fight)
        : services_(services), roster_(std::move(roster)) {
        thread_ = std::jthread([this, fight = std::move(fight)](std::stop_token stop) {
            stop_ = stop;
            try {
                const BattleOutcome outcome = fight(*this, *this);
                push(BattleFinished{outcome, {}});
            } catch (const Stopped&) {
            } catch (const std::exception& error) {
                push(BattleFinished{BattleOutcome::None, error.what()});
            }
        });
    }

    std::optional<BattleUpdate> poll() override {
        const std::scoped_lock lock(mutex_);
        if (queue_.empty()) return std::nullopt;
        BattleUpdate update = std::move(queue_.front());
        queue_.pop_front();
        return update;
    }

    void answer(BattleAction action) override {
        {
            const std::scoped_lock lock(mutex_);
            answer_ = std::move(action);
        }
        answered_.notify_all();
    }

    BattleAction chooseAction(const Battle& battle) override {
        const int slot = static_cast<int>(battle.actingSlot());
        if (slot == 0) {
            claimedMembers_.clear();
            claimedItems_.clear();
        }
        BattleAction action = ask(snapshot(battle, slot, false));
        if (action.type == BattleActionType::Switch) claimedMembers_.push_back(action.index);
        if (!action.itemId.empty()) ++claimedItems_[action.itemId];
        return action;
    }

    std::size_t chooseSwitch(const Battle& battle) override {
        claimedMembers_.clear();
        claimedItems_.clear();
        return ask(snapshot(battle, static_cast<int>(*battle.pendingSwitchSlot()), true)).index;
    }

    void onEvent(const BattleEvent& event) override {
        if (stop_.stop_requested()) throw Stopped{};
        push(BattleStep{describeBattleEvent(event, services_.texts), changeFor(event)});
    }

private:
    void push(BattleUpdate update) {
        const std::scoped_lock lock(mutex_);
        queue_.push_back(std::move(update));
    }

    BattleAction ask(BattlePrompt prompt) {
        std::unique_lock lock(mutex_);
        queue_.push_back(std::move(prompt));
        if (!answered_.wait(lock, stop_, [this] { return answer_.has_value(); })) throw Stopped{};
        BattleAction action = std::move(*answer_);
        answer_.reset();
        return action;
    }

    BattlePrompt snapshot(const Battle& battle, int slot, bool forced) {
        BattlePrompt prompt;
        slots_.clear();
        for (std::size_t side = 0; side < 2; ++side) {
            for (std::size_t i = 0; i < battle.activeCount(side); ++i) {
                const Pokemon& pokemon = battle.active(side, i);
                const std::size_t index = memberIndex(static_cast<int>(side), pokemon.species().id, pokemon.nickname());
                RosterMember& entry = roster_[index];
                entry.hp = pokemon.hp();
                entry.maxHp = pokemon.maxHp();
                entry.level = pokemon.level();
                slots_[{static_cast<int>(side), static_cast<int>(i)}] = index;
                BattleFighter fighter = viewOf(entry, static_cast<int>(i));
                fighter.status = statusLabel(pokemon, services_.texts);
                prompt.fighters.push_back(std::move(fighter));
            }
        }
        prompt.menu = buildMenu(services_, battle, slot, forced, claimedMembers_, claimedItems_);
        return prompt;
    }

    static BattleFighter viewOf(const RosterMember& entry, int slot) {
        return {entry.side, slot, entry.species, entry.name, entry.level, entry.hp, entry.maxHp, {}, entry.hp == 0};
    }

    std::size_t memberIndex(int side, const std::string& species, const std::string& nickname) {
        const auto found = std::ranges::find_if(roster_, [&](const RosterMember& entry) {
            return entry.side == side && entry.species == species && entry.nickname == nickname;
        });
        if (found != roster_.end()) return static_cast<std::size_t>(found - roster_.begin());
        const std::string name = nickname.empty() ? services_.texts.text("species." + species) : nickname;
        roster_.push_back(RosterMember{side, species, nickname, name, 1, 1, 1});
        return roster_.size() - 1;
    }

    std::optional<BattleChange> changeFor(const BattleEvent& event) {
        if (!event.has("side")) return std::nullopt;
        const int side = event.number("side");
        const std::string& key = event.key();

        if (!event.has("slot")) {
            if (key != "hp_restored" || !event.has("species")) return std::nullopt;
            const std::size_t index = memberIndex(side, event.text("species"), event.text("nickname"));
            RosterMember& entry = roster_[index];
            entry.hp = std::min(entry.maxHp, entry.hp + event.number("amount"));
            for (const auto& [position, slotIndex] : slots_)
                if (slotIndex == index)
                    return BattleChange{BattleChange::Kind::Health, viewOf(entry, position.second), {}};
            return std::nullopt;
        }

        const std::pair<int, int> position{side, event.number("slot")};
        if (key == "send_out") {
            const std::size_t index = memberIndex(side, event.text("species"), event.text("nickname"));
            slots_[position] = index;
            return BattleChange{BattleChange::Kind::Enter, viewOf(roster_[index], position.second), {}};
        }
        const auto found = slots_.find(position);
        if (found == slots_.end()) return std::nullopt;
        RosterMember& entry = roster_[found->second];
        if (event.has("hp")) {
            entry.hp = event.number("hp");
            entry.maxHp = event.number("maxHp");
            return BattleChange{BattleChange::Kind::Health, viewOf(entry, position.second), {}};
        }
        if (key == "switch_out") return BattleChange{BattleChange::Kind::Leave, viewOf(entry, position.second), {}};
        if (key == "fainted") {
            entry.hp = 0;
            return BattleChange{BattleChange::Kind::Faint, viewOf(entry, position.second), {}};
        }
        if (key == "move_used") {
            const MoveData& move = services_.data.move(event.text("move"));
            return BattleChange{BattleChange::Kind::Attack, viewOf(entry, position.second),
                                services_.data.types().id(move.type)};
        }
        return std::nullopt;
    }

    Services services_;
    std::vector<RosterMember> roster_;
    std::map<std::pair<int, int>, std::size_t> slots_;
    std::vector<std::size_t> claimedMembers_;
    std::map<std::string, int> claimedItems_;

    std::mutex mutex_;
    std::condition_variable_any answered_;
    std::deque<BattleUpdate> queue_;
    std::optional<BattleAction> answer_;
    std::stop_token stop_;
    std::jthread thread_;
};

class BattleSessionService final : public IBattleSessionService {
public:
    BattleSessionService(const IDataRepository& data, const ILocalizationService& texts, const IItemService& items,
                         const IBattleEngine& engine, const ITrainerEncounterService& trainers,
                         const ITrainerFactory& factory, IEventService& events)
        : services_{data, texts, items}, engine_(engine), trainers_(trainers), factory_(factory), events_(events) {}

    std::unique_ptr<IBattleSession> start(const Player& player, const std::vector<Pokemon>& foes,
                                          BattleFight fight) const override {
        auto roster = rosterOf(player.party(), 0, services_.texts);
        const auto opponents = rosterOf(foes, 1, services_.texts);
        roster.insert(roster.end(), opponents.begin(), opponents.end());
        return std::make_unique<BattleSession>(services_, std::move(roster), std::move(fight));
    }

    std::unique_ptr<IBattleSession> wild(Player& player, std::vector<Pokemon> wild) const override {
        const int count = static_cast<int>(wild.size());
        const auto foes = wild;
        return start(player, foes,
                     [&engine = engine_, &events = events_, &player, count, wild = std::move(wild)](
                         IBattleController& controller, IBattleObserver& observer) {
                         const BattleOutcome outcome = engine.run(
                             BattleSetup::againstWild(player, wild).withActivePerSide(std::max(1, count)), controller,
                             observer);
                         runWildOutcomeEvent(events, player, outcome, wild);
                         return outcome;
                     });
    }

    std::unique_ptr<IBattleSession> trainer(Player& player, std::string trainerId) const override {
        const Npc opponent = factory_.createNpc(trainerId);
        return start(player, opponent.party(),
                     [&trainers = trainers_, &player, id = std::move(trainerId)](IBattleController& controller,
                                                                                  IBattleObserver& observer) {
                         return trainers.challenge(player, id, controller, observer);
                     });
    }

    BattleMenu menu(const Battle& battle, std::size_t slot, bool forcedSwitch) const override {
        std::map<std::string, int> claimedItems;
        return buildMenu(services_, battle, static_cast<int>(slot), forcedSwitch, {}, claimedItems);
    }

private:
    Services services_;
    const IBattleEngine& engine_;
    const ITrainerEncounterService& trainers_;
    const ITrainerFactory& factory_;
    IEventService& events_;
};

}
}

std::unique_ptr<IBattleSessionService> createBattleSessionService(const IDataRepository& data,
                                                                  const ILocalizationService& texts,
                                                                  const IItemService& items,
                                                                  const IBattleEngine& engine,
                                                                  const ITrainerEncounterService& trainers,
                                                                  const ITrainerFactory& factory,
                                                                  IEventService& events) {
    return std::make_unique<impl::BattleSessionService>(data, texts, items, engine, trainers, factory, events);
}

}
