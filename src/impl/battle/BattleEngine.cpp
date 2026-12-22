#include <algorithm>
#include <array>
#include <cmath>
#include <map>
#include <set>
#include <stdexcept>
#include <tuple>

#include "Components.hpp"
#include "battle/BattleStepper.hpp"
#include "pokelib/core/TurnOrder.hpp"
#include "battle/Abilities.hpp"
#include "battle/BattleAccess.hpp"
#include "battle/BattleEvents.hpp"
#include "battle/Damage.hpp"
#include "battle/MoveEffects.hpp"

namespace pokelib {
namespace impl {
namespace {

using Events = std::vector<BattleEvent>;

struct QueuedAction {
    std::size_t side;
    int actorUid;
    BattleAction action;
    std::optional<int> targetUid;
    int priorityClass;
    int movePriority;
    int speed;
};

bool isCatchBall(const ItemData& item) {
    return std::any_of(item.effects.begin(), item.effects.end(),
                       [](const ItemEffect& e) { return std::holds_alternative<CatchEffect>(e); });
}

CatchEffect catchEffectOf(const ItemData& item) {
    for (const ItemEffect& e : item.effects)
        if (std::holds_alternative<CatchEffect>(e)) return std::get<CatchEffect>(e);
    throw std::logic_error("item has no catch effect");
}

bool anyMoveHasPp(const Pokemon& pokemon) {
    return std::any_of(pokemon.moves().begin(), pokemon.moves().end(),
                       [](const MoveSlot& slot) { return slot.pp > 0; });
}

std::optional<BattlePosition> findByUid(const Battle& battle, int uid) {
    for (std::size_t side = 0; side < 2; ++side)
        for (std::size_t slot = 0; slot < battle.activeCount(side); ++slot)
            if (BattleAccess::slotUid(battle, {side, slot}) == uid) return BattlePosition{side, slot};
    return std::nullopt;
}

bool validTarget(const Battle& battle, BattlePosition p) {
    return p.side < 2 && p.slot < battle.activeCount(p.side) && !battle.active(p.side, p.slot).isFainted();
}

class BattleStepper final : public IBattleStepper {
public:
    BattleStepper(const IDataRepository& data, IRandom& random, const IItemService& items,
                 const IBattleAIRegistry& ais)
        : data_(data), random_(random), items_(items), ais_(ais) {}

    Battle start(BattleSetup setup) const override {
        Player& player = setup.player();
        if (!player.hasAblePokemon()) throw std::invalid_argument("player has no able pokemon");

        std::unique_ptr<Trainer> wildHolder;
        std::string aiId = "random";
        int prize = 0;
        std::optional<int> requestedCount = setup.activePerSide();
        if (setup.isWild()) {
            wildHolder = std::make_unique<Trainer>(data_, "wild");
            for (Pokemon& wild : setup.takeWild()) wildHolder->addToParty(std::move(wild));
            if (!wildHolder->hasAblePokemon()) throw std::invalid_argument("no able wild pokemon");
        } else {
            if (!setup.npc().hasAblePokemon()) throw std::invalid_argument("opponent has no able pokemon");
            aiId = setup.npc().aiId();
            prize = setup.npc().reward();
            if (!requestedCount) requestedCount = setup.npc().activePerSide();
        }
        const int requested = requestedCount.value_or(data_.battleConfig().activePerSide);
        if (requested < 1) throw std::invalid_argument("activePerSide must be at least 1");

        Trainer& opponent = setup.isWild() ? *wildHolder : static_cast<Trainer&>(setup.npc());
        const bool wild = setup.isWild();
        const std::string nameKey = wild ? std::string() : setup.npc().nameKey();

        Battle battle = BattleAccess::create(player, opponent, std::move(wildHolder));
        auto& sides = BattleAccess::sides(battle);
        BattleAccess::kind(battle) = wild ? BattleKind::Wild : BattleKind::Trainer;
        BattleAccess::prizeMoney(battle) = prize;
        BattleAccess::activePerSide(battle) = requested;
        for (std::size_t side = 0; side < 2; ++side) {
            const auto& party = sides[side].trainer.get().party();
            for (std::size_t i = 0; i < party.size() && sides[side].slots.size() < static_cast<std::size_t>(requested);
                 ++i) {
                if (party[i].isFainted()) continue;
                ActiveSlot slot;
                slot.partyIndex = i;
                slot.uid = BattleAccess::newUid(battle);
                sides[side].slots.push_back(std::move(slot));
            }
        }
        sides[1].ai = ais_.create(aiId);
        sides[1].nameKey = nameKey;
        if (!setup.weather().empty()) {
            const auto weather = data_.battleConfig().findWeather(setup.weather());
            if (!weather) throw std::invalid_argument("unknown weather '" + setup.weather() + "'");
            BattleAccess::weather(battle) = setup.weather();
            BattleAccess::weatherTurns(battle) = 0;
        }

        if (!setup.terrain().empty()) {
            if (!data_.battleConfig().findTerrain(setup.terrain()))
                throw std::invalid_argument("unknown terrain '" + setup.terrain() + "'");
            BattleAccess::terrain(battle) = setup.terrain();
            BattleAccess::terrainTurns(battle) = 0;
        }

        Events events;
        if (wild)
            events.push_back(BattleEvent("start_wild").with("species", opponent.party()[sides[1].slots[0].partyIndex].species().id));
        else
            events.push_back(BattleEvent("start_trainer").with("trainer", nameKey));
        if (!battle.weather().empty())
            events.push_back(BattleEvent("weather_started").with("weather", battle.weather()));
        if (!battle.terrain().empty())
            events.push_back(BattleEvent("terrain_started").with("terrain", battle.terrain()));
        for (std::size_t side : {std::size_t{1}, std::size_t{0}})
            for (std::size_t slot = 0; slot < sides[side].slots.size(); ++slot) enter(battle, {side, slot}, events);
        append(battle, events);
        return battle;
    }

    std::vector<BattleEvent> submitAll(Battle& battle, const std::vector<BattleAction>& actions) const override {
        if (battle.finished()) throw std::logic_error("the battle is over");
        Events events;
        if (battle.state() == BattleState::AwaitingSwitch) {
            if (actions.size() != 1) throw std::invalid_argument("one forced switch is required");
            validateForcedSwitch(battle, actions[0]);
            const std::size_t slot = *battle.pendingSwitchSlot();
            if (!battle.active(0, slot).isFainted()) events.push_back(subjectEvent("switch_out", battle, {0, slot}));
            sendOut(battle, {0, slot}, actions[0].index, events);
            settle(battle);
        } else {
            validateActions(battle, actions);
            playTurn(battle, actions, events);
        }
        append(battle, events);
        return events;
    }

private:
    static void append(Battle& battle, const Events& events) {
        auto& log = BattleAccess::log(battle);
        log.insert(log.end(), events.begin(), events.end());
    }

