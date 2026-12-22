# 10. The world

[Italiano](../../../../it/porting/python/guide/10-world.md) · [Index](../00-index.md)

A map is a **grid**: every square is a step. The player stands on a square, looks in a direction (`Up`, `Down`, `Left`, `Right`) and moves by one. The library decides what is possible; you draw.

`x` grows to the right, `y` downwards, from `(0, 0)` at the top left.

## In short

| I want... | I use |
|---|---|
| a complete step | `exploration.step(state, pokelib.Direction.UP)` |
| just to move | `world.move(player, pokelib.Direction.UP)` |
| an encounter | `encounters.on_step(state)` |
| to fish | `encounters.fish(state, "old_rod")` |
| to let time pass | `clock.advance(state, 1)` |
| after a defeat | `defeat.resolve(player, outcome)` |

- **Events that fire:** `step_taken`, `map_enter`, `map_exit`, `building_enter`, `building_exit`, `fly_to`, `time_of_day_changed`, `defeat`
- **You can change:** maps and tiles in the data; what happens at every step with the [events](02-events.md)
- **All the details:** [world](../reference/04-world.md)

## Walking

```python
world = game.world
step = world.move(player, pokelib.Direction.RIGHT)

if step.outcome == pokelib.MoveOutcome.MOVED:
    ...    # one step forward
elif step.outcome == pokelib.MoveOutcome.WARPED:
    ...    # exit: you are now on another map
elif step.outcome == pokelib.MoveOutcome.BLOCKED:
    ...    # wall: bump sound
elif step.outcome == pokelib.MoveOutcome.NEEDS_MOVE:
    ...    # step.required_move, for example "surf"
```

The player turns even if the step is blocked. `check` answers without moving.

> If you want doors, wild Pokémon, events and trainers to fire by themselves, use [`exploration.step`](12-game-loop.md).

## Drawing the map

```python
map = game.world.current_map(player)

for y in range(map.height):
    for x in range(map.width):
        # tile.id picks the graphics
        tile = game.world.tile_at(player, pokelib.Position(x=x, y=y))
```

`tile_at` already takes into account the bushes the player has cut.

## Tiles

The tile types are in `config/world.json`; add as many as you want.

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

| `kind` | Behavior |
|---|---|
| `walkable` | you walk on it |
| `blocked` | you cannot pass |
| `water` | you pass if a Pokémon able to fight knows the required move |
| `air` | same as above, for sinkholes |
| `breakable` | blocks until you destroy it |

```python
if game.world.can_destroy(player):
    game.world.destroy(player)  # the tile in front
```

The change is valid for that playthrough and is saved.

## Writing a map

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

Every character of `rows` is the `symbol` of a tile. The fragment shows the shape: in real maps the buildings have to fit inside. The starting map and square are `startMap`, `startX`, `startY` in `world.json`.

An **exit** leads from the edge of a map to a square of another: put one per direction.

## Buildings and interiors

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

The building occupies a rectangle; you enter only through the door. The interior is a normal map. `facade` (optional) is a tile drawing of the exterior, only for your renderer.

```python
world = game.world

if world.can_enter(player):
    world.enter(player)

house = world.current_building(player)

if house:
    game.localization.text(house.name_key)

if world.can_leave(player):
    world.leave(player)
```

Without `interior` the player stays on the door and your game decides what to show.

## Wild Pokémon

Each species says [where it lives](09-your-content.md#species). The rest is automatic:

```python
game.world.move(player, pokelib.Direction.RIGHT)

wild_pokemon = game.encounters.on_step(state)

if wild_pokemon:
    setup = pokelib.BattleSetup.against_wild(player, wild_pokemon)

    game.battle_engine.run(setup, controller, observer)
```

- `on_step` rolls the tile's probability: outside grass and water nothing happens.
- `roll("route_1", "grass", now)` always finds something: for moving bushes or story encounters.
- `table("route_1", "grass", now)` lists who is there: for the "where to find it" page of the Pokédex.

### Groups

So that sometimes two or three wild Pokémon pop up together, in `world.json`:

```json
"encounterGroups": {
  "grass": [
    { "size": 1, "weight": 9 },
    { "size": 2, "weight": 1 }
  ]
}
```

The groups are composed by [`exploration.step`](12-game-loop.md).

## Fishing and repels

```python
encounters = game.encounters

encounters.use_repel(player, "repel")    # no Pokémon weaker than your first

if encounters.can_fish(player, "old_rod"):    # you have the rod and look at the water
    fish = encounters.fish(state, "old_rod")

    if fish:
        ...    # it bit
```

For the rod, species use as `kind` the name given by the rod (`fishing_old`).

## Fly

The player remembers the maps visited. The destinations are the `flyPoints` of `world.json`:

```json
"flyPoints": [
  { "map": "marlow", "x": 20, "y": 12 }
]
```

```python
if game.world.can_fly(player):
    for destination in game.world.fly_destinations(player):
        ...    # the Fly map
```

Then `fly_to(player, destination)`. It needs a Pokémon that knows `fly`, and you have to be outdoors.

## Time

The library does not read the computer's clock: you make time advance.

```python
game.clock.advance(state, 1)  # a real second has passed
game.clock.hour(state)
game.clock.period(state).id  # "dawn", "day", "evening", "night"
game.clock.skip_minutes(state, 8 * 60)  # the player sleeps
game.clock.set_time(state, 22, 30)
```

In `world.json`:

```json
"clock": { "startHour": 8, "gameSecondsPerSecond": 60 },
"timeOfDay": [
  { "id": "day", "from": 6, "to": 20 },
  { "id": "night", "from": 20, "to": 6 }
]
```

With 60, a real second is a game minute. The slots must cover the 24 hours with no gaps. If you prefer real time, pass it yourself to the functions that ask for `now` and use `time_of_day.period_at(now)`.

## Defeat

```python
outcome = game.battle_engine.run(
    pokelib.BattleSetup.against_wild(player, wild_pokemon),
    controller,
)

lost = game.defeat.resolve(player, outcome)

if lost:
    # lost.money_lost, lost.at_last_center: show your message
    ...
```

It takes money, heals the party and takes the player back. The rule is in `world.json`:

```json
"defeat": {
  "moneyLossPercent": 50,
  "moneyLossMax": 5000,
  "returnTo": "lastCenter"
}
```

`returnTo`: `lastCenter`, `start`, or `building` (with `"building": "<id>"`). For completely different rules, [replace the `defeat` event](12-game-loop.md#changing-the-standard-rules).

Examples: `world_service_example`, `encounter_service_example`, `encounter_modifiers_example`, `clock_example`, `time_of_day_example`, `defeat_example`.

Next: [11. People, places and story](11-places-and-people.md)
