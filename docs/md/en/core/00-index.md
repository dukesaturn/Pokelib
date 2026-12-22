# core

[Italiano](../../it/core/00-index.md) · [Index](../00-index.md)

`core` is the low-level foundation under Pokélib: target `pokelib_core`, namespace `pokelib::core`, headers in `core/include/pokelib/core/`. It knows nothing about Pokémon and never depends on `pokelib`.

**A game does not use it.** The `core` headers are not on a game's include path and no public Pokélib header names them. If you think you need something from `core` in your game code, Pokélib is missing an application-level function: add it to `pokelib`. This section is for people working on the library itself.

| Part | What it does | Page |
|---|---|---|
| `IJsonService`, `IJsonNode`, `JsonValue` | reads JSON into a typed tree, writes JSON from a tree of values; hides `nlohmann_json` | [JSON](01-json.md) |
| `IResourceProvider` | reads data files by relative path from memory, disk or layers | [Resource provider](03-resources.md) |
| `Registry`, `TurnOrder`, `applyBounded` | generic header-only building blocks used by the battle engine | [Primitives](02-primitives.md) |

## Rules

- Everything is created with the factory functions in `pokelib/core/CoreServices.hpp`.
- The only place that includes `nlohmann/json.hpp` is `core/src/NlohmannJsonService.cpp`.
- Embedded data (`data/**/*.json`) becomes bytes at build time with `cmake/embed_data.cmake` and is compiled into `pokelib_core`.
- Every part has a test in `tests/core/` and an example in `examples/core/`.
- For every new class, decide whether it is `core` (technical, with no knowledge of the game) or application-level (a game concept). When in doubt, it belongs to the application level.

See the [architecture](../01-architecture.md) for how `pokelib` uses `core`.
