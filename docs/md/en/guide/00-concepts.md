# 0. How the library thinks

[Italiano](../../it/guide/00-concepts.md) · [Index](../00-index.md) · [First steps](01-first-steps.md)

This chapter does not teach you a function: it explains **how the library is built**, what its pieces are and how they talk to each other. If you read it once, all the other chapters become obvious. If you skip it and then find yourself wondering "but where does this data live?" or "but who runs this rule?", the answer is here.

It is deliberately long. Every section can be read on its own.

## The map on one page

Pokélib is made of **five families of things**. Everything else is a special case of one of these.

| Family | Examples | What it is for | Who creates it |
|---|---|---|---|
| **Context** | `IGameContext` | the single entry point: from it you get everything else | you, with `createGameContext()` |
| **Data** | `IDataRepository`, the JSON files | describe the *possible world*: which species, moves, maps exist | the library, reading `data/` |
| **Models** | `Pokemon`, `Player`, `Bag`, `PcStorage`, `Pokedex`, `GameState` | describe the *real world of the game*: this Pokémon, this bag | the services (sometimes you) |
| **Services** | `IShopService`, `ICenterService`, `IBattleEngine`... | **know how to do things**: they check whether it can be done and have the pure actions | the context |
| **Events** | `IGameEvent` and the 46 standard classes | **decide what happens** when something occurs, by calling the services | the library (and you, if you replace them) |

```mermaid
flowchart TD
    tu["Your game"] -->|"calls"| ctx["IGameContext"]
    ctx --> srv["Services<br/>(checks + actions)"]
    srv -->|"reads"| dati["JSON data<br/>(read-only)"]
    srv -->|"modifies"| mod["Models<br/>(Player, Pokemon, GameState...)"]
    srv -->|"fires"| ev["Events<br/>(the rule)"]
    ev -->|"calls the actions of the"| srv
    ev -.->|"notifies"| oss["Observers<br/>(your game)"]
```

The sentence to remember is this:

> **Services expose the logic. Events run it, when the moment comes.**

The rest of the chapter develops it.

## 1. Data and game are two different worlds

This is the most important distinction and the most forgotten one.

