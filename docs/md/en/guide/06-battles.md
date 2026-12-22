# 6. Battles

[Italiano](../../it/guide/06-battles.md) · [Index](../00-index.md)

The battle loop is already written. You answer two questions: **what does the player do?** and **how do I show what happens?**

```mermaid
sequenceDiagram
    participant G as Your game
    participant M as Battle engine
    G->>M: run(setup, controller, observer)
    loop every turn
        M->>G: chooseAction (controller)
        M->>G: onEvent, onEvent... (observer)
    end
    M-->>G: outcome: won, lost, caught, fled
```

## In short

| I want... | I use |
|---|---|
| a battle from a terminal or a test | `battleEngine().run(setup, controller, observer)` |
| a battle in a frame-based game | `battleSessions().wild(player, wildPokemon)` |
| a trainer on the map | `trainerEncounters().challenge(player, id, controller, observer)` |
| an automatic player | `createAiController(battleAis().create("smart"))` |

- **Events that fire:** `level_up`, `pokemon_fainted`, `move_learn_requested`; at the end `victory`, `wild_victory`, `caught` or `fled`
- **You can change:** controller, observer and AI with classes of your own; numbers and weather in `battle.json`
- **All the details:** [battle](../reference/03-battle.md)

## The simplest battle

The decisions live in the **controller**, the presentation in the **observer**:

```cpp
#include <iostream>
#include "pokelib/Services.hpp"
using namespace pokelib;

struct FirstMove : IBattleController {
    BattleAction chooseAction(const Battle&) override {
        return BattleAction::fight(0);
    }

    std::size_t chooseSwitch(const Battle& b) override {
        return *b.trainer(0).firstAbleIndex();
    }
};

struct Print : IBattleObserver {
    const ILocalizationService& text;

    explicit Print(const ILocalizationService& t) : text(t) {}

    void onEvent(const BattleEvent& e) override {
        std::cout << describeBattleEvent(e, text) << '\n';
    }
};

int main() {
    auto game = createGameContext();
    GameState state = game->newGame("player", "Red");
    state.player().receivePokemon(game->pokemonFactory().create("charmander", 8));

    FirstMove controller;
    Print observer(game->localization());
    const BattleOutcome outcome = game->battleEngine().run(
        BattleSetup::againstWild(state.player(), game->pokemonFactory().create("pidgey", 4)),
        controller, observer);

    game->defeat().resolve(state.player(), outcome);   // if you lost, apply the consequences
}
```

This is the lowest level of control: `run` runs the battle and nothing else. After a wild battle call `finishWild`, which fires `wild_victory`, `caught` or `fled` (and therefore the evolutions):

```cpp
const std::vector<pokelib::Pokemon> enemies{game->pokemonFactory().create("pidgey", 4)};
const auto result = game->battleEngine().run(pokelib::BattleSetup::againstWild(player, enemies),
                                             controller, observer);
game->exploration().finishWild(player, result, enemies);
game->defeat().resolve(player, result);
```

`battleSessions().wild` already does it by itself.

Against a trainer only the setup changes:

```cpp
pokelib::Npc rival = game->trainerFactory().createNpc("rival_blue");
game->battleEngine().run(pokelib::BattleSetup::againstTrainer(player, rival), controller,
                         observer);
```

