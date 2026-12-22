# 3. Battle

[Italiano](../../../../it/porting/python/reference/03-battle.md) · [← Reference](00-index.md)

Guide chapter: [Battles](../guide/06-battles.md). The `Battle` and `BattleAction` objects are in the [models](06-models.md#battle).

**On this page**

| Entry | What it is for |
|---|---|
| [BattleEngine: `battle_engine`](#battleengine-battle_engine) | Runs a whole battle |
| [StatusRegistry: `status_effects`](#statusregistry-status_effects) | Registers status conditions |
| [StatusEffect](#statuseffect) | The behaviour of one status |
| [BattleController](#battlecontroller) | The player's choices in battle (you write it) |
| [BattleObserver](#battleobserver) | Receives what happens in battle (you write it) |
| [BattleAI](#battleai) | The opponent's choices |
| [BattleAIRegistry: `battle_ais`](#battleairegistry-battle_ais) | Registers AIs |
| [BattleSessionService: `battle_sessions`](#battlesessionservice-battle_sessions) | Battles inside a frame loop |

## BattleEngine: `battle_engine`

`run(setup, controller, observer)` runs the whole battle and returns the outcome: `Won`, `Lost`, `Caught`, `Escaped`. The observer can be omitted.

### Methods

| `BattleSetup` | Does |
|---|---|
| `against_wild(player, pokemon)` | wild battle, also with a vector |
| `against_trainer(player, npc)` | battle against a trainer |
| `.with_active_per_side(n)` | doubles, triples... |
| `.with_weather(id)`, `.with_terrain(id)` | starting weather or terrain |

### Example

```python
automatic = game.battle_ais.create_controller("smart")
setup = pokelib.BattleSetup.against_wild(
    player,
    game.pokemon_factory.create("zubat", 10),
    active_per_side=1,
    weather="rain",
)

outcome = game.battle_engine.run(setup, automatic)
```

`run` does not run the end-of-battle events. After a wild battle call `exploration.finish_wild`. After a defeat call `defeat.resolve`. For trainers on the map use `trainer_encounters.challenge`, which also takes care of the victory.

### What you can do with it

Arenas, test battles, AI-versus-AI simulations, double battles in the rain.

### Replace

The engine, no. You change it with `config/battle.json` (numbers, weather, terrains), with moves, abilities and items in JSON, and with AIs.

### Used by the library in

Trainers on the map and battle sessions.

## StatusRegistry: `status_effects`

It holds the behavior of every status condition. The six standard classes are already registered. The explanation, the tables and the examples are in [Battles: status conditions](../guide/06-battles.md#status-conditions).

### Methods

| Method | Does |
|---|---|
| `add(effect)` | registers a behavior; `ValueError` if the id is already registered or is not declared |
| `replace(effect)` | registers or replaces |
| `has(id)` | is there a behavior for that id? |
| `effect(status)` | the behavior of a status (one that does nothing if missing) |
| `missing()` | the declared statuses without a behavior |

### Replace

`replace`. New statuses are declared in `custom_statuses` of `battle.json`.

### Used by the library in

The battle engine, the damage calculation, the items that cure, and saving (to recognize the ids).

## StatusEffect

The behaviour of **one** status condition. **You write it** when you want a new or different status, then register it in `status_effects`.

Only `id` is mandatory: every other method has a default that changes nothing.

### Methods

| Method | Decides |
|---|---|
| `id` | which status it is about |
| `initial_counter` | the starting counter (for example sleep turns) |
| `phase` | whether it acts before or after flinching |
| `before_action` | whether the Pokémon acts, and whether it recovers |
| `residual_damage` | the damage at the end of the turn |
| `modify_speed`, `physical_attack_multiplier` | stat modifiers |
| `catch_bonus` | how much it helps catching |
| `cured_by(cure)` | whether a given cure removes it |

Full examples are in [Battles: status conditions](../guide/06-battles.md#status-conditions).

## BattleController

It decides what the player does. **You write it.**

### Methods

| Method | When |
|---|---|
| `choose_action(battle)` | every turn, once per active slot (`battle.acting_slot`) |
| `choose_switch(battle)` | when you have to send out another Pokémon |

If the action is not valid it is asked for again. After 8 wrong attempts in a row the engine throws an error.

### What you can do with it

Menus, commands from the network, replays, an automatic player in tests.

### Replace

It is made for that. `create_ai_controller(ai)` turns an AI into a controller.

## BattleObserver

`on_event(event)` receives everything that happens. **You write it.**

### Example

```python
class Sounds(pokelib.BattleObserver):
    def on_event(self, event):
        if event.key == "critical":
            print("BAM")
```

### What you can do with it

Text, animations, sounds, logs, statistics. The list of keys is in [battle events](07-events.md#battle-events).

## BattleAI

It decides for the opponent.

### Methods

| Method | Does |
|---|---|
| `choose_action(battle, side, slot)` | the move |
| `choose_switch(battle, side)` | the replacement |

`random`, `greedy` and `smart` are included.

## BattleAIRegistry: `battle_ais`

### Methods

| Method | Does |
|---|---|
| `add(id, factory)` | registers, and **replaces** if the id exists |
| `has(id)`, `ids` | to know what is there |
| `create(id)` | a new AI |

**Replacing an AI:** write the class and register it. A trainer uses it with `"ai": "first_move"` in their JSON. If you register `"smart"`, you change the AI of everyone who uses it.

### Example

```python
class FirstMoveAi(pokelib.BattleAI):
    def choose_action(self, battle, side, slot):
        moves = battle.active(side, slot).moves

        for index, move in enumerate(moves):
            if move.pp > 0:
                return pokelib.BattleAction.fight(index)

        return pokelib.BattleAction.fight(0)

    def choose_switch(self, battle, side):
        return battle.first_able_index(side)
```

```python
game.battle_ais.add("first_move", FirstMoveAi)
```

Register it right after `create_game_context()`.

## BattleSessionService: `battle_sessions`

It is for when your game has a frame loop and cannot stay stuck inside `run`.

### Methods

| Method | Does |
|---|---|
| `wild(player, pokemon)` | wild battle, with end-of-battle events |
| `trainer(player, id)` | trainer on the map, with `victory` |
| `start(player, opponents, fight)` | a battle you build yourself |
| `menu(battle, slot, forced)` | the allowed choices, also useful in your controller |

`BattleSession` has two methods: `poll()` and `answer(action)`. `poll` returns `BattleStep` (a sentence and a change to animate), `BattlePrompt` (it is up to you) or `BattleFinished`.

### Example

```python
session = game.battle_sessions.wild(player, [game.pokemon_factory.create("pidgey", 4)])
over = False

while not over:
    update = session.poll()

    if update is None:
        continue

    if isinstance(update, pokelib.BattleStep):
        print(update.message)

    if isinstance(update, pokelib.BattlePrompt):
        session.answer(pokelib.BattleAction.run())

    over = isinstance(update, pokelib.BattleFinished)
```

The battle runs on another thread. Your events that run during the battle also run there. While the session is open do not modify the player from your thread, except to answer. Destroying the session interrupts the battle.

### Replace

With `start` you pass your own battle function, for example to add the weather:

```python
foes = [game.pokemon_factory.create("geodude", 12)]


def fight(controller, observer):
    setup = pokelib.BattleSetup.against_wild(player, foes, weather="rain")

    return game.battle_engine.run(setup, controller, observer)


rainy = game.battle_sessions.start(player, foes, fight)
```

### Used by the library in

Nobody. A wrapper is enough.
