# Python

[Italiano](../../../it/porting/python/01-python.md) · [Index](../../00-index.md)

`porting/Python/` wraps the **whole public API** of Pokélib (`include/pokelib/`) with pybind11, so a game can be written in Python on top of the same C++ rules, data and save files. Everything the guide says about the library holds in Python too: this chapter only explains how the names change and what is different.

| Page | What is in it |
|---|---|
| **Python** (this page) | build, first program, naming rules, ownership, threads, errors, typing |
| [Python guide and reference](00-index.md) | the whole C++ guide and reference rewritten for Python: same chapters, same explanations, Python code |
| [API: services](03-python-api-services.md) | every service and every member, generated from the package |
| [API: models](04-python-api-model.md) | `Pokemon`, `Player`, `Bag`, `GameState`, the battle view and the value types |
| [API: data, values and enums](05-python-api-data.md) | species, moves, items, maps, configuration, results, enums, functions |
| [Examples and tests](06-python-examples.md) | the scripts in `porting/Python/examples/` and how the package is tested |

## Build

Needs what the library needs (GCC, CMake, Conan 2, Ninja) plus a Python with development headers: a `uv` Python, or the system one with its `-devel` package. Tested with Python 3.13 on Linux.

```bash
cd porting/Python
uv venv -p 3.13 .venv
conan install . -s build_type=Release -s compiler.cppstd=23 --build=missing
cmake --preset conan-release -DPython_EXECUTABLE=$PWD/.venv/bin/python
cmake --build --preset conan-release
ctest --test-dir build/Release --output-on-failure
```

The package is created in `build/Release/python/pokelib`. Add its parent folder to `PYTHONPATH`:

```bash
export PYTHONPATH=$PWD/build/Release/python
.venv/bin/python examples/battle_engine_example.py
```