    static bool hasBench(const Battle& battle, std::size_t side) { return !benchIndexes(battle, side).empty(); }

    void validateForcedSwitch(const Battle& battle, const BattleAction& action) const {
        const auto& party = battle.trainer(0).party();
        if (action.type != BattleActionType::Switch || action.index >= party.size() ||
            party[action.index].isFainted() || battle.isActive(0, action.index))
            throw std::invalid_argument("a switch to an able pokemon is required");
    }

    void validateActions(const Battle& battle, const std::vector<BattleAction>& actions) const {
        if (actions.size() != battle.activeCount(0))
            throw std::invalid_argument("one action per active pokemon is required");
        std::set<std::size_t> slots;
        std::set<std::size_t> claimed;
        for (const BattleAction& action : actions) {
            if (action.slot >= battle.activeCount(0) || !slots.insert(action.slot).second)
                throw std::invalid_argument("invalid or repeated active slot");
            validateAction(battle, action, claimed);
        }
    }

    void validateAction(const Battle& battle, const BattleAction& action, std::set<std::size_t>& claimed) const {
        const Player& player = battle.player();
        const auto& party = player.party();
        switch (action.type) {
        case BattleActionType::Fight: {
            const Pokemon& active = battle.active(0, action.slot);
            if (action.target && (!validTarget(battle, *action.target) || *action.target == BattlePosition{0, action.slot}))
                throw std::invalid_argument("invalid target");
            if (!anyMoveHasPp(active)) return;
            if (action.index >= active.moves().size() || active.moves()[action.index].pp <= 0)
                throw std::invalid_argument("invalid move slot");
            return;
        }
        case BattleActionType::Switch:
            if (action.index >= party.size() || party[action.index].isFainted() ||
                battle.isActive(0, action.index) || !claimed.insert(action.index).second)
                throw std::invalid_argument("invalid switch target");
            if (battle.isTrapped(0, action.slot)) throw std::invalid_argument("the pokemon is trapped");
            return;
        case BattleActionType::UseItem: {
            if (action.index >= party.size()) throw std::invalid_argument("invalid item target");
            const ItemData& item = data_.item(action.itemId);
            if (!player.bag().has(item.id) || isCatchBall(item) ||
                !items_.canUse(item, party[action.index]))
                throw std::invalid_argument("item cannot be used");
            return;
        }
        case BattleActionType::ThrowBall: {
            if (battle.kind() != BattleKind::Wild) throw std::invalid_argument("cannot catch a trainer's pokemon");
            const ItemData& item = data_.item(action.itemId);
            if (!isCatchBall(item) || !player.bag().has(item.id))
                throw std::invalid_argument("no such ball");
            if (player.partyFull() && player.pc().isFull()) throw std::invalid_argument("no room for a new pokemon");
            if (action.target && (!validTarget(battle, *action.target) || action.target->side != 1))
                throw std::invalid_argument("invalid target");
            return;
        }
        case BattleActionType::Run:
            if (battle.kind() != BattleKind::Wild) throw std::invalid_argument("cannot run from a trainer");
            return;
        }
    }

    BattleAction sanitizeOpponent(const Battle& battle, std::size_t slot, BattleAction action,
                                  std::set<std::size_t>& claimed) const {
        const Pokemon& active = battle.active(1, slot);
        action.slot = slot;
        if (action.type == BattleActionType::UseItem) {
            const auto& party = battle.trainer(1).party();
            if (action.index < party.size() && battle.trainer(1).bag().has(action.itemId)) {
                const ItemData& item = data_.item(action.itemId);
                if (!isCatchBall(item) && items_.canUse(item, party[action.index])) return action;
            }
            action = BattleAction::fight(0).from(slot);
        }
        if (action.type == BattleActionType::Switch) {
            const auto& party = battle.trainer(1).party();
            if (action.index < party.size() && !party[action.index].isFainted() &&
                !battle.isActive(1, action.index) && !battle.isTrapped(1, slot) && claimed.insert(action.index).second)
                return action;
            action = BattleAction::fight(0).from(slot);
        }
        if (action.type != BattleActionType::Fight) action = BattleAction::fight(0).from(slot);
        if (action.target && (!validTarget(battle, *action.target) || *action.target == BattlePosition{1, slot}))
            action.target.reset();
        if (anyMoveHasPp(active) &&
            (action.index >= active.moves().size() || active.moves()[action.index].pp <= 0)) {
            for (std::size_t i = 0; i < active.moves().size(); ++i)
                if (active.moves()[i].pp > 0) {
                    action.index = i;
                    break;
                }
        }
        return action;
    }

    QueuedAction queue(const Battle& battle, BattlePosition position, const BattleAction& action) const {
        QueuedAction q{position.side, BattleAccess::slotUid(battle, position), action, std::nullopt, 1, 0,
                       effectiveSpeed(data_, battle, position)};
        if (action.target) q.targetUid = BattleAccess::slotUid(battle, *action.target);
        if (action.type == BattleActionType::Fight) {
            q.priorityClass = 0;
            const Pokemon& active = battle.active(position.side, position.slot);
            if (!anyMoveHasPp(active))
                q.movePriority = data_.move(data_.battleConfig().struggleMove).priority;
            else if (action.index < active.moves().size())
                q.movePriority = data_.move(active.moves()[action.index].moveId).priority;
        }
        return q;
    }

    void playTurn(Battle& battle, const std::vector<BattleAction>& playerActions, Events& events) const {
        auto& sides = BattleAccess::sides(battle);
        std::vector<QueuedAction> queued;
        for (const BattleAction& action : playerActions) queued.push_back(queue(battle, {0, action.slot}, action));
        std::set<std::size_t> claimed;
        for (std::size_t slot = 0; slot < battle.activeCount(1); ++slot) {
            const BattleAction chosen = sides[1].ai->chooseAction(battle, 1, slot);
            queued.push_back(queue(battle, {1, slot}, sanitizeOpponent(battle, slot, chosen, claimed)));
        }

        core::TurnOrder<QueuedAction> turnOrder;
        for (QueuedAction& q : queued) {
            const std::vector<int> keys{q.priorityClass, q.movePriority, q.speed};
            turnOrder.add(std::move(q), keys);
        }
        const std::vector<QueuedAction> order =
            turnOrder.resolve([&](int low, int high) { return random_.nextInt(low, high); });

        for (std::size_t i = 0; i < order.size() && !battle.finished(); ++i) {
            const QueuedAction& q = order[i];
            const auto found = findByUid(battle, q.actorUid);
            if (!found || BattleAccess::active(battle, *found).isFainted()) continue;
            const BattlePosition position = *found;
            switch (q.action.type) {
            case BattleActionType::Fight: {
                const bool targetMovesLater = std::any_of(
                    order.begin() + static_cast<std::ptrdiff_t>(i) + 1, order.end(), [&](const QueuedAction& o) {
                        return o.side != q.side && o.action.type == BattleActionType::Fight;
                    });
                fight(battle, position, q, targetMovesLater, events);
                break;
            }
            case BattleActionType::Switch:
                events.push_back(subjectEvent("switch_out", battle, position));
                sendOut(battle, position, q.action.index, events);
                break;
            case BattleActionType::UseItem:
                useItem(battle, position.side, q.action, events);
                break;
            case BattleActionType::ThrowBall:
                throwBall(battle, q, events);
                break;
            case BattleActionType::Run:
                run(battle, events);
                break;
            }
            resolveFaints(battle, events);
            if (!battle.finished()) checkHeldItems(battle, events);
            if (!battle.finished()) refreshForms(battle, events);
        }

        if (!battle.finished()) resolvePivots(battle, events);
        if (!battle.finished()) endOfTurn(battle, events);
        if (!battle.finished()) {
            ++BattleAccess::turn(battle);
            settle(battle);
        }
    }

