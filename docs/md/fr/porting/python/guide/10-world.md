# 10. Le monde

[Italiano](../../../../it/porting/python/guide/10-world.md) · [English](../../../../en/porting/python/guide/10-world.md) · [Index](../00-index.md)

Une carte est une **grille** : chaque case est un pas. Le joueur est sur une case, regarde dans une direction (`Up`, `Down`, `Left`, `Right`) et avance d'un. La bibliothèque décide de ce qui est possible ; toi, tu dessines.

`x` croît vers la droite, `y` vers le bas, à partir de `(0, 0)` en haut à gauche.

## En bref

| Je veux... | J'utilise |
|---|---|
| un pas complet | `exploration.step(state, pokelib.Direction.UP)` |
| seulement déplacer | `world.move(player, pokelib.Direction.UP)` |
| une rencontre | `encounters.on_step(state)` |
| pêcher | `encounters.fish(state, "old_rod")` |
| faire passer le temps | `clock.advance(state, 1)` |
| après une défaite | `defeat.resolve(player, issue)` |

- **Événements qui partent :** `step_taken`, `map_enter`, `map_exit`, `building_enter`, `building_exit`, `fly_to`, `time_of_day_changed`, `defeat`
- **Tu peux changer :** cartes et tuiles dans les données ; ce qui se passe à chaque pas avec les [événements](02-events.md)
- **Tous les détails :** [monde](../reference/04-world.md)

## Marcher

```python
world = game.world
step = world.move(player, pokelib.Direction.RIGHT)

if step.outcome == pokelib.MoveOutcome.MOVED:
    ...    # un pas en avant
elif step.outcome == pokelib.MoveOutcome.WARPED:
    ...    # sortie : tu es maintenant dans une autre carte
elif step.outcome == pokelib.MoveOutcome.BLOCKED:
    ...    # mur : bruit de choc
elif step.outcome == pokelib.MoveOutcome.NEEDS_MOVE:
    ...    # pas.requiredMove, par exemple "surf"
```

Le joueur se tourne même si le pas est bloqué. `check` répond sans bouger.

> Si tu veux que portes, sauvages, événements et dresseurs se déclenchent tout seuls, utilise [`exploration.step`](12-game-loop.md).

## Dessiner la carte

```python
carte = game.world.current_map(player)

for y in range(carte.height):
    for x in range(carte.width):
        # tile.id choisit le graphisme
        tile = game.world.tile_at(player, pokelib.Position(x=x, y=y))
```

`tile_at` tient déjà compte des buissons que le joueur a coupés.

## Les tuiles

Les types de tuile sont dans `config/world.json` ; ajoutes-en autant que tu veux.

```json
{ "id": "ground", "symbol": ".", "kind": "walkable" },
{
  "id": "grass",
  "symbol": ",",
  "kind": "walkable",
  "encounter": "grass",
  "encounterChance": 15
},
{
  "id": "water",
  "symbol": "~",
  "kind": "water",
  "requiresMove": "surf"
},
{
  "id": "bush",
  "symbol": "b",
  "kind": "breakable",
  "breakWith": "cut",
  "becomes": "ground"
}
```

| `kind` | Comportement |
|---|---|
| `walkable` | tu y marches |
| `blocked` | tu ne passes pas |
| `water` | tu passes si un Pokémon en forme connaît la capacité requise |
| `air` | comme ci-dessus, pour les gouffres |
| `breakable` | bloque tant que tu ne le détruis pas |

```python
if game.world.can_destroy(player):
    game.world.destroy(player)  # la tuile devant
```

La modification vaut pour cette partie et est sauvegardée.

## Écrire une carte

```json
{
  "id": "dawnbrook",
  "nameKey": "map.name.dawnbrook",
  "width": 6,
  "height": 3,
  "rows": ["TTTTTT", "T..,,.", "TTTTTT"],
  "buildings": [
    { "building": "professor_lab", "x": 1, "y": 0 }
  ],
  "exits": [
    {
      "x": 5,
      "y": 1,
      "toMap": "route_1",
      "toX": 1,
      "toY": 8
    }
  ]
}
```

Chaque caractère de `rows` est le `symbol` d'une tuile. Le fragment montre la forme : dans les vraies cartes les bâtiments doivent tenir dedans. La carte et la case de départ sont `startMap`, `startX`, `startY` dans `world.json`.

Une **sortie** mène du bord d'une carte à une case d'une autre : mets-en une par direction.

## Bâtiments et intérieurs

