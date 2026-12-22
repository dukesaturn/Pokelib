# 8. Saving and loading

[Italiano](../../../../it/porting/python/guide/08-saving.md) · [Index](../00-index.md)

## In short

| I want... | I use |
|---|---|
| to save | `save_service.save_game(state, file)` |
| to load | `save_service.load_state(file)` |
| several slots | `save_slots("saves").list()` |
| data of my own | `state.set_setting("key", "value")` |

- **Events that fire:** `game_saved`, `game_loaded`
- **You can change:** where to write, with `serialize`; the format you cannot
- **All the details:** [saves](../reference/01-context-data.md)

## One line to save, one to load

```python
game.save_service.save(state, "save.json")
resumed = game.save_service.load_state("save.json")
```

Everything is saved: party, PC, bag, money, badges, Pokédex, day care, position, cut bushes, story flags, quests, play time, clock and settings. NPCs are not needed: they are rebuilt from the data. **A battle in progress is not saved**: save before or after.

Writing is atomic: if the power goes out, the old file stays whole.

If you want to react to the save (a message, a sound) use `save_game`: it writes the same file and runs the `game_saved` event.

```python
game.save_service.save_game(state, "save.json")
```

`save` and the slots do not run the event. Loading always fires `game_loaded`.

## Several slots

For the classic "Continue / New game" menu:

```python
slots = game.save_slots("saves")
slots.save("one", state)

for info in slots.list():  # newest first
    if not info.valid:
        continue  # info.error says why
    print(f"{info.slot}: {info.summary.player_name}, badges {info.summary.badges}")

loaded = slots.load("one")
slots.remove("one")
```

`list()` does not load the games: it reads only the summary (name, money, badges, party, caught, time, map). Slot names are 1-32 letters, digits, `_` or `-`.

## Your settings

`GameState` has a small dictionary for what you want to remember:

```python
state.set_setting("text_speed", "fast")
state.setting("text_speed", "normal")  # "normal" if it does not exist
```

## When something goes wrong

```python
try:
    loaded = game.save_service.load_state("save.json")
except pokelib.SaveError as error:
    print(error)    # says which field is wrong
```

The whole file is checked: a tampered save, or one with content that no longer exists, is rejected, not half loaded. Be careful if you **remove** species, moves or items from the data after releasing your game.

Saves from earlier versions of the format (1 to 5) can still be read.

## Without files

For the cloud or a console with its own API, work with strings:

```python
document = game.save_service.serialize(state)
resumed = game.save_service.deserialize_state(document)
```

Examples: `save_service_example`, `save_slots_example`, `game_state_example`.

Next: [9. Your content](09-your-content.md)