    void resolvePivots(Battle& battle, Events& events) const {
        auto& sides = BattleAccess::sides(battle);
        for (std::size_t slot = 0; slot < sides[1].slots.size(); ++slot) {
            ActiveSlot& s = sides[1].slots[slot];
            if (!s.mustSwitch) continue;
            s.mustSwitch = false;
            const auto bench = benchIndexes(battle, 1);
            if (bench.empty() || BattleAccess::active(battle, {1, slot}).isFainted()) continue;
            std::size_t next = sides[1].ai->chooseSwitch(battle, 1);
            if (std::find(bench.begin(), bench.end(), next) == bench.end()) next = bench.front();
            events.push_back(subjectEvent("switch_out", battle, {1, slot}));
            sendOut(battle, {1, slot}, next, events);
        }
        for (ActiveSlot& s : sides[0].slots)
            if (s.mustSwitch && benchIndexes(battle, 0).empty()) s.mustSwitch = false;
    }

    static void settle(Battle& battle) {
        auto& slots = BattleAccess::sides(battle)[0].slots;
        std::size_t bench = benchIndexes(battle, 0).size();
        for (std::size_t slot = 0; slot < slots.size();) {
            if (battle.active(0, slot).isFainted()) {
                if (bench > 0) {
                    --bench;
                } else {
                    slots.erase(slots.begin() + static_cast<std::ptrdiff_t>(slot));
                    continue;
                }
            }
            ++slot;
        }
        BattleAccess::state(battle) =
            battle.pendingSwitchSlot() ? BattleState::AwaitingSwitch : BattleState::AwaitingAction;
    }

    void enter(Battle& battle, BattlePosition position, Events& events) const {
        auto& sides = BattleAccess::sides(battle);
        if (position.side == 1) {
            ActiveSlot& slot = BattleAccess::slot(battle, position);
            slot.faced.clear();
            for (const ActiveSlot& mine : sides[0].slots) slot.faced.insert(mine.partyIndex);
            BattleAccess::player(battle).pokedex().markSeen(battle.active(1, position.slot).species().id);
        } else {
            const std::size_t index = battle.activeIndex(0, position.slot);
            for (ActiveSlot& foe : sides[1].slots) foe.faced.insert(index);
        }
        events.push_back(subjectEvent("send_out", battle, position));
        {
            HistoryEntry entry;
            entry.turn = battle.turn();
            entry.kind = HistoryKind::SwitchedIn;
            entry.uid = BattleAccess::slotUid(battle, position);
            entry.side = position.side;
            entry.slot = position.slot;
            BattleAccess::history(battle).record(std::move(entry));
        }
        entryAbilities(battle, position, events);
        refreshForm(battle, position, events);
    }

    void refreshForms(Battle& battle, Events& events) const {
        for (int uid : activeUids(battle))
            if (const auto position = findByUid(battle, uid)) refreshForm(battle, *position, events);
    }

    void refreshForm(Battle& battle, BattlePosition position, Events& events) const {
        Pokemon& pokemon = BattleAccess::active(battle, position);
        if (pokemon.isFainted() || (pokemon.isTransformed() && !pokemon.isBattleForm())) return;
        const SpeciesData& base = pokemon.baseSpecies();
        const SpeciesData* wanted = nullptr;
        for (const BattleForm& form : base.battleForms) {
            bool active = false;
            switch (form.trigger) {
            case FormTrigger::Weather: active = battle.weather() == form.weatherId; break;
            case FormTrigger::HeldItem: active = pokemon.heldItemId() == form.itemId; break;
            case FormTrigger::HpBelow:
                active = pokemon.hp() * 100 < pokemon.maxHp() * form.hpBelowPercent ||
                         (pokemon.isBattleForm() && pokemon.species().id == form.speciesId);
                break;
            }
            if (active) {
                wanted = &data_.species(form.speciesId);
                break;
            }
        }
        const SpeciesData& current = pokemon.species();
        if (!wanted) {
            if (!pokemon.isBattleForm()) return;
            pokemon.revertTransform();
        } else if (&current == wanted) {
            return;
        } else {
            pokemon.assumeForm(*wanted);
        }
        events.push_back(subjectEvent("form_changed", battle, position).with("newSpecies", pokemon.species().id));
    }

    void entryAbilities(Battle& battle, BattlePosition position, Events& events) const {
        const Pokemon& entering = BattleAccess::active(battle, position);
        for (const EntryStatStageAbility& entry : abilityEffects<EntryStatStageAbility>(data_, entering)) {
            events.push_back(subjectEvent("ability_activated", battle, position).with("ability", entering.abilityId()));
            const std::size_t foeSide = 1 - position.side;
            for (std::size_t slot = 0; slot < battle.activeCount(foeSide); ++slot) {
                if (BattleAccess::active(battle, {foeSide, slot}).isFainted()) continue;
                changeStatStage(data_, battle, events, {foeSide, slot}, entry.stat, entry.stages);
            }
        }
    }

    void sendOut(Battle& battle, BattlePosition position, std::size_t partyIndex, Events& events) const {
        BattleAccess::active(battle, position).revertTransform();
        ActiveSlot fresh;
        fresh.partyIndex = partyIndex;
        fresh.uid = BattleAccess::newUid(battle);
        BattleAccess::slot(battle, position) = std::move(fresh);
        enter(battle, position, events);
    }

