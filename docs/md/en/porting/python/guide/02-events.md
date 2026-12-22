# 2. Events: the rules of the game

[Italiano](../../../../it/porting/python/guide/02-events.md) · [Index](../00-index.md) · [Events reference](../reference/07-events.md)

An event is a small class that says **what happens at a certain moment**: when you win, when you buy, when you enter a map. The library registers 46 ready-made ones. You can replace them, extend them or put your own next to them.

It is the main way to make the game yours without touching the library.

## How it works

```mermaid
flowchart LR
    tu["Your game: shops.buy"] --> servizio["The service checks it is allowed"]
    servizio --> evento["Event shop_bought"]
    evento --> effetto["Money and items move"]
```

The service checks. The event acts. If you change the event, you change the rule.

## Your first event

Three steps: write the class, register it at startup, let it fire.

```python
import pokelib


class GentleDefeat(pokelib.GameEvent):
    def id(self):
        return "defeat"

    def run(self, context):
        context.player.heal_all()
```

```python
game.events.replace(GentleDefeat())
```

From now on losing costs no money and does not move you.

| Method | When to use it |
|---|---|
| `replace` | for an id that already exists (all the standard ones) |
| `add` | for a new id of your own. Error if it already exists |
| `run(player, id, subject)` | to fire it by hand. Error if the id does not exist |

Register your events **right after `create_game_context`**, before `new_game` and before loading a game.

## What reaches you in `run`

| Field | What it is |
|---|---|
| `c.game` | all the services |
| `c.player` | the player |
| `c.subject` | what it is about: species, item, map, trainer |
| `c.index` | the position in the party, when needed |
| `c.amount` | a quantity, for example how many you bought |

## Adding without losing the base rule

`replace` throws away the standard rule. To keep it, call it from your event:

```python
class MapMusic(pokelib.GameEvent):
    def __init__(self):
        self.base = pokelib.StandardEvent("map_enter")

    def id(self):
        return "map_enter"

    def run(self, context):
        self.base.run(context)
        print("music of", context.subject)
```

```python
game.events.replace(MapMusic())
```

Every id has **only one event**. If you want two reactions, put them in the same class.

## Giving your event what it needs

Your event is an object of yours: pass your audio system, your menus, whatever you want to its `__init__`.

```python
class Sounds:
    def play(self, name):
        print("sound", name)


class BadgeFanfare(pokelib.GameEvent):
    def __init__(self, sounds):
        self.sounds = sounds
        self.base = pokelib.StandardEvent("badge_earned")

    def id(self):
        return "badge_earned"

    def run(self, context):
        self.base.run(context)
        self.sounds.play("badge_" + context.subject)
```

```python
sounds = Sounds()
game.events.replace(BadgeFanfare(sounds))
```

`sounds` must live as long as `game`.

## Which moments exist

Every id is also available as the standard rule: `pokelib.StandardEvent("shop_bought")` builds it, and its `run(context)` does what the library does. This holds for all of them.

### The ones that hold a rule

If you replace them, **you have to do that thing yourself**.

| Id | Fires when | Standard rule |
|---|---|---|
| `new_game` | `new_game` | the starting kit from `newgame.json` |
| `defeat` | `defeat.resolve` | takes money, heals, brings you back |
| `victory` | you beat a trainer | evolutions, flags, badge |
| `wild_victory`, `caught`, `fled` | a wild battle ends | evolutions |
| `level_up` | a level is gained | more friendship |
| `pokemon_fainted` | one of yours faints | friendship -1 |
| `evolution` | an evolution | Pokédex |
| `step_taken` | a step | day care and eggs |
| `egg_hatched` | an egg hatches | Pokédex, friendship 120 |
| `shop_bought`, `shop_sold` | `shops.buy`, `sell` | money and items move |
| `center_healed` | `center.heal` | heals and remembers the Center |
| `pc_deposit`, `pc_withdraw` | `center.deposit`, `withdraw` | moves the Pokémon |
| `quest_started`, `quest_completed` | `quests` | starts, rewards and closes |
| `pokemon_received`, `trade_completed` | gifts and trades | Pokédex |
| `starter_chosen` | `gifts.choose_starter` | flag `has_starter` |
| `map_enter` | you arrive on a map | map visited, useful for Fly |
| `building_enter`, `building_exit`, `fly_to` | buildings and Fly | turns the player; `fly_to` also moves them to the destination |
| `game_loaded` | you load a game | if the map no longer exists, you go back to the start |
| `item_found` | you pick up an item from the ground | puts it in the bag or, if it is full, in the PC |
| `badge_earned` | a new badge | raises obedience (the level comes from the gym leader) |
| `pc_opened` | `center.open_pc` | opens the PC on the box that has room |
| `heal_party`, `hall_of_fame` | you place them on a map | heals; League rewards |

