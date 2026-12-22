# 1. Contexte, données, textes et sauvegardes

[← Référence](00-index.md)

**Dans cette page**

| Entrée | À quoi elle sert |
|---|---|
| [GameContext](#gamecontext) | La porte d'entrée vers tous les services |
| [DataRepository : `data`](#datarepository--data) | Lit ce qui est dans les JSON |
| [LocalizationService : `localization`](#localizationservice--localization) | Textes traduits et langues |
| [Random : `random`](#random--random) | Les nombres aléatoires de la partie |
| [SaveService : `save_service`](#saveservice--save_service) | Sauvegarde et recharge la partie |
| [SaveSlotService : `save_slots(dossier)`](#saveslotservice--save_slotsdossier) | Plusieurs sauvegardes dans un dossier |

## GameContext

C'est la porte d'entrée. Tu le crées avec `create_game_context()` et tu lui demandes les services. Il doit vivre plus longtemps que tout ce que tu as obtenu de lui.

### Méthodes

| Méthode | Renvoie |
|---|---|
| `new_game(id, nom)` | un nouveau `GameState`, après l'événement `new_game` |
| `save_slots(dossier)` | un nouveau `SaveSlotService`, à toi |
| tous les autres | une référence au service |

### Remplacer

Non. L'interface est publique, mais la bibliothèque utilise toujours son contexte.

## DataRepository : `data`

Lit tout ce qui est dans les JSON.

### Méthodes

| Contenu | Liste | Cherche (peut ne pas trouver) | Prends (erreur s'il manque) |
|---|---|---|---|
| natures | `natures()` | `find_nature` | `nature` |
| courbes de croissance | `growth_rates()` | `find_growth_rate` | `growth_rate` |
| capacités | `all_moves` | `find_move` | `move` |
| talents | `all_abilities()` | `find_ability` | `ability` |
| objets | `all_items()` | `find_item` | `item` |
| espèces | `all_species()` | `find_species`, `find_species_by_dex` | `species` |
| dresseurs | `all_trainers()` | `find_trainer` | `trainer` |
| bâtiments | `all_buildings()` | `find_building` | `building` |
| cartes | `all_maps()` | `find_map` | `map` |
| quêtes | `all_quests()` | `find_quest` | `quest` |
| boutiques | `all_shops()` | `find_shop` | `shop` |

Il y a ensuite `types`, `new_game_config()`, `world_config()`, `game_config()`, `battle_config()` et `is_known_flag(flag)`.

### Exemple

```python
for species in game.data.all_species():
    print(f"{species.dex_number} {species.id}")

chart = game.data.types
multiplier = chart.effectiveness("water", "fire")

move = game.data.find_move("tackle")
if move:
    print(move.power)
```

### Ce que tu peux en faire

- Un Pokédex complet avec statistiques et capacités.
- Un écran qui explique un objet ou une capacité.
- Savoir dans quelles cartes vit une espèce, depuis `species.encounters`.
- Un tableau des types.

### Remplacer

Non. Tu changes les données avec `data_override_directory`. Les formats sont dans le chapitre [Tes contenus](../guide/09-your-content.md). Un JSON faux lève `DataError` au démarrage.

### Utilisé par la bibliothèque dans

Presque tous les services.

## LocalizationService : `localization`

### Méthodes

| Méthode | Fait |
|---|---|
| `text(clé, paramètres)` | le texte traduit, avec les `{nom}` remplacés |
| `has(clé)` | dit si la clé existe |
| `language()`, `default_language` | langue actuelle et de secours |
| `languages()`, `language_name(id)` | pour le menu des langues |
| `set_language(id)` | change de langue à la volée |

Si une clé manque dans la langue actuelle, il utilise l'anglais. Si elle manque aussi là, il renvoie la clé elle-même.

### Exemple

```python
for id in game.localization.languages():
    print(game.localization.language_name(id))

game.localization.set_language("fr")
name = game.localization.text("species.pikachu")
```

### Ce que tu peux en faire

Menu des langues, textes à toi dans le même fichier que ceux de la bibliothèque, noms d'espèces et de capacités.

### Remplacer

Non à l'intérieur de la bibliothèque. Tu changes les textes dans `locales/`, même seulement certains, ou tu ajoutes une langue. `describe_battle_event` accepte cependant n'importe quel `LocalizationService` : là tu peux passer le tien.

### Utilisé par la bibliothèque dans

`item_service` (messages), `battle_sessions` (phrases et menus).

## Random : `random`

### Méthodes

| Méthode | Fait |
|---|---|
| `next_int(min, max)` | un entier, bornes comprises |
| `chance(pourcentage)` | vrai avec cette probabilité |
| `next_double()` | entre 0 et 1 |

### Exemple

```python
if game.random.chance(10):
    "Événement rare !\n"
```

### Ce que tu peux en faire

Des événements aléatoires à toi qui respectent le seed de la partie.

### Remplacer

Non. Tu peux fixer `random_seed` pour avoir des parties reproductibles, utile dans les tests.

### Utilisé par la bibliothèque dans

Fabrique de Pokémon, moteur de combat, IA, rencontres, pension, exploration.

## SaveService : `save_service`

### Méthodes

| Méthode | Fait | Exécute l'événement |
|---|---|---|
| `save(state, file)` | écrit la partie | non |
| `save_game(state, file)` | comme ci-dessus | `game_saved` |
| `load_state(file)` | relit la partie | `game_loaded` |
| `serialize`, `deserialize_state` | la même chose sur une chaîne | `game_loaded` en lecture |
| `describe(file)` | un résumé `SaveSummary` sans charger | non |
| `save(player, file)`, `load`, `serialize(player)`, `deserialize` | seulement le joueur, sans horloge ni réglages | non |

Les erreurs sont `SaveError`.

### Exemple

```python
game.save_service.save_game(state, "save.json")
loaded = game.save_service.load_state("save.json")

text = game.save_service.serialize(state)
summary = game.save_service.describe("save.json")
print(f"{summary.player_name} {summary.badges}")
```

### Ce que tu peux en faire

Sauvegarde automatique, sauvegarde dans le cloud (avec la chaîne), aperçu dans le menu principal.

### Remplacer

Le format non. Pour écrire ailleurs (cloud, base de données, chiffrement) utilise `serialize` et `deserialize_state` et gère toi-même le transport. Pour des données à toi, utilise `state.set_setting`.

### Utilisé par la bibliothèque dans

`save_slots()`.

## SaveSlotService : `save_slots(dossier)`

### Méthodes

| Méthode | Fait |
|---|---|
| `list()` | les slots, du plus récent, même ceux abîmés (`valid == false`) |
| `save(slot, state)`, `load(slot)` | écrit et lit |
| `exists(slot)`, `remove(slot)`, `path(slot)`, `directory` | gestion |

Le nom d'un slot a 32 caractères au maximum : lettres, chiffres, `_` et `-`. Le `save` des slots n'exécute **pas** `game_saved`. `load` exécute `game_loaded`.

### Exemple

```python
slots = game.save_slots("saves")
slots.save("slot-1", state)

for info in slots.list():
    print(info.slot, "" if info.valid else " (abîmé)")
```

### Remplacer

Oui, facilement : c'est un objet à toi, tu peux écrire une autre implémentation de `SaveSlotService` au-dessus de `serialize`.