    bool canAct(Battle& battle, BattlePosition position, Events& events) const {
        Pokemon& pokemon = BattleAccess::active(battle, position);
        ActiveSlot& s = BattleAccess::slot(battle, position);
        const BattleConfig& config = data_.battleConfig();

        const auto statusCheck = [&](StatusPhase phase) {
            if (pokemon.status().isNone()) return true;
            const IStatusEffect& effect = data_.statusEffects().effect(pokemon.status());
            if (effect.phase() != phase) return true;
            int counter = pokemon.statusCounter();
            const StatusTurn turn = effect.beforeAction(counter, random_, config);
            pokemon.setStatusCounter(counter);
            if (turn.cure) pokemon.clearStatus();
            if (!turn.event.empty()) events.push_back(subjectEvent(turn.event, battle, position));
            return turn.acts;
        };
        if (!statusCheck(StatusPhase::BeforeFlinch)) return false;
        if (s.flinched) {
            events.push_back(subjectEvent("flinched", battle, position));
            return false;
        }
        if (!statusCheck(StatusPhase::AfterFlinch)) return false;
        if (s.infatuatedWithUid != 0) {
            if (!findByUid(battle, s.infatuatedWithUid)) {
                s.infatuatedWithUid = 0;
            } else {
                events.push_back(subjectEvent("in_love", battle, position));
                if (random_.chance(config.infatuationImmobilizePercent)) {
                    events.push_back(subjectEvent("immobilized_by_love", battle, position));
                    return false;
                }
            }
        }
        if (s.confusionTurns > 0) {
            if (--s.confusionTurns == 0) {
                events.push_back(subjectEvent("confusion_ended", battle, position));
            } else {
                events.push_back(subjectEvent("confused", battle, position));
                if (random_.chance(config.confusionSelfHitPercent)) {
                    hurtItself(battle, position, events);
                    return false;
                }
            }
        }
        return true;
    }

    void hurtItself(Battle& battle, BattlePosition position, Events& events) const {
        MoveData blow;
        blow.id = "confusion";
        blow.type = 0;
        blow.category = MoveCategory::Physical;
        blow.power = data_.battleConfig().confusionSelfHitPower;
        blow.accuracy = 0;
        blow.pp = 1;
        blow.priority = 0;
        blow.typeless = true;
        Pokemon& pokemon = BattleAccess::active(battle, position);
        const int amount = pokemon.takeDamage(computeDamage(data_, battle, position, position, blow, {false, 100, false}));
        BattleEvent event = subjectEvent("hurt_itself", battle, position);
        event.with("amount", amount);
        addHp(event, pokemon);
        events.push_back(std::move(event));
    }

    bool rollsCritical(int stage) const {
        const auto& denominators = data_.battleConfig().criticalStageDenominators;
        const int index = std::clamp(stage, 0, static_cast<int>(denominators.size()) - 1);
        const int denominator = denominators[static_cast<std::size_t>(index)];
        return denominator <= 1 || random_.nextInt(1, denominator) == 1;
    }

    void fight(Battle& battle, BattlePosition user, const QueuedAction& q, bool targetMovesLater,
               Events& events) const {
        ActiveSlot& own = BattleAccess::slot(battle, user);
        if (!canAct(battle, user, events)) {
            own.charging.clear();
            return;
        }
        Pokemon& attacker = BattleAccess::active(battle, user);
        const bool continuing = !own.charging.empty();
        const bool struggling = !continuing && !anyMoveHasPp(attacker);
        if (struggling) events.push_back(subjectEvent("no_moves_left", battle, user));
        const MoveData& move = data_.move(continuing   ? own.charging
                                          : struggling ? data_.battleConfig().struggleMove
                                                       : attacker.moves()[q.action.index].moveId);
        if (!struggling && !continuing) {
            attacker.usePp(q.action.index);
            own.lastMoveSlot = static_cast<int>(q.action.index);
        }
        events.push_back(subjectEvent("move_used", battle, user).with("move", move.id));
        {
            HistoryEntry entry;
            entry.turn = battle.turn();
            entry.kind = HistoryKind::MoveUsed;
            entry.uid = own.uid;
            entry.side = user.side;
            entry.slot = user.slot;
            entry.moveId = move.id;
            entry.targetUid = q.targetUid.value_or(0);
            BattleAccess::history(battle).record(std::move(entry));
        }
        own.charging.clear();
        for (const MoveEffect& effect : move.effects) {
            if (!std::holds_alternative<ChargeEffect>(effect) || continuing) continue;
            const std::string& skip = std::get<ChargeEffect>(effect).skipWeather;
            if (!skip.empty() && battle.weather() == skip) continue;
            own.charging = move.id;
            events.push_back(subjectEvent("charging", battle, user).with("move", move.id));
            return;
        }
        const bool protecting = std::any_of(move.effects.begin(), move.effects.end(), [](const MoveEffect& effect) {
            return std::holds_alternative<ProtectEffect>(effect);
        });
        if (!protecting) BattleAccess::slot(battle, user).protectStreak = 0;

        std::optional<BattlePosition> chosen;
        if (q.targetUid) chosen = findByUid(battle, *q.targetUid);
        const std::vector<BattlePosition> targets = moveTargets(battle, user, move, chosen);
        const bool spread = targets.size() > 1;
        for (BattlePosition target : targets) hitTarget(battle, user, target, move, spread, targetMovesLater, events);
    }

