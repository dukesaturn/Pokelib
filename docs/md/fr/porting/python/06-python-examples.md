# Python : exemples et tests

[Italiano](../../../it/porting/python/06-python-examples.md) · [English](../../../en/porting/python/06-python-examples.md) · [Python](01-python.md) · [Index](../../00-index.md)

## Exemples

`porting/Python/examples/` a **un script par service**, en parallèle avec `examples/` de la bibliothèque C++. Chacun tourne seul et affiche ce qu'il fait :

```bash
export PYTHONPATH=$PWD/porting/Python/build/Release/python
porting/Python/.venv/bin/python porting/Python/examples/exploration_example.py
```

Ils chargent tous le monde d'exemple (`tests/data` : cartes, dresseurs, une boutique, une ligue) avec `example_world.create_game()`, donc la sortie est la même à chaque exécution : les seeds sont fixes.

| Script | Service | Ce qu'il montre |
|---|---|---|
| `data_repository_example.py` | `data` | types, natures, courbes de croissance, espèces et capacités ; données non valides (passe un dossier en argument) |
| `random_example.py` | `random` | générateurs avec seed et séquences reproductibles |
| `localization_example.py` | `localization` | langues, textes avec paramètres fictifs |
| `pokemon_factory_example.py` | `pokemon_factory` | espèce et niveau, `PokemonSpec`, restauration d'un état sauvegardé |
| `item_service_example.py` | `item_service`, `Bag` | potion, antidote, une pierre d'évolution et un super bonbon utilisés depuis le sac |
| `trainer_factory_example.py` | `trainer_factory` | le joueur et un PNJ depuis les données |
| `battle_engine_example.py` | `battle_engine` | un combat entier avec un controller et un observateur |
| `battle_mechanics_example.py` | `battle_engine` | Morphing et historique du combat lu par le controller |
| `battle_session_example.py` | `battle_sessions` | interroger un combat image par image |
| `status_effects_example.py` | `status_effects`, `events` | remplacer le comportement de la brûlure ; un observateur d'événements |
| `save_service_example.py` | `save_service` | sauvegarder et charger un joueur, le résumé d'une sauvegarde, un fichier corrompu |
| `save_slots_example.py` | `save_slots` | slots nommés, liste, suppression |
| `world_service_example.py` | `world` | marcher, bâtiments, capacités de terrain, vol |
| `time_of_day_example.py` | `time_of_day` | les plages de la journée |
| `clock_example.py` | `clock` | faire avancer l'horloge de jeu |
| `encounter_service_example.py` | `encounters` | tables de rencontres et tirages |
| `encounter_modifiers_example.py` | `encounters` | rencontres par pas, avec et sans repousse ; pêche |
| `shop_service_example.py` | `shops` | acheter, vendre et les résultats d'erreur |
| `center_service_example.py` | `center` | soins et PC |
| `story_service_example.py` | `story` | drapeaux et conditions |
| `quest_example.py` | `quests` | démarrer, faire avancer et terminer les missions |
| `interaction_example.py` | `interactions` | parler et ramasser des objets |
| `trainer_encounter_example.py` | `trainer_encounters` | être repéré et défier un dresseur |
| `event_service_example.py` | `events` | ajouter et remplacer des événements, les lancer |
| `descriptive_event_example.py` | `descriptive_events` | une scène qui en enchaîne une autre |
| `defeat_example.py` | `defeat` | ce qui se passe quand le joueur perd |
| `game_state_example.py` | `GameState` | temps de jeu, réglages, horloge de jeu et un état sauvegardé |
| `trade_example.py` | `pokemon_trade` | un échange avec évolution, et évolutions par amitié |
| `breeding_example.py` | `breeding` | la pension, les œufs, l'éclosion |
| `collection_example.py` | `Bag`, `item_service` | objets par statistiques et PP, capacités répétables, un Pokémon chromatique |
| `exploration_example.py` | `exploration` | les appels de la boucle de jeu : step, view, confirm |
| `standard_rules_example.py` | `events`, `evolutions`, `obedience`, `center`, `pokedex` | remplacer les événements standard et les observer |

`console.py` contient les controllers et l'observateur que les exemples de combat partagent ; `example_world.py` est l'aide qui pointe le contexte vers `tests/data`.

## Tests

```bash
ctest --test-dir porting/Python/build/Release --output-on-failure
```

lance `python -m unittest discover` sur `porting/Python/tests/` :

| Fichier | Ce qu'il vérifie |
|---|---|
| `test_bindings.py` | chaque exemple tourne, durée de vie des objets, vues de l'équipe, vues de combat expirées, callbacks qui lèvent des exceptions, une IA Python, formes de combat, état de transformation |
| `test_flow.py` | `Status` comme valeur, un `StatusEffect` personnalisé, contenu des événements et observateurs, exploration, sessions de combat (avec les combats intégrés, avec un combat Python, un combat qui échoue, une session abandonnée), cadeaux, évolutions, amitié, Pokédex, obéissance, PC, missions, boutiques, sauvegardes, configuration |
| `test_docs.py` | chaque bloc de code du [guide et de la référence Python](00-index.md) est du Python valide, en anglais, en italien et en français |

Quand tu ajoutes un binding, ajoute l'exemple (un nouveau service en a toujours un), un test et la ligne dans les pages API (lance `python3 scripts/build_python_stubs.py`, puis `python3 scripts/build_python_api.py`).
