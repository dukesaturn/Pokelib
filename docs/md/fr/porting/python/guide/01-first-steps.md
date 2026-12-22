# 1. Premiers pas

[Italiano](../../../../it/porting/python/guide/01-first-steps.md) · [English](../../../../en/porting/python/guide/01-first-steps.md) · [Index](../00-index.md)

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
| `BattleController` et `BattleObserver`, ou une session | choisir les capacités et montrer le combat | oui ([6](06-battles.md)) |
| tes données JSON | cartes, villes, boutiques, dresseurs, quêtes, starters, textes | oui pour le monde : `data/` a les 151 espèces, les capacités et les règles, mais aucun contenu de jeu ([9](09-your-content.md)) |
| tes événements | changer ce qui se passe à un moment du jeu | non ([2](02-events.md)) |

Chaque action suit le même chemin :

```python
if game.center.can_heal(player):
    game.center.heal(player)
```

Tu **demandes** si c'est possible, tu **fais**, et la bibliothèque exécute l'[événement](02-events.md) qui contient la règle.

## Ce qu'il faut

Un compilateur C++23 (testé avec GCC 15, pour l'instant seulement Linux), CMake 3.25+, Conan 2, Ninja et Python 3.10 ou plus récent avec les header de développement. Le C++ se compile une fois ; ensuite tu n'écris que du Python.

```bash
cd porting/Python
uv venv -p 3.13 .venv
conan install . -s build_type=Release -s compiler.cppstd=23 --build=missing
cmake --preset conan-release -DPython_EXECUTABLE=$PWD/.venv/bin/python
cmake --build --preset conan-release
```

## L'utiliser dans ton jeu

Le paquet est créé dans `porting/Python/build/Release/python/pokelib`. Mets le dossier qui le contient dans le chemin de recherche et importe-le :

```bash
export PYTHONPATH=$PWD/build/Release/python
python mon_jeu.py
```

Le paquet inclut aussi `_native.pyi` et `py.typed` : les éditeurs complètent les noms et contrôlent les types. Comment les noms C++ deviennent des noms Python : [Python](../01-python.md).

## Le contexte de jeu

Tout part d'un seul objet :

```python
game = pokelib.create_game_context(language="fr", random_seed=42)
```

`game` est ton point d'accès à tout : tu lui demandes un **service** et tu l'utilises. Au démarrage il charge et contrôle les données ; si un fichier est faux, il lève `pokelib.DataError` en te disant quel fichier et quel champ.

> **Règle à retenir :** garde `game` en vie tant que tu utilises quelque chose qui en est sorti (Pokémon, joueurs, combats).

## Le premier programme

Un joueur, un starter et son nom à l'écran :

```python
import pokelib

game = pokelib.create_game_context()
state = game.new_game("player", "Rouge")

state.player.receive_pokemon(game.pokemon_factory.create("charmander", 5))

starter = state.player.party[0]
name = game.localization.text("species." + starter.species.id)

print(f"{name} Niv. {starter.level}  PV {starter.hp}/{starter.max_hp}")
```

Il y a déjà ici les trois gestes que tu répéteras toujours : **demande un service**, **appelle-le**, **traduis le résultat** avant de l'afficher.

`state` est ta partie : dedans il y a le joueur, le temps de jeu, l'horloge du monde et les réglages. C'est ce que tu sauvegarderas.

## Les services

| Service | À quoi il sert | Chap. |
|---|---|---|
| `pokemon_factory` | créer des Pokémon | [3](03-pokemon.md) |
| `trainer_factory` | créer joueur et dresseurs | [4](04-trainers.md) |
| `breeding`, `pokemon_trade` | pension, œufs, échanges | [4](04-trainers.md) |
| `evolutions`, `friendship`, `gifts` | évolutions, amitié, Pokémon offerts | [3](03-pokemon.md), [4](04-trainers.md) |
| `events` | [changer les règles du jeu](02-events.md) | [2](02-events.md) |
| `item_service` | utiliser des objets | [5](05-items.md) |
| `battle_engine`, `battle_sessions`, `battle_ais` | combats et IA | [6](06-battles.md) |
| `localization`, `random` | texte et nombres aléatoires | [7](07-text-and-random.md) |
| `save_service`, `save_slots(dossier)` | sauvegardes | [8](08-saving.md) |
| `data` | lire espèces, capacités, objets... | [9](09-your-content.md) |
| `world`, `encounters` | cartes et Pokémon sauvages | [10](10-world.md) |
| `time_of_day`, `clock`, `defeat` | moment de la journée, horloge, défaite | [10](10-world.md) |
| `shops`, `center` | boutiques, soins, PC | [11](11-places-and-people.md) |
| `trainer_encounters`, `interactions` | dresseurs, personnages, objets par terre | [11](11-places-and-people.md) |
| `story`, `quests`, `events`, `descriptive_events` | l'histoire | [11](11-places-and-people.md) |
| `exploration` | « j'ai appuyé sur haut » : il fait tout | [12](12-game-loop.md) |

## Erreurs

| Exception | Quand |
|---|---|
| `DataError` | données manquantes ou fausses, id inconnu |
| `SaveError` | sauvegarde illisible ou non inscriptible |
| `WorldError` | tu as demandé une chose impossible (soigner hors d'un Centre) |

Presque chaque action qui peut échouer a une question à poser avant (`can_enter`, `can_use`, `can_buy`...) : utilise-la pour activer et désactiver les entrées des menus.

## Si tu te perds

Dans `examples/` il y a un petit programme exécutable pour chaque fonction, et dans `game_template/` un jeu complet à copier.

Suite : [2. Événements](02-events.md)
