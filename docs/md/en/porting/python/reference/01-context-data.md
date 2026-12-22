# 1. Context, data, text and saves

[Italiano](../../../../it/porting/python/reference/01-context-data.md) · [← Reference](00-index.md)

**On this page**

| Entry | What it is for |
|---|---|
| [GameContext](#gamecontext) | The entry point to every service |
| [DataRepository: `data`](#datarepository-data) | Reads what is in the JSON files |
| [LocalizationService: `localization`](#localizationservice-localization) | Translated texts and languages |
| [Random: `random`](#random-random) | The game's random numbers |
| [SaveService: `save_service`](#saveservice-save_service) | Saves and loads the game |
| [SaveSlotService: `save_slots(dir)`](#saveslotservice-save_slotsdir) | Several save slots in a folder |

## GameContext

It is the front door. You create it with `create_game_context()` and ask it for the services. It must outlive everything you got from it.

### Methods

| Method | Returns |
|---|---|
| `new_game(id, name)` | a new `GameState`, after the `new_game` event |
| `save_slots(dir)` | a new `SaveSlotService`, yours |
| all the others | a reference to the service |

### Replace

No. The interface is public, but the library always uses its own context.

## DataRepository: `data`

It reads everything that lives in the JSON.

### Methods

| Content | List | Search (may not find) | Get (error if missing) |
|---|---|---|---|
| natures | `natures()` | `find_nature` | `nature` |
| growth curves | `growth_rates()` | `find_growth_rate` | `growth_rate` |
| moves | `all_moves` | `find_move` | `move` |
| abilities | `all_abilities()` | `find_ability` | `ability` |
| items | `all_items()` | `find_item` | `item` |
| species | `all_species()` | `find_species`, `find_species_by_dex` | `species` |
| trainers | `all_trainers()` | `find_trainer` | `trainer` |
| buildings | `all_buildings()` | `find_building` | `building` |
| maps | `all_maps()` | `find_map` | `map` |
| quests | `all_quests()` | `find_quest` | `quest` |
| shops | `all_shops()` | `find_shop` | `shop` |

Then there are `types`, `new_game_config()`, `world_config()`, `game_config()`, `battle_config()` and `is_known_flag(flag)`.

### Example

```python
for species in game.data.all_species():
    print(f"{species.dex_number} {species.id}")

chart = game.data.types
multiplier = chart.effectiveness("water", "fire")

move = game.data.find_move("tackle")
if move:
    print(move.power)
```

### What you can do with it

- A complete Pokédex with stats and moves.
- A screen that explains an item or a move.
- Know in which maps a species lives, from `species.encounters`.
- A type chart.

### Replace

No. You change the data with `data_override_directory`. The formats are in the chapter [Your content](../guide/09-your-content.md). Wrong JSON raises `DataError` at startup.

### Used by the library in

Almost all the services.

## LocalizationService: `localization`

### Methods

| Method | Does |
|---|---|
| `text(key, params)` | the translated text, with `{name}` placeholders replaced |
| `has(key)` | tells whether the key exists |
| `language()`, `default_language` | current and fallback language |
| `languages()`, `language_name(id)` | for the language menu |
| `set_language(id)` | changes language on the fly |

If a key is missing in the current language it uses English. If it is missing there too it returns the key itself.

### Example

```python
for id in game.localization.languages():
    print(game.localization.language_name(id))

game.localization.set_language("it")
name = game.localization.text("species.pikachu")
```

### What you can do with it

A language menu, texts of your own in the same file as the library's, species and move names.

### Replace

No inside the library. You change the texts in `locales/`, even just some of them, or add a language. `describe_battle_event`, however, accepts any `LocalizationService`: there you can pass your own.

### Used by the library in

`item_service` (messages), `battle_sessions` (sentences and menus).

## Random: `random`

### Methods

| Method | Does |
|---|---|
| `next_int(min, max)` | an integer, both ends included |
| `chance(percent)` | true with that probability |
| `next_double()` | between 0 and 1 |

### Example

```python
if game.random.chance(10):
    "Rare event!\n"
```

### What you can do with it

Random events of your own that respect the game's seed.

### Replace

No. You can set `random_seed` to have repeatable games, useful in tests.

### Used by the library in

Pokémon factory, battle engine, AI, encounters, day care, exploration.

## SaveService: `save_service`

### Methods

| Method | Does | Runs the event |
|---|---|---|
| `save(state, file)` | writes the game | no |
| `save_game(state, file)` | same as above | `game_saved` |
| `load_state(file)` | reads the game back | `game_loaded` |
| `serialize`, `deserialize_state` | the same thing on a string | `game_loaded` when reading |
| `describe(file)` | a `SaveSummary` summary without loading | no |
| `save(player, file)`, `load`, `serialize(player)`, `deserialize` | the player only, without clock and settings | no |

Errors are `SaveError`.

### Example

```python
game.save_service.save_game(state, "save.json")
loaded = game.save_service.load_state("save.json")

text = game.save_service.serialize(state)
summary = game.save_service.describe("save.json")
print(f"{summary.player_name} {summary.badges}")
```

### What you can do with it

Autosave, cloud saves (with the string), a preview in the main menu.

### Replace

Not the format. To write elsewhere (cloud, database, encryption) use `serialize` and `deserialize_state` and handle the transport yourself. For data of your own use `state.set_setting`.

### Used by the library in

`save_slots()`.

## SaveSlotService: `save_slots(dir)`

### Methods

| Method | Does |
|---|---|
| `list()` | the slots, newest first, including the damaged ones (`valid == false`) |
| `save(slot, state)`, `load(slot)` | writes and reads |
| `exists(slot)`, `remove(slot)`, `path(slot)`, `directory` | management |

A slot name has at most 32 characters: letters, digits, `_` and `-`. The slots' `save` does **not** run `game_saved`. `load` runs `game_loaded`.

### Example

```python
slots = game.save_slots("saves")
slots.save("slot-1", state)

for info in slots.list():
    print(info.slot, "" if info.valid else " (damaged)")
```

### Replace

Yes, easily: it is an object of yours, you can write another implementation of `SaveSlotService` on top of `serialize`.
