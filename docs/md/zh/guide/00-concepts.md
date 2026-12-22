# 0. 库是怎么思考的

[目录](../00-index.md) · [第一步](01-first-steps.md) · [Italiano](../../it/guide/00-concepts.md) · [English](../../en/guide/00-concepts.md) · [Français](../../fr/guide/00-concepts.md) · [Español](../../es/guide/00-concepts.md) · [Deutsch](../../de/guide/00-concepts.md) · [日本語](../../ja/guide/00-concepts.md)

这一章不教你某个函数：它向你说明**这个库是怎么构成的**，它有哪些部件，以及这些部件之间怎么交谈。读过一遍之后，其他所有章节都会变得顺理成章。如果你跳过了这一切，之后又问自己「这个数据住在哪里？」或者「这条规则是谁在执行？」，答案就在这里。

它故意写得很长。每一节都可以单独阅读。

## 一页纸的地图

Pokélib 由**五类东西**构成。其余的一切，都是其中某一类的特例。

| 类别 | 例子 | 用来做什么 | 谁创建它 |
|---|---|---|---|
| **上下文** | `IGameContext` | 唯一的入口：其余一切都从它得到 | 你，用 `createGameContext()` |
| **数据** | `IDataRepository`、JSON 文件 | 描述*可能存在的世界*：存在哪些种类、招式、地图 | 库，读取 `data/` |
| **模型** | `Pokemon`、`Player`、`Bag`、`PcStorage`、`Pokedex`、`GameState` | 描述*游戏进程中的真实世界*：这只宝可梦、这个背包 | 服务（有时是你） |
| **服务** | `IShopService`、`ICenterService`、`IBattleEngine`…… | **会做事**：检查能不能做，并提供纯粹的动作 | 上下文 |
| **事件** | `IGameEvent` 和 46 个标准类 | 当某件事发生时，**决定会发生什么**，方法是调用服务 | 库（如果你替换了它们，就是你） |

```mermaid
flowchart TD
    tu["你的游戏"] -->|"调用"| ctx["IGameContext"]
    ctx --> srv["服务<br/>（检查 + 动作）"]
    srv -->|"读取"| dati["JSON 数据<br/>（只读）"]
    srv -->|"修改"| mod["模型<br/>（Player、Pokemon、GameState……）"]
    srv -->|"触发"| ev["事件<br/>（规则）"]
    ev -->|"调用服务的动作"| srv
    ev -.->|"通知"| oss["observer<br/>（你的游戏）"]
```

要记住的一句话是：

> **服务暴露逻辑。事件在时机到来时执行逻辑。**

本章余下的部分就是在展开这句话。

## 1. 数据和游戏进程是两个不同的世界

这是最重要、也最容易被忘记的区别。

- **数据**是写在 JSON 文件里的一切：「存在小火龙这个种类，它有这些基础能力值，在 7 级学会火花」。它对所有玩家都一样，游戏过程中不会改变，用 `game->data()` 读取，并且**不会被保存**（它们已经在游戏文件里了）。
- **游戏进程**是属于*这位*玩家的一切：「他有一只 12 级、名叫火焰的小火龙，有 3 瓶伤药，打败了弗林特」。它每走一步都在变，用 `newGame` 创建，并且**会被保存**。

```cpp
// 数据：永远相同
const pokelib::SpeciesData& zhonglei = game->data().species("charmander");
// 游戏进程：这是「你的」小火龙
pokelib::Pokemon huoyan = game->pokemonFactory().create("charmander", 12);
```

实际的后果：

- 添加一个种类 = 写一个 JSON。不需要重新编译，也不需要碰存档。
- 存档里不包含小火龙的能力值：它只包含「一只 12 级、有这些 IV 的小火龙」。所以，如果你在发布游戏之后从数据里**删掉**了一个种类，包含它的旧存档就会被拒绝（见[保存和读取](08-saving.md)）。
- 所有的游戏进程模型都保存着对数据的引用。因此上下文必须**比它产生的每一个** `Pokemon`、`Player` 或 `GameState` **活得更久**。实际做法是：在程序开始时创建上下文，在结束时销毁它。

## 2. `IGameContext`：入口

```cpp
#include "pokelib/Services.hpp"

auto game = pokelib::createGameContext();
```

