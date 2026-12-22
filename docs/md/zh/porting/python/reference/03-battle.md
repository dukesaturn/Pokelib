# 3. 战斗

[← 参考](00-index.md) · [Italiano](../../../../it/porting/python/reference/03-battle.md) · [English](../../../../en/porting/python/reference/03-battle.md) · [Français](../../../../fr/porting/python/reference/03-battle.md) · [Español](../../../../es/porting/python/reference/03-battle.md) · [Deutsch](../../../../de/porting/python/reference/03-battle.md) · [日本語](../../../../ja/porting/python/reference/03-battle.md)

指南章节：[战斗](../guide/06-battles.md)。`Battle` 和 `BattleAction` 对象在[模型](06-models.md#战斗)里。

**本页内容**

| 条目 | 用途 |
|---|---|
| [BattleEngine: `battle_engine`](#battleengine-battle_engine) | 执行一整场战斗 |
| [StatusRegistry: `status_effects`](#statusregistry-status_effects) | 注册异常状态 |
| [StatusEffect](#statuseffect) | 一种状态的行为 |
| [BattleController](#battlecontroller) | 玩家在战斗中的选择（由你编写） |
| [BattleObserver](#battleobserver) | 接收战斗中发生的事（由你编写） |
| [BattleAI](#battleai) | 对手的选择 |
| [BattleAIRegistry: `battle_ais`](#battleairegistry-battle_ais) | 注册 AI |
| [BattleSessionService: `battle_sessions`](#battlesessionservice-battle_sessions) | 在按帧循环里的战斗 |

## BattleEngine: `battle_engine`

`run(setup, controller, observer)` 执行整场战斗并返回结果：`Won`、`Lost`、`Caught`、`Escaped`。observer 可以省略。

### 方法

| `BattleSetup` | 作用 |
|---|---|
| `against_wild(player, pokemon)` | 野生战斗，也可以传一个 vector |
| `against_trainer(player, npc)` | 和训练家的战斗 |
| `.with_active_per_side(n)` | 双打、三打…… |
| `.with_weather(id)`、`.with_terrain(id)` | 初始天气或场地 |

### 示例

```python
automatic = game.battle_ais.create_controller("smart")
setup = pokelib.BattleSetup.against_wild(
    player,
    game.pokemon_factory.create("zubat", 10),
    active_per_side=1,
    weather="rain",
)

outcome = game.battle_engine.run(setup, automatic)
```

`run` 不执行战斗结束的事件。野生战斗之后调用 `exploration.finish_wild`。战败之后调用 `defeat.resolve`。对地图上的训练家使用 `trainer_encounters.challenge`，它还会处理胜利。

### 你能用它做什么

竞技场、试验战斗、AI 对 AI 的模拟、雨中的双打。

### 替换

引擎不能换。通过 `config/battle.json`（数值、天气、场地）、JSON 里的招式、特性和道具，以及 AI 来改变它。

### 库内部使用者

地图上的训练家和战斗会话。

## StatusRegistry: `status_effects`

保存每种异常状态的行为。六个标准类已经注册好了。说明、表格和示例见[战斗：异常状态](../guide/06-battles.md#异常状态)。

### 方法

| 方法 | 作用 |
|---|---|
| `add(xiaoguo)` | 注册一个行为；如果 id 已经注册或未声明，抛出 `ValueError` |
| `replace(xiaoguo)` | 注册或替换 |
| `has(id)` | 这个 id 有行为吗？ |
| `effect(zhuangtai)` | 一种状态的行为（缺少时返回一个什么都不做的） |
| `missing()` | 已声明但没有行为的状态 |

### 替换

用 `replace`。新状态在 `battle.json` 的 `custom_statuses` 里声明。

### 库内部使用者

战斗引擎、伤害计算、治疗道具和存档（用来识别 id）。

## StatusEffect

**一种**异常状态的行为。如果你想要一个新的或不同的状态，**由你编写**，然后在 `status_effects` 里注册。

只有 `id` 是必须的：其他每个方法都有一个不改变任何东西的默认行为。

### 方法

| 方法 | 决定 |
|---|---|
| `id` | 针对哪种状态 |
| `initial_counter` | 初始计数器（例如睡眠的回合数） |
| `phase` | 在畏缩之前还是之后起作用 |
| `before_action` | 宝可梦能不能行动、会不会痊愈 |
| `residual_damage` | 回合结束的伤害 |
| `modify_speed`、`physical_attack_multiplier` | 对能力值的修正 |
| `catch_bonus` | 对捕获的帮助有多大 |
| `cured_by(zhiliao)` | 某种治疗能否解除它 |

完整的示例见[战斗：异常状态](../guide/06-battles.md#异常状态)。

## BattleController

决定玩家做什么。**由你编写。**

### 方法

| 方法 | 什么时候 |
|---|---|
| `choose_action(battle)` | 每个回合，每个出场位置一次（`battle.acting_slot`） |
| `choose_switch(battle)` | 当你必须派出另一只宝可梦时 |

如果行动无效，会再次询问。连续 8 次错误尝试之后，引擎抛出错误。

### 你能用它做什么

菜单、来自网络的指令、回放、测试里的自动玩家。

### 替换

它就是为此而设计的。`create_ai_controller(ai)` 把一个 AI 变成 controller。

## BattleObserver

`on_event(event)` 接收发生的一切。**由你编写。**

### 示例

```python
class Sounds(pokelib.BattleObserver):
    def on_event(self, event):
        if event.key == "critical":
            print("BAM")
```

### 你能用它做什么

文本、动画、声音、日志、统计。键的清单见[战斗事件](07-events.md#战斗事件)。

## BattleAI

替对手做决定。

### 方法

| 方法 | 作用 |
|---|---|
| `choose_action(battle, fang, weizhi)` | 招式 |
| `choose_switch(battle, fang)` | 替换上场的宝可梦 |

自带 `random`、`greedy` 和 `smart`。

## BattleAIRegistry: `battle_ais`

### 方法

| 方法 | 作用 |
|---|---|
| `add(id, gongchang)` | 注册，如果 id 已存在就**替换** |
| `has(id)`、`ids` | 知道里面有什么 |
| `create(id)` | 一个新的 AI |

### 替换

**替换一个 AI：** 编写类并注册它。训练家在自己的 JSON 里用 `"ai": "first_move"` 来使用它。如果你注册 `"smart"`，所有使用它的人的 AI 都会改变。

```python
class FirstMoveAi(pokelib.BattleAI):
    def choose_action(self, battle, side, slot):
        moves = battle.active(side, slot).moves

        for index, move in enumerate(moves):
            if move.pp > 0:
                return pokelib.BattleAction.fight(index)

        return pokelib.BattleAction.fight(0)

    def choose_switch(self, battle, side):
        return battle.first_able_index(side)
```

```python
game.battle_ais.add("first_move", FirstMoveAi)
```

请在 `create_game_context()` 之后立刻注册它。

## BattleSessionService: `battle_sessions`

当你的游戏是按帧循环、不能停在 `run` 里面时就需要它。

### 方法

| 方法 | 作用 |
|---|---|
| `wild(player, pokemon)` | 野生战斗，带战斗结束事件 |
| `trainer(player, id)` | 地图上的训练家，带 `victory` |
| `start(player, duishou, fight)` | 一场由你构建的战斗 |
| `menu(battle, weizhi, qiangzhi)` | 合法的选项，在你的 controller 里也很有用 |

`BattleSession` 有两个方法：`poll()` 和 `answer(xingdong)`。`poll` 返回 `BattleStep`（一句话和一个要做动画的变化）、`BattlePrompt`（轮到你了）或 `BattleFinished`。

### 示例

```python
session = game.battle_sessions.wild(player, [game.pokemon_factory.create("pidgey", 4)])
over = False

while not over:
    update = session.poll()

    if update is None:
        continue

    if isinstance(update, pokelib.BattleStep):
        print(update.message)

    if isinstance(update, pokelib.BattlePrompt):
        session.answer(pokelib.BattleAction.run())

    over = isinstance(update, pokelib.BattleFinished)
```

战斗运行在另一个线程上。战斗期间执行的你的事件也运行在那里。会话打开期间，除了回应之外，不要从你的线程修改玩家。销毁会话会中断战斗。

### 替换

用 `start` 传入你自己的战斗函数，例如用来添加天气：

```python
foes = [game.pokemon_factory.create("geodude", 12)]


def fight(controller, observer):
    setup = pokelib.BattleSetup.against_wild(player, foes, weather="rain")

    return game.battle_engine.run(setup, controller, observer)


rainy = game.battle_sessions.start(player, foes, fight)
```

### 库内部使用者

无。一个包装器就够了。
