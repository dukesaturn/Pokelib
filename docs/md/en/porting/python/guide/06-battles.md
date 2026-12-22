# 6. Battles

[Italiano](../../../../it/porting/python/guide/06-battles.md) · [Index](../00-index.md)

The battle loop is already written. You answer two questions: **what does the player do?** and **how do I show what happens?**

```mermaid
sequenceDiagram
    participant G as Your game
    participant M as Battle engine
    G->>M: run(setup, controller, observer)
    loop every turn
        M->>G: choose_action (controller)
        M->>G: on_event, on_event... (observer)
    end
    M-->>G: outcome: won, lost, caught, fled
```

## In short

| I want... | I use |
|---|---|
| a battle from a terminal or a test | `battle_engine.run(setup, controller, observer)` |
| a battle in a frame-based game | `battle_sessions.wild(player, wildPokemon)` |
| a trainer on the map | `trainer_encounters.challenge(player, id, controller, observer)` |
| an automatic player | `battle_ais.create_controller("smart")` |

- **Events that fire:** `level_up`, `pokemon_fainted`, `move_learn_requested`; at the end `victory`, `wild_victory`, `caught` or `fled`
- **You can change:** controller, observer and AI with classes of your own; numbers and weather in `battle.json`
- **All the details:** [battle](../reference/03-battle.md)

## The simplest battle

The decisions live in the **controller**, the presentation in the **observer**:

```python
import pokelib


class FirstMove(pokelib.BattleController):
    def choose_action(self, battle):
        return pokelib.BattleAction.fight(0)

    def choose_switch(self, battle):
        return battle.first_able_index(0)


class Print(pokelib.BattleObserver):
    def __init__(self, text):
        self.text = text

    def on_event(self, event):
        print(pokelib.describe_battle_event(event, self.text))


game = pokelib.create_game_context()
state = game.new_game("player", "Red")
state.player.receive_pokemon(game.pokemon_factory.create("charmander", 8))

wild = game.pokemon_factory.create("pidgey", 4)
setup = pokelib.BattleSetup.against_wild(state.player, wild)
outcome = game.battle_engine.run(setup, FirstMove(), Print(game.localization))

# if you lost, apply the consequences
game.defeat.resolve(state.player, outcome)
```

This is the lowest level of control: `run` runs the battle and nothing else. After a wild battle call `finish_wild`, which fires `wild_victory`, `caught` or `fled` (and therefore the evolutions):

```python
enemies = [game.pokemon_factory.create("pidgey", 4)]

result = game.battle_engine.run(
    pokelib.BattleSetup.against_wild(player, enemies),
    controller,
    observer,
)

game.exploration.finish_wild(player, result, enemies)
game.defeat.resolve(player, result)
```

`battle_sessions.wild` already does it by itself.

Against a trainer only the setup changes:

```python
rival = game.trainer_factory.create_npc("rival_blue")
game.battle_engine.run(pokelib.BattleSetup.against_trainer(player, rival), controller, observer)
```

