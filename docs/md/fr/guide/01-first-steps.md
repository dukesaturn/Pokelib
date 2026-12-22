# 1. Premiers pas

[Italiano](../../it/guide/01-first-steps.md) · [English](../../en/guide/01-first-steps.md) · [Index](../00-index.md)

## Ce que fait la bibliothèque et ce que tu fais

| Pokélib s'en charge | Tu t'en charges |
|---|---|
| statistiques, expérience, évolutions | graphismes, animations, sons |
| tout le combat, tour par tour | les menus où le joueur choisit |
| collisions, portes, rencontres sauvages | la caméra et les commandes |
| boutiques, quêtes, sauvegardes | quand et comment tout montrer |

Tu n'as pas à écrire de règles ni la boucle des combats. Tu fournis deux choses : les **décisions** du joueur et la **présentation** de ce qui se passe.

## L'idée en une minute

**Pokélib décide, tu demandes et tu dessines.** Tout ton code tient en quatre endroits :

| Tu écris | Ça sert à | Obligatoire ? |
|---|---|---|
| la boucle de jeu | lire les touches, appeler un service, dessiner | oui ([12](12-game-loop.md)) |
| `IBattleController` et `IBattleObserver`, ou une session | choisir les capacités et montrer le combat | oui ([6](06-battles.md)) |
| tes données JSON | cartes, villes, boutiques, dresseurs, quêtes, starters, textes | oui pour le monde : `data/` a les 151 espèces, les capacités et les règles, mais aucun contenu de jeu ([9](09-your-content.md)) |
| tes événements | changer ce qui se passe à un moment du jeu | non ([2](02-events.md)) |

Chaque action suit le même chemin :

```cpp
if (game->center().canHeal(player))
    game->center().heal(player);
```

Tu **demandes** si c'est possible, tu **fais**, et la bibliothèque exécute l'[événement](02-events.md) qui contient la règle.

## Ce qu'il faut

Un compilateur C++23 (testé avec GCC 15, pour l'instant seulement Linux), CMake 3.25+, Conan 2 (apporte `nlohmann_json`) et Ninja.

```bash
conan install . -s build_type=Debug -s compiler.cppstd=23 --build=missing
cmake --preset debug
cmake --build --preset debug
```

## La brancher à ton jeu

```cmake
set(POKELIB_BUILD_TESTS OFF)
set(POKELIB_BUILD_EXAMPLES OFF)
set(POKELIB_BUILD_TOOLS OFF)
add_subdirectory(pokelib)

add_executable(mon_jeu main.cpp)
target_link_libraries(mon_jeu PRIVATE pokelib::pokelib)
```

Sinon, `cmake --install` puis `find_package(pokelib 0.1 REQUIRED)`.

## Le contexte de jeu

Tout part d'un seul objet :

```cpp
pokelib::GameOptions options;
options.language = "fr";   // si tu ne l'écris pas, c'est "en"
options.randomSeed = 42;   // retire-le pour avoir des parties toujours différentes
auto game = pokelib::createGameContext(options);
```

`game` est ton point d'accès à tout : tu lui demandes un **service** et tu l'utilises. Au démarrage il charge et contrôle les données ; si un fichier est faux, il lève `pokelib::DataError` en te disant quel fichier et quel champ.

> **Règle à retenir :** garde `game` en vie tant que tu utilises quelque chose qui en est sorti (Pokémon, joueurs, combats).

## Le premier programme

Un joueur, un starter et son nom à l'écran :

```cpp
#include <iostream>
#include "pokelib/Services.hpp"

int main() {
    auto game = pokelib::createGameContext();
    pokelib::GameState state = game->newGame("player", "Rouge");

    state.player().receivePokemon(game->pokemonFactory().create("charmander", 5));

    const pokelib::Pokemon& starter = state.player().party()[0];
    std::cout << game->localization().text("species." + starter.species().id) << " Niv. "
              << starter.level() << "  PV " << starter.hp() << "/" << starter.maxHp() << '\n';
}
```

Il y a déjà ici les trois gestes que tu répéteras toujours : **demande un service**, **appelle-le**, **traduis le résultat** avant de l'afficher.

`state` est ta partie : dedans il y a le joueur, le temps de jeu, l'horloge du monde et les réglages. C'est ce que tu sauvegarderas.

## Les services

| Service | À quoi il sert | Chap. |
|---|---|---|
| `pokemonFactory()` | créer des Pokémon | [3](03-pokemon.md) |
| `trainerFactory()` | créer joueur et dresseurs | [4](04-trainers.md) |
| `breeding()`, `pokemonTrade()` | pension, œufs, échanges | [4](04-trainers.md) |
| `evolutions()`, `friendship()`, `gifts()` | évolutions, amitié, Pokémon offerts | [3](03-pokemon.md), [4](04-trainers.md) |
| `events()` | [changer les règles du jeu](02-events.md) | [2](02-events.md) |
| `itemService()` | utiliser des objets | [5](05-items.md) |
| `battleEngine()`, `battleSessions()`, `battleAis()` | combats et IA | [6](06-battles.md) |
| `localization()`, `random()` | texte et nombres aléatoires | [7](07-text-and-random.md) |
| `saveService()`, `saveSlots(dossier)` | sauvegardes | [8](08-saving.md) |
| `data()` | lire espèces, capacités, objets... | [9](09-your-content.md) |
| `world()`, `encounters()` | cartes et Pokémon sauvages | [10](10-world.md) |
| `timeOfDay()`, `clock()`, `defeat()` | moment de la journée, horloge, défaite | [10](10-world.md) |
| `shops()`, `center()` | boutiques, soins, PC | [11](11-places-and-people.md) |
| `trainerEncounters()`, `interactions()` | dresseurs, personnages, objets par terre | [11](11-places-and-people.md) |
| `story()`, `quests()`, `events()`, `descriptiveEvents()` | l'histoire | [11](11-places-and-people.md) |
| `exploration()` | « j'ai appuyé sur haut » : il fait tout | [12](12-game-loop.md) |

## Erreurs

| Exception | Quand |
|---|---|
| `DataError` | données manquantes ou fausses, id inconnu |
| `SaveError` | sauvegarde illisible ou non inscriptible |
| `WorldError` | tu as demandé une chose impossible (soigner hors d'un Centre) |

Presque chaque action qui peut échouer a une question à poser avant (`canEnter`, `canUse`, `canBuy`...) : utilise-la pour activer et désactiver les entrées des menus.

## Si tu te perds

Dans `examples/` il y a un petit programme exécutable pour chaque fonction, et dans `game_template/` un jeu complet à copier.

Suite : [2. Événements](02-events.md)