The package folder holds `_native.*.so` (the bindings), `__init__.py` (the classes you subclass), `_native.pyi` and `py.typed` (type hints, see [Typing](#typing-and-autocompletion)).

## A small program

```python
import pokelib


class FirstMove(pokelib.BattleController):
    def choose_action(self, battle):
        return pokelib.BattleAction.fight(0)

    def choose_switch(self, battle):
        return battle.first_able_index(0)


class Printer(pokelib.BattleObserver):
    def __init__(self, text):
        self.text = text

    def on_event(self, event):
        print(pokelib.describe_battle_event(event, self.text))


game = pokelib.create_game_context()
state = game.new_game("player", "Red")
state.player.receive_pokemon(game.pokemon_factory.create("charmander", 8))

wild = game.pokemon_factory.create("pidgey", 5)
setup = pokelib.BattleSetup.against_wild(state.player, wild)
game.battle_engine.run(setup, FirstMove(), Printer(game.localization))

game.save_service.save(state, "save.json")
```

`create_game_context()` takes only keyword arguments: `data_override_directory` (your content, see [chapter 9](../../guide/09-your-content.md)), `language` and `random_seed`.

## Naming rules

The mapping is mechanical, so you can read any C++ chapter and write the Python line without a table.

| C++ | Python |
|---|---|
| `createGameContext(options)` | `create_game_context(data_override_directory=..., language=..., random_seed=...)` |
| `game->pokemonFactory()` | `game.pokemon_factory`: every service is a read-only property |
| `takeDamage`, `maxHp()`, `isFainted()` | `take_damage`, `max_hp`, `is_fainted`: methods are `snake_case`, getters without arguments are **properties** |
| `setNickname(name)` | `set_nickname(name)`; on some objects also a writable property (`player.location = location`) |
| `Status::BadPoison`, `Direction::Up` | `Status.BAD_POISON`, `Direction.UP`: enum members are `UPPER_SNAKE_CASE` |
| `OptionalRef<const T>`, `std::optional<T>` | the value or `None` |
| `std::vector<T>`, `std::map<K, V>` | `list`, `dict` (copies) |
| `std::filesystem::path` | `str` or `pathlib.Path` |
| `raise(player, level)` (`raise` is a Python keyword) | `raise_level(player, level)` |
| `TimePeriod::from`, `to` (`from` is a keyword) | `start_hour`, `end_hour` |
| `IBattleController`, `IBattleObserver`, `IBattleAI` | subclass `BattleController`, `BattleObserver`, `BattleAI` |
| `IGameEvent`, `IDescriptiveEvent`, `IStatusEffect` | subclass `GameEvent`, `DescriptiveEvent`, `StatusEffect` |
| `createAiController(game->battleAis().create(id))` | `game.battle_ais.create_controller(id)` |
| `BattleSetup::againstWild(p, w).withWeather(id)` | `BattleSetup.against_wild(p, w, weather=id)` |
| `EventPayload{subject, index, amount}` | `subject=`, `index=`, `amount=` keywords of `events.run`; `index` is `None` when absent |
| `DataError`, `SaveError`, `WorldError` | exceptions with the same names, all deriving from `RuntimeError` |
| `std::out_of_range`, `std::invalid_argument` | `IndexError`, `ValueError` |

Every service has a Python page in the API chapters with its members and the name of the C++ method each one wraps, so any of them can be looked up in the [reference](../../reference/00-index.md).

## What is exposed

All services of `IGameContext`: `data`, `localization`, `random`, `pokemon_factory`, `item_service`, `trainer_factory`, `battle_ais`, `battle_engine`, `battle_sessions`, `time_of_day`, `clock`, `defeat`, `pokemon_trade`, `breeding`, `evolutions`, `gifts`, `friendship`, `pokedex`, `obedience`, `status_effects`, `world`, `encounters`, `story`, `events`, `descriptive_events`, `interactions`, `exploration`, `quests`, `shops`, `center`, `trainer_encounters`, `save_service`, plus `new_game` and `save_slots`.

You can **replace or add** behavior from Python wherever C++ lets you: game events (`events.add`, `events.replace`), descriptive events, battle controllers and observers, opponent AIs (`battle_ais.add`), and status behavior (`status_effects.add`, `status_effects.replace`). Event observers (`events.add_observer`) work too. See [Python battles chapter](guide/06-battles.md).

Not exposed: `core/`, the private foundation of the library, and the C++ implementation classes (`src/`). Services cannot be replaced wholesale with a Python object; replace the events and statuses that use them.

## Things that differ from C++

- **Copies.** Giving a Pokémon to a party, the PC or the day care stores a *copy*. Changing your variable afterwards does not change the stored one.
- **Party slots are live views.** `player.party[i]` is a view of **slot** `i`: it changes the party, and after a swap or a removal it shows whatever is in that slot (`IndexError` if empty). Use `.copy()` to keep one Pokémon.
- **Pokémon coming out of a service are copies**: those from the battle, the PC, the day care, `encounters.roll`, `exploration.step`. Read them; do not expect changes to stick. To keep one, give it to the player.
- **The `battle` view expires.** The `battle` passed to a controller or an AI is valid only during that call. Using it later raises `RuntimeError`.
- **Lists and structures are copies.** What a property returns (`player.badges`, `map.trainers`, `player.location`) is a copy: change the player with its own methods or assign the property (`player.location = location`).
- **Lifetimes are handled for you.** Every object keeps the context it came from alive, so `species = create_game_context().data.species("pikachu")` is safe.
- **Overloads.** Where C++ has a shorter overload, Python has an optional argument: `onInteract(player)` and `onInteract(player, direction)` are `on_interact(player, direction=None)`. Where the two overloads take different things, both stay: `encounters.on_step(player, hour)` and `encounters.on_step(state)`.

## Errors

C++ exceptions become Python exceptions with the same name: `pokelib.DataError`, `pokelib.SaveError`, `pokelib.WorldError`, all deriving from `RuntimeError`. `std::out_of_range` is `IndexError`, `std::invalid_argument` is `ValueError`.

An exception raised **inside your callback** (a controller, an AI, an event, an observer, a status) crosses the C++ code and reaches the line that started the work: `game.battle_engine.run(...)` raises your `KeyError`. A battle session reports it in `BattleFinished.error` instead, because it runs on its own thread.

## Threads

`game.battle_sessions` runs each battle on a **background thread** (the same as in C++). The Python package releases the GIL while the engine works and takes it back whenever it calls into your code, so:

- your callbacks (events, AIs, observers) can run on that thread: do not touch other Python state from them without care;
- do not read or change the `Player` that is in a session until it has finished: the battle owns it;
- dropping a session object stops its battle without waiting for a decision.

`battle_engine.run` and `trainer_encounters.challenge` run synchronously on your thread. Everything else in the library is single-threaded: call it from one thread at a time.

## Typing and autocompletion

The package ships `_native.pyi` and a `py.typed` marker, so editors and `mypy` know every class, property and signature. The stub is generated from the compiled module:

```bash
python3 scripts/build_python_stubs.py
```

The same stub feeds the API pages of this documentation (`python3 scripts/build_python_api.py`). Run both after changing the bindings, then rebuild the HTML with `python3 scripts/build_docs.py`.

The stub is generated with `pybind11-stubgen`, to install once in the environment of the package:

```bash
uv pip install --python porting/Python/.venv/bin/python pybind11-stubgen
```

On Windows the interpreter is `porting\Python\.venv\Scripts\python.exe`: give it both to `uv pip install --python` and to the `PYTHON` variable, and use `py` instead of `python3`.

## Limits

- The Python package needs the data to load: without `data_override_directory` you get the base data of the library (rules, Pokémon, moves) and no maps or trainers. The examples use `tests/data`, the larger test world.
- Services are not replaceable as a whole, only the events, statuses, AIs and controllers listed above.
- The `Battle` object is a read-only snapshot; the engine is the only one that changes a battle.
