# 3. 战斗

[← 参考](00-index.md) · [Italiano](../../it/reference/03-battle.md) · [English](../../en/reference/03-battle.md) · [Français](../../fr/reference/03-battle.md) · [Español](../../es/reference/03-battle.md) · [Deutsch](../../de/reference/03-battle.md) · [日本語](../../ja/reference/03-battle.md)

指南章节：[战斗](../guide/06-battles.md)。`Battle` 和 `BattleAction` 对象在[模型](06-models.md#战斗)里。

**本页内容**

| 条目 | 用途 |
|---|---|
| [IBattleEngine: `battleEngine()`](#ibattleengine-battleengine) | 执行一整场战斗 |
| [IStatusRegistry: `statusEffects()`](#istatusregistry-statuseffects) | 注册异常状态 |
| [IStatusEffect](#istatuseffect) | 一种状态的行为 |
| [IBattleController](#ibattlecontroller) | 玩家在战斗中的选择（由你编写） |
| [IBattleObserver](#ibattleobserver) | 接收战斗中发生的事（由你编写） |
| [IBattleAI](#ibattleai) | 对手的选择 |
| [IBattleAIRegistry: `battleAis()`](#ibattleairegistry-battleais) | 注册 AI |
| [IBattleSessionService: `battleSessions()`](#ibattlesessionservice-battlesessions) | 在按帧循环里的战斗 |

## IBattleEngine: `battleEngine()`

`run(setup, controller, observer)` 执行整场战斗并返回结果：`Won`、`Lost`、`Caught`、`Escaped`。observer 可以省略。

### 方法

| `BattleSetup` | 作用 |
|---|---|
| `againstWild(player, pokemon)` | 野生战斗，也可以传一个 vector |
| `againstTrainer(player, npc)` | 和训练家的战斗 |
| `.withActivePerSide(n)` | 双打、三打…… |
| `.withWeather(id)`、`.withTerrain(id)` | 初始天气或场地 |

### 声明

```cpp
class IBattleEngine {
public:
    BattleOutcome run(BattleSetup setup, IBattleController& controller,
                      IBattleObserver& observer) const;

    BattleOutcome run(BattleSetup setup, IBattleController& controller) const;
};
```

### 示例

```cpp
auto automatic = createAiController(game.battleAis().create("smart"));
auto setup = BattleSetup::againstWild(player, game.pokemonFactory().create("zubat", 10))
                 .withActivePerSide(1)
                 .withWeather("rain");
BattleOutcome outcome = game.battleEngine().run(std::move(setup), *automatic);
```

`run` 不执行战斗结束的事件。野生战斗之后调用 `exploration().finishWild`。战败之后调用 `defeat().resolve`。对地图上的训练家使用 `trainerEncounters().challenge`，它还会处理胜利。

### 你能用它做什么

竞技场、试验战斗、AI 对 AI 的模拟、雨中的双打。

### 替换

引擎不能换。通过 `config/battle.json`（数值、天气、场地）、JSON 里的招式、特性和道具，以及 AI 来改变它。

### 库内部使用者

地图上的训练家和战斗会话。

## IStatusRegistry: `statusEffects()`

保存每种异常状态的行为。六个标准类已经注册好了。说明、表格和示例见[战斗：异常状态](../guide/06-battles.md#异常状态)。

### 方法

| 方法 | 作用 |
|---|---|
| `add(xiaoguo)` | 注册一个行为；如果 id 已经注册或未声明，抛出 `std::invalid_argument` |
| `replace(xiaoguo)` | 注册或替换 |
| `has(id)` | 这个 id 有行为吗？ |
| `effect(zhuangtai)` | 一种状态的行为（缺少时返回一个什么都不做的） |
| `missing()` | 已声明但没有行为的状态 |

### 声明

```cpp
class IStatusRegistry {
public:
    void add(std::unique_ptr<IStatusEffect> effect);
    void replace(std::unique_ptr<IStatusEffect> effect);
    bool has(std::string_view id) const;
    const IStatusEffect& effect(const Status& status) const;
    std::vector<std::string> missing() const;
};
```

### 替换

用 `replace`。新状态在 `battle.json` 的 `customStatuses` 里声明。

### 库内部使用者

战斗引擎、伤害计算、治疗道具和存档（用来识别 id）。

## IStatusEffect

**一种**异常状态的行为。如果你想要一个新的或不同的状态，**由你编写**，然后在 `statusEffects()` 里注册。

只有 `id()` 是必须的：其他每个方法都有一个不改变任何东西的默认行为。

### 方法

| 方法 | 决定 |
|---|---|
| `id()` | 针对哪种状态 |
| `initialCounter` | 初始计数器（例如睡眠的回合数） |
| `phase()` | 在畏缩之前还是之后起作用 |
| `beforeAction` | 宝可梦能不能行动、会不会痊愈 |
| `residualDamage` | 回合结束的伤害 |
| `modifySpeed`、`physicalAttackMultiplier` | 对能力值的修正 |
| `catchBonus` | 对捕获的帮助有多大 |
| `curedBy(zhiliao)` | 某种治疗能否解除它 |

完整的示例见[战斗：异常状态](../guide/06-battles.md#异常状态)。

### 声明

```cpp
enum class StatusPhase { BeforeFlinch, AfterFlinch };

struct StatusTurn {
    bool acts = true;
    bool cure = false;
    std::string event;
};

class IStatusEffect {
public:
    std::string id() const;

    int initialCounter(IRandom&, const BattleConfig&) const;
    StatusPhase phase() const;
    StatusTurn beforeAction(int&, IRandom&, const BattleConfig&) const;
    int residualDamage(int&, int, const BattleConfig&) const;
    int modifySpeed(int speed) const;
    double physicalAttackMultiplier(const BattleConfig&) const;
    double catchBonus(const BattleConfig& config) const;
    bool curedBy(const Status& cure) const;
};
```

## IBattleController

决定玩家做什么。**由你编写。**

### 方法

| 方法 | 什么时候 |
|---|---|
| `chooseAction(battle)` | 每个回合，每个出场位置一次（`battle.actingSlot()`） |
| `chooseSwitch(battle)` | 当你必须派出另一只宝可梦时 |

如果行动无效，会再次询问。连续 8 次错误尝试之后，引擎抛出错误。

### 声明

```cpp
class IBattleController {
public:
    BattleAction chooseAction(const Battle& battle);
    std::size_t chooseSwitch(const Battle& battle);
};

std::unique_ptr<IBattleController> createAiController(std::unique_ptr<IBattleAI> ai);
```

### 你能用它做什么

菜单、来自网络的指令、回放、测试里的自动玩家。

### 替换

它就是为此而设计的。`createAiController(ai)` 把一个 AI 变成 controller。

## IBattleObserver

`onEvent(event)` 接收发生的一切。**由你编写。**

### 声明

```cpp
class IBattleObserver {
public:
    void onEvent(const BattleEvent& event);
};
```

### 示例

```cpp
class Sounds final : public IBattleObserver {
public:
    void onEvent(const BattleEvent& event) override {
        if (event.key() == "critical")
            std::cout << "BAM\n";
    }
};
```

### 你能用它做什么

文本、动画、声音、日志、统计。键的清单见[战斗事件](07-events.md#战斗事件)。

## IBattleAI

替对手做决定。

### 方法

| 方法 | 作用 |
|---|---|
| `chooseAction(battle, fang, weizhi)` | 招式 |
| `chooseSwitch(battle, fang)` | 替换上场的宝可梦 |

自带 `random`、`greedy` 和 `smart`。

### 声明

```cpp
class IBattleAI {
public:
    BattleAction chooseAction(const Battle& battle, std::size_t side, std::size_t slot);
    std::size_t chooseSwitch(const Battle& battle, std::size_t side);
};
```

## IBattleAIRegistry: `battleAis()`

### 方法

| 方法 | 作用 |
|---|---|
| `add(id, gongchang)` | 注册，如果 id 已存在就**替换** |
| `has(id)`、`ids()` | 知道里面有什么 |
| `create(id)` | 一个新的 AI |

### 声明

```cpp
using BattleAiFactory =
    std::function<std::unique_ptr<IBattleAI>(const IDataRepository&, IRandom&)>;

class IBattleAIRegistry {
public:
    void add(std::string id, BattleAiFactory factory);
    bool has(std::string_view id) const;
    std::vector<std::string> ids() const;
    std::unique_ptr<IBattleAI> create(std::string_view id) const;
};
```

### 替换

**替换一个 AI：** 编写类并注册它。训练家在自己的 JSON 里用 `"ai": "first_move"` 来使用它。如果你注册 `"smart"`，所有使用它的人的 AI 都会改变。

```cpp
class FirstMoveAi final : public IBattleAI {
public:
    BattleAction chooseAction(const Battle& battle, std::size_t side,
                              std::size_t slot) override {
        const auto& moves = battle.active(side, slot).moves();
        for (std::size_t i = 0; i < moves.size(); ++i)
            if (moves[i].pp > 0)
                return BattleAction::fight(i);
        return BattleAction::fight(0);
    }

    std::size_t chooseSwitch(const Battle& battle, std::size_t side) override {
        return *battle.trainer(side).firstAbleIndex();
    }
};
```

```cpp
game.battleAis().add("first_move", [](const IDataRepository&, IRandom&) {
    return std::make_unique<FirstMoveAi>();
});
```

请在 `createGameContext()` 之后立刻注册它。

## IBattleSessionService: `battleSessions()`

当你的游戏是按帧循环、不能停在 `run` 里面时就需要它。

### 方法

| 方法 | 作用 |
|---|---|
| `wild(player, pokemon)` | 野生战斗，带战斗结束事件 |
| `trainer(player, id)` | 地图上的训练家，带 `victory` |
| `start(player, duishou, fight)` | 一场由你构建的战斗 |
| `menu(battle, weizhi, qiangzhi)` | 合法的选项，在你的 controller 里也很有用 |

`IBattleSession` 有两个方法：`poll()` 和 `answer(xingdong)`。`poll` 返回 `BattleStep`（一句话和一个要做动画的变化）、`BattlePrompt`（轮到你了）或 `BattleFinished`。

### 声明

```cpp
class IBattleSessionService {
public:
    std::unique_ptr<IBattleSession>
    start(const Player& player, const std::vector<Pokemon>& foes, BattleFight fight) const;
    std::unique_ptr<IBattleSession> wild(Player& player, std::vector<Pokemon> wild) const;
    std::unique_ptr<IBattleSession> trainer(Player& player, std::string trainerId) const;

    BattleMenu menu(const Battle& battle, std::size_t slot, bool forcedSwitch) const;
};
```

### 示例

```cpp
auto session = game.battleSessions().wild(player, {game.pokemonFactory().create("pidgey", 4)});
bool over = false;
while (!over) {
    auto update = session->poll();
    if (!update)
        continue;
    if (const auto* step = std::get_if<BattleStep>(&*update))
        std::cout << step->message << "\n";
    if (std::holds_alternative<BattlePrompt>(*update))
        session->answer(BattleAction::run());
    over = std::holds_alternative<BattleFinished>(*update);
}
```

战斗运行在另一个线程上。战斗期间执行的你的事件也运行在那里。会话打开期间，除了回应之外，不要从你的线程修改玩家。销毁会话会中断战斗。

### 替换

用 `start` 传入你自己的战斗函数，例如用来添加天气：

```cpp
std::vector<Pokemon> foes{game.pokemonFactory().create("geodude", 12)};
auto rainy = game.battleSessions().start(
    player, foes,
    [&game, &player, foes](IBattleController& controller, IBattleObserver& observer) {
        return game.battleEngine().run(
            BattleSetup::againstWild(player, foes).withWeather("rain"), controller, observer);
    });
```

### 库内部使用者

无。一个包装器就够了。