    void hitTarget(Battle& battle, BattlePosition user, BattlePosition target, const MoveData& move, bool spread,
                   bool targetMovesLater, Events& events) const {
        if (BattleAccess::active(battle, target).isFainted()) return;
        const BattleConfig& config = data_.battleConfig();
        if (target != user && BattleAccess::slot(battle, target).shielded) {
            events.push_back(subjectEvent("protected", battle, target));
            return;
        }
        HitPlan plan;
        for (const MoveEffect& effect : move.effects) moveEffectHandler(effect).plan(effect, plan);
        if (isDamaging(move) && target != user) {
            for (const TypeImmunityAbility& immunity :
                 abilityEffects<TypeImmunityAbility>(data_, BattleAccess::active(battle, target)))
                if (immunity.moveType == move.type) {
                    events.push_back(subjectEvent("ability_immune", battle, target)
                                         .with("ability", BattleAccess::active(battle, target).abilityId()));
                    return;
                }
        }
        if (plan.oneHitKo && target != user) {
            const int levelGap = BattleAccess::active(battle, user).level() - BattleAccess::active(battle, target).level();
            if (levelGap < 0 || random_.nextInt(1, 100) > std::min(100, move.accuracy + levelGap)) {
                events.push_back(subjectEvent("missed", battle, user));
                return;
            }
        } else if (!move.neverMisses() && target != user) {
            const int chance = accuracyPercent(move.accuracy, battle.stage(user.side, user.slot, StageStat::Accuracy),
                                               battle.stage(target.side, target.slot, StageStat::Evasion),
                                               config.statStageLimit);
            if (random_.nextInt(1, 100) > chance) {
                events.push_back(subjectEvent("missed", battle, user));
                return;
            }
        }

        const bool damaging = isDamaging(move);
        int totalDamage = 0;
        if (damaging) {
            Pokemon& defender = BattleAccess::active(battle, target);
            const double effectiveness = typeMultiplier(data_, move, defender);
            if (effectiveness == 0.0) {
                events.push_back(subjectEvent("no_effect", battle, target));
                return;
            }
            const bool fixed = plan.oneHitKo || plan.fixedDamage > 0 || plan.fixedEqualsLevel;
            const int hits = fixed ? 1
                             : plan.minHits == plan.maxHits ? plan.minHits
                                                           : random_.nextInt(plan.minHits, plan.maxHits);
            int landed = 0;
            for (int i = 0; i < hits && !defender.isFainted(); ++i) {
                const bool critical = !fixed && rollsCritical(plan.criticalStage);
                const int roll = fixed ? 100 : random_.nextInt(config.randomDamageMinPercent, config.randomDamageMaxPercent);
                int amount = 0;
                if (plan.oneHitKo) amount = defender.hp();
                else if (plan.fixedEqualsLevel) amount = BattleAccess::active(battle, user).level();
                else if (plan.fixedDamage > 0) amount = plan.fixedDamage;
                else amount = computeDamage(data_, battle, user, target, move, {critical, roll, spread});
                if (amount >= defender.hp() && defender.hp() == defender.maxHp() && target != user) {
                    if (const auto item = data_.findItem(defender.heldItemId());
                        item && item->get().held && item->get().held->surviveAtFull) {
                        amount = defender.hp() - 1;
                        events.push_back(subjectEvent("held_item_survived", battle, target).with("item", item->get().id));
                        defender.setHeldItem("");
                    }
                }
                const int damage = defender.takeDamage(amount);
                if (plan.oneHitKo) events.push_back(subjectEvent("one_hit_ko", battle, target));
                totalDamage += damage;
                ++landed;
                BattleEvent event = subjectEvent("damage", battle, target);
                event.with("amount", damage);
                addHp(event, defender);
                events.push_back(std::move(event));
                if (critical) events.push_back(BattleEvent("critical"));
            }
            if (effectiveness > 1.0) events.push_back(BattleEvent("super_effective"));
            if (effectiveness < 1.0) events.push_back(BattleEvent("not_very_effective"));
            if (landed > 1) events.push_back(BattleEvent("hit_count").with("count", landed));
            if (landed > 0 && move.category == MoveCategory::Physical && target != user)
                contactAbilities(battle, user, target, events);
            if (landed > 0 && target != user) heldItemReactions(battle, user, target, move, events);
        }

        const std::function<void(const MoveData&)> callMove = [&](const MoveData& called) {
            events.push_back(subjectEvent("move_used", battle, user).with("move", called.id));
            const std::vector<BattlePosition> aimed = moveTargets(battle, user, called, target);
            for (BattlePosition aim : aimed)
                hitTarget(battle, user, aim, called, aimed.size() > 1, targetMovesLater, events);
        };
        EffectContext context{data_, random_,     battle, user,    target, move,
                              totalDamage, damaging, targetMovesLater, events, callMove};
        for (const MoveEffect& effect : move.effects) moveEffectHandler(effect).apply(effect, context);
    }

    void heldItemReactions(Battle& battle, BattlePosition user, BattlePosition target, const MoveData& move,
                           Events& events) const {
        auto reaction = [&](BattlePosition holderPosition, BattlePosition victimPosition, int percent, const char* key) {
            Pokemon& holder = BattleAccess::active(battle, holderPosition);
            Pokemon& victim = BattleAccess::active(battle, victimPosition);
            if (percent <= 0 || victim.isFainted()) return;
            const int dealt = victim.takeDamage(std::max(1, victim.maxHp() * percent / 100));
            BattleEvent event = subjectEvent(key, battle, victimPosition);
            event.with("item", holder.heldItemId()).with("amount", dealt);
            addHp(event, victim);
            events.push_back(std::move(event));
        };
        const Pokemon& attacker = BattleAccess::active(battle, user);
        if (const auto item = data_.findItem(attacker.heldItemId()); item && item->get().held)
            reaction(user, user, item->get().held->recoilPercent, "held_item_recoil");
        const Pokemon& defender = BattleAccess::active(battle, target);
        if (move.category == MoveCategory::Physical && !defender.isFainted())
            if (const auto item = data_.findItem(defender.heldItemId()); item && item->get().held)
                reaction(target, user, item->get().held->contactDamagePercent, "held_item_contact");
    }

    void contactAbilities(Battle& battle, BattlePosition attackerPosition, BattlePosition defenderPosition,
                          Events& events) const {
        Pokemon& attacker = BattleAccess::active(battle, attackerPosition);
        const Pokemon& defender = BattleAccess::active(battle, defenderPosition);
        for (const ContactStatusAbility& contact : abilityEffects<ContactStatusAbility>(data_, defender)) {
            if (attacker.isFainted() || attacker.status() != Status::None) return;
            if (contact.chancePercent < 100 && !random_.chance(contact.chancePercent)) continue;
            bool blocked = false;
            for (const StatusImmunityAbility& immunity : abilityEffects<StatusImmunityAbility>(data_, attacker))
                if (std::find(immunity.statuses.begin(), immunity.statuses.end(), contact.status) !=
                    immunity.statuses.end())
                    blocked = true;
            if (blocked) {
                events.push_back(subjectEvent("ability_blocked", battle, attackerPosition)
                                     .with("ability", attacker.abilityId()));
                continue;
            }
            const BattleConfig& config = data_.battleConfig();
            const int counter = data_.statusEffects().effect(contact.status).initialCounter(random_, config);
            if (!attacker.setStatus(contact.status, counter)) continue;
            events.push_back(subjectEvent("ability_activated", battle, defenderPosition)
                                 .with("ability", defender.abilityId()));
            events.push_back(subjectEvent("status_inflicted", battle, attackerPosition)
                                 .with("status", std::string(statusId(contact.status))));
            return;
        }
    }