(For trainers on the map [`challenge`](11-places-and-people.md#trainers-on-the-map) is more convenient, since it also records the victory.)

## The player's actions

| Action | What it does | Notes |
|---|---|---|
| `BattleAction::fight(slot)` | uses a move | needs at least 1 PP |
| `BattleAction::switchTo(position)` | switches Pokémon | not if it is trapped |
| `BattleAction::useItem(id, position)` | uses an item | on a party member |
| `BattleAction::throwBall(id)` | throws a Ball | wild Pokémon only |
| `BattleAction::run()` | flees | wild Pokémon only |

When all PP are gone, the Pokémon uses Struggle by itself.

An impossible action does not lose the turn: the engine asks again. After 8 wrong answers in a row it throws `std::runtime_error`, so check your menu carefully.

## What the controller can read

```cpp
battle.active(0);                              // your Pokémon on the field
battle.active(1);                              // the opponent
battle.stage(0, pokelib::StageStat::Attack);   // boosts
battle.weather();
battle.terrain();
battle.turn();
battle.kind();                 // wild or trainer
battle.history().lastMove();   // what happened before
```

Side 0 is the player, side 1 is the opponent.

## Showing events

Everything that happens arrives as a `BattleEvent`: a key plus parameters. For ready-made text there is `describeBattleEvent`. For animations you look at the key:

```cpp
void animate(const pokelib::BattleEvent& e) {
    if (e.key() == "damage") {
        const int side = e.number("side");
        const int hp = e.number("hp");
        const int maxHp = e.number("maxHp");
        // lower the bar
    }
}
```

The most useful keys: `send_out`, `switch_out`, `move_used`, `missed`, `damage`, `critical`, `super_effective`, `fainted`, `status_inflicted`, `stat_rose`, `stat_fell`, `ball_thrown`, `ball_shakes`, `caught`, `exp_gained`, `level_up`, `wants_to_learn`, `money_gained`, `battle_won`, `battle_lost`. The complete list is the `battle.*` entries of `data/locales/en.json`.

## Battles in a frame-based game

`run` does not return until the battle is over: perfect from a terminal, awkward if you have to draw 60 times a second. Use a **session**: the battle runs on its own and you query it at every frame.

```cpp
// or wild(player, wildPokemon)
auto session = game->battleSessions().trainer(player, "youngster_joey");

// inside your drawing loop:
if (auto update = session->poll()) {
    if (auto* step = std::get_if<pokelib::BattleStep>(&*update)) {
        // step->message: the sentence
        // step->change: what to animate (enters, leaves, loses HP, faints, attacks)
    } else if (auto* choice = std::get_if<pokelib::BattlePrompt>(&*update)) {
        // choice->menu: moves, reserves, items, whether fleeing is possible
        // choice->fighters: who is on the field
        session->answer(pokelib::BattleAction::fight(0));   // when the player has chosen
    } else if (auto* done = std::get_if<pokelib::BattleFinished>(&*update)) {
        // done->outcome; done->error if something went wrong
    }
}
```

- `poll()` never waits: it returns the next update, or nothing.
- The menu is already prepared: translated names, only the items that make sense, only the possible switches.
- While the battle is running, **do not modify the player**: the engine is working on it. Wait for `BattleFinished`.
- Destroying the session interrupts the battle.

## The opponent: the AI

Every trainer picks theirs in the file (`"ai": "smart"`).

| Id | How it plays |
|---|---|
| `random` | at random (wild Pokémon) |
| `greedy` | the move that deals the most damage |
| `smart` | like `greedy`, but it switches Pokémon and uses healing items |

Want your own? Implement `IBattleAI` and register it at startup:

```cpp
struct Stubborn : pokelib::IBattleAI {
    pokelib::BattleAction chooseAction(const pokelib::Battle&, std::size_t,
                                       std::size_t) override {
        return pokelib::BattleAction::fight(0);
    }

    std::size_t chooseSwitch(const pokelib::Battle& b, std::size_t side) override {
        return *b.trainer(side).firstAbleIndex();
    }
};

game->battleAis().add("stubborn", [](const pokelib::IDataRepository&, pokelib::IRandom&) {
    return std::make_unique<Stubborn>();
});
```

An AI can also play **in place of the player** (demos, tests, automatic battles):

```cpp
auto pilot = pokelib::createAiController(game->battleAis().create("greedy"));
game->battleEngine().run(pokelib::BattleSetup::againstWild(player, wildPokemon), *pilot);
```

## Double battles and beyond

How many Pokémon per side is data: in `config/battle.json`, in the trainer's file, or for the single battle.

```cpp
game->battleEngine().run(
    pokelib::BattleSetup::againstTrainer(player, rival).withActivePerSide(2), controller,
    observer);
```

- `chooseAction` is called once for each of your Pokémon on the field; `battle.actingSlot()` tells you which one.
- The target is chosen like this: `BattleAction::fight(0).at(1, 1)` (side 1, position 1).
- Some moves hit everyone, and deal less damage to each.
- For a double battle between wild Pokémon pass a `std::vector<Pokemon>` to `againstWild`.

## Status conditions

Burn, freeze, paralysis, poison, bad poison and sleep are **behaviors in code**, one per class, registered by id. At every turn the engine asks the status the Pokémon has what to do.

```mermaid
flowchart TD
    turno["Start of a Pokémon's turn"] --> early{"Status with phase<br/>BeforeFlinch?"}
    early -- "yes (sleep, freeze)" --> a1["beforeAction: can it act?"]
    early -- no --> flinch
    a1 -- yes --> flinch["Flinch"]
    a1 -- no --> fine["Skip the turn"]
    flinch --> late{"Status with phase<br/>AfterFlinch?"}
    late -- "yes (paralysis)" --> a2["beforeAction: can it act?"]
    a2 -- yes --> mossa["Use the move"]
    a2 -- no --> fine
    late -- no --> mossa
    mossa --> res["At the end of the turn: residualDamage"]
```

The six standard classes are in `include/pokelib/status/` (`BurnStatusEffect`, `FreezeStatusEffect`, `ParalysisStatusEffect`, `PoisonStatusEffect`, `BadPoisonStatusEffect`, `SleepStatusEffect`) and register themselves. **The numbers** (percentages, durations, damage fractions) stay in the JSON: they are the ones in `battle.json`, and the class reads them from there.

A behavior (`IStatusEffect`) can define the following, all optional:

| Method | When the engine calls it | Default |
|---|---|---|
| `initialCounter(random, config)` | when the status is applied: duration or initial counter | 0 |
| `phase()` | whether the start-of-turn check goes before or after the flinch | `AfterFlinch` |
| `beforeAction(counter, random, config)` | at the start of the turn: returns `StatusTurn{acts, cure, event}`: whether it can act, whether it should be cured, which message to show | it acts |
| `residualDamage(counter, maxHp, config)` | at the end of the turn: the HP to remove (0 = nothing) | 0 |
| `modifySpeed(speed)` | when the turn order is computed | unchanged |
| `physicalAttackMultiplier(config)` | when a physical attacker attacks | 1 |
| `catchBonus(config)` | when you throw a Poké Ball | `catchOtherStatusBonus` |
| `curedBy(status)` | when an item cures: the Antidote also cures bad poison | cures only its own |

### Replacing a standard status

```cpp
#include "pokelib/status/StandardStatuses.hpp"

class HeavyBurn final : public pokelib::IStatusEffect {
public:
    std::string id() const override {
        return pokelib::BurnStatusEffect::kId;
    }

    double physicalAttackMultiplier(const pokelib::BattleConfig&) const override {
        return 0.25;
    }

    int residualDamage(int&, int maxHp, const pokelib::BattleConfig&) const override {
        return std::max(1, maxHp / 4);
    }
};

game->statusEffects().replace(std::make_unique<HeavyBurn>());
```

From now on a burn takes a quarter of the HP and brings the physical attack down to 25%. If you want to keep the base rule and add something, keep a `BurnStatusEffect` inside your class and call it, as for events.

### Adding a new status

You need three things: **declare the id** in the data, **write the behavior** and **use it**.

1. In `config/battle.json`, the list `"customStatuses": ["drowsy"]`. The ids cannot be empty, repeated or equal to a standard one. Also add the text `status.drowsy` in the languages, so you see it on your screens.
2. Write the class and register it. The id must have been declared, otherwise `add` throws `std::invalid_argument`:

```cpp
class Drowsiness final : public pokelib::IStatusEffect {
public:
    std::string id() const override {
        return "drowsy";
    }

    pokelib::StatusPhase phase() const override {
        return pokelib::StatusPhase::BeforeFlinch;
    }

    pokelib::StatusTurn beforeAction(int&, pokelib::IRandom& random,
                                     const pokelib::BattleConfig&) const override {
        if (random.chance(50))
            return {false, false, "dozing"};
        return {};
    }

    int modifySpeed(int speed) const override {
        return speed * 3 / 4;
    }
};

game->statusEffects().add(std::make_unique<Drowsiness>());
```

3. In a move, an item or an ability use `"status": "drowsy"` as for the standard ones.

`dozing` is the key of the battle event that appears when the Pokémon skips the turn: your interface can show it (the list of the standard ones is in [Showing events](#showing-events)).

If you declare a status and forget to register its behavior, **nothing serious happens**: the status is applied, saved and loaded, but it does nothing. `game->statusEffects().missing()` lists the ones without a behavior: check it at startup.

The save remembers the status as text, so new statuses are saved and loaded by themselves. Remember, though, that a save with `drowsy` is **rejected** if you later remove `drowsy` from `customStatuses`.

From the game you can listen to `status_applied` and `status_cured` (empty events, see [Events](02-events.md#observing-events-from-the-game)): the `subject` is the status id and `index` the Pokémon in the party. They fire only for **your** Pokémon, on the battle thread.

Complete example: `status_effects_example`.

## Weather and terrain

A battle can start with an atmosphere, for example in a desert:

```cpp
auto setup = pokelib::BattleSetup::againstWild(player, wildPokemon)
                 .withWeather("sandstorm")   // rain, sun, sandstorm, hail
                 .withTerrain("grassy");     // grassy, electric, misty
```

During the battle it is the moves that change them. You can invent new ones in the data.

## What the engine handles

Priority and speed, critical hits, types, statuses, boosts, weather, terrain, abilities, held items, multi-hit moves, two-turn moves, trapping moves, confusion, infatuation, protection, screens, Transform, Mimic, Copycat, battle forms, catching, fleeing, experience, effort values and prize money.

What `run` does **not** do by itself: the end-of-battle events (`finishWild` for wild Pokémon, `challenge` for trainers) and the consequences of defeat ([`defeat()`](10-world.md#defeat)).

Examples: `battle_engine_example`, `battle_session_example`, `battle_mechanics_example`.

Next: [7. Text and randomness](07-text-and-random.md)
