# 7. Events

[Italiano](../../../../it/porting/python/reference/07-events.md) · [← Reference](00-index.md)

There are three families, different from one another.

| Family | What it is | You write it to |
|---|---|---|
| `GameEvent` | a rule that fires at a moment | change what happens |
| `BattleEvent` | a message from the battle | show the battle |
| `DescriptiveEvent` | a scene with the world frozen | tell a story |

**On this page**

| Entry | What it is for |
|---|---|
| [GameEvent](#gameevent) | The rule of an action (you can replace it) |
| [Battle events](#battle-events) | `BattleObserver` receives them |
| [Scenes](#scenes) | See [DescriptiveEventService](05-story-places.md#descriptiveeventservice-descriptive_events) |

## GameEvent

It has two methods: `id` and `run(context)`. `EventContext` carries `game`, `player`, `subject`, `index` (position in the party, or `None`) and `amount` (a quantity).

After every run the player receives the flag `event:<id>`.

### Standard events

They are **all already registered** when you create the context. They are changed with `replace`; `add` is only for ids of your own.

Replacing an event means replacing its rule. If you rewrite `shop_bought` and do not take the money, the purchase costs nothing and delivers nothing.

The class of every event has the name of the id (`shop_bought` is `ShopBoughtEvent`) and `pokelib.StandardEvent(id)` builds the standard rule.

#### Game and battle

| Id | When | `subject` | What it does by default |
|---|---|---|---|
| `new_game` | `new_game` | | party, bag, money, flags and position from `newgame.json` |
| `defeat` | `defeat.resolve` | | takes money, heals, moves |
| `victory` | trainer beaten | trainer id | evolutions, flags, badge |
| `wild_victory`, `caught`, `fled` | end of a wild battle | species | evolutions |
| `trainer_challenged` | start of a challenge | trainer id | nothing |
| `level_up` | a level gained (`index`) | species | friendship |
| `level_cap_reached` | maximum level (`index`) | species | nothing |
| `move_learn_requested` | pending move in battle | species | nothing |
| `pokemon_fainted` | one of your Pokémon faints (`index`) | species | friendship -1 |
| `evolution` | after an evolution | new species | records in the Pokédex |
| `status_applied` | one of your Pokémon gets a status in battle (`index`) | status id | nothing |
| `status_cured` | one of your Pokémon recovers from a status in battle (`index`) | status id | nothing |
| `badge_earned` | new badge (`amount` = level) | badge id | **raises obedience** |

`wild_victory`, `caught` and `fled` fire with `battle_sessions.wild` or with `exploration.finish_wild`.

#### World

| Id | When | `subject` | What it does by default |
|---|---|---|---|
| `step_taken` | every step | map id | day care and eggs |
| `map_enter` | map change | map id | marks the map as visited |
| `map_exit` | map change | map id | nothing |
| `building_enter`, `building_exit` | building | building id | turns the player up or down |
| `talk` | dialogue | text key | nothing |
| `item_found` | item picked up (`amount`) | item id | **bag**, or PC if it is full |
| `shiny_found` | wild shiny | species | nothing |
| `field_move_used` | move used to get around | move id | nothing |
| `fly_to` | Fly | map id | moves the player to the destination and turns them down |
| `time_of_day_changed` | slot change | slot id | nothing |

#### Places, collections and story

| Id | When | `subject` | What it does by default |
|---|---|---|---|
| `shop_bought` | `shops.buy` (`amount`) | item id | **pays and delivers** |
| `shop_sold` | `shops.sell` (`amount`) | item id | **takes away and collects** |
| `center_healed` | `center.heal` | map id | **heals** and remembers the Center |
| `pc_opened` | `center.open_pc` | map id | **opens the box** with room |
| `pc_deposit` | `center.deposit` (`index`) | species | **deposits** |
| `pc_withdraw` | `center.withdraw` (`index` box, `amount` slot) | species | **withdraws** |
| `quest_started` | `quests.start` | quest id | **starts** the quest |
| `quest_completed` | `quests.complete` | quest id | **rewards** and closing |
| `pokemon_received` | `gifts.give` | species | Pokédex |
| `starter_chosen` | `gifts.choose_starter` | species | flag `has_starter` |
| `trade_completed` | trade, once per player | species received | Pokédex |
| `egg_hatched` | egg hatched (`index`) | species | Pokédex, friendship 120 |
| `item_used` | `use_on_party` | item id | nothing |
| `friendship_changed` | friendship (`index`) | species | nothing |
| `story_flag_set` | new flag | the flag | nothing |
| `game_won` | League won | `champion` | nothing |
| `game_saved` | `save_game` | map id | nothing |
| `game_loaded` | loading | | if the map does not exist, takes you back to the start |
| `heal_party` | from a map | | heals the party |
| `hall_of_fame` | from a map | | `champion` badge, 20000, `game_won` |

The "nothing" events exist to be filled by you (texts, sounds, scenes) and can be [observed](../guide/02-events.md#observing-events-from-the-game) without replacing them.

### Example

Replacing from scratch:

```python
class SoftDefeat(pokelib.GameEvent):
    def id(self):
        return "defeat"

    def run(self, context):
        context.player.heal_all()
```

```python
game.events.replace(SoftDefeat())
```

Keeping the base rule and adding one:

```python
class VictoryWithPrize(pokelib.GameEvent):
    def __init__(self):
        self.standard = pokelib.StandardEvent("victory")

    def id(self):
        return "victory"

    def run(self, context):
        self.standard.run(context)
        context.player.bag.add("potion", 1)
```

```python
game.events.replace(VictoryWithPrize())
```

To add something to an event that does nothing, just replace it:

```python
class MapMusic(pokelib.GameEvent):
    def __init__(self):
        self.standard = pokelib.StandardEvent("map_enter")

    def id(self):
        return "map_enter"

    def run(self, context):
        self.standard.run(context)
        print("music of", context.subject)
```

```python
game.events.replace(MapMusic())
```

There is **one event per id**. If you need two reactions, put them in the same class.

### Map events

They are events with an id of your own, written in the map: they fire on the step or on the action key. The text is the key `event.<id>`. `events.missing()` lists the forgotten ones. See the [guide](../guide/11-places-and-people.md#writing-an-event).

### What you can do with it

Objectives, music per map, statistics, autosave, economic rules of your own.

## Battle events

`BattleObserver` receives them. `describe_battle_event(event, localization)` turns them into sentences.

| Moment | Keys |
|---|---|
| start and end | `start_wild`, `start_trainer`, `battle_won`, `battle_lost`, `ran_away`, `cannot_escape`, `money_gained` |
| field | `send_out`, `switch_out`, `fainted`, `form_changed`, `transformed`, `move_copied` |
| moves | `move_used`, `missed`, `no_effect`, `no_moves_left`, `charging`, `hit_count`, `one_hit_ko` |
| damage | `damage`, `critical`, `super_effective`, `not_very_effective`, `drained`, `recoil`, `hurt_itself`, `residual_damage` |
| statuses | `status_inflicted`, `status_failed`, `status_cured`, `asleep`, `woke_up`, `frozen_solid`, `thawed`, `full_paralysis`, `flinched` |
| volatile statuses | `confusion_inflicted`, `confused`, `confusion_ended`, `infatuated`, `in_love`, `immobilized_by_love`, `trapped`, `trap_damage`, `trap_ended` |
| stats | `stat_rose`, `stat_rose_sharply`, `stat_fell`, `stat_fell_sharply`, `stat_cant_go_higher`, `stat_cant_go_lower` |
| protections | `protect_up`, `protected`, `protect_failed`, `screen_up`, `screen_ended` |
| weather and terrain | `weather_started`, `weather_ended`, `weather_damage`, `terrain_started`, `terrain_ended`, `terrain_heal`, `terrain_blocked` |
| abilities and items | `ability_activated`, `ability_immune`, `ability_blocked`, `held_item_used`, `held_item_heal`, `held_item_survived`, `held_item_recoil`, `held_item_contact` |
| bag and catching | `item_used`, `foe_item_used`, `hp_restored`, `revived`, `ball_thrown`, `ball_shakes`, `broke_free`, `caught`, `sent_to_pc` |
| growth | `exp_gained`, `level_up`, `move_learned`, `wants_to_learn` |

The most common parameters are `side`, `slot`, `index`, `species`, `nickname`, `hp`, `max_hp`, `move` and `amount`. Check with `has` before reading them.

**Replace:** the sentences are changed in `locales/`, under `battle.<key>`. The keys are fixed.

## Scenes

See [DescriptiveEventService](05-story-places.md#descriptiveeventservice-descriptive_events). They are added but not replaced. There are no ready-made scenes.