    void useItem(Battle& battle, std::size_t side, const BattleAction& action, Events& events) const {
        BattleSideState& s = BattleAccess::sides(battle)[side];
        Trainer& trainer = s.trainer.get();
        Pokemon& target = trainer.partyMember(action.index);
        const int hpBefore = target.hp();
        const Status statusBefore = target.status();
        const bool wasFainted = target.isFainted();

        const ItemUseResult result = items_.useFromBag(trainer.bag(), action.itemId, target);
        if (!result.used) return;
        if (side == 0)
            events.push_back(pokemonEvent("item_used", 0, target).with("item", action.itemId));
        else
            events.push_back(pokemonEvent("foe_item_used", side, target)
                                 .with("item", action.itemId)
                                 .with("trainer", s.nameKey));
        if (wasFainted && !target.isFainted()) events.push_back(pokemonEvent("revived", side, target));
        if (target.hp() > hpBefore && !wasFainted)
            events.push_back(pokemonEvent("hp_restored", side, target).with("amount", target.hp() - hpBefore));
        if (statusBefore != Status::None && target.status() == Status::None)
            events.push_back(pokemonEvent("status_cured", side, target)
                                 .with("status", std::string(statusId(statusBefore)))
                                 .with("index", static_cast<int>(action.index)));
    }

    void throwBall(Battle& battle, const QueuedAction& q, Events& events) const {
        Player& player = BattleAccess::player(battle);
        if (!player.bag().has(q.action.itemId)) return;
        std::optional<BattlePosition> chosen;
        if (q.targetUid) chosen = findByUid(battle, *q.targetUid);
        if (!chosen || chosen->side != 1 || BattleAccess::active(battle, *chosen).isFainted()) {
            chosen.reset();
            for (std::size_t slot = 0; slot < battle.activeCount(1); ++slot)
                if (!battle.active(1, slot).isFainted()) {
                    chosen = BattlePosition{1, slot};
                    break;
                }
        }
        if (!chosen) return;
        const BattlePosition position = *chosen;

        const ItemData& item = data_.item(q.action.itemId);
        const CatchEffect ball = catchEffectOf(item);
        player.bag().remove(q.action.itemId);
        events.push_back(BattleEvent("ball_thrown").with("item", q.action.itemId));

        Pokemon& wild = BattleAccess::active(battle, position);
        const BattleConfig& config = data_.battleConfig();
        double statusBonus = 1.0;
        if (!wild.status().isNone())
            statusBonus = data_.statusEffects().effect(wild.status()).catchBonus(config);

        const double maxHp = wild.maxHp();
        const double a = std::max(1.0, (3.0 * maxHp - 2.0 * wild.hp()) * wild.species().catchRate *
                                           ball.multiplier * statusBonus / (3.0 * maxHp));
        const int maxShakes = config.catchShakes;
        int shakes = maxShakes;
        if (!ball.guaranteed && a < config.catchGuaranteedAbove) {
            const double b = config.catchShakeNumerator / std::sqrt(std::sqrt(config.catchShakeDenominator / a));
            shakes = 0;
            while (shakes < maxShakes && random_.nextInt(0, config.catchRollRange) < b) ++shakes;
        }
        if (shakes > 0 && shakes < maxShakes) events.push_back(BattleEvent("ball_shakes").with("count", shakes));
        if (shakes < maxShakes) {
            events.push_back(subjectEvent("broke_free", battle, position));
            return;
        }

        auto& sides = BattleAccess::sides(battle);
        PokemonState state = wild.snapshot();
        state.ownerId = player.id();
        state.originalTrainerId = player.id();
        state.originalTrainerName = player.name();
        state.originalTrainerNumber = player.trainerNumber();
        const std::size_t wildIndex = sides[1].slots[position.slot].partyIndex;
        sides[1].trainer.get().removeFromParty(wildIndex);
        sides[1].slots.erase(sides[1].slots.begin() + static_cast<std::ptrdiff_t>(position.slot));
        for (ActiveSlot& other : sides[1].slots)
            if (other.partyIndex > wildIndex) --other.partyIndex;
        Pokemon caught(data_, std::move(state));
        const std::string speciesId = caught.species().id;
        const std::string nickname = caught.nickname();
        const ReceiveDestination destination = player.receivePokemon(std::move(caught));
        events.push_back(BattleEvent("caught").with("species", speciesId).with("nickname", nickname));
        if (destination == ReceiveDestination::Pc)
            events.push_back(BattleEvent("sent_to_pc").with("species", speciesId).with("nickname", nickname));
        if (!sides[1].trainer.get().hasAblePokemon()) finish(battle, BattleOutcome::Caught);
    }

    int fastestSpeed(const Battle& battle, std::size_t side) const {
        int best = 1;
        for (std::size_t slot = 0; slot < battle.activeCount(side); ++slot)
            best = std::max(best, effectiveSpeed(data_, battle, {side, slot}));
        return best;
    }

    void run(Battle& battle, Events& events) const {
        for (std::size_t slot = 0; slot < battle.activeCount(0); ++slot)
            if (battle.isTrapped(0, slot)) {
                events.push_back(BattleEvent("cannot_escape"));
                return;
            }
        const int playerSpeed = fastestSpeed(battle, 0);
        const int wildSpeed = fastestSpeed(battle, 1);
        int& attempts = BattleAccess::escapeAttempts(battle);
        ++attempts;
        bool escaped = playerSpeed >= wildSpeed;
        if (!escaped) {
            const BattleConfig& rules = data_.battleConfig();
            const int odds = playerSpeed * rules.escapeSpeedFactor / wildSpeed + rules.escapeAttemptBonus * attempts;
            escaped = odds > rules.escapeRollRange || random_.nextInt(0, rules.escapeRollRange) < odds;
        }
        if (escaped) {
            events.push_back(BattleEvent("ran_away"));
            finish(battle, BattleOutcome::Escaped);
        } else {
            events.push_back(BattleEvent("cannot_escape"));
        }
    }

    static void finish(Battle& battle, BattleOutcome outcome) {
        for (std::size_t side = 0; side < 2; ++side)
            for (std::size_t slot = 0; slot < battle.activeCount(side); ++slot)
                BattleAccess::active(battle, {side, slot}).revertTransform();
        BattleAccess::outcome(battle) = outcome;
        BattleAccess::state(battle) = BattleState::Finished;
    }

