# 4. 世界

[← 参考](00-index.md) · [Italiano](../../it/reference/04-world.md) · [English](../../en/reference/04-world.md) · [Français](../../fr/reference/04-world.md) · [Español](../../es/reference/04-world.md) · [Deutsch](../../de/reference/04-world.md) · [日本語](../../ja/reference/04-world.md)

指南章节：[世界](../guide/10-world.md)、[游戏循环](../guide/12-game-loop.md)。

**本页内容**

| 条目 | 用途 |
|---|---|
| [IExplorationService: `exploration()`](#iexplorationservice-exploration) | 按一次键，一次调用 |
| [IWorldService: `world()`](#iworldservice-world) | 位置、格子、建筑和飞行 |
| [IEncounterService: `encounters()`](#iencounterservice-encounters) | 野生宝可梦、钓鱼和驱虫 |
| [IInteractionService: `interactions()`](#iinteractionservice-interactions) | 对话和拾取 |
| [IClockService: `clock()`](#iclockservice-clock) | 游戏里的时间 |
| [ITimeOfDayService: `timeOfDay()`](#itimeofdayservice-timeofday) | 时间段 |

## IExplorationService: `exploration()`

这是高层服务：按一次键，一次调用。

### 方法

| 方法 | 作用 |
|---|---|
| `step(state, fangxiang)` | 门、移动、事件、训练家、遭遇 |
| `confirm(state)` | 行动键：门、对话、物品、事件 |
| `view(player)` | 一个用于绘制的 `WorldView` |
| `flyTo(player, ditu)` | 飞行，连同它的事件 |
| `wildBattle(player, yesheng)` | 准备好的 `BattleSetup` |
| `finishWild(player, jieguo, diren)` | 执行 `wild_victory`、`caught` 或 `fled` |

### 声明

```cpp
enum class StepOutcome { Blocked, NeedsMove, Moved, EnteredBuilding, LeftBuilding };

struct TriggeredEvent {
    std::string id;
    std::string textKey;
};

struct StepResult {
    StepOutcome outcome = StepOutcome::Blocked;
    std::string requiredMove;
    std::optional<TriggeredEvent> event;
    std::optional<std::string> trainerId;
    std::vector<Pokemon> wild;

    bool moved() const noexcept {
        return outcome != StepOutcome::Blocked && outcome != StepOutcome::NeedsMove;
    }

    bool wildEncounter() const noexcept {
        return !wild.empty();
    }
};

enum class ConfirmOutcome {
    Nothing,
    EnteredBuilding,
    LeftBuilding,
    Talk,
    Pickup,
    PickupToPc,
    PickupBagFull,
    Event
};

struct ConfirmResult {
    ConfirmOutcome outcome = ConfirmOutcome::Nothing;
    std::string textKey;
    std::string itemId;
    int quantity = 0;
    std::optional<TriggeredEvent> event;
};

class IExplorationService {
public:
    StepResult step(GameState& state, Direction direction) const;
    ConfirmResult confirm(GameState& state) const;

    WorldView view(const Player& player) const;
    BattleSetup wildBattle(Player& player, std::vector<Pokemon> wild) const;
    void flyTo(Player& player, std::string_view mapId) const;
    void finishWild(Player& player, BattleOutcome outcome,
                    const std::vector<Pokemon>& foes) const;
};
```

### 示例

```cpp
StepResult result = game.exploration().step(state, Direction::Up);
if (result.outcome == StepOutcome::NeedsMove)
    std::cout << "需要 " << result.requiredMove << "\n";
if (result.wildEncounter()) {
    auto session = game.battleSessions().wild(player, result.wild);
}
if (result.trainerId) {
    auto session = game.battleSessions().trainer(player, *result.trainerId);
}
WorldView view = game.exploration().view(player);
```

### 你能用它做什么

一场冒险的整个循环，2D 或 3D 都行。

### 替换

如果规则的顺序不合你意，就用 `world()`、`events()`、`trainerEncounters()` 和 `encounters()` 写你自己的循环。要知道，这样一来 `map_enter`、`talk`、`step_taken` 之类不会自己触发：需要你用 `events().run` 来执行。

### 库内部使用者

无。一个包装器就够了。

## IWorldService: `world()`

这是底层：位置和格子，不带事件。

### 方法

| 方法 | 作用 |
|---|---|
| `currentMap`、`currentBuilding`、`tileAt` | 你在哪里 |
| `check(player, fangxiang)` | 会发生什么 |
| `move(player, fangxiang)` | 移动 |
| `canDestroy`、`destroy` | 居合斩、碎岩 |
| `flyDestinations`、`canFly`、`flyTo` | 飞行 |
| `canEnter`、`enter`、`canLeave`、`leave` | 建筑 |
| `markVisited(player, ditu)` | 把地图标记为已访问（对飞行有用）：事件 `map_enter` 做这件事 |
| `turn(player, fangxiang)` | 让玩家转向：`building_enter`、`building_exit` 和 `fly_to` 做这件事 |
| `locationExists(player)`、`moveToStart(player)` | 保存的地图还存在吗？以及把玩家放回起点：`game_loaded` 使用它们 |

`MoveCheck` 说明 `Moved`、`Warped`、`Blocked` 或 `NeedsMove`。场景进行期间一切都被锁住。

### 声明

```cpp
enum class MoveOutcome { Moved, Warped, Blocked, NeedsMove };

struct MoveCheck {
    MoveOutcome outcome = MoveOutcome::Blocked;
    std::string requiredMove;
    std::string usedMove;

    bool allowed() const noexcept {
        return outcome == MoveOutcome::Moved || outcome == MoveOutcome::Warped;
    }
};

class IWorldService {
public:
    const MapData& currentMap(const Player& player) const;
    OptionalRef<const BuildingData> currentBuilding(const Player& player) const;
    const TileData& tileAt(const Player& player, Position position) const;

    MoveCheck check(const Player& player, Direction direction) const;
    MoveCheck move(Player& player, Direction direction) const;

    bool canDestroy(const Player& player, Direction direction) const;
    void destroy(Player& player, Direction direction) const;

    MoveCheck check(const Player& player) const;
    bool canDestroy(const Player& player) const;
    void destroy(Player& player) const;

    std::vector<std::string> flyDestinations(const Player& player) const;
    bool canFly(const Player& player) const;
    void flyTo(Player& player, std::string_view mapId) const;
    void markVisited(Player& player, std::string_view mapId) const;
    void turn(Player& player, Direction direction) const;
    bool locationExists(const Player& player) const;
    void moveToStart(Player& player) const;

    bool canEnter(const Player& player) const;
    void enter(Player& player) const;

    bool canLeave(const Player& player) const;
    void leave(Player& player) const;
};
```

### 示例

```cpp
if (game.world().canDestroy(player))
    game.world().destroy(player);
if (game.world().check(player, Direction::Left).allowed())
    game.world().move(player, Direction::Left);
```

### 你能用它做什么

小地图、自动寻路、显示能走到哪里的光标。

### 替换

不行。格子、地图和飞行点在 JSON 里。

### 库内部使用者

事件、交互、探索、遭遇、商店、中心、训练家。

## IEncounterService: `encounters()`

### 方法

| 方法 | 作用 |
|---|---|
| `table(ditu, leixing, shike)` | 可能遇到谁，带权重 |
| `roll(ditu, leixing, shike)` | 抽取其中一只 |
| `onStep(state)` | 每一步的掷骰：格子、特性、驱虫喷雾 |
| `canFish`、`fish` | 钓鱼 |
| `useRepel(player, daoju)` | 驱虫喷雾 |

### 声明

```cpp
struct EncounterEntry {
    std::string speciesId;
    int minLevel = 1;
    int maxLevel = 1;
    int weight = 1;
};

class IEncounterService {
public:
    std::vector<EncounterEntry> table(std::string_view mapId, std::string_view kind,
                                      int hour) const;

    std::optional<Pokemon> roll(std::string_view mapId, std::string_view kind, int hour) const;

    std::optional<Pokemon> onStep(Player& player, int hour) const;
    std::optional<Pokemon> onStep(GameState& state) const;

    bool canFish(const Player& player, std::string_view rodItemId) const;
    std::optional<Pokemon> fish(Player& player, std::string_view rodItemId, int hour) const;
    std::optional<Pokemon> fish(GameState& state, std::string_view rodItemId) const;

    bool useRepel(Player& player, std::string_view itemId) const;
};
```

### 示例

```cpp
for (const EncounterEntry& entry : game.encounters().table("route_1", "grass", 12))
    std::cout << entry.speciesId << " " << entry.weight << "\n";
if (game.encounters().canFish(player, "old_rod")) {
    auto hooked = game.encounters().fish(state, "old_rod");
}
```

### 你能用它做什么

图鉴的栖息地页面、沙沙作响的草丛、强制遭遇。

### 替换

不行。谁在哪里出现由种类 JSON 里的 `encounters` 决定。概率在 `config/world.json` 的格子里。

### 库内部使用者

探索。

## IInteractionService: `interactions()`

`interact(player, fangxiang)` 查看面前的格子：对话、拾取，或者发现一个事件。它设置标记，对地上的物品则触发事件 `item_found`，把它放进背包，背包满了就放进电脑（`InteractionKind::PickupToPc`）。如果哪里都放不下（`PickupBagFull`），它就留在地图上。它返回事件的 id，但**不执行它**：执行由 `exploration().confirm` 完成。

### 声明

```cpp
class IInteractionService {
public:
    InteractionResult interact(Player& player, Direction direction) const;
    InteractionResult interact(Player& player) const;
};
```

### 示例

```cpp
InteractionResult found = game.interactions().interact(player);
if (found.kind == InteractionKind::Talk)
    std::cout << game.localization().text(found.textKey) << "\n";
```

### 替换

不行。人物和物品在地图的 JSON 里。

### 库内部使用者

探索。

## IClockService: `clock()`

### 方法

| 方法 | 作用 |
|---|---|
| `day`、`hour`、`minute`、`period` | 读取游戏里的时间 |
| `advance(state, shijiMiao)` | 让时间流逝，累计游戏时间 |
| `skipMinutes(state, fenzhong)` | 向前跳 |
| `setTime(state, xiaoshi, fenzhong)` | 设置时间 |

执行 `time_of_day_changed`。只有你调用时时钟才走。

### 声明

```cpp
class IClockService {
public:
    int day(const GameState& state) const;
    int hour(const GameState& state) const;
    int minute(const GameState& state) const;
    const TimePeriod& period(const GameState& state) const;

    void advance(GameState& state, int realSeconds) const;
    void skipMinutes(GameState& state, int gameMinutes) const;
    void setTime(GameState& state, int hour, int minute = 0) const;
};
```

### 示例

```cpp
game.clock().advance(state, 1);
game.clock().setTime(state, 22);
std::cout << game.clock().period(state).id << "\n";
```

### 你能用它做什么

白天的光照、睡觉、夜间事件。

### 替换

速度和起始时间在 `config/world.json`。调用 `setTime` 就可以用电脑的时间。

### 库内部使用者

遭遇、探索。

## ITimeOfDayService: `timeOfDay()`

`periods()`、`periodAt(shike)`、`matches(shiduanId, shike)`。

### 声明

```cpp
class ITimeOfDayService {
public:
    const std::vector<TimePeriod>& periods() const;
    const TimePeriod& periodAt(int hour) const;
    bool matches(const std::vector<std::string>& periodIds, int hour) const;
};
```

### 示例

```cpp
const TimePeriod& now = game.timeOfDay().periodAt(21);
std::cout << now.id << "\n";
```

### 替换

时间段在 `config/world.json`。

### 库内部使用者

时钟、遭遇。
