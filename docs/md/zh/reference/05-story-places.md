# 5. 故事和地点

[← 参考](00-index.md) · [Italiano](../../it/reference/05-story-places.md) · [English](../../en/reference/05-story-places.md) · [Français](../../fr/reference/05-story-places.md) · [Español](../../es/reference/05-story-places.md) · [Deutsch](../../de/reference/05-story-places.md) · [日本語](../../ja/reference/05-story-places.md)

指南章节：[人物、地点和故事](../guide/11-places-and-people.md)。

**本页内容**

| 条目 | 用途 |
|---|---|
| [IStoryService: `story()`](#istoryservice-story) | 剧情标记 |
| [IQuestService: `quests()`](#iquestservice-quests) | 任务和奖励 |
| [IEventService: `events()`](#ieventservice-events) | 注册、替换和执行事件 |
| [IDescriptiveEventService: `descriptiveEvents()`](#idescriptiveeventservice-descriptiveevents) | 让世界停下来的场景 |
| [IShopService: `shops()`](#ishopservice-shops) | 购买和出售 |
| [ICenterService: `center()`](#icenterservice-center) | 宝可梦中心和电脑 |
| [IDefeatService: `defeat()`](#idefeatservice-defeat) | 输了会发生什么 |
| [ITrainerEncounterService: `trainerEncounters()`](#itrainerencounterservice-trainerencounters) | 地图上的训练家 |

## IStoryService: `story()`

### 方法

| 方法 | 作用 |
|---|---|
| `has`、`set`、`clear` | 一个标记 |
| `satisfied(player, tiaojian)` | 全部为真；`!flag` 表示「还没有」 |
| `defeatedFlag(xunlianjiaId)` | 胜利标记的名字 |

`set` 和 `clear` 只接受在 `config/world.json` 里声明过的标记。新的标记会执行 `story_flag_set`。

### 声明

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

### 示例

```cpp
if (!game.story().satisfied(player, {"!hall_of_fame"}))
    std::cout << "你是冠军\n";
```

### 你能用它做什么

被挡住的道路、关上的门、会变化的对话。

### 替换

不行。

### 库内部使用者

世界、交互、事件、任务、训练家。

## IQuestService: `quests()`

### 方法

| 方法 | 作用 |
|---|---|
| `status(player, id)` | `Unavailable`、`Available`、`Active`、`Completable`、`Completed` |
| `objectives(player, id)` | 各个目标以及是否完成 |
| `start`、`complete` | 手动：先检查，然后触发事件 |
| `markStarted`、`grantRewards` | 纯动作，供事件 `quest_started` 和 `quest_completed` 使用：标记任务并发放奖励（金钱、道具、标记） |
| `available`、`active`、`completed` | 清单 |
| `advance(player)` | 开始并完成一切可能的任务 |

执行 `quest_started` 和 `quest_completed`。放不进背包的奖励会进入 `notGiven`。

### 声明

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

### 示例

```cpp
QuestProgress progress = game.quests().advance(player);
for (const std::string& id : game.quests().active(player))
    for (const ObjectiveState& objective : game.quests().objectives(player, id))
        std::cout << (objective.done ? "[x] " : "[ ] ")
                  << game.localization().text(objective.textKey) << "\n";
```

### 你能用它做什么

任务日志、通知。如果不用 `advance`，你可以让任务由某个 NPC 手动交给玩家接受。

### 替换

任务在 `quests/*.json` 里。`complete` 检查能不能完成，然后由事件 `quest_completed` 发放奖励：想要不同的奖励就替换它。如果你替换了它又想保留标准奖励，调用 `quests().grantRewards(player, id)`：它发放奖励并设置标记 `quest:<id>:completed`。

### 库内部使用者

无。一个包装器就够了。

## IEventService: `events()`

### 方法

| 方法 | 作用 |
|---|---|
| `add(shijian)` | 注册；如果 id 已存在则报错 |
| `replace(shijian)` | 注册或替换 |
| `has`、`missing()` | `missing` 列出地图用到但没有注册的事件 |
| `run(player, id, zhuti, suoyin)` 或 `run(player, id, EventPayload)` | 执行；如果 id 不存在则报错 |
| `onStep`、`onInteract` | 哪个地图事件会触发 |
| `hasRun`、`textKey` | 是否已经发生过，以及文本的键 |
| `addObserver(hanshu)`、`removeObserver(jubing)` | 监听**每一个**事件，包括空事件。函数收到一个 `EventNotice`（`id`、`subject`、`index`、`amount`）和玩家，在事件完成它那部分**之后**。它运行在触发事件的线程上 |

### 声明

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

### 替换

**替换一个事件：** 用 `replace`。见[事件](07-events.md)。

```cpp
for (const std::string& id : game.events().missing())
    std::cout << "缺少事件 " << id << "\n";
```

### 库内部使用者

几乎所有服务。服务本身不能替换，单个事件可以。

## IDescriptiveEventService: `descriptiveEvents()`

让世界停下来的场景，分两步进行。

### 方法

| 方法 | 作用 |
|---|---|
| `add(changjing)` | 注册；不能替换 |
| `start(player, id)` | 调用 `prepare` |
| `execute(player)` | 调用 `run` 然后 `finish` |
| `then(id)`、`hasNext`、`startNext` | 场景链 |
| `cancel()` | 取消一切 |
| `active()`、`phase()`、`frozen()`、`hasRun` | 状态 |

### 声明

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

### 示例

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

在 `start` 和 `execute` 之间世界是静止的：你可以从容地展示场景。

### 库内部使用者

`world()`，用来阻止移动。

## IShopService: `shops()`

### 方法

| 方法 | 作用 |
|---|---|
| `shopHere(player)` | 你所在建筑的商店 |
| `sellPrice(daoju)` | 出售价 |
| `canBuy`、`buy`、`canSell`、`sell` | 返回一个 `TradeResult` |
| `settlePurchase`、`settleSale` | 纯动作：移动金钱和道具，没有检查也没有事件 |

`buy` 和 `sell` 做检查，然后金钱和物品的交换由事件 `shop_bought` 和 `shop_sold` 完成，它们调用 `settlePurchase` 和 `settleSale`。因此你自己的事件可以直接调用它们，做「标准的工作再加点别的」。

### 声明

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

### 示例

```cpp
if (auto shop = game.shops().shopHere(player))
    for (const ShopEntry& entry : shop->get().stock)
        std::cout << entry.itemId << " " << entry.price << "\n";
if (game.shops().buy(player, "potion", 3) == TradeResult::NotEnoughMoney)
    std::cout << "钱不够\n";
```

### 替换

商品和价格在 `shops/*.json`，出售百分比在 `config/world.json`。要改变交换过程，替换 `shop_bought` 和 `shop_sold`。要禁止某个动作，使用[包装器](00-index.md#包装器)。

例如，在游戏第 0 天半价，保存在一个标记里：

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

### 库内部使用者

无。一个包装器就够了。

## ICenterService: `center()`

和每个服务一样，它有**三个层次**的方法（[说明](../guide/00-concepts.md#3-服务两个层次)）。

### 方法

| 层次 | 方法 | 作用 |
|---|---|---|
| 检查 | `canHeal`、`canUsePc` | 说明你是否在提供该服务的建筑里 |
| 入口 | `heal`、`openPc`、`deposit`、`withdraw` | 做检查并**触发事件** |
| 纯动作 | `restore`、`store`、`fetch`、`openStorage`、`selectBox` | 直接执行，没有检查也没有事件 |
| 读取 | `currentBox`、`boxContents` | 不改变任何东西 |
| 物品 | `receiveItem` | 把一个道具放进背包或电脑 |

| 入口 | 事件 | 它执行的动作 |
|---|---|---|
| `heal` | `center_healed` | `restore`：治疗队伍并记住中心 |
| `openPc` | `pc_opened` | `openStorage`：选择有空位的盒子（当前的，然后是下一个） |
| `deposit(player, duiwuSuoyin)` | `pc_deposit` | `store`：把宝可梦移进一个盒子 |
| `withdraw(player, box, geizi)` | `pc_withdraw` | `fetch`：把宝可梦从盒子移到队伍 |

`receiveItem(player, daoju, shuliang)` 返回一个 `ItemDestination`：`Bag`（在背包里）、`Pc`（在仓库 `player.pcItems()` 里，因为背包满了）或 `None`（哪里都放不下）。事件 `item_found` 做的就是这件事。

要绘制电脑：`boxContents(player, box)` 给出一个 `std::vector<PcSlotView>`，包含每个占用格子的 `slot`、`speciesId`、`nickname` 和 `level`；`currentBox` 说明打开的是哪个盒子，`selectBox` 切换它（不存在则 `std::out_of_range`）。

### 声明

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

### 示例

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

### 替换

`heal`、`deposit` 和 `withdraw` 检查地点，然后由事件执行。想要收费治疗就替换 `center_healed`，想要电脑规则就替换 `pc_deposit` 或 `pc_withdraw`，想在打开时选别的盒子就替换 `pc_opened`，想给物品别的去处就替换 `item_found`。在 `pc_withdraw` 里，`index` 是盒子，`amount` 是格子。哪些建筑能治疗由 `buildings/*.json` 决定。

### 库内部使用者

探索（`view().canHeal`）以及事件 `item_found`。

## IDefeatService: `defeat()`

`resolve(player, jieguo)` 只在你输了时起作用。`handleDefeat(player)` 总是起作用。两者都执行事件 `defeat`，并说明你损失了多少、现在在哪里。

### 声明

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

### 示例

```cpp
if (auto defeat = game.defeat().resolve(player, BattleOutcome::Lost))
    std::cout << defeat->moneyLost << "\n";
```

### 替换

百分比、上限和目的地在 `config/world.json`。要别的规则，就替换事件 `defeat`。

### 库内部使用者

无。一个包装器就够了。

## ITrainerEncounterService: `trainerEncounters()`

### 方法

| 方法 | 作用 |
|---|---|
| `spotter(player)` | 谁看到了你 |
| `isActive`、`defeated`、`canChallenge` | 状态 |
| `challenge(player, id, controller, observer)` | 战斗，带 `trainer_challenged` 和 `victory` |

### 声明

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

### 示例

```cpp
auto automatic = createAiController(game.battleAis().create("greedy"));
if (auto id = game.trainerEncounters().spotter(player))
    game.trainerEncounters().challenge(player, *id, *automatic);
```

### 替换

位置、视野、徽章和标记在地图里。要改变胜利之后发生的事，替换 `victory`。

### 库内部使用者

探索和战斗会话。
