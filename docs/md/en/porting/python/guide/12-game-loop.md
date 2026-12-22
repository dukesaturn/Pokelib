# 12. The game loop

[Italiano](../../../../it/porting/python/guide/12-game-loop.md) · [Index](../00-index.md)

You have seen the pieces. Now we put them together. A Pokémon game always does the same thing:

```mermaid
flowchart TD
    input["Player input"] --> tipo{"Arrow or action?"}
    tipo -- arrow --> step["exploration.step"]
    tipo -- action --> confirm["exploration.confirm"]
    step --> lotta{"Trainer or wild Pokémon?"}
    lotta -- yes --> sessione["battle session"]
    lotta -- no --> disegna["exploration.view and draw"]
    confirm --> disegna
    sessione --> disegna
```

## In short

| I want... | I use |
|---|---|
| an arrow key | `exploration.step(state, direction)` |
| the action key | `exploration.confirm(state)` |
| what to draw | `exploration.view(player)` |
| to start | `new_game("player", "Red")` |

- **Events that fire:** those of world, battle and places; `new_game` at the start
- **You can change:** every rule with the [events](02-events.md)
- **All the details:** [`exploration`](../reference/04-world.md)

## Two calls for exploration

With `exploration` you do not have to combine movement, doors, events, trainers and wild Pokémon by hand.

**Arrow pressed:**

```python
step = game.exploration.step(state, pokelib.Direction.UP)

if step.outcome == pokelib.StepOutcome.NEEDS_MOVE:
    ...    # "needs " + step.required_move

if step.event:
    game.localization.text(step.event.text_key)    # event already run

if step.trainer_id:
    battle = game.battle_sessions.trainer(state.player, step.trainer_id)
elif step.wild_encounter:
    battle = game.battle_sessions.wild(state.player, step.wild)
```

(The session must be kept for as long as the battle lasts: in the example, keep it in a variable of your game.)

`step` enters houses when you reach the door, leaves when you go down from the entrance, runs the events, checks whether someone has seen you and rolls the encounters. For trainers it does not start the battle: it just tells you.

**Action key:**

```python
action = game.exploration.confirm(state)

if action.outcome == pokelib.ConfirmOutcome.TALK:
    game.localization.text(action.text_key)
elif action.outcome == pokelib.ConfirmOutcome.PICKUP:
    ...    # action.item_id, action.quantity
elif action.outcome == pokelib.ConfirmOutcome.PICKUP_TO_PC:
    ...    # bag full: it ended up in the PC
elif action.outcome == pokelib.ConfirmOutcome.PICKUP_BAG_FULL:
    ...    # it fits nowhere: it stays on the ground
elif action.outcome == pokelib.ConfirmOutcome.EVENT:
    game.localization.text(action.text_key)
else:
    ...    # door, or nothing
```

## One call to draw

```python
view = game.exploration.view(state.player)
view.tiles  # tile ids, row by row: tiles[y * width + x]
view.buildings  # position, size, door, facade
view.trainers  # who and where they look (also talkers and pickups)
view.player  # where you are
view.can_enter  # and canLeave, canHeal: for the on-screen hints
```

Inside an interior `view.interior` is true and `view.room_kind` says which room it is. The view is a snapshot: ask for it again after every change.

## The new game

`game.new_game("player", name)` runs the `new_game` event, which reads `config/newgame.json`:

```json
{
  "party": [
    { "species": "charmander", "level": 5 }
  ],
  "bag": { "potion": 5, "poke_ball": 10 },
  "money": 3000,
  "flags": ["has_starter"],
  "map": "dawnbrook",
  "x": 16,
  "y": 12,
  "facing": "down"
}
```

Everything is optional. Without `map` you start from the world's initial position.

## A whole game, in miniature

```python
import pokelib

KEYS = {
    "w": pokelib.Direction.UP,
    "s": pokelib.Direction.DOWN,
    "a": pokelib.Direction.LEFT,
    "d": pokelib.Direction.RIGHT,
}

game = pokelib.create_game_context()
state = game.new_game("player", "Red")
state.player.receive_pokemon(game.pokemon_factory.create("charmander", 8))
pilot = game.battle_ais.create_controller("greedy")

while (key := input("> ")) != "q":
    step = game.exploration.step(state, KEYS.get(key, pokelib.Direction.RIGHT))
    outcome = None

    if step.trainer_id:
        outcome = game.trainer_encounters.challenge(state.player, step.trainer_id, pilot)
    elif step.wild_encounter:
        setup = game.exploration.wild_battle(state.player, step.wild)
        outcome = game.battle_engine.run(setup, pilot)
        game.exploration.finish_wild(state.player, outcome, step.wild)

    if outcome is not None:
        game.defeat.resolve(state.player, outcome)

    game.clock.advance(state, 1)
    view = game.exploration.view(state.player)

    print(view.map_id, view.player.at.x, view.player.at.y)

game.save_service.save(state, "save.json")
```

Replace the keyboard with your own input, `pilot` with your menus and the printing with your graphics: the structure stays this one.

## Changing the standard rules

How a game starts, what happens when you win or lose: they are [events](02-events.md). Replace them **before** calling `new_game`.

```python
class StartWithEevee(pokelib.GameEvent):
    def id(self):
        return "new_game"

    def run(self, context):
        context.player.add_money(1000)
        context.player.receive_pokemon(context.game.pokemon_factory.create("eevee", 5))


game.events.replace(StartWithEevee())
fresh = game.new_game("player", "Red")
```

## The sample game

`game_template/` is a complete 3D game on raylib: `game_template/logic/` uses Pokélib and prepares what is to be shown, `game_template/engine/` only draws. It is a good model to copy.

Examples: `exploration_example`, `standard_rules_example`, `battle_session_example`.

Next: [13. The data editor](13-data-editor.md)