    void endOfTurn(Battle& battle, Events& events) const {
        const BattleConfig& config = data_.battleConfig();
        std::vector<std::pair<int, int>> order;
        for (std::size_t side = 0; side < 2; ++side)
            for (std::size_t slot = 0; slot < battle.activeCount(side); ++slot)
                order.emplace_back(effectiveSpeed(data_, battle, {side, slot}), BattleAccess::slotUid(battle, {side, slot}));
        std::stable_sort(order.begin(), order.end(), [](const auto& a, const auto& b) { return a.first > b.first; });

        for (const auto& [speed, uid] : order) {
            if (battle.finished()) return;
            const auto found = findByUid(battle, uid);
            if (!found) continue;
            const BattlePosition position = *found;
            Pokemon& pokemon = BattleAccess::active(battle, position);
            if (pokemon.isFainted()) continue;
            ActiveSlot& trapSlot = BattleAccess::slot(battle, position);
            if (trapSlot.trappedTurns > 0) {
                const int dealt = pokemon.takeDamage(std::max(1, pokemon.maxHp() / config.trapDamageDenominator));
                BattleEvent trap = subjectEvent("trap_damage", battle, position);
                trap.with("amount", dealt);
                addHp(trap, pokemon);
                events.push_back(std::move(trap));
                if (--trapSlot.trappedTurns == 0 && !pokemon.isFainted())
                    events.push_back(subjectEvent("trap_ended", battle, position));
                if (pokemon.isFainted()) {
                    resolveFaints(battle, events);
                    continue;
                }
            }
            if (pokemon.status().isNone()) continue;
            int counter = pokemon.statusCounter();
            const int amount = data_.statusEffects().effect(pokemon.status()).residualDamage(counter, pokemon.maxHp(), config);
            pokemon.setStatusCounter(counter);
            if (amount <= 0) continue;
            const Status status = pokemon.status();
            const int dealt = pokemon.takeDamage(amount);
            BattleEvent event = subjectEvent("residual_damage", battle, position);
            event.with("status", std::string(statusId(status))).with("amount", dealt);
            addHp(event, pokemon);
            events.push_back(std::move(event));
            resolveFaints(battle, events);
        }
        weatherEndOfTurn(battle, events);
        if (battle.finished()) return;
        terrainEndOfTurn(battle, events);
        if (battle.finished()) return;
        for (std::size_t side = 0; side < 2; ++side)
            for (std::size_t index = 0; index < 2; ++index) {
                int& turns = BattleAccess::sides(battle)[side].screenTurns[index];
                if (turns > 0 && --turns == 0)
                    events.push_back(BattleEvent("screen_ended")
                                         .with("side", static_cast<int>(side))
                                         .with("category", index == 0 ? "physical" : "special"));
            }
        heldItemsEndOfTurn(battle, events);
        if (!battle.finished()) checkHeldItems(battle, events);
        if (!battle.finished()) refreshForms(battle, events);
        if (battle.finished()) return;
        for (auto& s : BattleAccess::sides(battle))
            for (ActiveSlot& slot : s.slots) {
                slot.flinched = false;
                slot.shielded = false;
            }
    }

    std::vector<int> activeUids(const Battle& battle) const {
        std::vector<int> uids;
        for (std::size_t side = 0; side < 2; ++side)
            for (std::size_t slot = 0; slot < battle.activeCount(side); ++slot)
                uids.push_back(BattleAccess::slotUid(battle, {side, slot}));
        return uids;
    }

    void checkHeldItems(Battle& battle, Events& events) const {
        for (int uid : activeUids(battle)) {
            const auto position = findByUid(battle, uid);
            if (!position) continue;
            Pokemon& pokemon = BattleAccess::active(battle, *position);
            if (pokemon.isFainted() || pokemon.heldItemId().empty()) continue;
            const auto found = data_.findItem(pokemon.heldItemId());
            if (!found || !found->get().held || !found->get().held->trigger) continue;
            const ItemData& item = found->get();
            const HeldItemData& held = *item.held;
            bool triggered = false;
            if (*held.trigger == HeldTrigger::HpBelow)
                triggered = pokemon.hp() * 100 < pokemon.maxHp() * held.hpBelowPercent;
            else if (*held.trigger == HeldTrigger::Status)
                triggered = pokemon.status() != Status::None;
            if (triggered && held.stageBoostStat) {
                events.push_back(pokemonEvent("held_item_used", position->side, pokemon).with("item", item.id));
                changeStatStage(data_, battle, events, *position, *held.stageBoostStat, held.stageBoostStages);
                if (held.consume) pokemon.setHeldItem("");
                continue;
            }
            if (!triggered || !items_.canUse(item, pokemon)) continue;

            const int hpBefore = pokemon.hp();
            const Status statusBefore = pokemon.status();
            items_.use(item, pokemon);
            events.push_back(pokemonEvent("held_item_used", position->side, pokemon).with("item", item.id));
            if (pokemon.hp() > hpBefore)
                events.push_back(
                    pokemonEvent("hp_restored", position->side, pokemon).with("amount", pokemon.hp() - hpBefore));
            if (statusBefore != Status::None && pokemon.status() == Status::None)
                events.push_back(subjectEvent("status_cured", battle, *position)
                                     .with("status", std::string(statusId(statusBefore))));
            if (held.consume) pokemon.setHeldItem("");
        }
    }

    void heldItemsEndOfTurn(Battle& battle, Events& events) const {
        for (int uid : activeUids(battle)) {
            const auto position = findByUid(battle, uid);
            if (!position) continue;
            Pokemon& pokemon = BattleAccess::active(battle, *position);
            if (pokemon.isFainted() || pokemon.heldItemId().empty()) continue;
            const auto found = data_.findItem(pokemon.heldItemId());
            if (!found || !found->get().held || found->get().held->trigger != HeldTrigger::EndOfTurn) continue;
            if (pokemon.hp() >= pokemon.maxHp()) continue;
            const int amount = pokemon.heal(std::max(1, pokemon.maxHp() * found->get().held->healPercentMaxHp / 100));
            BattleEvent event = subjectEvent("held_item_heal", battle, *position);
            event.with("item", found->get().id).with("amount", amount);
            addHp(event, pokemon);
            events.push_back(std::move(event));
        }
    }

    void terrainEndOfTurn(Battle& battle, Events& events) const {
        if (battle.terrain().empty()) return;
        const auto found = data_.battleConfig().findTerrain(battle.terrain());
        if (!found) return;
        const TerrainData& terrain = found->get();
        if (terrain.healDenominator > 0)
            for (int uid : activeUids(battle)) {
                const auto position = findByUid(battle, uid);
                if (!position) continue;
                Pokemon& pokemon = BattleAccess::active(battle, *position);
                if (pokemon.isFainted() || pokemon.hp() >= pokemon.maxHp() || !isGrounded(data_, pokemon)) continue;
                const int amount = pokemon.heal(std::max(1, pokemon.maxHp() / terrain.healDenominator));
                BattleEvent event = subjectEvent("terrain_heal", battle, *position);
                event.with("terrain", terrain.id).with("amount", amount);
                addHp(event, pokemon);
                events.push_back(std::move(event));
            }
        int& turns = BattleAccess::terrainTurns(battle);
        if (turns > 0 && --turns == 0) {
            events.push_back(BattleEvent("terrain_ended").with("terrain", battle.terrain()));
            BattleAccess::terrain(battle).clear();
        }
    }

