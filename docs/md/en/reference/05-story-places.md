# 5. Story and places

[Italiano](../../it/reference/05-story-places.md) · [← Reference](00-index.md)

Guide chapter: [People, places and story](../guide/11-places-and-people.md).

**On this page**

| Entry | What it is for |
|---|---|
| [IStoryService: `story()`](#istoryservice-story) | Story flags |
| [IQuestService: `quests()`](#iquestservice-quests) | Quests and rewards |
| [IEventService: `events()`](#ieventservice-events) | Registers, replaces and runs events |
| [IDescriptiveEventService: `descriptiveEvents()`](#idescriptiveeventservice-descriptiveevents) | Scenes that freeze the world |
| [IShopService: `shops()`](#ishopservice-shops) | Buying and selling |
| [ICenterService: `center()`](#icenterservice-center) | Pokémon Center and PC |
| [IDefeatService: `defeat()`](#idefeatservice-defeat) | What happens when you lose |
| [ITrainerEncounterService: `trainerEncounters()`](#itrainerencounterservice-trainerencounters) | Trainers on the map |

## IStoryService: `story()`

### Methods

| Method | Does |
|---|---|
| `has`, `set`, `clear` | a flag |
| `satisfied(player, requirements)` | all true; `!flag` means "not yet" |
| `defeatedFlag(trainerId)` | the name of the victory flag |

`set` and `clear` accept only flags declared in `config/world.json`. A new flag runs `story_flag_set`.

### Declaration

```cpp
class IStoryService {
public:
    bool has(const Player& player, std::string_view flag) const;
    void set(Player& player, std::string_view flag) const;
    void clear(Player& player, std::string_view flag) const;

    bool satisfied(const Player& player, const std::vector<std::string>& requirements) const;

    std::string defeatedFlag(std::string_view trainerId) const;
};
```

### Example

```cpp
if (!game.story().satisfied(player, {"!hall_of_fame"}))
    std::cout << "You are the champion\n";
```

### What you can do with it

Blocked roads, closed doors, dialogues that change.

### Replace

No.

### Used by the library in

World, interactions, events, quests, trainers.

## IQuestService: `quests()`

### Methods

| Method | Does |
|---|---|
| `status(player, id)` | `Unavailable`, `Available`, `Active`, `Completable`, `Completed` |
| `objectives(player, id)` | the objectives and whether they are done |
| `start`, `complete` | by hand: they check, then fire the event |
| `markStarted`, `grantRewards` | pure actions, used by the `quest_started` and `quest_completed` events: they mark the quest and hand over the rewards (money, items, flags) |
| `available`, `active`, `completed` | lists |
| `advance(player)` | starts and completes everything possible |

It runs `quest_started` and `quest_completed`. A reward that does not fit in the bag ends up in `notGiven`.

### Declaration

```cpp
enum class QuestStatus { Unavailable, Available, Active, Completable, Completed };

struct ObjectiveState {
    std::string id;
    std::string textKey;
    bool done = false;
};

struct QuestReward {
    int money = 0;
    std::vector<QuestItemReward> items;
    std::vector<QuestItemReward> notGiven;
};

struct CompletedQuest {
    std::string id;
    QuestReward reward;
};

struct QuestProgress {
    std::vector<std::string> started;
    std::vector<CompletedQuest> completed;

    bool empty() const noexcept {
        return started.empty() && completed.empty();
    }
};

class IQuestService {
public:
    QuestStatus status(const Player& player, std::string_view questId) const;
    std::vector<ObjectiveState> objectives(const Player& player,
                                           std::string_view questId) const;

    void start(Player& player, std::string_view questId) const;
    QuestReward complete(Player& player, std::string_view questId) const;
    void markStarted(Player& player, std::string_view questId) const;
    void grantRewards(Player& player, std::string_view questId) const;

    std::vector<std::string> available(const Player& player) const;
    std::vector<std::string> active(const Player& player) const;
    std::vector<std::string> completed(const Player& player) const;

    QuestProgress advance(Player& player) const;
};
```

### Example

```cpp
QuestProgress progress = game.quests().advance(player);
for (const std::string& id : game.quests().active(player))
    for (const ObjectiveState& objective : game.quests().objectives(player, id))
        std::cout << (objective.done ? "[x] " : "[ ] ")
                  << game.localization().text(objective.textKey) << "\n";
```

### What you can do with it

A quest journal, notifications. Without `advance` you can have an NPC accept them by hand.

### Replace

The quests are in `quests/*.json`. `complete` checks that it is possible, then the rewards are handed over by the `quest_completed` event: replace it for different rewards. If you replace it and want to keep the standard rewards, call `quests().grantRewards(player, id)`: it hands over the rewards and sets the `quest:<id>:completed` flag.

### Used by the library in

Nobody. A wrapper is enough.

## IEventService: `events()`

### Methods

| Method | Does |
|---|---|
| `add(event)` | registers; error if the id already exists |
| `replace(event)` | registers or replaces |
| `has`, `missing()` | `missing` lists the events used by the maps and not registered |
| `run(player, id, subject, index)` or `run(player, id, EventPayload)` | runs; error if the id does not exist |
| `onStep`, `onInteract` | which map event fires |
| `hasRun`, `textKey` | whether it already happened, and the text key |
| `addObserver(function)`, `removeObserver(handle)` | listens to **every** event, even the empty ones. The function receives an `EventNotice` (`id`, `subject`, `index`, `amount`) and the player, **after** the event has done its part. It runs on the thread that fired the event |

**Replacing an event:** `replace`. See [events](07-events.md).

### Declaration

```cpp
struct EventNotice {
    std::string id;
    std::string subject;
    std::size_t index = kNoPartyIndex;
    int amount = 0;
};

using EventObserver = std::function<void(const EventNotice&, const Player&)>;

class IEventService {
public:
    void add(std::unique_ptr<IGameEvent> event);
    void replace(std::unique_ptr<IGameEvent> event);
    bool has(std::string_view eventId) const;
    std::vector<std::string> missing() const;

    std::optional<std::string> onStep(const Player& player) const;
    std::optional<std::string> onInteract(const Player& player, Direction direction) const;

    std::optional<std::string> onInteract(const Player& player) const;

    void run(Player& player, std::string_view eventId, EventPayload payload);
    void run(Player& player, std::string_view eventId);
    void run(Player& player, std::string_view eventId, std::string subject);
    void run(Player& player, std::string_view eventId, std::string subject, std::size_t index);
    std::string textKey(std::string_view eventId) const;
    int addObserver(EventObserver observer);
    void removeObserver(int handle);
    bool hasRun(const Player& player, std::string_view eventId) const;
};
```

### Example

```cpp
for (const std::string& id : game.events().missing())
    std::cout << "Missing event " << id << "\n";
```

### Used by the library in

Almost all the services. The service cannot be replaced, the single events can.

## IDescriptiveEventService: `descriptiveEvents()`

Scenes that freeze the world, in two steps.

### Methods

| Method | Does |
|---|---|
| `add(scene)` | registers; it cannot be replaced |
| `start(player, id)` | calls `prepare` |
| `execute(player)` | calls `run` then `finish` |
| `then(id)`, `hasNext`, `startNext` | chain of scenes |
| `cancel()` | cancels everything |
| `active()`, `phase()`, `frozen()`, `hasRun` | state |

### Declaration

```cpp
enum class DescriptivePhase { Idle, Prepared };

class IDescriptiveEventService {
public:
    void add(std::unique_ptr<IDescriptiveEvent> event);
    bool has(std::string_view eventId) const;

    void start(Player& player, std::string_view eventId);
    void execute(Player& player);
    void cancel();

    void then(std::string_view eventId);
    bool hasNext() const;
    void startNext(Player& player);

    DescriptivePhase phase() const;
    std::optional<std::string> active() const;
    bool frozen() const;

    bool hasRun(const Player& player, std::string_view eventId) const;
};
```

### Example

```cpp
class Intro final : public IDescriptiveEvent {
public:
    std::string id() const override {
        return "intro";
    }

    void run(DescriptiveContext& context) override {
        context.player.addMoney(100);
    }
};
```

```cpp
game.descriptiveEvents().add(std::make_unique<Intro>());
game.descriptiveEvents().start(player, "intro");
game.descriptiveEvents().execute(player);
```

Between `start` and `execute` the world is frozen: you show the scene at your leisure.

### Used by the library in

`world()`, to block movement.

## IShopService: `shops()`

### Methods

| Method | Does |
|---|---|
| `shopHere(player)` | the shop of the building you are in |
| `sellPrice(item)` | selling price |
| `canBuy`, `buy`, `canSell`, `sell` | return a `TradeResult` |
| `settlePurchase`, `settleSale` | pure actions: they move money and items, without checks or events |

`buy` and `sell` check, then the exchange of money and items is done by the `shop_bought` and `shop_sold` events, which call `settlePurchase` and `settleSale`. So an event of yours can do "the standard job and then something else" by calling exactly those.

### Declaration

```cpp
enum class TradeResult {
    Ok,
    NotHere,
    NotInStock,
    NotEnoughMoney,
    BagFull,
    NotSellable,
    NotInBag,
    InvalidQuantity
};

class IShopService {
public:
    OptionalRef<const ShopData> shopHere(const Player& player) const;

    int sellPrice(std::string_view itemId) const;

    TradeResult canBuy(const Player& player, std::string_view itemId, int quantity) const;
    TradeResult buy(Player& player, std::string_view itemId, int quantity) const;

    TradeResult canSell(const Player& player, std::string_view itemId, int quantity) const;
    TradeResult sell(Player& player, std::string_view itemId, int quantity) const;
    void settlePurchase(Player& player, std::string_view itemId, int quantity) const;
    void settleSale(Player& player, std::string_view itemId, int quantity) const;
};
```

### Example

```cpp
if (auto shop = game.shops().shopHere(player))
    for (const ShopEntry& entry : shop->get().stock)
        std::cout << entry.itemId << " " << entry.price << "\n";
if (game.shops().buy(player, "potion", 3) == TradeResult::NotEnoughMoney)
    std::cout << "Not enough money\n";
```

### Replace

Wares and prices in `shops/*.json`, selling percentage in `config/world.json`. The exchange is changed by replacing `shop_bought` and `shop_sold`. To forbid an action use the [wrapper](00-index.md#the-wrapper).

For example, half price on day 0 of the game, saved in a flag:

```cpp
class Discount final : public IGameEvent {
public:
    std::string id() const override {
        return ShopBoughtEvent::kId;
    }

    void run(EventContext& context) override {
        const auto shop = context.game.shops().shopHere(context.player);
        if (!shop)
            return;
        for (const ShopEntry& entry : shop->get().stock)
            if (entry.itemId == context.subject) {
                const int price = entry.price * context.amount;
                context.player.spendMoney(context.player.hasFlag("sale") ? price / 2 : price);
                context.player.bag().add(context.subject, context.amount);
            }
    }
};
```

```cpp
game.events().replace(std::make_unique<Discount>());
player.setFlag("sale");
```

### Used by the library in

Nobody. A wrapper is enough.

## ICenterService: `center()`

It has **three levels** of methods, like every service ([explanation](../guide/00-concepts.md#3-services-two-levels)).

### Methods

| Level | Methods | They do |
|---|---|---|
| checks | `canHeal`, `canUsePc` | tell whether you are in a building with that service |
| entry points | `heal`, `openPc`, `deposit`, `withdraw` | check and **fire the event** |
| pure actions | `restore`, `store`, `fetch`, `openStorage`, `selectBox` | act, without checks or events |
| reads | `currentBox`, `boxContents` | no change |
| items | `receiveItem` | puts an item in the bag or in the PC |

| Entry point | Event | Action it runs |
|---|---|---|
| `heal` | `center_healed` | `restore`: heals the party and remembers the Center |
| `openPc` | `pc_opened` | `openStorage`: picks the box with room (the current one, then the next) |
| `deposit(player, partyIndex)` | `pc_deposit` | `store`: moves the Pokémon into a box |
| `withdraw(player, box, slot)` | `pc_withdraw` | `fetch`: moves the Pokémon from the box to the party |

`receiveItem(player, item, quantity)` returns an `ItemDestination`: `Bag` (in the bag), `Pc` (in the `player.pcItems()` storage, because the bag was full) or `None` (it fitted nowhere). It is what the `item_found` event does.

To draw the PC: `boxContents(player, box)` gives a `std::vector<PcSlotView>` with `slot`, `speciesId`, `nickname` and `level` of every occupied slot; `currentBox` says which box is open and `selectBox` changes it (`std::out_of_range` if it does not exist).

### Declaration

```cpp
class ICenterService {
public:
    bool canHeal(const Player& player) const;
    void heal(Player& player) const;

    bool canUsePc(const Player& player) const;
    void openPc(Player& player) const;
    bool deposit(Player& player, std::size_t partyIndex) const;
    bool withdraw(Player& player, std::size_t box, std::size_t slot) const;

    void restore(Player& player) const;
    bool store(Player& player, std::size_t partyIndex) const;
    bool fetch(Player& player, std::size_t box, std::size_t slot) const;
    std::size_t currentBox(const Player& player) const;
    void selectBox(Player& player, std::size_t box) const;
    std::vector<PcSlotView> boxContents(const Player& player, std::size_t box) const;
    void openStorage(Player& player) const;
    ItemDestination receiveItem(Player& player, std::string_view itemId, int quantity) const;
};
```

### Example

```cpp
if (game.center().canHeal(player))
    game.center().heal(player);
if (game.center().canUsePc(player)) {
    game.center().openPc(player);
    const std::size_t box = game.center().currentBox(player);
    for (const PcSlotView& slot : game.center().boxContents(player, box))
        std::cout << slot.slot << ": " << slot.nickname << " Lv." << slot.level << "\n";
    game.center().withdraw(player, box, 0);
}
```

### Replace

`heal`, `deposit` and `withdraw` check the room, then the event acts. Replace `center_healed` for a paid healing, `pc_deposit` or `pc_withdraw` for rules on the PC, `pc_opened` to pick another box on opening, `item_found` for another destination of items. In `pc_withdraw`, `index` is the box and `amount` the slot. Which buildings heal is decided in `buildings/*.json`.

### Used by the library in

Exploration (`view().canHeal`) and the `item_found` event.

## IDefeatService: `defeat()`

`resolve(player, outcome)` acts only if you lost. `handleDefeat(player)` always acts. Both run the `defeat` event and tell you how much you lost and where you are.

### Declaration

```cpp
struct DefeatResult {
    int moneyLost = 0;
    Location destination;
    bool atLastCenter = false;
};

class IDefeatService {
public:
    DefeatResult handleDefeat(Player& player) const;
    std::optional<DefeatResult> resolve(Player& player, BattleOutcome outcome) const;
};
```

### Example

```cpp
if (auto defeat = game.defeat().resolve(player, BattleOutcome::Lost))
    std::cout << defeat->moneyLost << "\n";
```

### Replace

Percentage, maximum and destination in `config/world.json`. For other rules replace the `defeat` event.

### Used by the library in

Nobody. A wrapper is enough.

## ITrainerEncounterService: `trainerEncounters()`

### Methods

| Method | Does |
|---|---|
| `spotter(player)` | who sees you |
| `isActive`, `defeated`, `canChallenge` | state |
| `challenge(player, id, controller, observer)` | battle, with `trainer_challenged` and `victory` |

### Declaration

```cpp
class ITrainerEncounterService {
public:
    bool isActive(const Player& player, const TrainerPlacement& placement) const;
    bool defeated(const Player& player, std::string_view trainerId) const;

    std::optional<std::string> spotter(const Player& player) const;

    bool canChallenge(const Player& player, std::string_view trainerId) const;
    BattleOutcome challenge(Player& player, std::string_view trainerId,
                            IBattleController& controller, IBattleObserver& observer) const;
    BattleOutcome challenge(Player& player, std::string_view trainerId,
                            IBattleController& controller) const;
};
```

### Example

```cpp
auto automatic = createAiController(game.battleAis().create("greedy"));
if (auto id = game.trainerEncounters().spotter(player))
    game.trainerEncounters().challenge(player, *id, *automatic);
```

### Replace

Position, sight, badge and flags are in the map. To change what happens after the victory replace `victory`.

### Used by the library in

Exploration and battle sessions.