### The ones ready to be filled

By default they do nothing. They are the places for texts, sounds, scenes and objectives, and they can be [observed](#observing-events-from-the-game).

| Id | Fires when |
|---|---|
| `map_exit` | you leave a map |
| `talk` | you talk to someone |
| `status_applied`, `status_cured` | one of your Pokémon gets or loses a status in battle (`subject` is the status id) |
| `shiny_found` | a shiny appears |
| `trainer_challenged` | a challenge begins |
| `game_won` | League won |
| `level_cap_reached`, `move_learn_requested` | level cap, pending move |
| `friendship_changed`, `item_used` | friendship, item used |
| `field_move_used` | Surf and the like |
| `time_of_day_changed` | the time slot changes |
| `story_flag_set`, `game_saved` | new flag, save |

## Observing events from the game

Even the empty events can be observed: the game subscribes and receives a notification **after** every event, whichever it is, with id, `subject`, `index` and `amount`.

```python
def on_notice(notice, player):
    if notice.id == "badge_earned":
        show_badge(notice.subject)

    if notice.id == "map_enter":
        change_music(notice.subject)


handle = game.events.add_observer(on_notice)
```

`remove_observer(handle)` removes it. The function runs on the thread that fired the event: with `battle_sessions` the battle's events fire from the battle thread, so queue the messages instead of drawing there.

## Why does my event not fire?

Events fire from the **services**. If you call the models or the low levels you skip them.

| If you call | It does not fire | Call instead |
|---|---|---|
| `pokemon.evolve_to` | `evolution` | `evolutions.evolve` |
| `pokemon.change_friendship` | `friendship_changed` | `friendship.change` |
| `player.receive_pokemon` | `pokemon_received` | `gifts.give` |
| `player.deposit_to_pc` | `pc_deposit` | `center.deposit` |
| `player.set_flag` | `story_flag_set` | `story.set` |
| `world.move` | `step_taken`, `map_enter` | `exploration.step` |
| `item_service.use_from_bag` | `item_used` | `item_service.use_on_party` |
| `battle_engine.run` against wild Pokémon | `wild_victory`, `caught`, `fled` | add `exploration.finish_wild` |
| `save_service.save` | `game_saved` | `save_service.save_game` |

With `battle_sessions` the battle runs on another thread, and so do the events that fire during the battle.

## Events on the map

They are events with an id of your own, written in the map file: a sign, a story encounter, the starter. See [People, places and story](11-places-and-people.md#events).

## The other two "events"

| Name | What it is | Where |
|---|---|---|
| `BattleEvent` | a battle message ("used Ember") to show | [Battles](06-battles.md#showing-events) |
| `DescriptiveEvent` | a scene with the world frozen (introduction, ceremony) | [Scenes](11-places-and-people.md#scenes-that-freeze-the-world) |

## Changing the rest

Events cover the rules. For everything else:

| I want to change | How |
|---|---|
| numbers, species, maps, texts | the [JSON data](09-your-content.md) |
| the choices in battle | your `BattleController` |
| the opponent AI | `battle_ais.add`, [here](06-battles.md#the-opponent-the-ai) |
| when an action is allowed | a class of yours that holds the service and checks first, then calls it |

Services cannot be replaced inside the library: `create_game_context` creates them itself.

Next: [3. Pokémon](03-pokemon.md)
