# 11. People, places and story

[Italiano](../../../../it/porting/python/guide/11-places-and-people.md) · [Index](../00-index.md)

This is where the map comes to life. Everything hooks into maps and buildings; your game shows the menus.

## In short

| I want to... | I use |
|---|---|
| buy | `shops.buy(player, "potion", 3)` |
| heal | `center.heal(player)` |
| know who sees you | `trainer_encounters.spotter(player)` |
| record a fact | `story.set(player, "has_starter")` |
| manage quests | `quests.advance(player)` |
| talk and pick things up | `interactions.interact(player)` |

- **Events that fire:** `shop_bought`, `center_healed`, `pc_deposit`, `trainer_challenged`, `victory`, `badge_earned`, `quest_started`, `quest_completed`, `story_flag_set`
- **You can change:** the rules with the [events](02-events.md); wares, trainers and quests in the data
- **All the details:** [story and places](../reference/05-story-places.md)

## Shops

A building names its shop (`"shop": "marlow_mart"`), and the shop says what it sells:

```json
{
  "id": "marlow_mart",
  "nameKey": "shop.name.marlow_mart",
  "stock": [
    { "item": "potion" },
    { "item": "ether", "price": 1500 }
  ]
}
```

```python
shops = game.shops
shop = shops.shop_here(player)

if shop:
    for entry in shop.stock:
        ...    # entry.item_id, entry.price

    result = shops.buy(player, "potion", 3)
    shops.sell(player, "potion", 1)
```

`buy` and `sell` answer `Ok` or the reason for the no: `NotHere`, `NotInStock`, `NotEnoughMoney`, `BagFull`, `NotSellable`, `NotInBag`, `InvalidQuantity`. `can_buy`, `can_sell` and `sell_price` are for the menu. Items are sold at `sell_percent` of the price (50%).

## Pokémon Center and PC

A building offers services: `"services": ["heal", "pc"]`.

```python
center = game.center
if center.can_heal(player):
    center.heal(player)
if center.can_use_pc(player):
    center.deposit(player, 1)  # from the party to the PC
    center.withdraw(player, 0, 0)  # box, slot
```

Whoever heals here will remember this Center in case of defeat.

### Opening the PC and browsing the boxes

For the PC menu you do not need to touch the model: the service already has the operations.

```python
center.open_pc(player)                  # pc_opened event: picks the box with room
box = center.current_box(player)        # which box is open

for view in center.box_contents(player, box):
    print(f"{view.slot}: {view.nickname} ({view.species_id}) Lv.{view.level}")

center.select_box(player, 2)            # change box (IndexError if it does not exist)
center.withdraw(player, box, 0)         # take out slot 0
```

`open_pc` picks the current box if it has room, otherwise the first one after it that does (going around, back to the start). If you want another criterion, replace the `pc_opened` event.

### Items in the PC

When you pick up an item and the bag is full it is not lost: it goes into the **PC item storage** (`player.pc_items`, a `Bag` that is saved with the game).

```python
where = center.receive_item(player, "potion", 3)

if where == pokelib.ItemDestination.BAG:
    ...    # in the bag
elif where == pokelib.ItemDestination.PC:
    ...    # bag full: in the PC
else:
    ...    # it fits nowhere

if player.pc_items.count("potion") > 0:
    ...    # show it in the PC menu
```

To bring an item back to the bag use the `Bag` methods (`pc_items.remove`, `bag.add`).

## Story flags

A flag is a "did it happen yes/no" saved with the game. First you declare them in `flags` of `world.json`, then:

```python
game.story.set(player, "has_starter")
game.story.has(player, "has_starter")
game.story.clear(player, "has_starter")
```

Their strength is in the data: `requires` closes doors, exits, trainers, events and quests until the conditions hold. `!` means "not yet".

```json
{
  "building": "marlow_hall",
  "x": 22,
  "y": 3,
  "requires": ["beat_flint"]
}
{
  "x": 0,
  "y": 15,
  "toMap": "route_1",
  "toX": 46,
  "toY": 8,
  "requires": ["has_starter", "!met_rival"]
}
```

The library creates a few by itself, usable in every `requires`: `defeated:<trainer>`, `event:<event>`, `descriptive:<scene>`.

## People and items on the ground

In a map file:

```json
"talkers": [
  {
    "id": "hiker",
    "text": "talk.route_1.hiker",
    "x": 4,
    "y": 8,
    "setsFlags": []
  }
],
"pickups": [
  {
    "id": "potion_1",
    "item": "potion",
    "quantity": 1,
    "x": 2,
    "y": 2
  }
]
```

When the player presses "action":

```python
found = game.interactions.interact(player)

if found.kind == pokelib.InteractionKind.TALK:
    game.localization.text(found.text_key)
elif found.kind == pokelib.InteractionKind.PICKUP:
    ...    # it is already in the bag
elif found.kind == pokelib.InteractionKind.PICKUP_TO_PC:
    ...    # bag full: it ended up in the PC
elif found.kind == pokelib.InteractionKind.PICKUP_BAG_FULL:
    ...    # bag full, it stays there
elif found.kind == pokelib.InteractionKind.EVENT:
    game.events.run(player, found.event_id)
else:
    ...
```

## Trainers on the map

```json
"trainers": [
  {
    "trainer": "leader_flint",
    "x": 8,
    "y": 3,
    "facing": "down",
    "sight": 6,
    "setsFlags": ["beat_flint"],
    "badge": "boulder"
  }
]
```

The trainer looks ahead up to `sight` squares; walls and other obstacles block the view.

