# core

[Italiano](../../it/core/00-index.md) · [English](../../en/core/00-index.md) · [Index](../00-index.md)

`core` est la fondation de bas niveau sous Pokélib : cible `pokelib_core`, namespace `pokelib::core`, header dans `core/include/pokelib/core/`. Il ne sait rien des Pokémon et ne dépend jamais de `pokelib`.

**Un jeu ne l'utilise pas.** Les header de `core` ne sont pas dans le chemin d'include d'un jeu et aucun header public de Pokélib ne les nomme. Si tu penses avoir besoin de quelque chose de `core` dans le code du jeu, il manque à Pokélib une fonction de niveau applicatif : ajoute-la à `pokelib`. Cette section s'adresse à qui travaille sur la bibliothèque elle-même.

| Partie | Ce qu'elle fait | Page |
|---|---|---|
| `IJsonService`, `IJsonNode`, `JsonValue` | lit du JSON dans un arbre typé, écrit du JSON à partir d'un arbre de valeurs ; cache `nlohmann_json` | [JSON](01-json.md) |
| `IResourceProvider` | lit les fichiers de données par chemin relatif depuis la mémoire, le disque ou des couches | [Resource provider](03-resources.md) |
| `Registry`, `TurnOrder`, `applyBounded` | briques génériques header-only utilisées par le moteur de combat | [Primitives](02-primitives.md) |

## Règles

- Tout se crée avec les fonctions de fabrique de `pokelib/core/CoreServices.hpp`.
- Le seul endroit qui inclut `nlohmann/json.hpp` est `core/src/NlohmannJsonService.cpp`.
- Les données incorporées (`data/**/*.json`) deviennent des octets au moment du build avec `cmake/embed_data.cmake` et sont compilées dans `pokelib_core`.
- Chaque partie a un test dans `tests/core/` et un example dans `examples/core/`.
- Pour chaque nouvelle classe, décide si elle est `core` (technique, sans connaissance du jeu) ou applicative (concept de jeu). Dans le doute, elle appartient au niveau applicatif.

Vois l'[architecture](../01-architecture.md) pour savoir comment `pokelib` utilise `core`.
