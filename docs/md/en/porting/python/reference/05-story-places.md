# 5. Story and places

[Italiano](../../../../it/porting/python/reference/05-story-places.md) · [← Reference](00-index.md)

Guide chapter: [People, places and story](../guide/11-places-and-people.md).

**On this page**

| Entry | What it is for |
|---|---|
| [StoryService: `story`](#storyservice-story) | Story flags |
| [QuestService: `quests`](#questservice-quests) | Quests and rewards |
| [EventService: `events`](#eventservice-events) | Registers, replaces and runs events |
| [DescriptiveEventService: `descriptive_events`](#descriptiveeventservice-descriptive_events) | Scenes that freeze the world |
| [ShopService: `shops`](#shopservice-shops) | Buying and selling |
| [CenterService: `center`](#centerservice-center) | Pokémon Center and PC |
| [DefeatService: `defeat`](#defeatservice-defeat) | What happens when you lose |
| [TrainerEncounterService: `trainer_encounters`](#trainerencounterservice-trainer_encounters) | Trainers on the map |

## StoryService: `story`

### Methods

| Method | Does |
|---|---|
| `has`, `set`, `clear` | a flag |
| `satisfied(player, requirements)` | all true; `!flag` means "not yet" |
| `defeated_flag(trainerId)` | the name of the victory flag |

`set` and `clear` accept only flags declared in `config/world.json`. A new flag runs `story_flag_set`.

### Example

```python
if not game.story.satisfied(player, {"!hall_of_fame"}):
    "You are the champion\n"
```

### What you can do with it

Blocked roads, closed doors, dialogues that change.

### Replace

No.

### Used by the library in

World, interactions, events, quests, trainers.

## QuestService: `quests`

### Methods

| Method | Does |
|---|---|
| `status(player, id)` | `Unavailable`, `Available`, `Active`, `Completable`, `Completed` |
| `objectives(player, id)` | the objectives and whether they are done |
| `start`, `complete` | by hand: they check, then fire the event |
| `mark_started`, `grant_rewards` | pure actions, used by the `quest_started` and `quest_completed` events: they mark the quest and hand over the rewards (money, items, flags) |
| `available`, `active`, `completed` | lists |
| `advance(player)` | starts and completes everything possible |

It runs `quest_started` and `quest_completed`. A reward that does not fit in the bag ends up in `not_given`.

### Example

```python
progress = game.quests.advance(player)

for quest_id in game.quests.active(player):
    for objective in game.quests.objectives(player, quest_id):
        mark = "[x] " if objective.done else "[ ] "

        print(mark + game.localization.text(objective.text_key))
```

### What you can do with it

A quest journal, notifications. Without `advance` you can have an NPC accept them by hand.

### Replace

The quests are in `quests/*.json`. `complete` checks that it is possible, then the rewards are handed over by the `quest_completed` event: replace it for different rewards. If you replace it and want to keep the standard rewards, call `quests.grant_rewards(player, id)`: it hands over the rewards and sets the `quest:<id>:completed` flag.

### Used by the library in

Nobody. A wrapper is enough.

## EventService: `events`

### Methods

| Method | Does |
|---|---|
| `add(event)` | registers; error if the id already exists |
| `replace(event)` | registers or replaces |
| `has`, `missing()` | `missing` lists the events used by the maps and not registered |
| `run(player, id, subject, index)` or `run(player, id, EventPayload)` | runs; error if the id does not exist |
| `on_step`, `on_interact` | which map event fires |
| `has_run`, `text_key` | whether it already happened, and the text key |
| `add_observer(function)`, `remove_observer(handle)` | listens to **every** event, even the empty ones. The function receives an `EventNotice` (`id`, `subject`, `index`, `amount`) and the player, **after** the event has done its part. It runs on the thread that fired the event |

**Replacing an event:** `replace`. See [events](07-events.md).

### Example

```python
for id in game.events.missing():
    print(f"Missing event {id}")
```

### Used by the library in

Almost all the services. The service cannot be replaced, the single events can.

## DescriptiveEventService: `descriptive_events`

Scenes that freeze the world, in two steps.

### Methods

| Method | Does |
|---|---|
| `add(scene)` | registers; it cannot be replaced |
| `start(player, id)` | calls `prepare` |
| `execute(player)` | calls `run` then `finish` |
| `then(id)`, `has_next`, `start_next` | chain of scenes |
| `cancel()` | cancels everything |
| `active`, `phase`, `frozen`, `has_run` | state |

### Example

```python
class Intro(pokelib.DescriptiveEvent):
    def id(self):
        return "intro"

    def run(self, context):
        context.player.add_money(100)
```

```python
game.descriptive_events.add(Intro())
game.descriptive_events.start(player, "intro")
game.descriptive_events.execute(player)
```

Between `start` and `execute` the world is frozen: you show the scene at your leisure.

### Used by the library in

`world`, to block movement.

## ShopService: `shops`

### Methods

| Method | Does |
|---|---|
| `shop_here(player)` | the shop of the building you are in |
| `sell_price(item)` | selling price |
| `can_buy`, `buy`, `can_sell`, `sell` | return a `TradeResult` |
| `settle_purchase`, `settle_sale` | pure actions: they move money and items, without checks or events |

`buy` and `sell` check, then the exchange of money and items is done by the `shop_bought` and `shop_sold` events, which call `settle_purchase` and `settle_sale`. So an event of yours can do "the standard job and then something else" by calling exactly those.

### Example

```python
shop = game.shops.shop_here(player)

if shop:
    for entry in shop.stock:
        print(entry.item_id, entry.price)

if game.shops.buy(player, "potion", 3) == pokelib.TradeResult.NOT_ENOUGH_MONEY:
    print("Not enough money")
```

### Replace

Wares and prices in `shops/*.json`, selling percentage in `config/world.json`. The exchange is changed by replacing `shop_bought` and `shop_sold`. To forbid an action use the [wrapper](00-index.md#the-wrapper).

For example, half price on day 0 of the game, saved in a flag:

```python
class Discount(pokelib.GameEvent):
    def id(self):
        return "shop_bought"

    def run(self, context):
        shop = context.game.shops.shop_here(context.player)

        if not shop:
            return

        for entry in shop.stock:
            if entry.item_id == context.subject:
                price = entry.price * context.amount

                if context.player.has_flag("sale"):
                    price //= 2

                context.player.spend_money(price)
                context.player.bag.add(context.subject, context.amount)
```

```python
game.events.replace(Discount())
player.set_flag("sale")
```

### Used by the library in

Nobody. A wrapper is enough.

## CenterService: `center`

It has **three levels** of methods, like every service ([explanation](../guide/00-concepts.md#3-services-two-levels)).

### Methods

| Level | Methods | They do |
|---|---|---|
| checks | `can_heal`, `can_use_pc` | tell whether you are in a building with that service |
| entry points | `heal`, `open_pc`, `deposit`, `withdraw` | check and **fire the event** |
| pure actions | `restore`, `store`, `fetch`, `open_storage`, `select_box` | act, without checks or events |
| reads | `current_box`, `box_contents` | no change |
| items | `receive_item` | puts an item in the bag or in the PC |

| Entry point | Event | Action it runs |
|---|---|---|
| `heal` | `center_healed` | `restore`: heals the party and remembers the Center |
| `open_pc` | `pc_opened` | `open_storage`: picks the box with room (the current one, then the next) |
| `deposit(player, partyIndex)` | `pc_deposit` | `store`: moves the Pokémon into a box |
| `withdraw(player, box, slot)` | `pc_withdraw` | `fetch`: moves the Pokémon from the box to the party |

`receive_item(player, item, quantity)` returns an `ItemDestination`: `Bag` (in the bag), `Pc` (in the `player.pc_items` storage, because the bag was full) or `None` (it fitted nowhere). It is what the `item_found` event does.

To draw the PC: `box_contents(player, box)` gives a `list[PcSlotView]` with `slot`, `species_id`, `nickname` and `level` of every occupied slot; `current_box` says which box is open and `select_box` changes it (`IndexError` if it does not exist).

### Example

```python
if game.center.can_heal(player):
    game.center.heal(player)
if game.center.can_use_pc(player):
    game.center.open_pc(player)
    box = game.center.current_box(player)
    for slot in game.center.box_contents(player, box):
        print(f"{slot.slot}: {slot.nickname} Lv.{slot.level}")
    game.center.withdraw(player, box, 0)
```

### Replace

`heal`, `deposit` and `withdraw` check the room, then the event acts. Replace `center_healed` for a paid healing, `pc_deposit` or `pc_withdraw` for rules on the PC, `pc_opened` to pick another box on opening, `item_found` for another destination of items. In `pc_withdraw`, `index` is the box and `amount` the slot. Which buildings heal is decided in `buildings/*.json`.

### Used by the library in

Exploration (`view().can_heal`) and the `item_found` event.

## DefeatService: `defeat`

`resolve(player, outcome)` acts only if you lost. `handle_defeat(player)` always acts. Both run the `defeat` event and tell you how much you lost and where you are.

### Example

```python
defeat = game.defeat.resolve(player, pokelib.BattleOutcome.LOST)
if defeat:
    print(defeat.money_lost)
```

### Replace

Percentage, maximum and destination in `config/world.json`. For other rules replace the `defeat` event.

### Used by the library in

Nobody. A wrapper is enough.

## TrainerEncounterService: `trainer_encounters`

### Methods

| Method | Does |
|---|---|
| `spotter(player)` | who sees you |
| `is_active`, `defeated`, `can_challenge` | state |
| `challenge(player, id, controller, observer)` | battle, with `trainer_challenged` and `victory` |

### Example

```python
automatic = game.battle_ais.create_controller("greedy")
id = game.trainer_encounters.spotter(player)
if id:
    game.trainer_encounters.challenge(player, id, automatic)
```

### Replace

Position, sight, badge and flags are in the map. To change what happens after the victory replace `victory`.

### Used by the library in

Exploration and battle sessions.
