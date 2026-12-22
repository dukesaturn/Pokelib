# 10. Le monde

[Italiano](../../it/guide/10-world.md) · [English](../../en/guide/10-world.md) · [Index](../00-index.md)

Une carte est une **grille** : chaque case est un pas. Le joueur est sur une case, regarde dans une direction (`Up`, `Down`, `Left`, `Right`) et avance d'un. La bibliothèque décide de ce qui est possible ; toi, tu dessines.

`x` croît vers la droite, `y` vers le bas, à partir de `(0, 0)` en haut à gauche.

## En bref

| Je veux... | J'utilise |
|---|---|
| un pas complet | `exploration().step(state, Direction::Up)` |
| seulement déplacer | `world().move(player, Direction::Up)` |
| une rencontre | `encounters().onStep(state)` |
| pêcher | `encounters().fish(state, "old_rod")` |
| faire passer le temps | `clock().advance(state, 1)` |
| après une défaite | `defeat().resolve(player, issue)` |

- **Événements qui partent :** `step_taken`, `map_enter`, `map_exit`, `building_enter`, `building_exit`, `fly_to`, `time_of_day_changed`, `defeat`
- **Tu peux changer :** cartes et tuiles dans les données ; ce qui se passe à chaque pas avec les [événements](02-events.md)
- **Tous les détails :** [monde](../reference/04-world.md)

## Marcher

```cpp
auto& world = game->world();
const pokelib::MoveCheck pas = world.move(player, pokelib::Direction::Right);

switch (pas.outcome) {
    case pokelib::MoveOutcome::Moved:
        break;   // un pas en avant
    case pokelib::MoveOutcome::Warped:
        break;   // sortie : tu es maintenant dans une autre carte
    case pokelib::MoveOutcome::Blocked:
        break;   // mur : bruit de choc
    case pokelib::MoveOutcome::NeedsMove:
        break;   // pas.requiredMove, par exemple "surf"
}
```

Le joueur se tourne même si le pas est bloqué. `check` répond sans bouger.

> Si tu veux que portes, sauvages, événements et dresseurs se déclenchent tout seuls, utilise [`exploration().step`](12-game-loop.md).

## Dessiner la carte

```cpp
const pokelib::MapData& carte = game->world().currentMap(player);
for (int y = 0; y < carte.height; ++y)
    for (int x = 0; x < carte.width; ++x) {
        // tile.id choisit le graphisme
        const pokelib::TileData& tile = game->world().tileAt(player, {x, y});
    }
```

`tileAt` tient déjà compte des buissons que le joueur a coupés.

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

```cpp
if (game->world().canDestroy(player))
    game->world().destroy(player);   // la tuile devant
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

```cpp
auto& world = game->world();
if (world.canEnter(player))
    world.enter(player);
if (auto maison = world.currentBuilding(player))
    game->localization().text(maison->get().nameKey);
if (world.canLeave(player))
    world.leave(player);
```

Sans `interior`, le joueur reste sur la porte et ton jeu décide quoi montrer.

## Sauvages

Chaque espèce dit [où elle vit](09-your-content.md#espèces). Le reste est automatique :

```cpp
game->world().move(player, pokelib::Direction::Right);
if (auto sauvage = game->encounters().onStep(player, heure)) {
    game->battleEngine().run(pokelib::BattleSetup::againstWild(player, std::move(*sauvage)),
                             controller, observer);
}
```

- `onStep` tire la probabilité de la tuile : hors de l'herbe et de l'eau il ne se passe rien.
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

Les groupes sont composés par [`exploration().step`](12-game-loop.md).

## Pêche et repousses

```cpp
auto& rencontres = game->encounters();
rencontres.useRepel(player, "repel");        // pas de Pokémon plus faibles que ton premier
if (rencontres.canFish(player, "old_rod"))   // tu as la canne et tu regardes l'eau
    if (auto poisson = rencontres.fish(player, "old_rod", heure)) {
        /* ça a mordu */
    }
```

Pour la canne, les espèces utilisent comme `kind` le nom indiqué par la canne (`fishing_old`).

## Vol

Le joueur se souvient des cartes visitées. Les destinations sont les `flyPoints` de `world.json` :

```json
"flyPoints": [
  { "map": "marlow", "x": 20, "y": 12 }
]
```

```cpp
if (game->world().canFly(player))
    for (const std::string& destination :
         game->world().flyDestinations(player)) {
             /* la carte du vol */
         }
```

Puis `flyTo(player, destination)`. Il faut un Pokémon qui connaisse `fly`, et être en plein air.

## Le temps

La bibliothèque ne lit pas l'horloge de l'ordinateur : le temps, c'est toi qui le fais avancer.

```cpp
game->clock().advance(state, 1);   // une vraie seconde s'est écoulée
game->clock().hour(state);
game->clock().period(state).id;             // "dawn", "day", "evening", "night"
game->clock().skipMinutes(state, 8 * 60);   // le joueur dort
game->clock().setTime(state, 22, 30);
```

Dans `world.json` :

```json
"clock": { "startHour": 8, "gameSecondsPerSecond": 60 },
"timeOfDay": [
  { "id": "day", "from": 6, "to": 20 },
  { "id": "night", "from": 20, "to": 6 }
]
```

Avec 60, une vraie seconde est une minute de jeu. Les plages doivent couvrir les 24 heures sans trous. Si tu préfères l'heure réelle, passe-la toi-même aux fonctions qui demandent `heure` et utilise `timeOfDay().periodAt(heure)`.

## Défaite

```cpp
const auto issue =
    game->battleEngine().run(pokelib::BattleSetup::againstWild(player, sauvage), controller);
if (auto defaite = game->defeat().resolve(player, issue)) {
    // defaite->moneyLost, defaite->atLastCenter : montre ton message
}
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
