# 1. First steps

[Italiano](../../../../it/porting/python/guide/01-first-steps.md) · [Index](../00-index.md)

## What the library does and what you do

| Pokélib handles | You handle |
|---|---|
| stats, experience, evolution | graphics, animation, sound |
| the whole battle, turn by turn | the menus where the player chooses |
| collisions, doors, wild encounters | camera and controls |
| shops, quests, saves | when and how to show it all |

You write no rules and no battle loop. You provide two things: the player's **decisions** and the **presentation** of what happens.

## The idea in one minute

**Pokélib decides, you ask and draw.** All your code lives in four places:

| You write | Used for | Required? |
|---|---|---|
| the game loop | reading keys, calling a service, drawing | yes ([12](12-game-loop.md)) |
| `BattleController` and `BattleObserver`, or a session | choosing moves and showing the battle | yes ([6](06-battles.md)) |
| your JSON data | maps, towns, shops, trainers, quests, starters, texts | yes for the world: `data/` has the 151 species, the moves and the rules, but no game content ([9](09-your-content.md)) |
| your events | changing what happens at a moment of the game | no ([2](02-events.md)) |

Every action follows the same path:

```python
if game.center.can_heal(player):
    game.center.heal(player)
```

You **ask** whether it can be done, you **do** it, and the library runs the [event](02-events.md) that holds the rule.

## What you need

A C++23 compiler (tested with GCC 15, Linux only so far), CMake 3.25+, Conan 2, Ninja and Python 3.10 or newer with its development headers. The C++ is compiled once; after that you only write Python.

```bash
cd porting/Python
uv venv -p 3.13 .venv
conan install . -s build_type=Release -s compiler.cppstd=23 --build=missing
cmake --preset conan-release -DPython_EXECUTABLE=$PWD/.venv/bin/python
cmake --build --preset conan-release
```

## Using it in your game

The package is created in `porting/Python/build/Release/python/pokelib`. Put its parent folder on the path and import it:

```bash
export PYTHONPATH=$PWD/build/Release/python
python my_game.py
```

The package also ships `_native.pyi` and `py.typed`, so editors complete the names and check the types. How the C++ names become Python names: [Python](../01-python.md).

## The game context

Everything starts from one object:

```python
game = pokelib.create_game_context(language="en", random_seed=42)
```

`game` is your door to everything: you ask it for a **service** and use it. At startup it loads and checks the data; if a file is wrong it raises `pokelib.DataError` telling you which file and which field.

> **Rule to remember:** keep `game` alive as long as you use anything that came out of it (Pokémon, players, battles).

## The first program

A player, a starter and its name on screen:

```python
import pokelib

game = pokelib.create_game_context()
state = game.new_game("player", "Red")

state.player.receive_pokemon(game.pokemon_factory.create("charmander", 5))

starter = state.player.party[0]
name = game.localization.text("species." + starter.species.id)

print(f"{name} Lv. {starter.level}  HP {starter.hp}/{starter.max_hp}")
```

The three moves you will always repeat are already here: **ask for a service**, **call it**, **translate the result** before showing it.

`state` is your playthrough: it holds the player, the play time, the world clock and the settings. It is what you will save.

## The services

| Service | Used for | Ch. |
|---|---|---|
| `pokemon_factory` | creating Pokémon | [3](03-pokemon.md) |
| `trainer_factory` | creating the player and trainers | [4](04-trainers.md) |
| `breeding`, `pokemon_trade` | day care, eggs, trades | [4](04-trainers.md) |
| `evolutions`, `friendship`, `gifts` | evolution, friendship, given Pokémon | [3](03-pokemon.md), [4](04-trainers.md) |
| `events` | [changing the rules of the game](02-events.md) | [2](02-events.md) |
| `item_service` | using items | [5](05-items.md) |
| `battle_engine`, `battle_sessions`, `battle_ais` | battles and AI | [6](06-battles.md) |
| `localization`, `random` | text and random numbers | [7](07-text-and-random.md) |
| `save_service`, `save_slots(dir)` | saves | [8](08-saving.md) |
| `data` | reading species, moves, items... | [9](09-your-content.md) |
| `world`, `encounters` | maps and wild Pokémon | [10](10-world.md) |
| `time_of_day`, `clock`, `defeat` | time of day, clock, defeat | [10](10-world.md) |
| `shops`, `center` | shops, healing, PC | [11](11-places-and-people.md) |
| `trainer_encounters`, `interactions` | trainers, people, items on the ground | [11](11-places-and-people.md) |
| `story`, `quests`, `events`, `descriptive_events` | the story | [11](11-places-and-people.md) |
| `exploration` | "I pressed up": it does it all | [12](12-game-loop.md) |

## Errors

| Exception | When |
|---|---|
| `DataError` | missing or wrong data, unknown id |
| `SaveError` | a save that cannot be read or written |
| `WorldError` | you asked for something impossible (healing outside a Center) |

Almost every action that can fail has a question to ask first (`can_enter`, `can_use`, `can_buy`...): use it to enable and disable menu entries.

## If you get lost

`examples/` has a small runnable program for each feature, and `game_template/` a complete game to copy from.

Next: [2. Events](02-events.md)
