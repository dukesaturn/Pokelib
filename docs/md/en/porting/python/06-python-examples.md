# Python: examples and tests

[Italiano](../../../it/porting/python/06-python-examples.md) · [Python](01-python.md) · [Index](../../00-index.md)

## Examples

`porting/Python/examples/` has **one script for each service**, mirroring `examples/` of the C++ library. Each one runs on its own and prints what it does:

```bash
export PYTHONPATH=$PWD/porting/Python/build/Release/python
porting/Python/.venv/bin/python porting/Python/examples/exploration_example.py
```

They all load the example world (`tests/data`: maps, trainers, a shop, a league) through `example_world.create_game()`, so the output is the same on every run: the seeds are fixed.

| Script | Service | What it shows |
|---|---|---|
| `data_repository_example.py` | `data` | types, natures, growth rates, species and moves; invalid data (pass a folder as argument) |
| `random_example.py` | `random` | seeded generators and repeatable sequences |
| `localization_example.py` | `localization` | languages, texts with placeholders |
| `pokemon_factory_example.py` | `pokemon_factory` | species and level, `PokemonSpec`, restoring a saved state |
| `item_service_example.py` | `item_service`, `Bag` | potion, antidote, an evolution stone and a rare candy used from the bag |
| `trainer_factory_example.py` | `trainer_factory` | the player and an NPC from the data |
| `battle_engine_example.py` | `battle_engine` | a whole battle with a controller and an observer |
| `battle_mechanics_example.py` | `battle_engine` | Transform, and the battle history read by the controller |
| `battle_session_example.py` | `battle_sessions` | polling a battle frame by frame |
| `status_effects_example.py` | `status_effects`, `events` | replacing the burn behavior; an event observer |
| `save_service_example.py` | `save_service` | saving and loading a player, a summary of a save, a corrupted file |
| `save_slots_example.py` | `save_slots` | named slots, listing, deleting |
| `world_service_example.py` | `world` | walking, buildings, field moves, fly |
| `time_of_day_example.py` | `time_of_day` | the periods of the day |
| `clock_example.py` | `clock` | advancing the game clock |
| `encounter_service_example.py` | `encounters` | encounter tables and rolls |
| `encounter_modifiers_example.py` | `encounters` | encounters per step, with and without a repel; fishing |
| `shop_service_example.py` | `shops` | buying, selling and the failure results |
| `center_service_example.py` | `center` | healing and the PC |
| `story_service_example.py` | `story` | flags and conditions |
| `quest_example.py` | `quests` | starting, progressing and completing quests |
| `interaction_example.py` | `interactions` | talking and picking things up |
| `trainer_encounter_example.py` | `trainer_encounters` | being spotted and fighting a trainer |
| `event_service_example.py` | `events` | adding and replacing events, running them |
| `descriptive_event_example.py` | `descriptive_events` | a scene that chains another one |
| `defeat_example.py` | `defeat` | what happens when the player loses |
| `game_state_example.py` | `GameState` | play time, settings, the game clock and a saved state |
| `trade_example.py` | `pokemon_trade` | a trade with an evolution, and friendship evolutions |
| `breeding_example.py` | `breeding` | the day care, eggs, hatching |
| `collection_example.py` | `Bag`, `item_service` | stat and PP items, relearnable moves, a shiny Pokémon |
| `exploration_example.py` | `exploration` | the game-loop calls: step, view, confirm |
| `standard_rules_example.py` | `events`, `evolutions`, `obedience`, `center`, `pokedex` | replacing standard events and watching them |

`console.py` holds the controllers and observer the battle examples share; `example_world.py` is the helper that points the context at `tests/data`.

## Tests

```bash
ctest --test-dir porting/Python/build/Release --output-on-failure
```

runs `python -m unittest discover` on `porting/Python/tests/`:

| File | What it checks |
|---|---|
| `test_bindings.py` | every example runs, object lifetimes, party views, expired battle views, callbacks that raise, a Python AI, battle forms, transform state |
| `test_flow.py` | `Status` as a value, a custom `StatusEffect`, event payload and observers, exploration, battle sessions (with the built-in fights, with a Python fight, a failing fight, an abandoned session), gifts, evolutions, friendship, Pokédex, obedience, PC, quests, shops, saves, configuration |
| `test_docs.py` | every code block of the [Python guide and reference](00-index.md) is valid Python, English and Italian |

When you add a binding, add the example (a new service always gets one), a test and a line in the API pages (run `python3 scripts/build_python_stubs.py`, then `python3 scripts/build_python_api.py`).
