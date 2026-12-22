# Pokemon Demo: the bundled Pokélib game

A 3D desert adventure with double battles, built on [Pokélib](../README.md) with raylib. Its look takes inspiration from *Pokémon Colosseum*. The *Pokémon* logo on the title screen and the creature models in `assets/models/pokemon/` belong to their owners and are meant for local testing only; the people, plants and buildings are original low-poly 3D (see [`assets/CREDITS.md`](assets/CREDITS.md)).

It is a starting point and an example. Pokélib does not depend on it: you can replace the engine, or the whole folder, with anything you like.

## Build and run

Needs a C++23 compiler, CMake 3.25+ and Conan 2. raylib 6.0 is taken from the system if installed, otherwise CMake downloads and builds it. All commands run from this folder.

Linux (install the OpenGL and X11 development packages first):

```bash
# Fedora
sudo dnf install mesa-libGL-devel libX11-devel libXrandr-devel libXinerama-devel libXcursor-devel libXi-devel

# Debian, Ubuntu
sudo apt install libgl1-mesa-dev libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev

conan install . -s build_type=Release -s compiler.cppstd=23 --build=missing
cmake --preset conan-release
cmake --build --preset conan-release
./build/Release/pokemon_demo
```

macOS (with LLVM from Homebrew):

```bash
conan install . -s build_type=Release -s compiler.cppstd=23 --build=missing
cmake --preset conan-release -DCMAKE_CXX_COMPILER="$(brew --prefix llvm)/bin/clang++"
cmake --build --preset conan-release
./build/Release/pokemon_demo
```

Windows:

```bat
conan install . -s build_type=Release -s compiler.cppstd=23 --build=missing -c tools.cmake.cmaketoolchain:generator=Ninja
cmake --preset conan-release
cmake --build --preset conan-release
build\Release\pokemon_demo.exe
```

The executable reads `data/` and `assets/` from this source folder.

## Controls