    void weatherEndOfTurn(Battle& battle, Events& events) const {
        if (battle.weather().empty()) return;
        const auto found = data_.battleConfig().findWeather(battle.weather());
        if (!found) return;
        const WeatherData& weather = found->get();
        if (weather.residualDenominator > 0) {
            std::vector<int> uids;
            for (std::size_t side = 0; side < 2; ++side)
                for (std::size_t slot = 0; slot < battle.activeCount(side); ++slot)
                    uids.push_back(BattleAccess::slotUid(battle, {side, slot}));
            for (int uid : uids) {
                if (battle.finished()) return;
                const auto position = findByUid(battle, uid);
                if (!position) continue;
                Pokemon& pokemon = BattleAccess::active(battle, *position);
                if (pokemon.isFainted()) continue;
                const auto& types = pokemon.species().types;
                const bool immune = std::any_of(types.begin(), types.end(), [&](std::size_t type) {
                    return std::find(weather.immuneTypes.begin(), weather.immuneTypes.end(), type) !=
                           weather.immuneTypes.end();
                });
                if (immune) continue;
                const int dealt = pokemon.takeDamage(std::max(1, pokemon.maxHp() / weather.residualDenominator));
                BattleEvent event = subjectEvent("weather_damage", battle, *position);
                event.with("weather", weather.id).with("amount", dealt);
                addHp(event, pokemon);
                events.push_back(std::move(event));
                resolveFaints(battle, events);
            }
        }
        int& turns = BattleAccess::weatherTurns(battle);
        if (turns > 0 && --turns == 0) {
            events.push_back(BattleEvent("weather_ended").with("weather", battle.weather()));
            BattleAccess::weather(battle).clear();
        }
    }

    static void recordFaint(Battle& battle, BattlePosition position) {
        HistoryEntry entry;
        entry.turn = battle.turn();
        entry.kind = HistoryKind::Fainted;
        entry.uid = BattleAccess::slotUid(battle, position);
        entry.side = position.side;
        entry.slot = position.slot;
        BattleAccess::history(battle).record(std::move(entry));
    }

    void resolveFaints(Battle& battle, Events& events) const {
        auto& sides = BattleAccess::sides(battle);
        if (battle.finished()) return;

        for (std::size_t slot = 0; slot < sides[1].slots.size();) {
            const BattlePosition position{1, slot};
            if (!BattleAccess::active(battle, position).isFainted()) {
                ++slot;
                continue;
            }
            events.push_back(subjectEvent("fainted", battle, position));
            recordFaint(battle, position);
            giveExperience(battle, position, events);
            const auto bench = benchIndexes(battle, 1);
            if (bench.empty()) {
                sides[1].slots.erase(sides[1].slots.begin() + static_cast<std::ptrdiff_t>(slot));
                continue;
            }
            std::size_t next = sides[1].ai->chooseSwitch(battle, 1);
            if (std::find(bench.begin(), bench.end(), next) == bench.end()) next = bench.front();
            sendOut(battle, position, next, events);
            ++slot;
        }
        if (!sides[1].trainer.get().hasAblePokemon()) {
            if (battle.kind() == BattleKind::Trainer && BattleAccess::prizeMoney(battle) > 0) {
                BattleAccess::player(battle).addMoney(BattleAccess::prizeMoney(battle));
                events.push_back(BattleEvent("money_gained").with("amount", BattleAccess::prizeMoney(battle)));
            }
            events.push_back(BattleEvent("battle_won"));
            finish(battle, BattleOutcome::Won);
            return;
        }

        for (std::size_t slot = 0; slot < sides[0].slots.size(); ++slot) {
            const BattlePosition position{0, slot};
            ActiveSlot& s = sides[0].slots[slot];
            if (BattleAccess::active(battle, position).isFainted() && !s.faintHandled) {
                s.faintHandled = true;
                events.push_back(subjectEvent("fainted", battle, position));
                recordFaint(battle, position);
            }
        }
        if (!sides[0].trainer.get().hasAblePokemon()) {
            events.push_back(BattleEvent("battle_lost"));
            finish(battle, BattleOutcome::Lost);
        }
    }

    void giveExperience(Battle& battle, BattlePosition foePosition, Events& events) const {
        Player& player = BattleAccess::player(battle);
        const Pokemon& foe = battle.active(foePosition.side, foePosition.slot);

        std::vector<std::size_t> earners;
        for (std::size_t index : BattleAccess::slot(battle, foePosition).faced)
            if (!player.party()[index].isFainted()) earners.push_back(index);
        if (earners.empty()) return;

        const BattleConfig& rules = data_.battleConfig();
        int total = foe.species().baseExperience * foe.level() / rules.experienceDivisor;
        if (battle.kind() == BattleKind::Trainer) total = total * rules.trainerExperiencePercent / 100;
        const int share = std::max(1, total / static_cast<int>(earners.size()));

        std::map<std::size_t, int> amounts;
        for (std::size_t index : earners) amounts[index] = share;
        for (std::size_t index = 0; index < player.party().size(); ++index) {
            const Pokemon& holder = player.party()[index];
            if (holder.isFainted() || amounts.contains(index) || holder.heldItemId().empty()) continue;
            const auto item = data_.findItem(holder.heldItemId());
            if (!item || !item->get().held || item->get().held->shareExperiencePercent == 0) continue;
            amounts[index] = std::max(1, share * item->get().held->shareExperiencePercent / 100);
        }

        for (const auto& [index, amount] : amounts) {
            Pokemon& winner = player.partyMember(index);
            const bool participated = std::find(earners.begin(), earners.end(), index) != earners.end();
            if (winner.level() < winner.maxLevel()) {
                events.push_back(pokemonEvent("exp_gained", 0, winner).with("amount", amount));
                const LevelUpResult up = winner.gainExperience(amount);
                if (up.levelsGained > 0)
                    events.push_back(pokemonEvent("level_up", 0, winner)
                                         .with("level", up.newLevel)
                                         .with("index", static_cast<int>(index)));
                for (const auto& move : up.learnedMoves)
                    events.push_back(pokemonEvent("move_learned", 0, winner).with("move", move));
                for (const auto& move : up.pendingMoves)
                    events.push_back(pokemonEvent("wants_to_learn", 0, winner).with("move", move));
            }
            if (!participated) continue;
            for (std::size_t i = 0; i < kStatCount; ++i)
                if (foe.species().evYield[i] > 0) winner.addEv(static_cast<Stat>(i), foe.species().evYield[i]);
        }
    }

    const IDataRepository& data_;
    IRandom& random_;
    const IItemService& items_;
    const IBattleAIRegistry& ais_;
};

}
}

std::unique_ptr<IBattleStepper> createBattleStepper(const IDataRepository& data, IRandom& random,
                                                    const IItemService& items,
                                                    const IBattleAIRegistry& ais) {
    return std::make_unique<impl::BattleStepper>(data, random, items, ais);
}

}
