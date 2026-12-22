# Pokélib documentation

[Italiano](../it/00-index.md)

Pokélib is the rules engine of a Pokémon game. It knows how damage is computed, when a Pokémon evolves, what happens when you walk into tall grass or lose a battle. **It draws nothing and reads no keyboard**: that is your game.

The deal is always the same:

```mermaid
flowchart LR
    giocatore["The player presses a key"] --> gioco["Your game"]
    gioco -- "asks" --> lib["Pokélib"]
    lib -- "answers with data" --> gioco
    gioco --> schermo["Drawing, sound, menus"]
```

## The guide

The chapters follow the order in which a game takes shape. Read them straight through or jump to what you need.

| # | Chapter | Read it when you want to... |
|---|---|---|
| 0 | [How the library thinks](guide/00-concepts.md) | understand context, data, models, services, events and `GameState` |
| 1 | [First steps](guide/01-first-steps.md) | link the library and understand how to use it |
| 2 | [Events: the rules of the game](guide/02-events.md) | change what happens, without touching the library |
| 3 | [Pokémon](guide/03-pokemon.md) | create Pokémon, grow and evolve them |
| 4 | [Trainers, PC, Pokédex, trades and eggs](guide/04-trainers.md) | give Pokémon to someone |
| 5 | [Items and bag](guide/05-items.md) | potions, balls, TMs, held items |
| 6 | [Battles](guide/06-battles.md) | make them fight |
| 7 | [Text, languages and randomness](guide/07-text-and-random.md) | show text on screen in the right language |
| 8 | [Saving and loading](guide/08-saving.md) | keep the progress |
| 9 | [Your content](guide/09-your-content.md) | invent species, moves, maps and everything else |
| 10 | [The world](guide/10-world.md) | walk, enter houses, find wild Pokémon |
| 11 | [People, places and story](guide/11-places-and-people.md) | shops, Centers, trainers, quests, scenes |
| 12 | [The game loop](guide/12-game-loop.md) | put it all together |
| 13 | [The data editor](guide/13-data-editor.md) | create content without writing JSON |

Every chapter starts with **In short**: the calls you need, the events that fire and what you can change. If you are in a hurry, read 0, 2 and 12.

## Reference

The [reference](reference/00-index.md) lists services, models and events: what they do, what you can do with them and what you can replace.

## "I want..."

| I want... | Go to |
|---|---|
| to react when something happens | [events](guide/02-events.md) |
| to understand why an event does not fire | [list](guide/02-events.md#why-does-my-event-not-fire) |
| the player to choose a starter | [events](guide/11-places-and-people.md#events) |
| a gym leader who gives a badge | [trainers on the map](guide/11-places-and-people.md#trainers-on-the-map) |
| a road blocked until something happens | [story flags](guide/11-places-and-people.md#story-flags) |
| double battles | [more Pokémon per side](guide/06-battles.md#double-battles-and-beyond) |
| battles inside a frame-based game | [battle sessions](guide/06-battles.md#battles-in-a-frame-based-game) |
| a different starting party | [the new game](guide/12-game-loop.md#the-new-game) |
| to change what happens on defeat | [events](guide/02-events.md#your-first-event) |
| my own AI | [AI](guide/06-battles.md#the-opponent-the-ai) |

## More

- Using Pokélib from Python: [overview](porting/python/01-python.md), [guide and reference](porting/python/00-index.md), API ([services](porting/python/03-python-api-services.md), [models](porting/python/04-python-api-model.md), [data and enums](porting/python/05-python-api-data.md)), [examples and tests](porting/python/06-python-examples.md)
- For people changing the library itself: [architecture](01-architecture.md), [core](core/00-index.md)