- The **data** is everything written in the JSON files: "the species Charmander exists, it has these base stats, it learns Ember at level 7". It is the same for all players, it does not change while playing, it is read with `game->data()` and it is **not saved** (it is already in the game's files).
- The **game** is everything that belongs to *this* player: "they have a level 12 Charmander called Flame, they have 3 potions, they have beaten Flint". It changes at every step, it is created with `newGame`, and it **is saved**.

```cpp
// data: always the same
const pokelib::SpeciesData& species = game->data().species("charmander");
// game: it is YOUR Charmander
pokelib::Pokemon flame = game->pokemonFactory().create("charmander", 12);
```

Practical consequences:

- Adding a species = writing a JSON. There is no need to recompile or to touch the save.
- A save does not contain Charmander's stats: it contains only "a level 12 Charmander with these IVs". That is why, if you **remove** a species from the data after releasing your game, the old saves that contain it are rejected (see [Saving and loading](08-saving.md)).
- All the game models keep a reference to the data. That is why the context must **outlive** every `Pokemon`, `Player` or `GameState` it has produced. In practice: create the context at the start of the program and destroy it at the end.

## 2. `IGameContext`: the front door

```cpp
#include "pokelib/Services.hpp"

auto game = pokelib::createGameContext();
```

`createGameContext()` does three things, all in one go:

1. it finds the data (the data embedded in the library, or an override folder of yours: see [Your content](09-your-content.md));
2. it **reads and validates all of it**: if a file is wrong (a move that does not exist, a negative level) creation fails immediately with a `DataError` that tells you the file and the field. A running game never meets half-valid data;
3. it builds all the services and registers the 46 standard events.

You can pass some options:

```cpp
pokelib::GameOptions options;
options.language = "it";      // language of the texts
options.randomSeed = 12345;   // repeatable randomness (useful in tests)
// your JSON, which wins over the standard ones
options.dataOverrideDirectory = "my_game/data";
auto game = pokelib::createGameContext(options);
```

`IGameContext` is just a **list of accessors**: `data()`, `localization()`, `random()`, `pokemonFactory()`, `itemService()`, `trainerFactory()`, `battleEngine()`, `battleSessions()`, `clock()`, `world()`, `exploration()`, `events()`, `shops()`, `center()`, `quests()`, `saveService()`, `pokedex()`, `obedience()`, `friendship()`, `evolutions()`, `gifts()` and so on. It contains no rules: the rules live in the services and in the events.

Why is it an abstract interface and not a class? Because this way you can write your own tests with a fake context, and because the library can change the implementation without your code noticing. For the same reason **you cannot replace a service inside the library**: `createGameContext` creates them itself. What you can replace are the **events**, which are the right place to change the rules (see [Events](02-events.md)).

## 3. Services: two levels

Every service (`IShopService`, `ICenterService`, `IFriendshipService`...) is an abstract class with methods on **two levels**:

| Level | What it does | Example | Does an event fire? |
|---|---|---|---|
| **Checks** | answers "can it be done?" without changing anything | `shops().canBuy(...)`, `center().canHeal(...)`, `center().canUsePc(...)` | no |
| **Pure actions** | changes the models, without checking or notifying | `shops().settlePurchase(...)`, `center().restore(...)`, `center().fetch(...)` | no |
| **Entry point** | checks, then **fires the event** | `shops().buy(...)`, `center().heal(...)`, `center().withdraw(...)` | **yes** |

The entry point is the one your game usually calls. It always does the same thing in three steps:

```mermaid
flowchart LR
    a["buy(player, 'potion', 3)"] --> b{"canBuy?"}
    b -- no --> c["returns an outcome that says why not<br/>nothing happens"]
    b -- yes --> d["fires the event<br/>shop_bought"]
    d --> e["the event calls<br/>shops().settlePurchase"]
    e --> f["money and bag change"]
```

Why all this structure instead of a single function that does everything? For three reasons:

1. **Change a rule without rewriting the checks.** Do you want buying to give a 10% discount? Replace the `shop_bought` event: the checks ("do you have enough money?") stay the library's.
2. **Reuse the actions.** Your event can call `settlePurchase` to do the standard job and then add something else (a sound, a statistic).
3. **Observe.** Since everything important goes through an event, your game can notice everything with a single listening point (section 6).

If, on the other hand, you call the pure actions directly, or the methods of the models (`player.depositToPc(...)`, `pokemon.evolveTo(...)`), **the event does not fire**. It is useful when you want to do something "behind the scenes", and it is the most common cause of "why does my event not fire?": the list is [here](02-events.md#why-does-my-event-not-fire).

### The service families

| Service | Accessor | Takes care of |
|---|---|---|
| data | `data()` | reading species, moves, items, maps, trainers |
| texts | `localization()` | translating keys into the chosen language |
| randomness | `random()` | the only source of random numbers (repeatable with a seed) |
| factories | `pokemonFactory()`, `trainerFactory()` | creating Pokémon, players, opponents |
| items | `itemService()` | using items on Pokémon |
| battle | `battleEngine()`, `battleSessions()`, `battleAis()`, `statusEffects()` | making them fight, in blocks or by frames; what the status conditions do |
| world | `world()`, `exploration()`, `encounters()`, `interactions()` | moving, doors, encounters, talking, picking up |
| time | `clock()`, `timeOfDay()` | world time and time slots |
| places and people | `shops()`, `center()`, `quests()`, `trainerEncounters()` | shops, Centers and PC, quests, challenges |
| creatures | `evolutions()`, `friendship()`, `breeding()`, `pokemonTrade()`, `gifts()`, `pokedex()`, `obedience()` | evolutions, friendship, eggs, trades, gifts, Pokédex, obedience |
| story | `story()`, `events()`, `descriptiveEvents()` | flags, events, scenes |
| defeat and saving | `defeat()`, `saveService()`, `saveSlots(...)` | what happens if you lose, writing to files |

## 4. Models: the objects of the game

Models are **objects with data and a little behavior**; they have no complex game rules. `Pokemon` knows how to compute its stats and learn a move, but it does not know *when* to evolve: `evolutions()` decides that.

```mermaid
flowchart TD
    gs["GameState<br/>the whole game"] --> pl["Player<br/>the player"]
    gs --> tempo["play time<br/>world time"]
    gs --> imp["your settings"]
    pl --> party["party: Pokemon (max 6)"]
    pl --> bag["Bag: the bag"]
    pl --> pc["PcStorage: the boxes"]
    pl --> pci["pcItems: items in the PC"]
    pl --> dex["Pokedex"]
    pl --> dc["DayCare: the day care"]
    pl --> misc["money, badges, flags,<br/>position, obedience..."]
```

### `Player` and `Trainer`

`Trainer` is the base: an id, some money, a bag, a party. `Player` adds what only the protagonist needs: name, PC, Pokédex, day care, badges, story flags, position on the map, visited maps, last Pokémon Center, repels, modified tiles (the cut bushes), obedience level and items in the PC. The opponents (`Npc`) are a `Trainer` plus the data from their JSON.

The player also has an **id** (`player.id()`), which is the string passed to `newGame`. It is used to recognize who the original trainer of a Pokémon is (`pokemon.originalTrainerId()`), which matters for trades and obedience.

### The bag, the PC and the items in the PC

There are **two** places where items live:

| Where | What it is | Limit | How you get there |
|---|---|---|---|
| `player.bag()` | the bag you use every day | a maximum per stack (`maxStack`), as in the data | `bag().add`, `bag().canAdd` |
| `player.pcItems()` | the PC's item storage | same limit per stack | `center().receiveItem` when the bag is full |

When you pick up an item from the ground, the `item_found` event calls `center().receiveItem`, which tells you where it ended up (`ItemDestination::Bag`, `Pc` or `None`): first in the bag, and only if it does not fit in the PC. If it fits nowhere the item **stays on the map**.

**Pokémon**, instead, go into the party (at most `maxPartySize`) and then into the PC boxes. `center().boxContents(player, box)` gives you a view ready to draw; `center().currentBox`, `selectBox` and `openStorage` manage which box is open. Opening the PC (`pc_opened`) picks the box with free room.

### `GameState`: the whole game

`GameState` is the **thing that gets saved and loaded**. It is a container that gathers everything that defines "this game, right now":

| It contains | How you use it | Notes |
|---|---|---|
| the **player** | `state.player()` | party, bag, PC, money, badges, flags, position, Pokédex... |
| the **play time** | `state.playTimeSeconds()` | real seconds; `clock().advance` takes care of increasing it |
| the **world time** | `state.gameSeconds()` | game seconds since the start; day, hour, minute and time slot are derived from it |
| **your settings** | `state.setSetting`, `state.setting`, `state.clearSetting` | a small text → text dictionary, saved together with the rest |

Why does it exist, if there is already `Player`? Because the player is **not enough** to describe a game: the play time and the world time do not belong to the character but to the world, and the settings (text speed, difficulty, language) belong to neither of the two. Keeping everything in a single object means that **saving is one line** and that you cannot forget a piece.

How it is created:

```cpp
pokelib::GameState state = game->newGame("player", "Red");
```

`newGame` creates a `Player`, runs the `new_game` event (which gives it the starting party, bag, money and position from `config/newgame.json`) and wraps it in a `GameState`. Do not build it by hand unless you are writing a test.

Who uses it, and who does not:

| If you call... | You need... |
|---|---|
| `exploration().step`, `confirm` | `GameState&` (because it sometimes advances the clock and steps count) |
| `clock().advance`, `skipMinutes`, `setTime`, `day`, `hour`, `period` | `GameState&` |
| `saveService().saveGame`, `loadState`, `serialize`, `deserializeState` | `GameState` |
| `shops()`, `center()`, `quests()`, `battleEngine()`, `evolutions()`... | only `Player&`: you get it with `state.player()` |

The practical rule: **if a function needs the world time or has to save, it wants `GameState`; otherwise it wants `Player`.**

The clock works like this: you call `clock().advance(state, realSeconds)` at every frame or every step. This increases the play time and makes the world time run (as fast as `gameSecondsPerSecond` in `world.json` says). When the time slot changes (dawn, day, evening, night) the `time_of_day_changed` event fires.

```cpp
game->clock().advance(state, 1);   // a second has passed
std::cout << game->clock().hour(state) << ':' << game->clock().minute(state) << '\n';
std::cout << game->clock().period(state).id << '\n';   // "dawn", "day", "evening", "night"
state.setSetting("text_speed", "fast");                // data of yours, it is saved by itself
```

Settings are **text only**: if you need a number, convert it yourself. The key cannot be empty.

### A model does not run events

Let us repeat it because it is a source of confusion: the methods of the models (`addMoney`, `receivePokemon`, `evolveTo`, `setFlag`...) do **only** what their name says. No events, no rule checks. To also get the rules go through the services. Example:

| If you do directly | What happens | If you go through the service | What happens in addition |
|---|---|---|---|
| `player.receivePokemon(p)` | the Pokémon is in the party | `gifts().give(player, pokemon)` | `pokemon_received` event, Pokédex |
| `pokemon.evolveTo("charmeleon")` | the species changes | `evolutions().evolve(player, i)` | `evolution` event, Pokédex |
| `player.setFlag("x")` | the flag is there | `story().set(player, "x")` | `story_flag_set` event |

## 5. Events: where the rules live

An **event** is a class with an id and a `run` method. For example defeat, victory, buying, healing, entering a map.

```cpp
class IGameEvent {
public:
    virtual std::string id() const = 0;
    virtual void run(EventContext& context) = 0;
};
```

`EventContext` gives you everything you need: `game` (the context, to call the services), `player`, and three pieces of information about *what* happened:

| Field | What it contains | Example |
|---|---|---|
| `subject` | the protagonist of the event, as text | the id of the item bought, of the map, of the species |
| `index` | a position, usually in the party (`kNoPartyIndex` if not needed) | which Pokémon leveled up |
| `amount` | a number | how many items, the obedience level, the PC slot |

The library registers **46 standard events**, all C++ classes in `include/pokelib/events/` (the `src/events/` folders contain the bodies). They are divided into two groups:

- **with a standard rule** (31): they do what a Pokémon game would do. `shop_bought` pays and delivers; `defeat` takes money, heals and takes you back to the Center; `item_found` puts the item in the bag or, if it is full, in the PC; `badge_earned` raises the obedience level; `pc_opened` opens the box that has room.
- **empty** (15): they exist to be filled by you. `talk`, `shiny_found`, `map_exit`, `game_saved`... there is no Pokémon "standard rule" for these, so by default they **do nothing**, but they are registered and observable.

A standard event **does not touch the models directly: it calls the service's actions**. For example `ShopBoughtEvent` is one line: `shops().settlePurchase(...)`. This is what lets you write an event of your own that *adds* something while keeping the base rule, or that *replaces* everything.

See chapter [2. Events](02-events.md) for complete replacement examples.

### Status conditions are services, not events

Poison, burn, sleep and the others have a behavior that **must answer questions** during the turn: "can it move?", "how much speed does it have?", "how much HP does it lose at the end of the turn?". An event returns nothing, so here the rule lives in an `IStatusEffect` class registered by id, which you get with `game->statusEffects()`. The six standard ones (`BurnStatusEffect`, `FreezeStatusEffect`, `ParalysisStatusEffect`, `PoisonStatusEffect`, `BadPoisonStatusEffect`, `SleepStatusEffect`) are in `include/pokelib/status/` and you can replace them with `replace`, or add new ones. The numbers (damage fractions, probabilities, durations) stay in the JSON. The `status_applied` and `status_cured` events are only for **observing**. The chapter [Battles](06-battles.md#status-conditions) explains how to write your own.

## 6. Observing: how your game notices everything

Your game needs to react: change the music if you enter a cave, show a message when you get a badge, play a sound when a Pokémon levels up. You do not have to replace the events to do it: **you subscribe**.

```cpp
const int handle = game->events().addObserver(
    [&](const pokelib::EventNotice& notice, const pokelib::Player& player) {
        if (notice.id == "map_enter")
            changeMusic(notice.subject);
        if (notice.id == "badge_earned")
            showBadge(notice.subject);
        if (notice.id == "level_up")
            sound("level");
    });

game->events().removeObserver(handle);
```

`EventNotice` has `id`, `subject`, `index` and `amount`: the same data as the event. Your function is called **after** the event has run its logic, so the models are already updated.

Three things to know:

1. It applies to **all** the events, even the 15 empty ones. That is why they exist: they do nothing, but they notify you.
2. An observer **does not change** the outcome: it only watches. If you want to change what happens, replace the event.
3. The function runs **on the thread that fired the event**. If you use `battleSessions()`, the battle runs on a thread of its own and the battle's events (`level_up`, `pokemon_fainted`, `victory`...) arrive from there. In a frame-based game, therefore, **do not draw inside the observer**: put the message in a queue and empty it in the main loop.

## 7. How a step becomes a game

Let us put the pieces together with a concrete example: the player presses the up arrow and arrives on a tall-grass tile.

```mermaid
sequenceDiagram
    participant G as Your game
    participant E as exploration()
    participant W as world()
    participant V as events()
    participant B as breeding()
    G->>E: step(state, Up)
    E->>W: move(player, Up)
    W-->>E: the player has moved
    E->>V: run "step_taken"
    V->>B: day care and eggs advance
    E->>E: checks the trainers who see you
    E->>E: rolls the wild encounters
    E-->>G: StepResult { wild: [...] }
    G->>G: starts the battle
```

Who does what:

- **`exploration().step`** is a *coordinator*: it has no rules of its own, it lines up movement, events, trainers and encounters.
- **`world().move`** is a service: it knows whether the tile can be walked on (and says `NeedsMove` if Surf is needed), but it notifies nobody.
- **`step_taken`** is an event: it contains the rule "every step advances the day care and the eggs" and runs it by calling `breeding()`.
- **Your game** decides what to do with the result: draw, start the battle, show a message.

The same pattern applies to everything that happens. When you look for where a rule lives, ask yourself: *is it a check (service), an action (service) or a decision about when to do it (event)?*

## 8. Battles: in blocks or by frames

A battle can be driven in two ways:

| Mode | How | When |
|---|---|---|
| **in blocks** | `battleEngine().run(battle, controller)`: returns when the battle is over | text games, tests, command-line tools |
| **by frames** | `battleSessions().trainer(...)` or `.wild(...)`: the battle runs on an internal thread and you listen to it | games with graphics that cannot block |

In both cases the choice of moves is made by an `IBattleController`: it can be an AI (`createAiController`), a class of yours that reads the menus, a fake controller in tests. At the end of the battle the result (`BattleOutcome`) goes through `defeat().resolve` if you lost, and the `victory`, `wild_victory`, `caught`, `fled` events assign rewards, evolutions and badges. Details in chapter [6. Battles](06-battles.md).

## 9. The data under the hood

For completeness, here is what happens to the JSON files:

1. at every build, CMake reads all the `data/**/*.json` and **embeds them in the executable**: there is no need to distribute folders;
2. `data/` is the **base**: species, moves, abilities, items, types, rules and texts. It contains no game content (maps, shops, quests, trainers, starters) apart from an empty `start` map that loading requires; you add those in the override folder. A complete world to take as an example is in `tests/data/`;
3. at runtime, if you have indicated an override folder, the library looks there first and then in the embedded data. You can therefore **replace a single file** (a species, a map) and inherit everything else;
4. `IDataRepository` reads, **validates** and turns the JSON into typed objects.

The validation is strict on purpose. Every reference must exist (a species that cites a move, a map that cites a trainer, a shop that sells an item), every number must be within the limits. An error always tells you **the file and the field**. An example from the content guide: a species can have `"machines": ["thunderbolt"]` only if there is a TM or HM that teaches `thunderbolt`.

The texts are not in the content JSON: every name or dialogue is a **key** (`species.name.charmander`) that is translated with `localization()` according to the language. This way a new language is one more file, not a change to the code.

## 10. Errors and golden rules

| Situation | What happens |
|---|---|
| a data file is wrong | `DataError` when the context is created, with file and field |
| a save is wrong or tampered with | `SaveError`, and **nothing is half loaded** |
| you pass an impossible argument to a model (`level` -1, index outside the party) | `std::invalid_argument` or `std::out_of_range` |
| a service cannot do the action (not enough money, party full) | the method returns an outcome (`TradeResult`, `false`...) that says why, **without an exception**: it is a normal game situation |

The golden rules:

1. **Go through the services**, not the models, when you want the rules to apply.
2. **Change the rules with events**, not by trying to replace the services.
3. **Your context outlives everything it has created.**
4. **Only one thread touches the game at a time.** The library is not designed to be called from several threads together; the only exception is the battle of `battleSessions()`, which runs on a thread of its own but tells you when you can read the results.
5. **No text in the code**: every string goes through `localization()`.
6. **Know where to look**: "what happens when X" → chapter [Events](02-events.md); "how is Y made" → [reference](../reference/00-index.md); "how do I create content" → [Your content](09-your-content.md).

Next: [1. First steps](01-first-steps.md)
