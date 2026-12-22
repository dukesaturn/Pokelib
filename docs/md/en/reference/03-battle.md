# 3. Battle

[Italiano](../../it/reference/03-battle.md) · [← Reference](00-index.md)

Guide chapter: [Battles](../guide/06-battles.md). The `Battle` and `BattleAction` objects are in the [models](06-models.md#battle).

**On this page**

| Entry | What it is for |
|---|---|
| [IBattleEngine: `battleEngine()`](#ibattleengine-battleengine) | Runs a whole battle |
| [IStatusRegistry: `statusEffects()`](#istatusregistry-statuseffects) | Registers status conditions |
| [IStatusEffect](#istatuseffect) | The behaviour of one status |
| [IBattleController](#ibattlecontroller) | The player's choices in battle (you write it) |
| [IBattleObserver](#ibattleobserver) | Receives what happens in battle (you write it) |
| [IBattleAI](#ibattleai) | The opponent's choices |
| [IBattleAIRegistry: `battleAis()`](#ibattleairegistry-battleais) | Registers AIs |
| [IBattleSessionService: `battleSessions()`](#ibattlesessionservice-battlesessions) | Battles inside a frame loop |

## IBattleEngine: `battleEngine()`

`run(setup, controller, observer)` runs the whole battle and returns the outcome: `Won`, `Lost`, `Caught`, `Escaped`. The observer can be omitted.

### Methods

| `BattleSetup` | Does |
|---|---|
| `againstWild(player, pokemon)` | wild battle, also with a vector |
| `againstTrainer(player, npc)` | battle against a trainer |
| `.withActivePerSide(n)` | doubles, triples... |
| `.withWeather(id)`, `.withTerrain(id)` | starting weather or terrain |

### Declaration

```cpp
class IBattleEngine {
public:
    BattleOutcome run(BattleSetup setup, IBattleController& controller,
                      IBattleObserver& observer) const;

    BattleOutcome run(BattleSetup setup, IBattleController& controller) const;
};
```

### Example

```cpp
auto automatic = createAiController(game.battleAis().create("smart"));
auto setup = BattleSetup::againstWild(player, game.pokemonFactory().create("zubat", 10))
                 .withActivePerSide(1)
                 .withWeather("rain");
BattleOutcome outcome = game.battleEngine().run(std::move(setup), *automatic);
```

`run` does not run the end-of-battle events. After a wild battle call `exploration().finishWild`. After a defeat call `defeat().resolve`. For trainers on the map use `trainerEncounters().challenge`, which also takes care of the victory.

### What you can do with it

Arenas, test battles, AI-versus-AI simulations, double battles in the rain.

### Replace

The engine, no. You change it with `config/battle.json` (numbers, weather, terrains), with moves, abilities and items in JSON, and with AIs.

### Used by the library in

Trainers on the map and battle sessions.

## IStatusRegistry: `statusEffects()`

It holds the behavior of every status condition. The six standard classes are already registered. The explanation, the tables and the examples are in [Battles: status conditions](../guide/06-battles.md#status-conditions).

### Methods

| Method | Does |
|---|---|
| `add(effect)` | registers a behavior; `std::invalid_argument` if the id is already registered or is not declared |
| `replace(effect)` | registers or replaces |
| `has(id)` | is there a behavior for that id? |
| `effect(status)` | the behavior of a status (one that does nothing if missing) |
| `missing()` | the declared statuses without a behavior |

### Declaration

```cpp
class IStatusRegistry {
public:
    void add(std::unique_ptr<IStatusEffect> effect);
    void replace(std::unique_ptr<IStatusEffect> effect);
    bool has(std::string_view id) const;
    const IStatusEffect& effect(const Status& status) const;
    std::vector<std::string> missing() const;
};
```

### Replace

`replace`. New statuses are declared in `customStatuses` of `battle.json`.

### Used by the library in

The battle engine, the damage calculation, the items that cure, and saving (to recognize the ids).

## IStatusEffect

The behaviour of **one** status condition. **You write it** when you want a new or different status, then register it in `statusEffects()`.

Only `id()` is mandatory: every other method has a default that changes nothing.

### Methods

| Method | Decides |
|---|---|
| `id()` | which status it is about |
| `initialCounter` | the starting counter (for example sleep turns) |
| `phase()` | whether it acts before or after flinching |
| `beforeAction` | whether the Pokémon acts, and whether it recovers |
| `residualDamage` | the damage at the end of the turn |
| `modifySpeed`, `physicalAttackMultiplier` | stat modifiers |
| `catchBonus` | how much it helps catching |
| `curedBy(cure)` | whether a given cure removes it |

Full examples are in [Battles: status conditions](../guide/06-battles.md#status-conditions).

### Declaration

```cpp
enum class StatusPhase { BeforeFlinch, AfterFlinch };

struct StatusTurn {
    bool acts = true;
    bool cure = false;
    std::string event;
};

class IStatusEffect {
public:
    std::string id() const;

    int initialCounter(IRandom&, const BattleConfig&) const;
    StatusPhase phase() const;
    StatusTurn beforeAction(int&, IRandom&, const BattleConfig&) const;
    int residualDamage(int&, int, const BattleConfig&) const;
    int modifySpeed(int speed) const;
    double physicalAttackMultiplier(const BattleConfig&) const;
    double catchBonus(const BattleConfig& config) const;
    bool curedBy(const Status& cure) const;
};
```

## IBattleController

It decides what the player does. **You write it.**

### Methods

| Method | When |
|---|---|
| `chooseAction(battle)` | every turn, once per active slot (`battle.actingSlot()`) |
| `chooseSwitch(battle)` | when you have to send out another Pokémon |

If the action is not valid it is asked for again. After 8 wrong attempts in a row the engine throws an error.

### Declaration

```cpp
class IBattleController {
public:
    BattleAction chooseAction(const Battle& battle);
    std::size_t chooseSwitch(const Battle& battle);
};

std::unique_ptr<IBattleController> createAiController(std::unique_ptr<IBattleAI> ai);
```

### What you can do with it

Menus, commands from the network, replays, an automatic player in tests.

### Replace

It is made for that. `createAiController(ai)` turns an AI into a controller.

## IBattleObserver

`onEvent(event)` receives everything that happens. **You write it.**

### Declaration

```cpp
class IBattleObserver {
public:
    void onEvent(const BattleEvent& event);
};
```

### Example

```cpp
class Sounds final : public IBattleObserver {
public:
    void onEvent(const BattleEvent& event) override {
        if (event.key() == "critical")
            std::cout << "BAM\n";
    }
};
```

### What you can do with it

Text, animations, sounds, logs, statistics. The list of keys is in [battle events](07-events.md#battle-events).

## IBattleAI

It decides for the opponent.

### Methods

| Method | Does |
|---|---|
| `chooseAction(battle, side, slot)` | the move |
| `chooseSwitch(battle, side)` | the replacement |

`random`, `greedy` and `smart` are included.

### Declaration

```cpp
class IBattleAI {
public:
    BattleAction chooseAction(const Battle& battle, std::size_t side, std::size_t slot);
    std::size_t chooseSwitch(const Battle& battle, std::size_t side);
};
```

## IBattleAIRegistry: `battleAis()`

### Methods

| Method | Does |
|---|---|
| `add(id, factory)` | registers, and **replaces** if the id exists |
| `has(id)`, `ids()` | to know what is there |
| `create(id)` | a new AI |

**Replacing an AI:** write the class and register it. A trainer uses it with `"ai": "first_move"` in their JSON. If you register `"smart"`, you change the AI of everyone who uses it.

### Declaration

```cpp
using BattleAiFactory =
    std::function<std::unique_ptr<IBattleAI>(const IDataRepository&, IRandom&)>;

class IBattleAIRegistry {
public:
    void add(std::string id, BattleAiFactory factory);
    bool has(std::string_view id) const;
    std::vector<std::string> ids() const;
    std::unique_ptr<IBattleAI> create(std::string_view id) const;
};
```

### Example

```cpp
class FirstMoveAi final : public IBattleAI {
public:
    BattleAction chooseAction(const Battle& battle, std::size_t side,
                              std::size_t slot) override {
        const auto& moves = battle.active(side, slot).moves();
        for (std::size_t i = 0; i < moves.size(); ++i)
            if (moves[i].pp > 0)
                return BattleAction::fight(i);
        return BattleAction::fight(0);
    }

    std::size_t chooseSwitch(const Battle& battle, std::size_t side) override {
        return *battle.trainer(side).firstAbleIndex();
    }
};
```

```cpp
game.battleAis().add("first_move", [](const IDataRepository&, IRandom&) {
    return std::make_unique<FirstMoveAi>();
});
```

Register it right after `createGameContext()`.

## IBattleSessionService: `battleSessions()`

It is for when your game has a frame loop and cannot stay stuck inside `run`.

### Methods

| Method | Does |
|---|---|
| `wild(player, pokemon)` | wild battle, with end-of-battle events |
| `trainer(player, id)` | trainer on the map, with `victory` |
| `start(player, opponents, fight)` | a battle you build yourself |
| `menu(battle, slot, forced)` | the allowed choices, also useful in your controller |

`IBattleSession` has two methods: `poll()` and `answer(action)`. `poll` returns `BattleStep` (a sentence and a change to animate), `BattlePrompt` (it is up to you) or `BattleFinished`.

### Declaration

```cpp
class IBattleSessionService {
public:
    std::unique_ptr<IBattleSession>
    start(const Player& player, const std::vector<Pokemon>& foes, BattleFight fight) const;
    std::unique_ptr<IBattleSession> wild(Player& player, std::vector<Pokemon> wild) const;
    std::unique_ptr<IBattleSession> trainer(Player& player, std::string trainerId) const;

    BattleMenu menu(const Battle& battle, std::size_t slot, bool forcedSwitch) const;
};
```

### Example

```cpp
auto session = game.battleSessions().wild(player, {game.pokemonFactory().create("pidgey", 4)});
bool over = false;
while (!over) {
    auto update = session->poll();
    if (!update)
        continue;
    if (const auto* step = std::get_if<BattleStep>(&*update))
        std::cout << step->message << "\n";
    if (std::holds_alternative<BattlePrompt>(*update))
        session->answer(BattleAction::run());
    over = std::holds_alternative<BattleFinished>(*update);
}
```

The battle runs on another thread. Your events that run during the battle also run there. While the session is open do not modify the player from your thread, except to answer. Destroying the session interrupts the battle.

### Replace

With `start` you pass your own battle function, for example to add the weather:

```cpp
std::vector<Pokemon> foes{game.pokemonFactory().create("geodude", 12)};
auto rainy = game.battleSessions().start(
    player, foes,
    [&game, &player, foes](IBattleController& controller, IBattleObserver& observer) {
        return game.battleEngine().run(
            BattleSetup::againstWild(player, foes).withWeather("rain"), controller, observer);
    });
```

### Used by the library in

Nobody. A wrapper is enough.
