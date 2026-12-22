# Python

[Italiano](../../../it/porting/python/01-python.md) · [English](../../../en/porting/python/01-python.md) · [Index](../../00-index.md)

`porting/Python/` encapsule **toute l'API publique** de Pokélib (`include/pokelib/`) avec pybind11, si bien qu'un jeu peut s'écrire en Python au-dessus des mêmes règles, des mêmes données et des mêmes fichiers de sauvegarde que le C++. Tout ce que le guide dit de la bibliothèque vaut aussi en Python : ce chapitre explique seulement comment changent les noms et ce qui est différent.

| Page | Ce qu'elle contient |
|---|---|
| **Python** (cette page) | build, premier programme, règles sur les noms, propriété des objets, threads, erreurs, types |
| [Guide et référence Python](00-index.md) | tout le guide et la référence du C++ réécrits pour Python : mêmes chapitres, mêmes explications, code Python |
| [API : services](03-python-api-services.md) | chaque service et chaque membre, généré à partir du paquet |
| [API : modèles](04-python-api-model.md) | `Pokemon`, `Player`, `Bag`, `GameState`, la vue du combat et les types valeur |
| [API : données, valeurs et enums](05-python-api-data.md) | espèces, capacités, objets, cartes, configuration, résultats, enums, fonctions |
| [Exemples et tests](06-python-examples.md) | les scripts de `porting/Python/examples/` et comment on teste le paquet |

## Build

Il faut ce qu'il faut à la bibliothèque (GCC, CMake, Conan 2, Ninja) plus un Python avec les header de développement : un Python de `uv`, ou celui du système avec son paquet `-devel`. Testé avec Python 3.13 sur Linux.

```bash
cd porting/Python
uv venv -p 3.13 .venv
conan install . -s build_type=Release -s compiler.cppstd=23 --build=missing
cmake --preset conan-release -DPython_EXECUTABLE=$PWD/.venv/bin/python
cmake --build --preset conan-release
ctest --test-dir build/Release --output-on-failure
```

Le paquet est créé dans `build/Release/python/pokelib`. Ajoute son dossier parent à `PYTHONPATH` :

```bash
export PYTHONPATH=$PWD/build/Release/python
.venv/bin/python examples/battle_engine_example.py
```