(For trainers on the map [`challenge`](11-places-and-people.md#trainers-on-the-map) is more convenient, since it also records the victory.)

## The player's actions

| Action | What it does | Notes |
|---|---|---|
| `BattleAction.fight(slot)` | uses a move | needs at least 1 PP |
| `BattleAction.switch_to(position)` | switches Pokémon | not if it is trapped |
| `BattleAction.use_item(id, position)` | uses an item | on a party member |
| `BattleAction.throw_ball(id)` | throws a Ball | wild Pokémon only |
| `BattleAction.run()` | flees | wild Pokémon only |

When all PP are gone, the Pokémon uses Struggle by itself.

An impossible action does not lose the turn: the engine asks again. After 8 wrong answers in a row it raises `RuntimeError`, so check your menu carefully.

## What the controller can read

```python
battle.active(0)  # your Pokémon on the field
battle.active(1)  # the opponent
battle.stage(0, pokelib.StageStat.ATTACK)  # boosts
battle.weather
battle.terrain
battle.turn
battle.kind  # wild or trainer
battle.history.last_move()  # what happened before
```

Side 0 is the player, side 1 is the opponent.

## Showing events

Everything that happens arrives as a `BattleEvent`: a key plus parameters. For ready-made text there is `describe_battle_event`. For animations you look at the key:

```python
def animate(e):
    if e.key == "damage":
        side = e.number("side")
        hp = e.number("hp")
        max_hp = e.number("maxHp")
        # lower the bar
```

The most useful keys: `send_out`, `switch_out`, `move_used`, `missed`, `damage`, `critical`, `super_effective`, `fainted`, `status_inflicted`, `stat_rose`, `stat_fell`, `ball_thrown`, `ball_shakes`, `caught`, `exp_gained`, `level_up`, `wants_to_learn`, `money_gained`, `battle_won`, `battle_lost`. The complete list is the `battle.*` entries of `data/locales/en.json`.

## Battles in a frame-based game

`run` does not return until the battle is over: perfect from a terminal, awkward if you have to draw 60 times a second. Use a **session**: the battle runs on its own and you query it at every frame.

```python
# or wild(player, [wild_pokemon])
session = game.battle_sessions.trainer(player, "youngster_joey")

# inside your drawing loop:
update = session.poll()

if isinstance(update, pokelib.BattleStep):
    # update.message: the sentence
    # update.change: what to animate (enters, leaves, loses HP, faints, attacks)
    ...
elif isinstance(update, pokelib.BattlePrompt):
    # update.menu: moves, reserves, items, whether fleeing is possible
    # update.fighters: who is on the field
    # when the player has chosen:
    session.answer(pokelib.BattleAction.fight(0))
elif isinstance(update, pokelib.BattleFinished):
    # update.outcome; update.error if something went wrong
    ...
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

Want your own? Implement `BattleAI` and register it at startup:

```python
class Stubborn(pokelib.BattleAI):
    def choose_action(self, battle, side, slot):
        return pokelib.BattleAction.fight(0)

    def choose_switch(self, battle, side):
        return battle.first_able_index(side)


game.battle_ais.add("stubborn", Stubborn)
```

An AI can also play **in place of the player** (demos, tests, automatic battles):

```python
pilot = game.battle_ais.create_controller("greedy")

game.battle_engine.run(pokelib.BattleSetup.against_wild(player, wild_pokemon), pilot)
```

## Double battles and beyond

How many Pokémon per side is data: in `config/battle.json`, in the trainer's file, or for the single battle.

```python
setup = pokelib.BattleSetup.against_trainer(player, rival, active_per_side=2)

game.battle_engine.run(setup, controller, observer)
```

- `chooseAction` is called once for each of your Pokémon on the field; `battle.acting_slot` tells you which one.
- The target is chosen like this: `BattleAction.fight(0).at(1, 1)` (side 1, position 1).
- Some moves hit everyone, and deal less damage to each.
- For a double battle between wild Pokémon pass a list of `Pokemon` to `againstWild`.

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

The six standard ones (burn, freeze, paralysis, poison, bad poison, sleep) are already registered. **The numbers** (percentages, durations, damage fractions) stay in the JSON: they are the ones in `battle.json`, and the class reads them from there.

A behavior (`StatusEffect`) can define the following, all optional:

| Method | When the engine calls it | Default |
|---|---|---|
| `initial_counter(random, config)` | when the status is applied: duration or initial counter | 0 |
| `phase` | whether the start-of-turn check goes before or after the flinch | `AfterFlinch` |
| `before_action(counter, random, config)` | at the start of the turn: returns `StatusTurn{acts, cure, event}`: whether it can act, whether it should be cured, which message to show | it acts |
| `residual_damage(counter, maxHp, config)` | at the end of the turn: the HP to remove (0 = nothing) | 0 |
| `modify_speed(speed)` | when the turn order is computed | unchanged |
| `physical_attack_multiplier(config)` | when a physical attacker attacks | 1 |
| `catch_bonus(config)` | when you throw a Poké Ball | `catchOtherStatusBonus` |
| `cured_by(status)` | when an item cures: the Antidote also cures bad poison | cures only its own |

### Replacing a standard status

```python
class HeavyBurn(pokelib.StatusEffect):
    def id(self):
        return "burn"

    def physical_attack_multiplier(self, config):
        return 0.25

    def residual_damage(self, counter, max_hp, config):
        return max(1, max_hp // 4)


game.status_effects.replace(HeavyBurn())
```

From now on a burn takes a quarter of the HP and brings the physical attack down to 25%. If you want to keep the base rule and add something, keep a `BurnStatusEffect` inside your class and call it, as for events.

### Adding a new status

You need three things: **declare the id** in the data, **write the behavior** and **use it**.

1. In `config/battle.json`, the list `"customStatuses": ["drowsy"]`. The ids cannot be empty, repeated or equal to a standard one. Also add the text `status.drowsy` in the languages, so you see it on your screens.
2. Write the class and register it. The id must have been declared, otherwise `add` raises `ValueError`:

```python
class Drowsiness(pokelib.StatusEffect):
    def id(self):
        return "drowsy"

    def phase(self):
        return pokelib.StatusPhase.BEFORE_FLINCH

    def before_action(self, counter, random, config):
        if random.chance(50):
            return pokelib.StatusTurn(False, False, "dozing")
        return pokelib.StatusTurn()

    def modify_speed(self, speed):
        return speed * 3 // 4


game.status_effects.add(Drowsiness())
```

3. In a move, an item or an ability use `"status": "drowsy"` as for the standard ones.

`dozing` is the key of the battle event that appears when the Pokémon skips the turn: your interface can show it (the list of the standard ones is in [Showing events](#showing-events)).

If you declare a status and forget to register its behavior, **nothing serious happens**: the status is applied, saved and loaded, but it does nothing. `game.status_effects.missing()` lists the ones without a behavior: check it at startup.

The save remembers the status as text, so new statuses are saved and loaded by themselves. Remember, though, that a save with `drowsy` is **rejected** if you later remove `drowsy` from `customStatuses`.

From the game you can listen to `status_applied` and `status_cured` (empty events, see [Events](02-events.md#observing-events-from-the-game)): the `subject` is the status id and `index` the Pokémon in the party. They fire only for **your** Pokémon, on the battle thread.

Complete example: `status_effects_example`.

## Weather and terrain

A battle can start with an atmosphere, for example in a desert:

```python
setup = pokelib.BattleSetup.against_wild(
    player,
    wild_pokemon,
    weather="sandstorm",    # rain, sun, sandstorm, hail
    terrain="grassy",       # grassy, electric, misty
)
```

During the battle it is the moves that change them. You can invent new ones in the data.

## What the engine handles

Priority and speed, critical hits, types, statuses, boosts, weather, terrain, abilities, held items, multi-hit moves, two-turn moves, trapping moves, confusion, infatuation, protection, screens, Transform, Mimic, Copycat, battle forms, catching, fleeing, experience, effort values and prize money.

What `run` does **not** do by itself: the end-of-battle events (`finish_wild` for wild Pokémon, `challenge` for trainers) and the consequences of defeat ([`defeat`](10-world.md#defeat)).

Examples: `battle_engine_example`, `battle_session_example`, `battle_mechanics_example`.

Next: [7. Text and randomness](07-text-and-random.md)