| Key | Action |
|-----|--------|
| Arrows | Walk, move in menus |
| Enter | **A**: confirm, interact, enter or leave a building, skip a message |
| Space | **B**: back, cancel an evolution, skip a message |
| Esc | **Start**: open or close the menu |
| H | Heal the team (in a center or in the player's house) |
| Q, Tab | Quest journal |
| C | World map (also in the pause menu) |
| F1 | Debug mode |
| F5 | New game |

You start in Dawnbrook. Walk onto a door to go in, and onto the mat from inside (pressing down) to go out. Route 1 is east of town: trainers and wild double battles wait there.

## The world

| Place | How to get there from Dawnbrook | What it shows |
|---|---|---|
| Snow Valley | west | snow that never melts, a frozen lake to walk on, a cabin |
| Coral Isle | south | a wide open sea to surf, the main island with a hut, islets and reefs |
| Emerald Forest | north | dense pines, tall grass, a pond |
| Stone Village | north, through the forest | cliffs, a Pokemon Center, a house, the cave mouth |
| Crystal Cave | the arch in Stone Village | a dark cave with crystals, water and its own wild Pokemon |

East of the village, past Route 1, Marlow has a river with a bridge, streets, hills to the north and meadows to the
south.

Neighbouring places are drawn beyond the edge of the map and blend into each other (ground colour, snow, trees and
falling flakes), so they look joined. A sign shows the name of the place when you get near a passage.

**Evolution:** after a battle, only a Pokemon that gained a level there and reached its evolution level starts to
evolve. Press `Space` during the scene to stop it; it tries again at its next level. A stone from the bag evolves at once.
The game gets this by replacing the library's end-of-battle events (`logic/world/BattleEvents.cpp`).

**Map:** press `C`, or choose **Map** in the pause menu. It is drawn like a paper relief map (sea, coasts, woods,
mountains, roads and a compass rose) and is built from the maps and their exits, so a new place shows
up by itself. Places not visited yet are faded, and the red pin is you.

**Fly:** open the party, pick a Pokemon that knows Fly (a new game has a Pidgeotto) and choose **Fly**: the map opens
and you pick the destination among the places you have already visited. The Pokemon swoops in, takes off with you,
lands at the destination and leaves.

A line of buoys closes the edge of the sea. A battle that starts on the water is fought at sea: water Pokemon float,
the others stand on a floating platform.

To surf, walk into the water: it takes a party member that knows **Surf**. A new game starts with a Squirtle that
knows it. An older save does not have it: press `F5` to start over.

Going from one map to another, or through a door, the old view fades into the new one.

## Wild Pokemon

When one of your Pokemon faints in a wild battle the game asks whether you want to run. **No** (the cursor starts
there) goes on as usual. **Yes** tries to escape: if a replacement is needed the next Pokemon in the party comes out
first. Escaping is not certain: it depends on the speed of the Pokemon.

Running is chosen once for the whole team, also with two Pokemon on the field.

## Layout

```
game.cpp     the game loop: read input, update the logic, draw
logic/       views and menus on top of Pokélib, no raylib, one folder per topic:
  app/         the game: modes, reload
  core/        commands and settings
  map/         the world map and the Fly destinations
  menu/        the pause menu
  world/       walking, doors, what the map shows
  battle/      battle menus and view (the battle itself is Pokélib's)
  quests/      the quest journal
  debug/       the F1 editor
engine/      raylib only: window, input, models, scenes, HUD
data/        a full copy of the Pokélib data, loaded as an override
assets/      models, textures, audio, fonts and the JSON that binds them to Pokélib ids
tools/       compress_models.py, which shrinks Pokemon models
```

The engine reads the plain view structs (`logic/*/…View.hpp`); the logic never includes raylib. The battle loop, the walking rules, the quests and the new game all live in Pokélib (`battleSessions()`, `exploration()`, `quests().advance()`, `newGame()`); `logic/` only turns their results into views, texts and menus.

## Customizing

### Game data

`data/` is a copy of the Pokélib data and overrides it file by file, so **when the library data changes, this copy does not follow**: bring the new files over. It holds species, moves, items, trainers, maps, rules and every text (the interface texts are under `ui` in `data/locales/`). `data/config/client.json` holds the settings of this game only: language, message and walking speed, cameras and the player name. The new game (position, money, team, bag) is `data/config/newgame.json`, and wild group sizes are `encounterGroups` in `data/config/world.json`.

Trainers fight two against two when their file has `"activePerSide": 2`.

### Events and quests

A new event is a class implementing `IGameEvent`, added with `events().add()` and placed in a map under `events` and given a text under `event.<id>` in the locales. The standard ones (`heal_party`, `new_game`, `defeat`, `victory`, `hall_of_fame`) are in Pokélib and you override them with `events().replace()`. A new quest is a file in `data/quests/` plus its texts.

### Models

The overworld is 3D seen from a fixed camera: people, grass, cacti and buildings are all geometry. The 3D world has a thin black outline drawn where the depth jumps (`engine/Canvas.cpp`), buildings draw their own lines around doors and windows and get a thinner depth outline (they write zero alpha to the canvas), people also have their own, and the title screen shows the logo in `assets/title_logo.png`, with `ui.title` written below it, and the silhouette of `assets/models/pikachu.glb` when you provide one. Everything is cel-shaded with two flat tones; the painted patches and strokes on sand and meadow come from the same shader. Grass sways, and water is cel-shaded: a rolling swell, drifting foam curls and a foam edge along the shores, all computed by the shader in `engine/Assets.cpp`. People are assembled from the parts in `assets/models/characters/`, and their arms and legs swing when they walk. `assets/bindings/characters.json` gives each id its hair style (`short`, `long`, `bun`, `bald`, or `cap` for the hair worn under a cap) and its colors:

```json
"youngster_joey": { "hair": "cap", "skin": "#ffcc99", "hairColor": "#6c4428", "shirt": "#f0c93a",
                    "sleeves": "#f0c93a", "pants": "#3b5a8a", "shoes": "#3f7fd0", "cap": "#3f7fd0" }
```

The optional colors `cap`, `capFront`, `emblem`, `vest`, `coat`, `collar` and `bag` add that piece.

A battle is fought where it started: outdoors on the map around the player, with the obstacles cleared from the middle; indoors in a room furnished like the building; gyms have a battle hall in the colour of their type and the league uses the arena.

Each file in `assets/bindings/` maps a Pokélib id to what is drawn: `species`, `characters`, `facades` (wall and roof color and texture, emblem and size of each building, by building id or kind; the images are in `assets/facades/`), `tiles`, `types` (colors) and `props`. Every file except `types.json` needs a `default` entry, used for ids without their own.

An entry either names a shared template and gives its colors:

```json
"pikachu": { "template": "quadruped", "scale": 0.7,
             "colors": { "primary": "#f4cf3e", "secondary": "#f3e3bd", "accent": "#3a3442" } }
```

or names a `.glb` model, its height in map tiles and an optional color:

```json
"pikachu": { "model": "models/pokemon/pikachu.glb", "height": 0.9, "color": "#f4cf3e" }
```

The bundled Pokemon models are static. In a model with animations, clips are picked by name (`Idle`, `Walk`, `Attack`, `HitReact`, `Death` and common variants). Or an entry lists static parts:

```json
"pikachu": { "scale": 1.0, "parts": [ { "model": "models/my_pikachu.obj", "color": "#ffffff" } ] }
```

Model paths are relative to `assets/`. A color of `#ffffff` keeps the model's own colors.

### Your own sprites and models

Put your files in `assets/` as listed below. They replace the bundled art with no JSON to edit; anything you leave out keeps the bundled one. You are responsible for having the right to use what you put there.

| File | Replaces |
|---|---|
| `assets/models/pokemon/<species>.glb` | the 3D model of that species in battle |
| `assets/pokemon/<species>/front.png` | the opponent's creature, drawn flat, when you give no model |
| `assets/pokemon/<species>/back.png` | your creature, drawn flat, when you give no model |

`<species>` is the Pokélib id (the file names in `data/species/`, such as `bulbasaur`). To change the look of the people, edit `assets/bindings/characters.json`.

In the creature PNG files, if the top left pixel is opaque its color is treated as transparent. The drawn size follows the pixel height, so keep one pixel scale across files.

Models can be `.glb`, `.gltf`, `.iqm`, `.m3d` or `.obj`, with their textures. They should stand upright (Y up) and face +Z. They are resized to the height of the species in `assets/bindings/species.json`. Animations are used when the clips have the names listed under Models; a model without them is animated by the game: it breathes and sways, flying species hover and beat their wings, and it lunges, recoils and falls over in battle.

Sprites are read at startup and each model the first time it appears on screen: restart the game after changing them.

### New places

A place is a map in `data/maps/` joined to the others by `exits` (one on each side), plus its name under
`map.name` in the locales. Buildings go in `data/buildings/`, and wild Pokemon are listed in each species file under
`encounters`, with the map and the tile kind (`grass`, `water`, `cave`). The tiles and their symbols are in
`data/config/world.json`.

How a place looks is set in `assets/themes.json`, by map id:

```json
"coral_isle": {
  "tree": "palm",
  "surround": "sea",
  "base": "seabed",
  "backdrop": "",
  "snow": false,
  "tiles": {
    "ground": "meadow",
    "water": "sea"
  }
}
```

| Field | Meaning |
|---|---|
| `tree` | the prop drawn on tree tiles (`cactus`, `palm`, `pine`, `oak`, `snowpine`, `crystal`) |
| `surround` | what is beyond the edge of the map: `desert`, `sea`, `forest`, `mountain` or `cave` |
| `base` | the tile under everything, also outside the map (use a flat one) |
| `backdrop` | `mesa` draws the mesas on the horizon |
| `tiles` | swaps a tile for another binding of `assets/bindings/tiles.json` |
| `dark` | no sky or weather, only a light around the player |
| `fringe` | the tile whose colour spreads into the neighbouring places (default `ground`) |
| `snow` | `false` turns snow into rain |
| `frozen` | `true` keeps the ground under snow and turns rain into snow |

## Rooms and gym leaders

Pokémon Centers, Marts and gyms have their own furnished interiors (`engine/RoomDecor.cpp`). What blocks the way is still the `rows` of the map (`data/maps/*_inside.json`), so keep them aligned with the furniture.

Gym leaders do not stop you on sight: face them and press Enter to challenge them. Other trainers still spot you.

## Day, night and weather

Outdoors the light follows the clock of the computer: dawn, day, sunset and night, with lamps at the doors after dark.
The sky follows too, also in battle: stars and moon on clear nights, grey with bad weather. At night the windows of the
houses light up, and indoors the rooms are dim, with warm lamps and dark windows. The weather (clear, cloudy, rain, snow in December to February, fog) is picked from the date and changes every three hours. Rain and snow fall on the ground and on the roofs, and while it snows the ground is covered. It is only visual: it does not change the battle rules.

`assets/bindings/sky.json` can force both, also from the debug panel: `hour` from `0` to `24` (`-1` follows the clock; both are on the **Quick** page) and `weather` as `clear`, `cloudy`, `rain`, `snow`, `fog` or `auto`.

## Debug mode

`F1` opens the debug panel over the running game and works with the mouse.

- **Left:** the categories. **Quick** holds time of day, weather, language, walking and message speed, starting money
  and a new game button. The others cover every JSON file in `data/` and `assets/bindings/`.
- **Middle:** the entries of the category, by name, with a search box, **Duplicate** and **Delete** (click twice).
- **Right:** the whole entry as one form. `-` and `+` change numbers, switches flip, references (species, moves,
  items, types, maps...) are picked from a searchable list, `X` removes a list element and **+ Add** adds one.

Type to search, scroll with the wheel. Enter confirms what you are typing, Esc cancels it, `F1` or **Close** leaves.

Each change is **written to the file** and applied at once: the game reloads its data and keeps your position, team and bag. A change that makes the data invalid is undone and the reason is shown. During a battle, data changes apply when it ends. The starting team, bag and position live in `data/config/newgame.json` and apply on `F5`.

A file saved by the panel is reformatted with two-space indentation.

## Music

`assets/bindings/music.json` sets the volume and the file of each track: `title`, `town`, `indoor`, `battle` and
`encounter`. The bundled tracks are CC0 lo-fi music (authors and links in [`assets/CREDITS.md`](assets/CREDITS.md));
replace the files or point the bindings at your own.

## Pause menu and saving

`Esc` opens the menu: party (pick two members to swap them), bag (use an item on a party member),
Pokedex, trainer card, save and options (music and sound levels). Saves go to
`$XDG_DATA_HOME/pokemon-demo` (`~/.local/share/pokemon-demo`), and the title screen then offers to continue.

## Sound effects

`assets/bindings/sounds.json` maps each effect to a file. The bundled effects were synthesized for this project and play several voices at once.
Cries are generated at run time from the species id, so they are original and not the ones of the games;
put `assets/cries/<species>.ogg` (or `.wav`, `.mp3`) to use your own.

**Keeping assets small:** sound effects are MP3 and music is OGG. After adding or replacing Pokemon models, run
`python3 tools/compress_models.py` (needs `ffmpeg`): it removes the data the game does not read, shrinks textures to
256 pixels and simplifies meshes, keeping the difference below a pixel at the size a Pokemon has on screen. It rewrites
the files in place, so keep your originals.

The sources and licences of models, music, fonts and logo are in [`assets/CREDITS.md`](assets/CREDITS.md).

## Battle intro

A battle opens with flashes and bars over the map, then reveals the arena with a banner while `encounter` plays
once (`once` in `music.json`). Each Pokemon then appears with its own send-out message: trainers' Pokemon and yours burst out of a thrown Poke Ball (`drawBall` and `drawBurst` in `engine/Effects.cpp`), also when switching, while wild ones come forward from the back of the arena. The ball plays `ball_open` when it bursts, followed by the cry. `kIntroSeconds` in `logic/battle/BattleView.hpp` sets its length.

## Interface

Cards are white with a dark outline (`card` and `panel` in `engine/Hud.cpp`). In battle your Pokemon also show an
experience bar, which fills (with the `exp` and `levelup` effects) when the next turn starts or when the battle ends.

## Pokedex

The Pokedex screen is drawn by `Hud::pokedex` with the species data (height, weight, catch rate, gender,
abilities, egg groups). The description is read from the locale key
`species_description.<species id>`, and shows `...` while a species has none.
