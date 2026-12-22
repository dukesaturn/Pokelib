# 4. World

[Italiano](../../../../it/porting/python/reference/04-world.md) · [← Reference](00-index.md)

Guide chapters: [The world](../guide/10-world.md), [The game loop](../guide/12-game-loop.md).

**On this page**

| Entry | What it is for |
|---|---|
| [ExplorationService: `exploration`](#explorationservice-exploration) | One key press, one call |
| [WorldService: `world`](#worldservice-world) | Position, tiles, buildings and Fly |
| [EncounterService: `encounters`](#encounterservice-encounters) | Wild Pokémon, fishing and repels |
| [InteractionService: `interactions`](#interactionservice-interactions) | Talking and picking up |
| [ClockService: `clock`](#clockservice-clock) | The game time |
| [TimeOfDayService: `time_of_day`](#timeofdayservice-time_of_day) | The periods of the day |

## ExplorationService: `exploration`

It is the high-level service: one key pressed, one call.

### Methods

| Method | Does |
|---|---|
| `step(state, direction)` | doors, movement, events, trainers, encounters |
| `confirm(state)` | the action key: doors, dialogues, items, events |
| `view(player)` | a `WorldView` to draw |
| `fly_to(player, map)` | Fly, with its events |
| `wild_battle(player, wildPokemon)` | the ready `BattleSetup` |
| `finish_wild(player, outcome, enemies)` | runs `wild_victory`, `caught` or `fled` |

### Example

```python
result = game.exploration.step(state, pokelib.Direction.UP)
if result.outcome == pokelib.StepOutcome.NEEDS_MOVE:
    print(f"Needs {result.required_move}")
if result.wild_encounter:
    session = game.battle_sessions.wild(player, result.wild)
if result.trainer_id:
    session = game.battle_sessions.trainer(player, result.trainer_id)
view = game.exploration.view(player)
```

### What you can do with it

The whole loop of an adventure, in 2D or 3D.

### Replace

If you do not like the order of the rules, write your own loop using `world`, `events`, `trainer_encounters` and `encounters`. Be aware that this way `map_enter`, `talk`, `step_taken` and the like do not fire by themselves: you run them with `events.run`.

### Used by the library in

Nobody. A wrapper is enough.

## WorldService: `world`

It is the low level: position and squares, without events.

### Methods

| Method | Does |
|---|---|
| `current_map`, `current_building`, `tile_at` | where you are |
| `check(player, direction)` | what would happen |
| `move(player, direction)` | moves |
| `can_destroy`, `destroy` | Cut, Rock Smash |
| `fly_destinations`, `can_fly`, `fly_to` | Fly |
| `can_enter`, `enter`, `can_leave`, `leave` | buildings |
| `mark_visited(player, map)` | marks the map as visited (useful for Fly): the `map_enter` event does it |
| `turn(player, direction)` | turns the player: `building_enter`, `building_exit` and `fly_to` do it |
| `location_exists(player)`, `move_to_start(player)` | does the saved map still exist? and put them back at the start: `game_loaded` uses them |

`MoveCheck` says `Moved`, `Warped`, `Blocked` or `NeedsMove`. During a scene everything is blocked.

### Example

```python
if game.world.can_destroy(player):
    game.world.destroy(player)
if game.world.check(player, pokelib.Direction.LEFT).allowed:
    game.world.move(player, pokelib.Direction.LEFT)
```

### What you can do with it

A minimap, automatic paths, a cursor that shows where you can go.

### Replace

No. Squares, maps and Fly points are in the JSON.

### Used by the library in

Events, interactions, exploration, encounters, shops, Center, trainers.

## EncounterService: `encounters`

### Methods

| Method | Does |
|---|---|
| `table(map, kind, hour)` | who can be met, with weights |
| `roll(map, kind, hour)` | draws one |
| `on_step(state)` | the roll at every step: square, ability, repel |
| `can_fish`, `fish` | fishing |
| `use_repel(player, item)` | repel |

### Example

```python
for entry in game.encounters.table("route_1", "grass", 12):
    print(f"{entry.species_id} {entry.weight}")
if game.encounters.can_fish(player, "old_rod"):
    hooked = game.encounters.fish(state, "old_rod")
```

### What you can do with it

The Pokédex habitat page, rustling grass, forced encounters.

### Replace

No. Who appears and where is decided in `encounters` in the species JSON. The probability in the squares of `config/world.json`.

### Used by the library in

Exploration.

## InteractionService: `interactions`

`interact(player, direction)` looks at the square in front: it talks, picks up or finds an event. It sets the flags and, for an item on the ground, fires the `item_found` event, which puts it in the bag or, if it is full, in the PC (`pokelib.InteractionKind.PICKUP_TO_PC`). If it fits nowhere (`PickupBagFull`) it stays on the map. It returns the id of the event but does **not run it**: `exploration.confirm` does.

### Example

```python
found = game.interactions.interact(player)
if found.kind == pokelib.InteractionKind.TALK:
    print(game.localization.text(found.text_key))
```

### Replace

No. People and items are in the map JSON.

### Used by the library in

Exploration.

## ClockService: `clock`

### Methods

| Method | Does |
|---|---|
| `day`, `hour`, `minute`, `period` | read the game time |
| `advance(state, realSeconds)` | lets time pass, counts the play time |
| `skip_minutes(state, minutes)` | skips ahead |
| `set_time(state, hour, minute)` | sets the time |

It runs `time_of_day_changed`. The clock advances only if you call it.

### Example

```python
game.clock.advance(state, 1)
game.clock.set_time(state, 22)
print(game.clock.period(state).id)
```

### What you can do with it

Daylight, sleeping, night events.

### Replace

Speed and starting time in `config/world.json`. You can use the computer's time by calling `set_time`.

### Used by the library in

Encounters, exploration.

## TimeOfDayService: `time_of_day`

`periods`, `period_at(hour)`, `matches(periodIds, hour)`.

### Example

```python
now = game.time_of_day.period_at(21)
print(now.id)
```

### Replace

The slots are in `config/world.json`.

### Used by the library in

Clock, encounters.
