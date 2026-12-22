# 11. People, places and story

[Italiano](../../it/guide/11-places-and-people.md) · [Index](../00-index.md)

This is where the map comes to life. Everything hooks into maps and buildings; your game shows the menus.

## In short

| I want to... | I use |
|---|---|
| buy | `shops().buy(player, "potion", 3)` |
| heal | `center().heal(player)` |
| know who sees you | `trainerEncounters().spotter(player)` |
| record a fact | `story().set(player, "has_starter")` |
| manage quests | `quests().advance(player)` |
| talk and pick things up | `interactions().interact(player)` |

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

```cpp
auto& shops = game->shops();
if (auto shop = shops.shopHere(player)) {
    for (const auto& entry : shop->get().stock) {
        /* entry.itemId, entry.price */
    }
    const pokelib::TradeResult result = shops.buy(player, "potion", 3);
    shops.sell(player, "potion", 1);
}
```

`buy` and `sell` answer `Ok` or the reason for the no: `NotHere`, `NotInStock`, `NotEnoughMoney`, `BagFull`, `NotSellable`, `NotInBag`, `InvalidQuantity`. `canBuy`, `canSell` and `sellPrice` are for the menu. Items are sold at `sellPercent` of the price (50%).

## Pokémon Center and PC

A building offers services: `"services": ["heal", "pc"]`.

```cpp
auto& center = game->center();
if (center.canHeal(player))
    center.heal(player);
if (center.canUsePc(player)) {
    center.deposit(player, 1);       // from the party to the PC
    center.withdraw(player, 0, 0);   // box, slot
}
```

Whoever heals here will remember this Center in case of defeat.

### Opening the PC and browsing the boxes

For the PC menu you do not need to touch the model: the service already has the operations.

```cpp
center.openPc(player);                               // pc_opened event: picks the box with room
const std::size_t box = center.currentBox(player);   // which box is open
for (const pokelib::PcSlotView& view : center.boxContents(player, box))
    std::cout << view.slot << ": " << view.nickname << " (" << view.speciesId << ") Lv."
              << view.level << '\n';
center.selectBox(player, 2);       // change box (std::out_of_range if it does not exist)
center.withdraw(player, box, 0);   // take out slot 0
```

`openPc` picks the current box if it has room, otherwise the first one after it that does (going around, back to the start). If you want another criterion, replace the `pc_opened` event.

### Items in the PC

When you pick up an item and the bag is full it is not lost: it goes into the **PC item storage** (`player.pcItems()`, a `Bag` that is saved with the game).

```cpp
switch (center.receiveItem(player, "potion", 3)) {
    case pokelib::ItemDestination::Bag:
        break;   // in the bag
    case pokelib::ItemDestination::Pc:
        break;   // bag full: in the PC
    case pokelib::ItemDestination::None:
        break;   // it fits nowhere
}

if (player.pcItems().count("potion") > 0) {
    /* show it in the PC menu */
}
```

To bring an item back to the bag use the `Bag` methods (`pcItems().remove`, `bag().add`).

## Story flags

A flag is a "did it happen yes/no" saved with the game. First you declare them in `flags` of `world.json`, then:

```cpp
game->story().set(player, "has_starter");
game->story().has(player, "has_starter");
game->story().clear(player, "has_starter");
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

```cpp
const auto found = game->interactions().interact(player);

switch (found.kind) {
    case pokelib::InteractionKind::Talk:
        game->localization().text(found.textKey);
        break;
    case pokelib::InteractionKind::Pickup:
        break;   // it is already in the bag
    case pokelib::InteractionKind::PickupToPc:
        break;   // bag full: it ended up in the PC
    case pokelib::InteractionKind::PickupBagFull:
        break;   // bag full, it stays there
    case pokelib::InteractionKind::Event:
        game->events().run(player, found.eventId);
        break;
    case pokelib::InteractionKind::Nothing:
        break;
}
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

