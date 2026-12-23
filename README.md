<p align="center">
  <img alt="AI-Generated" src="https://img.shields.io/badge/AI-Generated-red?logo=github">
</p>

<p align="center">
  <img src="assets/logo.png" alt="Pokélib logo" width="600">
</p>

<h1 align="center">Pokélib</h1>

<p align="center">
  <b>The engine-agnostic core for building your own Pokémon-style game.</b><br>
  Creatures, moves, items, battles, maps, quests and saves, already working.<br>
  You make it look, sound and feel like your game.
</p>

<p align="center">
  <img alt="C++23" src="https://img.shields.io/badge/C%2B%2B-23-blue">
  <img alt="CMake 3.25+" src="https://img.shields.io/badge/CMake-3.25%2B-064F8C">
  <img alt="Conan 2" src="https://img.shields.io/badge/Conan-2-6699CB">
  <img alt="Version" src="https://img.shields.io/badge/version-0.1.0-green">
</p>

<p align="center">
  <a href="#quick-start">Quick start</a> · <a href="#tools">Tools</a> · <a href="#template">Template</a> · <a href="#documentation-generator">HTML docs</a> · <a href="#documentation">Documentation</a> · <a href="docs/md/it/00-index.md">Italiano</a> · <a href="docs/md/fr/00-index.md">Français</a> · <a href="docs/md/es/00-index.md">Español</a> · <a href="docs/md/pt/00-index.md">Português</a> · <a href="docs/md/de/00-index.md">Deutsch</a> · <a href="docs/md/ja/00-index.md">日本語</a> · <a href="docs/md/zh/00-index.md">简体中文</a>
</p>

---

## What is Pokélib?

A C++23 library that contains the **rules** of a Pokémon-style game: creatures, battles, maps, shops, quests and saves. It has no window, no renderer and no engine dependency.

**Pokélib decides, you ask and you draw.** Your game sends what the player chose and gets back data and events, which you show with raylib, SDL, Unreal, a terminal or anything else.

| Area | What already works |
|---|---|
| **Pokémon** | stats, natures, abilities, held items, experience, moves, evolution, shiny, eggs, trading |
| **Battles** | the whole turn loop: types, status, weather, switching, items, catching, double battles, opponent AI |
| **World** | tile maps, interiors, day and night, wild encounters, fishing, repels, Fly |
| **Story** | shops, Pokémon Centers, PC, trainers, NPCs, quests, flags, scripted scenes |
| **Saving** | save slots, defeat and return rules |

Species, moves, items, maps, trainers and every line of text are **JSON files**: a new game is mostly a new `data/` folder.

## Quick start

### Requirements

A C++23 compiler, CMake 3.25+, Ninja and Conan 2. Install them once: every section below builds on these.

Everything here is tested on Linux (Fedora, GCC 15). **The macOS and Windows steps have not been tested yet.**

<details>
<summary><b>Linux</b></summary>

```bash
# Fedora
sudo dnf install gcc-c++ cmake ninja-build pipx python3

# Debian, Ubuntu
sudo apt install g++ cmake ninja-build pipx python3 python3-venv

pipx install conan
conan profile detect
```

</details>

<details>
<summary><b>macOS</b></summary>

