# 13. The data editor

[Italiano](../../it/guide/13-data-editor.md) · [Index](../00-index.md)

`pokelib_editor` is a Qt desktop tool for editing the game data without touching JSON. It lives in `tools/editor/` and is not part of the library: a game never links it.

## Build and start

It needs Qt 6 (or Qt 5) Widgets, for example `qt6-qtbase-devel` on Fedora. Without Qt, CMake skips it and everything else builds as usual. `-DPOKELIB_BUILD_TOOLS=OFF` turns the whole `tools` folder off.

```
build/Debug/tools/editor/pokelib_editor data/
```

Pass any data folder: `data/` (the base, without game content), `tests/data/` (the complete test world, useful to see how a game is made) or the override directory of your game (`GameOptions::dataOverrideDirectory`). To create your own game start from `data/` and add maps, buildings, shops, trainers and quests with the editor pages. Without an argument use **File > Open data folder...**.

## One page per category

The sidebar groups the data the way you think about a game. Each category has its own form, built for what it contains.

| Group | Category | What the page gives you |
|-------|----------|-------------------------|
| Pokémon | **Pokémon** | Types, abilities and hidden abilities as selects, six base stats, growth rate, EV yield, a learnset table (level + move), evolutions (level or item), and where it lives (map, terrain, levels, weight, time of day) |
| | **Moves** | Type, category, power, accuracy, PP, priority, target, and a list of effects where each effect type shows only its own fields |
| | **Abilities** | Effects (low HP boost, contact status, type immunity, status immunity) with their fields |
| | **Items** | Category, price, stack, effects when used, and what it does when held |
| People | **Trainers** | Class, gender, AI, reward, a party of cards (species, level, nature, ability, held item, moves, IVs), the bag and the dialogue lines |
| World | **Quests** | Conditions, objectives and rewards |
| | **Shops** | A stock table: item and optional price |
| | **Buildings** | Kind, shop, services, interior; a **Footprint and door** grid and an **Interior** tab with the interior map as a tile grid |
| | **Maps** | The grid editor (see below) |
| Rules and settings | **World** | Start position, tile types, periods of the day, story flags, building kinds, sell percent |
| | **Game limits**, **Battle rules**, **Natures**, **Growth rates** | The numbers of the game, with a label and a valid range each |
| | **Types** | The effectiveness chart as a coloured matrix: click a cell to cycle x1, x2, x1/2, 0 |
| Texts | **Texts and languages** | Every text side by side in all languages, with a filter and an "only missing" switch |
| Advanced | **Raw JSON files** | A tree editor for any file, for what the forms do not cover |

Everything that refers to something else is a **select** filled from your data: a move list shows your moves, a map select your maps, flags come from the world settings. A new move shows up in every select as soon as you save it.

## New, duplicate, delete

Each list has **New Pokémon** (or move, item, trainer...), **Duplicate** and **Delete**.

- **New** asks for an id, creates the file with valid defaults and puts the id as a placeholder name in every language, so the texts exist at once. Then fill in the details and press **Save**.
- **Duplicate** copies the entity and its texts under a new id.
- **Delete** removes the file and its texts. The confirmation lists the other files that mention its id. They are not touched; **Tools > Validate data** (`F5`) lists them.

The id of an existing entity is fixed: to rename, duplicate and delete.

## Names next to the data

Each form ends with **Names and texts**: one field per language for the name, the ability description, the trainer dialogue and so on. They are saved in `locales/*.json` together with the entity, so you never edit a locale file by hand.

## Maps and buildings

The map editor is a grid with one cell per tile.

- **Tiles**: pick one in the palette (coloured by type) and click or drag to paint.
- **Buildings, trainers, exits**: drag an id from the palette onto the grid. A building is drawn at its real size with its door darkened. Placements outside the map or overlapping another building or marker are refused.
- **Move** a placed item by dragging it. **Edit selected...** opens a form with selects for map, trainer, building and flags. **Add event marker...** places an event id; events are written in your game.
- **Map size...** resizes the grid. **New map** creates a map with a walkable grid.

A building has no map of its own on the world; its **Footprint and door** tab sets its size in tiles and where the door is (click a cell). With the tool set to **Paint the facade** you drag tiles over the footprint to draw how the building looks from outside (`facade` in its file); **Clear facade** removes it. The facade is also drawn on the map grid. Its **Interior** tab is the interior map as a grid you paint with tiles, exactly like any other map. **Create interior map** makes `maps/<building>_inside.json` and links it.

## Saving and validating

**Edit > Undo** (`Ctrl+Z`) and **Redo** (`Ctrl+Shift+Z`) step through the changes of the entity you have open (form fields, the map grid, the footprint and facade), up to 200 steps, until you open another entity. The texts typed in the name fields are kept as they are when you undo. Text inside a field keeps its own undo while you type in it.

**Save** writes the entity and its texts. The sidebar marks pages with unsaved changes with `*`, and switching entity or closing asks before discarding. **Tools > Validate data** (`F5`) saves and loads the whole folder with the library's own loader, so it reports the same errors, naming the file. Files keep their key order, so saving something you did not change leaves it identical. Save with `Ctrl+S` (`Ctrl+Shift+S` saves every page).