`createGameContext()` 一次做三件事：

1. 找到数据（库里内嵌的数据，或者你自己的覆盖文件夹：见[你自己的内容](09-your-content.md)）；
2. **读取并验证全部数据**：如果某个文件有错（一个不存在的招式、一个负的等级），创建会立刻失败，并抛出一个 `DataError`，说明文件和字段。运行中的游戏永远不会遇到只有一半有效的数据；
3. 构建所有服务，并注册 46 个标准事件。

你可以传入一些选项：

```cpp
pokelib::GameOptions xuanxiang;
xuanxiang.language = "zh";      // 文本的语言
xuanxiang.randomSeed = 12345;   // 可重复的随机性（测试时有用）
// 你自己的 JSON，优先于自带的
xuanxiang.dataOverrideDirectory = "wode_youxi/data";
auto game = pokelib::createGameContext(xuanxiang);
```

`IGameContext` 只是一**份访问器的清单**：`data()`、`localization()`、`random()`、`pokemonFactory()`、`itemService()`、`trainerFactory()`、`battleEngine()`、`battleSessions()`、`clock()`、`world()`、`exploration()`、`events()`、`shops()`、`center()`、`quests()`、`saveService()`、`pokedex()`、`obedience()`、`friendship()`、`evolutions()`、`gifts()` 等等。它不包含规则：规则在服务和事件里。

为什么它是抽象接口，而不是一个类？因为这样你可以用一个假的上下文写自己的测试，也因为库可以更换实现，而你的代码毫无察觉。出于同样的原因，**你不能替换库内部的某个服务**：`createGameContext` 自己创建它们。你能替换的是**事件**，它们才是改变规则的正确位置（见[事件](02-events.md)）。

## 3. 服务：两个层次

每个服务（`IShopService`、`ICenterService`、`IFriendshipService`……）都是一个抽象类，其方法分属**两个层次**：

| 层次 | 做什么 | 例子 | 会触发事件吗？ |
|---|---|---|---|
| **检查** | 回答「可以吗？」，不改变任何东西 | `shops().canBuy(...)`、`center().canHeal(...)`、`center().canUsePc(...)` | 不会 |
| **纯动作** | 修改模型，不检查也不通知 | `shops().settlePurchase(...)`、`center().restore(...)`、`center().fetch(...)` | 不会 |
| **入口** | 先检查，然后**触发事件** | `shops().buy(...)`、`center().heal(...)`、`center().withdraw(...)` | **会** |

入口是你的游戏通常会调用的那个。它总是分三步做同一件事：

```mermaid
flowchart LR
    a["buy(player, 'potion', 3)"] --> b{"canBuy?"}
    b -- 否 --> c["返回一个结果，说明为什么不行<br/>什么都不会发生"]
    b -- 是 --> d["触发事件<br/>shop_bought"]
    d --> e["事件调用<br/>shops().settlePurchase"]
    e --> f["金钱和背包发生变化"]
```

为什么要这么一大套结构，而不是一个函数包办一切？有三个理由：

1. **改变一条规则，而不用重写检查。** 你想让购买打九折？替换事件 `shop_bought` 就行：检查（「钱够吗？」）依然是库的那一套。
2. **复用动作。** 你的事件可以调用 `settlePurchase` 来完成标准的工作，然后再添加别的东西（一个声音、一项统计）。
3. **观察。** 由于每件重要的事都要经过一个事件，你的游戏只需要一个监听点，就能察觉所有事情（第 6 节）。