Le dossier du paquet contient `_native.*.so` (les bindings), `__init__.py` (les classes à étendre), `_native.pyi` et `py.typed` (les types, vois [Types](#types-et-autocomplétion)).

## Un petit programme

```python
import pokelib


class FirstMove(pokelib.BattleController):
    def choose_action(self, battle):
        return pokelib.BattleAction.fight(0)

    def choose_switch(self, battle):
        return battle.first_able_index(0)


class Printer(pokelib.BattleObserver):
    def __init__(self, text):
        self.text = text

    def on_event(self, event):
        print(pokelib.describe_battle_event(event, self.text))


game = pokelib.create_game_context()
state = game.new_game("player", "Red")
state.player.receive_pokemon(game.pokemon_factory.create("charmander", 8))

wild = game.pokemon_factory.create("pidgey", 5)
setup = pokelib.BattleSetup.against_wild(state.player, wild)
game.battle_engine.run(setup, FirstMove(), Printer(game.localization))

game.save_service.save(state, "save.json")
```

`create_game_context()` n'accepte que des arguments nommés : `data_override_directory` (tes contenus, vois le [chapitre 9](../../guide/09-your-content.md)), `language` et `random_seed`.

## Règles sur les noms

La correspondance est mécanique, donc tu peux lire un chapitre C++ et écrire la ligne Python sans consulter de tableau.

| C++ | Python |
|---|---|
| `createGameContext(options)` | `create_game_context(data_override_directory=..., language=..., random_seed=...)` |
| `game->pokemonFactory()` | `game.pokemon_factory` : chaque service est une propriété en lecture seule |
| `takeDamage`, `maxHp()`, `isFainted()` | `take_damage`, `max_hp`, `is_fainted` : les méthodes sont en `snake_case`, les getters sans arguments sont des **propriétés** |
| `setNickname(nom)` | `set_nickname(nom)` ; sur certains objets aussi une propriété modifiable (`player.location = location`) |
| `Status::BadPoison`, `Direction::Up` | `Status.BAD_POISON`, `Direction.UP` : les membres des enums sont en `MAJUSCULES_AVEC_TIRETS_BAS` |
| `OptionalRef<const T>`, `std::optional<T>` | la valeur ou `None` |
| `std::vector<T>`, `std::map<K, V>` | `list`, `dict` (copies) |
| `std::filesystem::path` | `str` ou `pathlib.Path` |
| `raise(player, level)` (`raise` est un mot réservé de Python) | `raise_level(player, level)` |
| `TimePeriod::from`, `to` (`from` est un mot réservé) | `start_hour`, `end_hour` |
| `IBattleController`, `IBattleObserver`, `IBattleAI` | étends `BattleController`, `BattleObserver`, `BattleAI` |
| `IGameEvent`, `IDescriptiveEvent`, `IStatusEffect` | étends `GameEvent`, `DescriptiveEvent`, `StatusEffect` |
| `createAiController(game->battleAis().create(id))` | `game.battle_ais.create_controller(id)` |
| `BattleSetup::againstWild(p, w).withWeather(id)` | `BattleSetup.against_wild(p, w, weather=id)` |
| `EventPayload{subject, index, amount}` | arguments `subject=`, `index=`, `amount=` de `events.run` ; `index` est `None` s'il manque |
| `DataError`, `SaveError`, `WorldError` | exceptions aux mêmes noms, toutes dérivées de `RuntimeError` |
| `std::out_of_range`, `std::invalid_argument` | `IndexError`, `ValueError` |

Chaque service a sa section dans les chapitres de l'API, avec ses membres et le nom de la méthode C++ que chacun encapsule, si bien qu'on peut chercher dans la [référence](../../reference/00-index.md).

## Ce qui est exposé

Tous les services d'`IGameContext` : `data`, `localization`, `random`, `pokemon_factory`, `item_service`, `trainer_factory`, `battle_ais`, `battle_engine`, `battle_sessions`, `time_of_day`, `clock`, `defeat`, `pokemon_trade`, `breeding`, `evolutions`, `gifts`, `friendship`, `pokedex`, `obedience`, `status_effects`, `world`, `encounters`, `story`, `events`, `descriptive_events`, `interactions`, `exploration`, `quests`, `shops`, `center`, `trainer_encounters`, `save_service`, plus `new_game` et `save_slots`.

Tu peux **remplacer ou ajouter** du comportement depuis Python partout où le C++ le permet : événements de jeu (`events.add`, `events.replace`), événements descriptifs, controllers et observateurs de combat, IA adverses (`battle_ais.add`) et comportement des statuts (`status_effects.add`, `status_effects.replace`). Les observateurs d'événements fonctionnent aussi (`events.add_observer`). Vois le [chapitre Combats en Python](guide/06-battles.md).

Non exposés : `core/`, la base privée de la bibliothèque, et les classes d'implémentation C++ (`src/`). Les services ne peuvent pas être remplacés entièrement par un objet Python ; remplace les événements et les statuts qui les utilisent.

## Ce qui change par rapport au C++

- **Copies.** Donner un Pokémon à une équipe, au PC ou à la pension en conserve une *copie*. Changer ensuite ta variable ne change pas celle qui est conservée.
- **Les emplacements de l'équipe sont des vues vivantes.** `player.party[i]` est une vue de l'**emplacement** `i` : elle modifie l'équipe et, après un échange ou un retrait, montre ce qu'il y a dans cet emplacement (`IndexError` s'il est vide). Utilise `.copy()` pour garder un Pokémon.
- **Les Pokémon qui sortent d'un service sont des copies** : ceux du combat, du PC, de la pension, `encounters.roll`, `exploration.step`. Lis-les ; n'attends pas que les modifications restent. Pour en garder un, donne-le au joueur.
- **La vue `battle` expire.** Le `battle` passé à un controller ou à une IA n'est valide que pendant cet appel. L'utiliser après lève `RuntimeError`.
- **Listes et structures sont des copies.** Ce que renvoie une propriété (`player.badges`, `map.trainers`, `player.location`) est une copie : change le joueur avec ses méthodes ou assigne la propriété (`player.location = location`).
- **Les durées de vie sont gérées pour toi.** Chaque objet maintient en vie le contexte dont il vient, donc `species = create_game_context().data.species("pikachu")` est sûr.
- **Surcharges.** Là où le C++ a une surcharge plus courte, Python a un argument optionnel : `onInteract(player)` et `onInteract(player, direction)` deviennent `on_interact(player, direction=None)`. Là où les deux surcharges prennent des choses différentes, elles restent toutes les deux : `encounters.on_step(player, hour)` et `encounters.on_step(state)`.

## Erreurs

Les exceptions C++ deviennent des exceptions Python de même nom : `pokelib.DataError`, `pokelib.SaveError`, `pokelib.WorldError`, toutes dérivées de `RuntimeError`. `std::out_of_range` est `IndexError`, `std::invalid_argument` est `ValueError`.

Une exception levée **dans un de tes callbacks** (un controller, une IA, un événement, un observateur, un statut) traverse le code C++ et arrive à la ligne qui a lancé le travail : `game.battle_engine.run(...)` lève ton `KeyError`. Une session de combat, elle, la rapporte dans `BattleFinished.error`, parce qu'elle tourne sur son propre thread.

## Threads

`game.battle_sessions` fait tourner chaque combat sur un **thread en arrière-plan** (comme en C++). Le paquet Python relâche le GIL pendant que le moteur travaille et le reprend chaque fois qu'il appelle ton code, donc :

- tes callbacks (événements, IA, observateurs) peuvent tourner sur ce thread : n'y touche pas à un autre état Python sans précaution ;
- ne lis ni ne modifie le `Player` qui est dans une session tant qu'elle n'est pas finie : le combat le possède ;
- laisser tomber l'objet session arrête le combat sans attendre une décision.

`battle_engine.run` et `trainer_encounters.challenge` tournent de façon synchrone sur ton thread. Tout le reste de la bibliothèque est mono-thread : appelle-le depuis un thread à la fois.

## Types et autocomplétion

Le paquet inclut `_native.pyi` et un marqueur `py.typed`, si bien qu'éditeurs et `mypy` connaissent chaque classe, propriété et signature. Le stub se génère à partir du module compilé :

```bash
python3 scripts/build_python_stubs.py
```

Le même stub alimente les pages API de cette documentation (`python3 scripts/build_python_api.py`). Lance-les tous les deux après avoir changé les bindings, puis reconstruis le HTML avec `python3 scripts/build_docs.py`.

Le stub est généré avec `pybind11-stubgen`, à installer une fois dans l'environnement du paquet :

```bash
uv pip install --python porting/Python/.venv/bin/python pybind11-stubgen
```

Sous Windows, l'interpréteur est `porting\Python\.venv\Scripts\python.exe` : passe-le à `uv pip install --python` et à la variable `PYTHON`, et utilise `py` à la place de `python3`.

## Limites

- Le paquet Python a besoin que les données se chargent : sans `data_override_directory` tu as les données de base de la bibliothèque (règles, Pokémon, capacités) et aucune carte ni dresseur. Les exemples utilisent `tests/data`, le monde d'essai le plus riche.
- Les services ne sont pas remplaçables en entier, seulement les événements, les statuts, les IA et les controllers listés ci-dessus.
- L'objet `Battle` est un instantané en lecture seule ; seul le moteur modifie un combat.
