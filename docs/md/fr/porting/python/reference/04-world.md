# 4. Monde

[← Référence](00-index.md)

Chapitres du guide : [Le monde](../guide/10-world.md), [La boucle de jeu](../guide/12-game-loop.md).

**Dans cette page**

| Entrée | À quoi elle sert |
|---|---|
| [ExplorationService : `exploration`](#explorationservice--exploration) | Une touche appuyée, un appel |
| [WorldService : `world`](#worldservice--world) | Position, cases, bâtiments et Vol |
| [EncounterService : `encounters`](#encounterservice--encounters) | Pokémon sauvages, pêche et repousses |
| [InteractionService : `interactions`](#interactionservice--interactions) | Parler et ramasser |
| [ClockService : `clock`](#clockservice--clock) | L'heure de jeu |
| [TimeOfDayService : `time_of_day`](#timeofdayservice--time_of_day) | Les plages horaires |

## ExplorationService : `exploration`

C'est le service de haut niveau : une touche appuyée, un appel.

### Méthodes

| Méthode | Fait |
|---|---|
| `step(state, direction)` | portes, déplacement, événements, dresseurs, rencontres |
| `confirm(state)` | la touche action : portes, dialogues, objets, événements |
| `view(player)` | une `WorldView` à dessiner |
| `fly_to(player, carte)` | Vol, avec ses événements |
| `wild_battle(player, sauvages)` | le `BattleSetup` prêt |
| `finish_wild(player, issue, ennemis)` | exécute `wild_victory`, `caught` ou `fled` |

### Exemple

```python
result = game.exploration.step(state, pokelib.Direction.UP)
if result.outcome == pokelib.StepOutcome.NEEDS_MOVE:
    print(f"Il faut {result.required_move}")
if result.wild_encounter:
    session = game.battle_sessions.wild(player, result.wild)
if result.trainer_id:
    session = game.battle_sessions.trainer(player, result.trainer_id)
view = game.exploration.view(player)
```

### Ce que tu peux en faire

Toute la boucle d'une aventure, en 2D ou 3D.

### Remplacer

Si l'ordre des règles ne te convient pas, écris ta propre boucle en utilisant `world`, `events`, `trainer_encounters` et `encounters`. Sache qu'ainsi `map_enter`, `talk`, `step_taken` et similaires ne partent pas tout seuls : tu les exécutes toi-même avec `events.run`.

### Utilisé par la bibliothèque dans

Aucun. Une enveloppe suffit.

## WorldService : `world`

C'est le bas niveau : position et cases, sans événements.

### Méthodes

| Méthode | Fait |
|---|---|
| `current_map`, `current_building`, `tile_at` | où tu es |
| `check(player, direction)` | ce qui se passerait |
| `move(player, direction)` | se déplace |
| `can_destroy`, `destroy` | Coupe, Éclate-Roc |
| `fly_destinations`, `can_fly`, `fly_to` | Vol |
| `can_enter`, `enter`, `can_leave`, `leave` | bâtiments |
| `mark_visited(player, carte)` | marque la carte visitée (utile au Vol) : c'est l'événement `map_enter` qui le fait |
| `turn(player, direction)` | tourne le joueur : le font `building_enter`, `building_exit` et `fly_to` |
| `location_exists(player)`, `move_to_start(player)` | la carte sauvegardée existe-t-elle encore ? et remets-le au début : les utilise `game_loaded` |

`MoveCheck` dit `Moved`, `Warped`, `Blocked` ou `NeedsMove`. Pendant une scène tout est bloqué.

### Exemple

```python
if game.world.can_destroy(player):
    game.world.destroy(player)
if game.world.check(player, pokelib.Direction.LEFT).allowed:
    game.world.move(player, pokelib.Direction.LEFT)
```

### Ce que tu peux en faire

Mini-carte, trajets automatiques, curseur qui montre où l'on peut aller.

### Remplacer

Non. Cases, cartes et points de Vol sont dans les JSON.

### Utilisé par la bibliothèque dans

Événements, interactions, exploration, rencontres, boutiques, Centre, dresseurs.

## EncounterService : `encounters`

### Méthodes

| Méthode | Fait |
|---|---|
| `table(carte, type, heure)` | qui on peut rencontrer, avec des poids |
| `roll(carte, type, heure)` | en tire un |
| `on_step(state)` | le tirage à chaque pas : case, talent, repousse |
| `can_fish`, `fish` | pêche |
| `use_repel(player, objet)` | repousse |

### Exemple

```python
for entry in game.encounters.table("route_1", "grass", 12):
    print(f"{entry.species_id} {entry.weight}")
if game.encounters.can_fish(player, "old_rod"):
    hooked = game.encounters.fish(state, "old_rod")
```

### Ce que tu peux en faire

Page habitat du Pokédex, herbe qui bruisse, rencontres forcées.

### Remplacer

Non. Qui apparaît et où se décide dans `encounters` dans les JSON des espèces. La probabilité dans les cases de `config/world.json`.

### Utilisé par la bibliothèque dans

Exploration.

## InteractionService : `interactions`

`interact(player, direction)` regarde la case devant : parle, ramasse ou trouve un événement. Il pose les drapeaux et, pour un objet au sol, fait partir l'événement `item_found`, qui le met dans le sac ou, s'il est plein, dans le PC (`pokelib.InteractionKind.PICKUP_TO_PC`). S'il ne rentre nulle part (`PickupBagFull`), il reste sur la carte. Il renvoie l'id de l'événement mais **ne l'exécute pas** : c'est `exploration.confirm` qui le fait.

### Exemple

```python
found = game.interactions.interact(player)
if found.kind == pokelib.InteractionKind.TALK:
    print(game.localization.text(found.text_key))
```

### Remplacer

Non. Personnages et objets sont dans les JSON des cartes.

### Utilisé par la bibliothèque dans

Exploration.

## ClockService : `clock`

### Méthodes

| Méthode | Fait |
|---|---|
| `day`, `hour`, `minute`, `period` | lisent l'heure de jeu |
| `advance(state, secondesReelles)` | fait passer le temps, compte le temps de jeu |
| `skip_minutes(state, minutes)` | saute en avant |
| `set_time(state, heure, minute)` | règle l'heure |

Exécute `time_of_day_changed`. L'horloge n'avance que si tu l'appelles.

### Exemple

```python
game.clock.advance(state, 1)
game.clock.set_time(state, 22)
print(game.clock.period(state).id)
```

### Ce que tu peux en faire

Lumière du jour, dormir, événements nocturnes.

### Remplacer

Vitesse et heure initiale dans `config/world.json`. Tu peux utiliser l'heure de l'ordinateur en appelant `set_time`.

### Utilisé par la bibliothèque dans

Rencontres, exploration.

## TimeOfDayService : `time_of_day`

`periods`, `period_at(heure)`, `matches(idPeriodes, heure)`.

### Exemple

```python
now = game.time_of_day.period_at(21)
print(now.id)
```

### Remplacer

Les plages sont dans `config/world.json`.

### Utilisé par la bibliothèque dans

Horloge, rencontres.