反过来，如果你直接调用纯动作，或者模型的方法（`player.depositToPc(...)`、`pokemon.evolveTo(...)`），**事件就不会触发**。当你想「悄悄地」做点什么时，这很有用；同时它也是「为什么我的事件没有触发？」最常见的原因：清单在[这里](02-events.md#为什么我的事件没有触发)。

### 服务的分类

| 服务 | 访问器 | 负责 |
|---|---|---|
| 数据 | `data()` | 读取种类、招式、道具、地图、训练家 |
| 文本 | `localization()` | 把键翻译成所选的语言 |
| 随机性 | `random()` | 唯一的随机数来源（用 seed 可重复） |
| 工厂 | `pokemonFactory()`、`trainerFactory()` | 创建宝可梦、玩家、对手 |
| 道具 | `itemService()` | 对宝可梦使用道具 |
| 战斗 | `battleEngine()`、`battleSessions()`、`battleAis()`、`statusEffects()` | 让宝可梦战斗，按整块或按帧；异常状态的作用 |
| 世界 | `world()`、`exploration()`、`encounters()`、`interactions()` | 移动、门、遭遇、对话、拾取 |
| 时间 | `clock()`、`timeOfDay()` | 世界的时间和时间段 |
| 地点和人物 | `shops()`、`center()`、`quests()`、`trainerEncounters()` | 商店、中心和电脑、任务、挑战 |
| 生物 | `evolutions()`、`friendship()`、`breeding()`、`pokemonTrade()`、`gifts()`、`pokedex()`、`obedience()` | 进化、亲密度、蛋、交换、赠送、图鉴、服从 |
| 故事 | `story()`、`events()`、`descriptiveEvents()` | 标记、事件、场景 |
| 战败和存档 | `defeat()`、`saveService()`、`saveSlots(...)` | 输了会发生什么，写入文件 |

## 4. 模型：游戏进程中的对象

模型是**带有数据和少量行为的对象**，它们没有复杂的游戏规则。`Pokemon` 知道怎么计算自己的能力值、怎么学一个招式，但它不知道*什么时候*进化：那是 `evolutions()` 决定的。

```mermaid
flowchart TD
    gs["GameState<br/>整个游戏进程"] --> pl["Player<br/>玩家"]
    gs --> tempo["游戏时间<br/>世界的时间"]
    gs --> imp["你自己的设置"]
    pl --> party["队伍：Pokemon（最多 6 只）"]
    pl --> bag["Bag：背包"]
    pl --> pc["PcStorage：盒子"]
    pl --> pci["pcItems：电脑里的道具"]
    pl --> dex["Pokedex"]
    pl --> dc["DayCare：培育屋"]
    pl --> misc["金钱、徽章、标记、<br/>位置、服从……"]
```

### `Player` 和 `Trainer`

`Trainer` 是基类：一个 id、金钱、一个背包、一支队伍。`Player` 增加了只有主角才需要的东西：名字、电脑、图鉴、培育屋、徽章、剧情标记、在地图上的位置、去过的地图、最后一个宝可梦中心、驱虫喷雾、被修改过的图块（被砍掉的灌木）、服从等级和电脑里的道具。对手（`Npc`）是一个 `Trainer`，再加上来自它们 JSON 的数据。

玩家还有一个 **id**（`player.id()`），就是传给 `newGame` 的那个字符串。它用来识别一只宝可梦的原训练家是谁（`pokemon.originalTrainerId()`），这对交换和服从很重要。

### 背包、电脑和电脑里的道具

道具有**两个**存放的地方：

| 位置 | 是什么 | 上限 | 怎么到达 |
|---|---|---|---|
| `player.bag()` | 你每天使用的背包 | 每一叠有最大值（`maxStack`），由数据决定 | `bag().add`、`bag().canAdd` |
| `player.pcItems()` | 电脑里的道具仓库 | 每一叠的上限相同 | 背包满时用 `center().receiveItem` |

当你从地上捡起一个道具时，事件 `item_found` 会调用 `center().receiveItem`，它会告诉你道具去了哪里（`ItemDestination::Bag`、`Pc` 或 `None`）：先进背包，只有放不下才进电脑。如果哪里都放不下，道具就**留在地图上**。

**宝可梦**则进入队伍（最多 `maxPartySize` 只），然后进入电脑的盒子。`center().boxContents(player, box)` 给你一个可以直接绘制的视图；`center().currentBox`、`selectBox` 和 `openStorage` 管理当前打开的是哪个盒子。打开电脑（`pc_opened`）会选择有空位的盒子。

### `GameState`：整个游戏进程

`GameState` 是**被保存和读取的东西**。它是一个容器，收集了定义「这一局游戏，此刻」的一切：

| 包含 | 怎么用 | 备注 |
|---|---|---|
| **玩家** | `state.player()` | 队伍、背包、电脑、金钱、徽章、标记、位置、图鉴…… |
| **游戏时间** | `state.playTimeSeconds()` | 真实的秒数；由 `clock().advance` 负责增加 |
| **世界的时间** | `state.gameSeconds()` | 自开始以来的游戏秒数；由此得出日、时、分和时间段 |
| **你自己的设置** | `state.setSetting`、`state.setting`、`state.clearSetting` | 一个小小的文本 → 文本字典，和其余内容一起保存 |

既然已经有 `Player`，为什么还需要它？因为光有玩家**不足以**描述一局游戏：游戏时间和世界的时间不属于角色，而属于世界；而设置（文字速度、难度、语言）既不属于这个也不属于那个。把一切放在同一个对象里，意味着**保存只需一行**，并且你不会漏掉任何一部分。

怎么创建：

```cpp
pokelib::GameState state = game->newGame("player", "红");
```

`newGame` 创建一个 `Player`，执行事件 `new_game`（它从 `config/newgame.json` 给玩家队伍、背包、金钱和初始位置），再把它包进一个 `GameState`。除非你在写测试，否则不要手动构造它。

谁用它，谁不用：

| 如果你调用…… | 你需要…… |
|---|---|
| `exploration().step`、`confirm` | `GameState&`（因为它有时会推进时钟，而且步数要计数） |
| `clock().advance`、`skipMinutes`、`setTime`、`day`、`hour`、`period` | `GameState&` |
| `saveService().saveGame`、`loadState`、`serialize`、`deserializeState` | `GameState` |
| `shops()`、`center()`、`quests()`、`battleEngine()`、`evolutions()`…… | 只要 `Player&`：用 `state.player()` 得到 |

实用的规则：**如果一个函数需要世界的时间或者要保存，它要的是 `GameState`；否则它要的是 `Player`。**

时钟是这样工作的：你在每一帧或者每一步调用 `clock().advance(state, shijiMiao)`。这会增加游戏时间，并让世界的时间流动（快慢由 `world.json` 里的 `gameSecondsPerSecond` 决定）。当时间段变化（黎明、白天、傍晚、夜晚）时，会触发事件 `time_of_day_changed`。

```cpp
game->clock().advance(state, 1);   // 过去了一秒
std::cout << game->clock().hour(state) << ':' << game->clock().minute(state) << '\n';
std::cout << game->clock().period(state).id << '\n';   // "dawn"、"day"、"evening"、"night"
state.setSetting("wenzi_sudu", "gao");                 // 你自己的数据，会自动保存
```

设置**只能是文本**：如果你需要数字，自己转换。键不能为空。

### 模型不会执行事件

再强调一遍，因为这是困惑的来源：模型的方法（`addMoney`、`receivePokemon`、`evolveTo`、`setFlag`……）**只**做它们名字所说的事。没有事件，也没有规则检查。要连规则也一起生效，就走服务。例子：

| 如果你直接做 | 发生什么 | 如果你走服务 | 额外发生什么 |
|---|---|---|---|
| `player.receivePokemon(p)` | 宝可梦进了队伍 | `gifts().give(player, pokemon)` | 事件 `pokemon_received`、图鉴 |
| `pokemon.evolveTo("charmeleon")` | 种类改变 | `evolutions().evolve(player, i)` | 事件 `evolution`、图鉴 |
| `player.setFlag("x")` | 标记存在了 | `story().set(player, "x")` | 事件 `story_flag_set` |

## 5. 事件：规则所在的地方

**事件**是一个带有 id 和一个 `run` 方法的类。比如战败、胜利、购买、治疗、进入一张地图。

```cpp
class IGameEvent {
public:
    virtual std::string id() const = 0;
    virtual void run(EventContext& context) = 0;
};
```

`EventContext` 给你所需要的一切：`game`（上下文，用来调用服务）、`player`，以及关于*发生了什么*的三条信息：

| 字段 | 包含什么 | 例子 |
|---|---|---|
| `subject` | 事件的主角，以文本表示 | 所购买道具、所在地图、所属种类的 id |
| `index` | 一个位置，通常是在队伍中的（不需要时为 `kNoPartyIndex`） | 哪一只宝可梦升级了 |
| `amount` | 一个数字 | 多少个道具、服从等级、电脑的格子 |

库注册了 **46 个标准事件**，全都是 `include/pokelib/events/` 里的 C++ 类（`src/events/` 文件夹里是它们的实现）。它们分成两组：

- **有标准规则的**（31 个）：它们做一款宝可梦游戏会做的事。`shop_bought` 付款并交付；`defeat` 扣钱、治疗并把你送回中心；`item_found` 把道具放进背包，背包满了就放进电脑；`badge_earned` 提高服从等级；`pc_opened` 打开有空位的盒子。
- **空的**（15 个）：它们的存在就是为了让你来填充。`talk`、`shiny_found`、`map_exit`、`game_saved`……宝可梦并没有适用于它们的「标准规则」，所以默认**什么都不做**，但它们已经注册，并且可以被观察。

标准事件**不会直接碰模型：它调用服务的动作**。比如 `ShopBoughtEvent` 只有一行：`shops().settlePurchase(...)`。这使你可以写一个自己的事件，在保留基本规则的同时*添加*一些东西，或者*替换*整个规则。

完整的替换示例见[第 2 章 事件](02-events.md)。

### 异常状态是服务，不是事件

中毒、灼伤、睡眠和其他状态有一种行为，它在回合中**必须回答问题**：「能行动吗？」「速度是多少？」「回合结束时失去多少 HP？」事件不返回任何东西，所以这里的规则放在一个按 id 注册的 `IStatusEffect` 类里，通过 `game->statusEffects()` 得到。六个标准类（`BurnStatusEffect`、`FreezeStatusEffect`、`ParalysisStatusEffect`、`PoisonStatusEffect`、`BadPoisonStatusEffect`、`SleepStatusEffect`）在 `include/pokelib/status/` 里，你可以用 `replace` 替换它们，或者添加新的。数值（伤害的比例、概率、持续时间）仍然在 JSON 里。事件 `status_applied` 和 `status_cured` 只用来**观察**。[战斗](06-battles.md#异常状态)一章会讲解怎么写你自己的。

## 6. 观察：你的游戏怎样察觉一切

你的游戏需要作出反应：进了洞窟就换音乐，获得徽章时显示一条消息，宝可梦升级时播放一个声音。要做到这些，你不必替换事件：**订阅**就行。

```cpp
const int dingyue = game->events().addObserver(
    [&](const pokelib::EventNotice& tongzhi, const pokelib::Player& wanjia) {
        if (tongzhi.id == "map_enter")
            qieHuanYinyue(tongzhi.subject);
        if (tongzhi.id == "badge_earned")
            xianshiHuizhang(tongzhi.subject);
        if (tongzhi.id == "level_up")
            yinxiao("shengji");
    });

game->events().removeObserver(dingyue);
```

`EventNotice` 有 `id`、`subject`、`index` 和 `amount`：和事件相同的数据。你的函数在事件执行完它的逻辑**之后**被调用，所以模型已经更新了。

要知道三件事：

1. 它对**所有**事件都有效，包括那 15 个空事件。这正是它们存在的原因：它们什么都不做，但会通知你。
2. observer **不会改变**结果：它只看。如果你想改变会发生什么，就替换事件。
3. 这个函数运行在**触发事件的线程上**。如果你用 `battleSessions()`，战斗运行在它自己的线程上，战斗的事件（`level_up`、`pokemon_fainted`、`victory`……）也从那里过来。因此，在按帧运行的游戏里，**不要在 observer 里绘制**：把消息放进一个队列，在主循环里清空它。

## 7. 一步怎样变成一个游戏

我们用一个具体的例子把这些部件串起来：玩家按下方向键上，走到了一格草丛上。

```mermaid
sequenceDiagram
    participant G as 你的游戏
    participant E as exploration()
    participant W as world()
    participant V as events()
    participant B as breeding()
    G->>E: step(state, Up)
    E->>W: move(player, Up)
    W-->>E: 玩家移动了
    E->>V: run "step_taken"
    V->>B: 培育屋和蛋推进
    E->>E: 检查看到你的训练家
    E->>E: 掷出野生遭遇
    E-->>G: StepResult { wild: [...] }
    G->>G: 开始战斗
```

谁做什么：

- **`exploration().step`** 是一个*协调者*：它没有自己的规则，只是把移动、事件、训练家和遭遇排成一列。
- **`world().move`** 是一个服务：它知道这一格能不能走（如果需要冲浪，就返回 `NeedsMove`），但不会通知任何人。
- **`step_taken`** 是一个事件：它包含「每一步都让培育屋和蛋推进」这条规则，并通过调用 `breeding()` 来执行。
- **你的游戏**决定怎么处理结果：绘制、开始战斗、显示一条消息。

每一件发生的事都是同样的模式。当你寻找某条规则在哪里时，问问自己：*它是一个检查（服务）、一个动作（服务），还是一个关于何时去做的决定（事件）？*

## 8. 战斗：按整块或按帧

战斗有两种驱动方式：

| 方式 | 怎么做 | 什么时候 |
|---|---|---|
| **按整块** | `battleEngine().run(zhandou, controller)`：战斗结束时才返回 | 文字游戏、测试、命令行工具 |
| **按帧** | `battleSessions().trainer(...)` 或 `.wild(...)`：战斗运行在一个内部线程上，由你来监听 | 不能被阻塞的图形游戏 |

两种方式下，招式的选择都由一个 `IBattleController` 完成：它可以是一个 AI（`createAiController`）、一个读取菜单的你自己的类，或者测试里的一个假 controller。战斗结束时，结果（`BattleOutcome`）如果你输了就交给 `defeat().resolve`，而事件 `victory`、`wild_victory`、`caught`、`fled` 负责发放奖励、进化和徽章。详情见[第 6 章 战斗](06-battles.md)。

## 9. 数据的内部机制

为了完整起见，下面是 JSON 文件会经历的事：

1. 每次构建时，CMake 读取所有 `data/**/*.json`，并把它们**内嵌进可执行文件**：不需要分发文件夹；
2. `data/` 是**基础**：种类、招式、特性、道具、属性、规则和文本。它不包含游戏内容（地图、商店、任务、训练家、初始宝可梦），只有一张加载所必需的空地图 `start`；那些内容由你加到覆盖文件夹里。一个可以拿来参考的完整世界在 `tests/data/`；
3. 运行时，如果你指定了覆盖文件夹，库会先看那里，再看内嵌的数据。因此你可以**只替换一个文件**（一个种类、一张地图），并继承其余的一切；
4. `IDataRepository` 读取、**验证**这些 JSON，并把它们转换成有类型的对象。

验证是故意做得很严格的。每个引用都必须存在（一个种类提到的招式、一张地图提到的训练家、一家商店卖的道具），每个数字都必须在范围内。错误总是会告诉你**文件和字段**。内容指南里有一个例子：只有存在一个教 `thunderbolt` 的招式机器（TM 或 HM）时，一个种类才可以有 `"machines": ["thunderbolt"]`。

文本不在内容的 JSON 里：每个名字或对话都是一个**键**（`species.name.charmander`），由 `localization()` 按语言翻译。所以新增一种语言只是多一个文件，而不是修改代码。

## 10. 错误和黄金法则

| 情况 | 发生什么 |
|---|---|
| 某个数据文件有错 | 创建上下文时抛出 `DataError`，带有文件和字段 |
| 某个存档有错或被篡改 | `SaveError`，并且**不会加载一半** |
| 你向模型传入了不可能的参数（`level` 为 -1、队伍之外的索引） | `std::invalid_argument` 或 `std::out_of_range` |
| 某个服务无法执行这个动作（钱不够、队伍已满） | 方法返回一个说明原因的结果（`TradeResult`、`false`……），**不抛异常**：这是游戏中的正常情况 |

黄金法则：

1. 当你希望规则生效时，**走服务**，而不是模型。
2. **用事件改变规则**，而不是试图替换服务。
3. **你的上下文比它创建的一切都活得更久。**
4. **同一时刻只有一个线程碰游戏进程。** 库不是设计成被多个线程同时调用的；唯一的例外是 `battleSessions()` 的战斗，它运行在自己的线程上，但会告诉你什么时候可以读取结果。
5. **代码里没有文本**：每一行文字都要经过 `localization()`。
6. **知道去哪里找**：「当 X 发生时会怎样」→ [事件](02-events.md)一章；「Y 是怎么构成的」→ [参考](../reference/00-index.md)；「我怎么创建内容」→ [你自己的内容](09-your-content.md)。

继续：[1. 第一步](01-first-steps.md)
