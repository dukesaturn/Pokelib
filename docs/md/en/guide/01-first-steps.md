# 1. First steps

[Italiano](../../it/guide/01-first-steps.md) · [Index](../00-index.md)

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
| `IBattleController` and `IBattleObserver`, or a session | choosing moves and showing the battle | yes ([6](06-battles.md)) |
| your JSON data | maps, towns, shops, trainers, quests, starters, texts | yes for the world: `data/` has the 151 species, the moves and the rules, but no game content ([9](09-your-content.md)) |
| your events | changing what happens at a moment of the game | no ([2](02-events.md)) |

Every action follows the same path:

```cpp
if (game->center().canHeal(player))
    game->center().heal(player);
```

You **ask** whether it can be done, you **do** it, and the library runs the [event](02-events.md) that holds the rule.

## What you need

A C++23 compiler (tested with GCC 15, Linux only so far), CMake 3.25+, Conan 2 (brings `nlohmann_json`) and Ninja.

```bash
conan install . -s build_type=Debug -s compiler.cppstd=23 --build=missing
cmake --preset debug
cmake --build --preset debug
```

## Linking it to your game

```cmake
set(POKELIB_BUILD_TESTS OFF)
set(POKELIB_BUILD_EXAMPLES OFF)
set(POKELIB_BUILD_TOOLS OFF)
add_subdirectory(pokelib)

add_executable(my_game main.cpp)
target_link_libraries(my_game PRIVATE pokelib::pokelib)
```

Or `cmake --install` and then `find_package(pokelib 0.1 REQUIRED)`.

## The game context

Everything starts from one object:

```cpp
pokelib::GameOptions options;
options.language = "en";   // if you do not write it, it is "en"
options.randomSeed = 42;   // remove it to get a different game each time
auto game = pokelib::createGameContext(options);
```

`game` is your door to everything: you ask it for a **service** and use it. At startup it loads and checks the data; if a file is wrong it throws `pokelib::DataError` telling you which file and which field.

> **Rule to remember:** keep `game` alive as long as you use anything that came out of it (Pokémon, players, battles).

## The first program

A player, a starter and its name on screen:

```cpp
#include <iostream>
#include "pokelib/Services.hpp"

int main() {
    auto game = pokelib::createGameContext();
    pokelib::GameState state = game->newGame("player", "Red");

    state.player().receivePokemon(game->pokemonFactory().create("charmander", 5));

    const pokelib::Pokemon& starter = state.player().party()[0];
    std::cout << game->localization().text("species." + starter.species().id) << " Lv. "
              << starter.level() << "  HP " << starter.hp() << "/" << starter.maxHp() << '\n';
}
```

The three moves you will always repeat are already here: **ask for a service**, **call it**, **translate the result** before showing it.

`state` is your playthrough: it holds the player, the play time, the world clock and the settings. It is what you will save.

## The services

| Service | Used for | Ch. |
|---|---|---|
| `pokemonFactory()` | creating Pokémon | [3](03-pokemon.md) |
| `trainerFactory()` | creating the player and trainers | [4](04-trainers.md) |
| `breeding()`, `pokemonTrade()` | day care, eggs, trades | [4](04-trainers.md) |
| `evolutions()`, `friendship()`, `gifts()` | evolution, friendship, given Pokémon | [3](03-pokemon.md), [4](04-trainers.md) |
| `events()` | [changing the rules of the game](02-events.md) | [2](02-events.md) |
| `itemService()` | using items | [5](05-items.md) |
| `battleEngine()`, `battleSessions()`, `battleAis()` | battles and AI | [6](06-battles.md) |
| `localization()`, `random()` | text and random numbers | [7](07-text-and-random.md) |
| `saveService()`, `saveSlots(dir)` | saves | [8](08-saving.md) |
| `data()` | reading species, moves, items... | [9](09-your-content.md) |
| `world()`, `encounters()` | maps and wild Pokémon | [10](10-world.md) |
| `timeOfDay()`, `clock()`, `defeat()` | time of day, clock, defeat | [10](10-world.md) |
| `shops()`, `center()` | shops, healing, PC | [11](11-places-and-people.md) |
| `trainerEncounters()`, `interactions()` | trainers, people, items on the ground | [11](11-places-and-people.md) |
| `story()`, `quests()`, `events()`, `descriptiveEvents()` | the story | [11](11-places-and-people.md) |
| `exploration()` | "I pressed up": it does it all | [12](12-game-loop.md) |

## Errors

| Exception | When |
|---|---|
| `DataError` | missing or wrong data, unknown id |
| `SaveError` | a save that cannot be read or written |
| `WorldError` | you asked for something impossible (healing outside a Center) |

Almost every action that can fail has a question to ask first (`canEnter`, `canUse`, `canBuy`...): use it to enable and disable menu entries.

## If you get lost

`examples/` has a small runnable program for each feature, and `game_template/` a complete game to copy from.

Next: [2. Events](02-events.md)