```python
challenges = game.trainer_encounters
trainer_id = challenges.spotter(player)    # someone has seen you

if trainer_id:
    outcome = challenges.challenge(player, trainer_id, controller, observer)
    game.defeat.resolve(player, outcome)
```

If you win, `challenge` records the victory, sets the flags and hands over the badge: the gym is done. The badge fires `badge_earned`, which also raises the player's **obedience level**: the value is `"obedienceLevel"` in the gym leader's JSON (for example 20 for Flint). To challenge someone by talking to them, use `can_challenge(player, id)`. In frame-based games use [`battle_sessions.trainer`](06-battles.md#battles-in-a-frame-based-game).

### Gyms and the Pokémon League

The test world in `tests/data/` (not `data/`, which has no game content) has a complete circuit, all in JSON that you can copy and change:

| Where | What |
|---|---|
| Marlow | Flint (rock, `boulder`) and Vera (psychic, `mind`) |
| Harbor Town | Marina (water, `cascade`) and Volt (electric, `spark`) |
| Cinder Town | Ember (fire, `flame`) and Venom (poison, `toxin`) |
| Verdant Town | Flora (grass, `leaf`) and Gale (flying, `feather`), and the **Pokémon League** |

A gym is a building with an interior map and its gym leader placed with `sets_flags` (`beat_<name>`) and `badge`, like Flint above. The badge names are texts under `badge.<id>`.

The League is a building that requires the eight `beat_*` flags (`requires` on its placement in `verdant`). Inside, `league_inside` is a tall room made of five chambers: four members of the Elite Four (`elite_nyx`, `elite_brann`, `elite_selene`, `elite_ignis`) and the champion `champion_aurelio`. Every chamber is closed by `exits` that require the flag of the trainer inside it, so no battle can be avoided:

```json
"exits": [
  {
    "x": 8,
    "y": 20,
    "toMap": "league_inside",
    "toX": 8,
    "toY": 19,
    "requires": ["beat_nyx"]
  }
]
```

Beating the champion sets `league_champion` and opens the last hall, where a step event runs `hall_of_fame` (the `champion` badge, 20000 coins, the `hall_of_fame` flag). Replace that event to do your own ceremony.

## Events

An event is "something that happens". You put it on the map:

```json
"events": [
  {
    "event": "choose_starter",
    "x": 5,
    "y": 6,
    "trigger": "step",
    "requires": ["!has_starter"]
  },
  {
    "event": "notice_board",
    "x": 9,
    "y": 2,
    "trigger": "interact",
    "once": false
  }
]
```

`step` fires by walking onto it, `interact` by pressing action in front of it. `once` (normally true) makes it happen only one time.

### Writing an event

An event is a small class: an id and a `run`.

```python
class ChooseStarter(pokelib.GameEvent):
    def id(self):
        return "choose_starter"

    def run(self, context):
        context.player.receive_pokemon(context.game.pokemon_factory.create("charmander", 5))
        context.game.story.set(context.player, "has_starter")


# once, at startup
game.events.add(ChooseStarter())
```

Inside `run` you have the whole game (`c.game`) and the player (`c.player`). How events are written, replaced and combined is explained in [chapter 2](02-events.md).

```python
events = game.events

event_id = events.on_step(player)

if event_id:
    events.run(player, event_id)

event_id = events.on_interact(player)

if event_id:
    events.run(player, event_id)

for event_id in events.missing():
    ...    # the map uses it but you have not written it
```

The sentence to show is the key `event.<id>`, which you get with `events.text_key(id)`.

### The ready-made events

Besides your own there are the 46 standard ones, for victories, purchases, healing, steps and more: the list is in [chapter 2](02-events.md#which-moments-exist).

## Quests

```json
{
  "id": "first_steps",
  "nameKey": "quest.name.first_steps",
  "objectives": [
    {
      "id": "get_starter",
      "requires": ["has_starter"]
    },
    {
      "id": "beat_flint",
      "requires": ["beat_flint"]
    }
  ],
  "rewards": {
    "money": 500,
    "items": [
      { "item": "potion", "quantity": 3 }
    ]
  }
}
```

The objectives are flags: you do not have to update anything by hand. A `requires` on the quest decides when it is available.

```python
quests = game.quests
quests.start(player, "first_steps")

for objective in quests.objectives(player, "first_steps"):
    ...    # objective.text_key, objective.done

if quests.status(player, "first_steps") == pokelib.QuestStatus.COMPLETABLE:
    quests.complete(player, "first_steps")    # hands over the rewards
```

`available`, `active` and `completed` fill the journal. `advance(player)` starts and completes by itself everything it can, and tells you what happened.

## Scenes that freeze the world

For the introduction, the Hall of Fame, a cutscene: an `DescriptiveEvent`. While it is active the player does not move, and **you decide when to run the code** (after a fade, for example).

```python
class Introduction(pokelib.DescriptiveEvent):
    def id(self):
        return "intro"

    def prepare(self, context):
        # what follows
        context.events.then("first_gift")

    def run(self, context):
        ...    # your scene


scenes = game.descriptive_events
scenes.add(Introduction())

scenes.start(player, "intro")    # prepare(): world frozen
scenes.execute(player)           # run() and finish()

if scenes.has_next():
    scenes.start_next(player)
```

The queued event (`first_gift`) must also be added with `add`. `frozen` tells you whether to block the controls, `has_run` whether the scene has already happened, `cancel()` cancels everything.

Examples: `shop_service_example`, `center_service_example`, `story_service_example`, `interaction_example`, `trainer_encounter_example`, `event_service_example`, `quest_example`, `descriptive_event_example`.

Next: [12. The game loop](12-game-loop.md)