```cpp
auto& challenges = game->trainerEncounters();
if (auto id = challenges.spotter(player)) {   // someone has seen you
    const auto outcome = challenges.challenge(player, *id, controller, observer);
    game->defeat().resolve(player, outcome);
}
```

If you win, `challenge` records the victory, sets the flags and hands over the badge: the gym is done. The badge fires `badge_earned`, which also raises the player's **obedience level**: the value is `"obedienceLevel"` in the gym leader's JSON (for example 20 for Flint). To challenge someone by talking to them, use `canChallenge(player, id)`. In frame-based games use [`battleSessions().trainer`](06-battles.md#battles-in-a-frame-based-game).

### Gyms and the Pokémon League

The test world in `tests/data/` (not `data/`, which has no game content) has a complete circuit, all in JSON that you can copy and change:

| Where | What |
|---|---|
| Marlow | Flint (rock, `boulder`) and Vera (psychic, `mind`) |
| Harbor Town | Marina (water, `cascade`) and Volt (electric, `spark`) |
| Cinder Town | Ember (fire, `flame`) and Venom (poison, `toxin`) |
| Verdant Town | Flora (grass, `leaf`) and Gale (flying, `feather`), and the **Pokémon League** |

A gym is a building with an interior map and its gym leader placed with `setsFlags` (`beat_<name>`) and `badge`, like Flint above. The badge names are texts under `badge.<id>`.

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

```cpp
class ChooseStarter final : public pokelib::IGameEvent {
public:
    std::string id() const override {
        return "choose_starter";
    }

    void run(pokelib::EventContext& c) override {
        c.player.receivePokemon(c.game.pokemonFactory().create("charmander", 5));
        c.game.story().set(c.player, "has_starter");
    }
};

game->events().add(std::make_unique<ChooseStarter>());   // once, at startup
```

Inside `run` you have the whole game (`c.game`) and the player (`c.player`). How events are written, replaced and combined is explained in [chapter 2](02-events.md).

```cpp
auto& events = game->events();
if (auto id = events.onStep(player))
    events.run(player, *id);
if (auto id = events.onInteract(player))
    events.run(player, *id);
for (const std::string& id :
     events.missing()) {
         /* the map uses it but you have not written it */
     }
```

The sentence to show is the key `event.<id>`, which you get with `events.textKey(id)`.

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

```cpp
auto& quests = game->quests();
quests.start(player, "first_steps");
for (const auto& t : quests.objectives(player, "first_steps")) {
    /* t.textKey, t.done */
}
if (quests.status(player, "first_steps") == pokelib::QuestStatus::Completable)
    quests.complete(player, "first_steps");   // hands over the rewards
```

`available`, `active` and `completed` fill the journal. `advance(player)` starts and completes by itself everything it can, and tells you what happened.

## Scenes that freeze the world

For the introduction, the Hall of Fame, a cutscene: an `IDescriptiveEvent`. While it is active the player does not move, and **you decide when to run the code** (after a fade, for example).

```cpp
class Introduction final : public pokelib::IDescriptiveEvent {
public:
    std::string id() const override {
        return "intro";
    }

    // what follows
    void prepare(pokelib::DescriptiveContext& c) override {
        c.events.then("first_gift");
    }

    void run(pokelib::DescriptiveContext&) override { /* your scene */ }
};

auto& scenes = game->descriptiveEvents();
scenes.add(std::make_unique<Introduction>());
scenes.start(player, "intro");   // prepare(): world frozen
scenes.execute(player);          // run() and finish()
if (scenes.hasNext())
    scenes.startNext(player);
```

The queued event (`first_gift`) must also be added with `add`. `frozen()` tells you whether to block the controls, `hasRun` whether the scene has already happened, `cancel()` cancels everything.

Examples: `shop_service_example`, `center_service_example`, `story_service_example`, `interaction_example`, `trainer_encounter_example`, `event_service_example`, `quest_example`, `descriptive_event_example`.

Next: [12. The game loop](12-game-loop.md)