```json
{
  "id": "marlow_museum",
  "nameKey": "building.name.marlow_museum",
  "kind": "museum",
  "width": 14,
  "height": 9,
  "door": { "x": 7, "y": 8 },
  "interior": {
    "map": "marlow_museum_inside",
    "x": 12,
    "y": 14
  }
}
```

Le bâtiment occupe un rectangle ; on n'entre que par la porte. L'intérieur est une carte normale. `facade` (facultative) est un dessin en tuiles de l'extérieur, seulement pour ton renderer.

```python
world = game.world

if world.can_enter(player):
    world.enter(player)

maison = world.current_building(player)

if maison:
    game.localization.text(maison.name_key)

if world.can_leave(player):
    world.leave(player)
```

Sans `interior`, le joueur reste sur la porte et ton jeu décide quoi montrer.

## Sauvages

Chaque espèce dit [où elle vit](09-your-content.md#espèces). Le reste est automatique :

```python
game.world.move(player, pokelib.Direction.RIGHT)

wild_pokemon = game.encounters.on_step(state)

if wild_pokemon:
    setup = pokelib.BattleSetup.against_wild(player, wild_pokemon)

    game.battle_engine.run(setup, controller, observer)
```

- `on_step` tire la probabilité de la tuile : hors de l'herbe et de l'eau il ne se passe rien.
- `roll("route_1", "grass", heure)` trouve toujours quelque chose : pour des buissons qui bougent ou des rencontres d'histoire.
- `table("route_1", "grass", heure)` liste qui est là : pour la page « où le trouver » du Pokédex.

### Groupes

Pour que parfois deux ou trois sauvages surgissent ensemble, dans `world.json` :

```json
"encounterGroups": {
  "grass": [
    { "size": 1, "weight": 9 },
    { "size": 2, "weight": 1 }
  ]
}
```

Les groupes sont composés par [`exploration.step`](12-game-loop.md).

## Pêche et repousses

```python
rencontres = game.encounters

rencontres.use_repel(player, "repel")    # pas de Pokémon plus faibles que ton premier

if rencontres.can_fish(player, "old_rod"):    # tu as la canne et tu regardes l'eau
    fish = rencontres.fish(state, "old_rod")

    if fish:
        ...    # ça a mordu
```

Pour la canne, les espèces utilisent comme `kind` le nom indiqué par la canne (`fishing_old`).

## Vol

Le joueur se souvient des cartes visitées. Les destinations sont les `flyPoints` de `world.json` :

```json
"flyPoints": [
  { "map": "marlow", "x": 20, "y": 12 }
]
```

```python
if game.world.can_fly(player):
    for destination in game.world.fly_destinations(player):
        ...    # la carte du vol
```

Puis `fly_to(player, destination)`. Il faut un Pokémon qui connaisse `fly`, et être en plein air.

## Le temps

La bibliothèque ne lit pas l'horloge de l'ordinateur : le temps, c'est toi qui le fais avancer.

```python
game.clock.advance(state, 1)  # une vraie seconde s'est écoulée
game.clock.hour(state)
game.clock.period(state).id  # "dawn", "day", "evening", "night"
game.clock.skip_minutes(state, 8 * 60)  # le joueur dort
game.clock.set_time(state, 22, 30)
```

Dans `world.json` :

```json
"clock": { "startHour": 8, "gameSecondsPerSecond": 60 },
"timeOfDay": [
  { "id": "day", "from": 6, "to": 20 },
  { "id": "night", "from": 20, "to": 6 }
]
```

Avec 60, une vraie seconde est une minute de jeu. Les plages doivent couvrir les 24 heures sans trous. Si tu préfères l'heure réelle, passe-la toi-même aux fonctions qui demandent `heure` et utilise `time_of_day.period_at(heure)`.

## Défaite

```python
outcome = game.battle_engine.run(
    pokelib.BattleSetup.against_wild(player, wild_pokemon),
    controller,
)

defaite = game.defeat.resolve(player, outcome)

if defaite:
    # defaite.moneyLost, defaite.atLastCenter : montre ton message
    ...
```

Elle retire de l'argent, soigne l'équipe et ramène le joueur en arrière. La règle est dans `world.json` :

```json
"defeat": {
  "moneyLossPercent": 50,
  "moneyLossMax": 5000,
  "returnTo": "lastCenter"
}
```

`returnTo` : `lastCenter`, `start`, ou `building` (avec `"building": "<id>"`). Pour des règles tout à fait différentes, [remplace l'événement `defeat`](12-game-loop.md#changer-les-règles-standard).

Exemples : `world_service_example`, `encounter_service_example`, `encounter_modifiers_example`, `clock_example`, `time_of_day_example`, `defeat_example`.

Suite : [11. Personnages, lieux et histoire](11-places-and-people.md)
