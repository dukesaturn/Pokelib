# 8. Saving and loading

[Italiano](../../it/guide/08-saving.md) · [Index](../00-index.md)

## In short

| I want... | I use |
|---|---|
| to save | `saveService().saveGame(state, file)` |
| to load | `saveService().loadState(file)` |
| several slots | `saveSlots("saves")->list()` |
| data of my own | `state.setSetting("key", "value")` |

- **Events that fire:** `game_saved`, `game_loaded`
- **You can change:** where to write, with `serialize`; the format you cannot
- **All the details:** [saves](../reference/01-context-data.md)

## One line to save, one to load

```cpp
game->saveService().save(state, "save.json");
pokelib::GameState resumed = game->saveService().loadState("save.json");
```

Everything is saved: party, PC, bag, money, badges, Pokédex, day care, position, cut bushes, story flags, quests, play time, clock and settings. NPCs are not needed: they are rebuilt from the data. **A battle in progress is not saved**: save before or after.

Writing is atomic: if the power goes out, the old file stays whole.

If you want to react to the save (a message, a sound) use `saveGame`: it writes the same file and runs the `game_saved` event.

```cpp
game->saveService().saveGame(state, "save.json");
```

`save` and the slots do not run the event. Loading always fires `game_loaded`.

## Several slots

For the classic "Continue / New game" menu:

```cpp
auto slots = game->saveSlots("saves");
slots->save("one", state);

for (const pokelib::SaveSlotInfo& info : slots->list()) {   // newest first
    if (!info.valid)
        continue;   // info.error says why
    std::cout << info.slot << ": " << info.summary.playerName << ", badges "
              << info.summary.badges << '\n';
}

pokelib::GameState loaded = slots->load("one");
slots->remove("one");
```

`list()` does not load the games: it reads only the summary (name, money, badges, party, caught, time, map). Slot names are 1-32 letters, digits, `_` or `-`.

## Your settings

`GameState` has a small dictionary for what you want to remember:

```cpp
state.setSetting("text_speed", "fast");
state.setting("text_speed", "normal");   // "normal" if it does not exist
```

## When something goes wrong

```cpp
try {
    auto loaded = game->saveService().loadState("save.json");
} catch (const pokelib::SaveError& error) {
    std::cerr << error.what() << '\n';   // says which field is wrong
}
```

The whole file is checked: a tampered save, or one with content that no longer exists, is rejected, not half loaded. Be careful if you **remove** species, moves or items from the data after releasing your game.

Saves from earlier versions of the format (1 to 5) can still be read.

## Without files

For the cloud or a console with its own API, work with strings:

```cpp
const std::string document = game->saveService().serialize(state);
auto resumed = game->saveService().deserializeState(document);
```

Examples: `save_service_example`, `save_slots_example`, `game_state_example`.

Next: [9. Your content](09-your-content.md)
