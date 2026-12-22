# core

[Italiano](../../it/core/00-index.md) · [English](../../en/core/00-index.md) · [Français](../../fr/core/00-index.md) · [Índice](../00-index.md)

`core` es el cimiento de bajo nivel bajo Pokélib: target `pokelib_core`, namespace `pokelib::core`, headers en `core/include/pokelib/core/`. No sabe nada de los Pokémon y nunca depende de `pokelib`.

**Un juego no lo usa.** Los headers de `core` no están en el include path de un juego y ningún header público de Pokélib los nombra. Si crees que necesitas algo de `core` en el código del juego, a Pokélib le falta una función de nivel de aplicación: añádela a `pokelib`. Esta sección es para quien trabaja en la propia biblioteca.

| Parte | Qué hace | Página |
|---|---|---|
| `IJsonService`, `IJsonNode`, `JsonValue` | lee JSON en un árbol tipado, escribe JSON a partir de un árbol de valores; oculta `nlohmann_json` | [JSON](01-json.md) |
| `IResourceProvider` | lee los archivos de datos por ruta relativa desde memoria, disco o capas | [Resource provider](03-resources.md) |
| `Registry`, `TurnOrder`, `applyBounded` | bloques genéricos header-only usados por el motor de combate | [Primitivas](02-primitives.md) |

## Reglas

- Todo se crea con las funciones de fábrica de `pokelib/core/CoreServices.hpp`.
- El único lugar que incluye `nlohmann/json.hpp` es `core/src/NlohmannJsonService.cpp`.
- Los datos incrustados (`data/**/*.json`) se convierten en bytes en tiempo de build con `cmake/embed_data.cmake` y se compilan en `pokelib_core`.
- Cada parte tiene un test en `tests/core/` y un example en `examples/core/`.
- Para cada clase nueva decide si es `core` (técnica, sin conocimiento del juego) o de aplicación (concepto de juego). En caso de duda pertenece al nivel de aplicación.

Mira la [arquitectura](../01-architecture.md) para ver cómo `pokelib` usa `core`.