Install [Homebrew](https://brew.sh), then:

```bash
xcode-select --install
brew install cmake ninja conan llvm python
conan profile detect
```

The compiler of Homebrew LLVM is used because the one of Apple may not have `std::jthread`, which the library needs.

</details>

<details>
<summary><b>Windows</b></summary>

Install [Visual Studio 2022](https://visualstudio.microsoft.com/) with the **Desktop development with C++** workload, then:

```bat
winget install Kitware.CMake Ninja-build.Ninja Python.Python.3.13
py -m pip install conan
```

Run every Windows command of this page in the **x64 Native Tools Command Prompt for VS 2022**. The first time:

```bat
conan profile detect
```

</details>

### Build and run an example

From the root of the repository:

<details>
<summary><b>Linux</b></summary>

```bash
conan install . -s build_type=Debug -s compiler.cppstd=23 --build=missing
cmake --preset debug
cmake --build --preset debug
ctest --preset debug
./build/Debug/examples/battle_engine_example
```

</details>

<details>
<summary><b>macOS</b></summary>

```bash
conan install . -s build_type=Debug -s compiler.cppstd=23 --build=missing
cmake --preset debug -DCMAKE_CXX_COMPILER="$(brew --prefix llvm)/bin/clang++"
cmake --build --preset debug
ctest --preset debug
./build/Debug/examples/battle_engine_example
```

</details>

<details>
<summary><b>Windows</b></summary>

```bat
conan install . -s build_type=Debug -s compiler.cppstd=23 --build=missing -c tools.cmake.cmaketoolchain:generator=Ninja
cmake --preset debug
cmake --build --preset debug
ctest --preset debug
build\Debug\examples\battle_engine_example.exe
```

</details>

### Your first program

A new game, a starter, a wild battle and a save:

```cpp
#include <iostream>
#include "pokelib/Services.hpp"
using namespace pokelib;

struct FirstMove : IBattleController {   // decisions

    BattleAction chooseAction(const Battle& b) override {
        const auto& moves = b.active(0).moves();
        for (std::size_t i = 0; i < moves.size(); ++i)
            if (moves[i].pp > 0)
                return BattleAction::fight(i);
        return BattleAction::fight(0);
    }

    std::size_t chooseSwitch(const Battle& b) override {
        return *b.trainer(0).firstAbleIndex();
    }
};

struct Printer : IBattleObserver {   // presentation
    const ILocalizationService& text;

    explicit Printer(const ILocalizationService& t) : text(t) {}

    void onEvent(const BattleEvent& e) override {
        std::cout << describeBattleEvent(e, text) << '\n';
    }
};

int main() {
    auto game = createGameContext();   // wires every service
    GameState state = game->newGame("player", "Red");
    state.player().receivePokemon(game->pokemonFactory().create("charmander", 8));

    Pokemon wild = game->pokemonFactory().create("pidgey", 5);
    FirstMove controller;
    Printer printer(game->localization());
    game->battleEngine().run(BattleSetup::againstWild(state.player(), std::move(wild)),
                             controller, printer);   // the whole fight loop
    game->saveService().save(state, "save.json");
}
```

### Use it in your game

**1. Link the library** (`game_template/CMakeLists.txt` is a working example):

```cmake
set(POKELIB_BUILD_TESTS OFF)
set(POKELIB_BUILD_EXAMPLES OFF)
set(POKELIB_BUILD_TOOLS OFF)
add_subdirectory(pokelib)
target_link_libraries(my_game PRIVATE pokelib::pokelib)
```

You can also use `cmake --install` and `find_package(pokelib 0.1 REQUIRED)`; `nlohmann_json` is needed too. `pokelib/Services.hpp` is the only header you include to start.

**2. Add your content.** Copy `data/` to your project and point the library at it. Files override the built-in ones one by one, and mistakes are reported at startup with file and field.

```cpp
GameOptions options;
options.dataOverrideDirectory = "my_game/data";
auto game = createGameContext(options);
```

`data/` holds the base data only (151 species, 293 moves, items, types, rules, EN and IT texts): maps, trainers, quests and shops are yours to create. Edit the JSON by hand or with the editor:

```bash
./build/Debug/tools/editor/pokelib_editor my_game/data
```

On Windows the program is `build\Debug\tools\editor\pokelib_editor.exe` (see [Data editor](#data-editor)).

**3. Write the loop and the frontend.** Read input, call `exploration()`, draw what it returns. `game_template/logic/` and `game_template/engine/` show how to keep rules and drawing apart.

## Tools

Each one needs the [requirements](#requirements) plus what is listed here.

### Data editor

`pokelib_editor` is a Qt desktop tool to create and change the game data without writing JSON by hand: Pokémon, moves, items, trainers, quests, shops, maps and texts. It needs Qt 6 (or Qt 5) Widgets. Everything it can do is in [The data editor](docs/md/en/guide/13-data-editor.md).

<details>
<summary><b>Linux</b></summary>

```bash
sudo dnf install qt6-qtbase-devel      # Fedora
sudo apt install qt6-base-dev          # Debian, Ubuntu

conan install . -s build_type=Debug -s compiler.cppstd=23 --build=missing
cmake --preset debug
cmake --build --preset debug --target pokelib_editor
./build/Debug/tools/editor/pokelib_editor game_template/data
```

</details>

<details>
<summary><b>macOS</b></summary>

```bash
brew install qt

conan install . -s build_type=Debug -s compiler.cppstd=23 --build=missing
cmake --preset debug -DCMAKE_CXX_COMPILER="$(brew --prefix llvm)/bin/clang++" -DCMAKE_PREFIX_PATH="$(brew --prefix qt)"
cmake --build --preset debug --target pokelib_editor
./build/Debug/tools/editor/pokelib_editor game_template/data
```

</details>

<details>
<summary><b>Windows</b></summary>

Install Qt with the [Qt online installer](https://www.qt.io/download-qt-installer-oss) (component **MSVC 2022 64-bit**) and use the version you installed:

```bat
set QT_DIR=C:\Qt\6.8.0\msvc2022_64
set PATH=%QT_DIR%\bin;%PATH%

conan install . -s build_type=Debug -s compiler.cppstd=23 --build=missing -c tools.cmake.cmaketoolchain:generator=Ninja
cmake --preset debug -DCMAKE_PREFIX_PATH="%QT_DIR%"
cmake --build --preset debug --target pokelib_editor
build\Debug\tools\editor\pokelib_editor.exe game_template\data
```

</details>

The last argument is the data folder to edit. If CMake prints `Qt Widgets not found`, pass the folder of Qt with `-DCMAKE_PREFIX_PATH` and configure again.

### Python package

The public API is also available in Python, including your own events, controllers and AIs:

```python
import pokelib

game = pokelib.create_game_context()
player = game.trainer_factory.create_player("player", "Red")
player.receive_pokemon(game.pokemon_factory.create("charmander", 8))
```

It needs [uv](https://docs.astral.sh/uv/) and the Python development headers. More in [Python setup](docs/md/en/porting/python/01-python.md).

<details>
<summary><b>Linux</b></summary>

```bash
cd porting/Python
uv venv -p 3.13 .venv
conan install . -s build_type=Release -s compiler.cppstd=23 --build=missing
cmake --preset conan-release -DPython_EXECUTABLE="$PWD/.venv/bin/python"
cmake --build --preset conan-release

export PYTHONPATH="$PWD/build/Release/python"
.venv/bin/python examples/battle_engine_example.py
```

</details>

<details>
<summary><b>macOS</b></summary>

```bash
brew install uv

cd porting/Python
uv venv -p 3.13 .venv
conan install . -s build_type=Release -s compiler.cppstd=23 --build=missing
cmake --preset conan-release -DCMAKE_CXX_COMPILER="$(brew --prefix llvm)/bin/clang++" -DPython_EXECUTABLE="$PWD/.venv/bin/python"
cmake --build --preset conan-release

export PYTHONPATH="$PWD/build/Release/python"
.venv/bin/python examples/battle_engine_example.py
```

</details>

<details>
<summary><b>Windows</b></summary>

```bat
winget install astral-sh.uv

cd porting\Python
uv venv -p 3.13 .venv
conan install . -s build_type=Release -s compiler.cppstd=23 --build=missing -c tools.cmake.cmaketoolchain:generator=Ninja
cmake --preset conan-release -DPython_EXECUTABLE="%CD%/.venv/Scripts/python.exe"
cmake --build --preset conan-release

set PYTHONPATH=%CD%\build\Release\python
.venv\Scripts\python.exe examples\battle_engine_example.py
```

</details>

### Documentation generator

Compiles the Markdown of `docs/md/` (one folder per language) into a static HTML site in `docs/html/`. It only needs Python. Run it again after changing a page; do not edit `docs/html/` by hand. The same site is published on [GitHub Pages](https://dukesaturn.github.io/Pokelib/) at every push to `main` that changes the documentation.

<details>
<summary><b>Linux</b></summary>

```bash
python3 -m venv .venv
.venv/bin/pip install markdown pygments
.venv/bin/python scripts/build_docs.py
xdg-open docs/html/index.html
```

</details>

<details>
<summary><b>macOS</b></summary>

```bash
python3 -m venv .venv
.venv/bin/pip install markdown pygments
.venv/bin/python scripts/build_docs.py
open docs/html/index.html
```

</details>

<details>
<summary><b>Windows</b></summary>

```bat
py -m venv .venv
.venv\Scripts\pip install markdown pygments
.venv\Scripts\python scripts\build_docs.py
start docs\html\index.html
```

</details>

## Template

`game_template/` is **Pokemon Demo**, a 3D game built on Pokélib with raylib. Its [README](game_template/README.md) covers controls, the world and how to customize it. Play it to see the library at work, then copy it as the starting point of your own game: `game_template/logic/` holds the rules and menus, `game_template/engine/` the drawing, `game_template/data/` the content. CMake downloads raylib 6.0 if your system does not have it. The authors of models and music are listed in [`game_template/assets/CREDITS.md`](game_template/assets/CREDITS.md).

<details>
<summary><b>Linux</b></summary>

```bash
# Fedora
sudo dnf install mesa-libGL-devel libX11-devel libXrandr-devel libXinerama-devel libXcursor-devel libXi-devel

# Debian, Ubuntu
sudo apt install libgl1-mesa-dev libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev

cd game_template
conan install . -s build_type=Release -s compiler.cppstd=23 --build=missing
cmake --preset conan-release
cmake --build --preset conan-release
./build/Release/pokemon_demo
```

</details>

<details>
<summary><b>macOS</b></summary>

```bash
cd game_template
conan install . -s build_type=Release -s compiler.cppstd=23 --build=missing
cmake --preset conan-release -DCMAKE_CXX_COMPILER="$(brew --prefix llvm)/bin/clang++"
cmake --build --preset conan-release
./build/Release/pokemon_demo
```

</details>

<details>
<summary><b>Windows</b></summary>

```bat
cd game_template
conan install . -s build_type=Release -s compiler.cppstd=23 --build=missing -c tools.cmake.cmaketoolchain:generator=Ninja
cmake --preset conan-release
cmake --build --preset conan-release
build\Release\pokemon_demo.exe
```

</details>

## Documentation

| I want to... | Read |
|---|---|
| understand how the library thinks | [Concepts](docs/md/en/guide/00-concepts.md) |
| build a game, step by step | [Guide](docs/md/en/00-index.md) |
| look up a class, method or event | [Reference](docs/md/en/reference/00-index.md) |
| use it from Python | [Guide and reference](docs/md/en/porting/python/00-index.md), API: [services](docs/md/en/porting/python/03-python-api-services.md), [models](docs/md/en/porting/python/04-python-api-model.md), [data](docs/md/en/porting/python/05-python-api-data.md) |
| change the library itself | [Architecture](docs/md/en/01-architecture.md) |

The same pages exist in [Italian](docs/md/it/00-index.md), [French](docs/md/fr/00-index.md), [Spanish](docs/md/es/00-index.md), [Portuguese](docs/md/pt/00-index.md), [German](docs/md/de/00-index.md), [Japanese](docs/md/ja/00-index.md) and [Simplified Chinese](docs/md/zh/00-index.md). The HTML version is built by the [documentation generator](#documentation-generator).

## Repository layout

| Path | Content |
|---|---|
| `include/`, `src/` | the library |
| `core/` | private foundation (JSON, resources); games never use it |
| `data/` | the base data every game starts from |
| `examples/` | one small program per feature |
| `game_template/` | Pokemon Demo, the [template](#template) |
| `tools/editor/` | Qt editor for data and maps |
| `porting/Python/` | Python bindings |
| `tests/` | Catch2 tests (register new files in `tests/CMakeLists.txt`) |
| `docs/` | Markdown sources (`md/`) and generated HTML (`html/`) |

CMake options, all `ON` by default: `POKELIB_BUILD_TESTS`, `POKELIB_BUILD_EXAMPLES`, `POKELIB_BUILD_TOOLS`, `POKELIB_INSTALL`.

## License

Pokélib is released under the [MIT License](LICENSE).

The license does not cover third-party material: Pokémon names, characters, models and logo belong to their owners, and the assets of the template keep their own terms, listed in [`game_template/assets/CREDITS.md`](game_template/assets/CREDITS.md).
