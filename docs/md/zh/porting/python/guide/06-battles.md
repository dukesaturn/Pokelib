# 6. 战斗

[Italiano](../../../../it/porting/python/guide/06-battles.md) · [English](../../../../en/porting/python/guide/06-battles.md) · [Français](../../../../fr/porting/python/guide/06-battles.md) · [Español](../../../../es/porting/python/guide/06-battles.md) · [Deutsch](../../../../de/porting/python/guide/06-battles.md) · [日本語](../../../../ja/porting/python/guide/06-battles.md) · [目录](../00-index.md)

战斗的循环已经写好了。你只需要回答两个问题：**玩家做什么？** 以及 **我怎样展示发生的事？**

```mermaid
sequenceDiagram
    participant G as 你的游戏
    participant M as 战斗引擎
    G->>M: run(setup, controller, observer)
    loop 每个回合
        M->>G: choose_action (controller)
        M->>G: on_event, on_event... (observer)
    end
    M-->>G: 结果：胜利、失败、捕获、逃跑
```

## 要点

| 我想要…… | 使用 |
|---|---|
| 终端或测试里的战斗 | `battle_engine.run(setup, controller, observer)` |
| 按帧运行的游戏里的战斗 | `battle_sessions.wild(player, yesheng)` |
| 地图上的训练家 | `trainer_encounters.challenge(player, id, controller, observer)` |
| 一个自动的玩家 | `battle_ais.create_controller("smart")` |

- **会触发的事件：** `level_up`、`pokemon_fainted`、`move_learn_requested`；结束时是 `victory`、`wild_victory`、`caught` 或 `fled`
- **你可以改变：** 用你自己的类改变 controller、observer 和 AI；数值和天气在 `battle.json` 里
- **全部细节：** [战斗](../reference/03-battle.md)

## 最简单的战斗

决定放在 **controller** 里，呈现放在 **observer** 里：

```python
import pokelib


class DiYiGeZhaoshi(pokelib.BattleController):
    def choose_action(self, battle):
        return pokelib.BattleAction.fight(0)

    def choose_switch(self, battle):
        return battle.first_able_index(0)


class Xianshi(pokelib.BattleObserver):
    def __init__(self, text):
        self.text = text

    def on_event(self, event):
        print(pokelib.describe_battle_event(event, self.text))


game = pokelib.create_game_context()
state = game.new_game("player", "红")
state.player.receive_pokemon(game.pokemon_factory.create("charmander", 8))

wild = game.pokemon_factory.create("pidgey", 4)
setup = pokelib.BattleSetup.against_wild(state.player, wild)
outcome = game.battle_engine.run(setup, DiYiGeZhaoshi(), Xianshi(game.localization))

# 如果你输了，就应用后果
game.defeat.resolve(state.player, outcome)
```

这是最底层的控制：`run` 只是执行战斗而已。在一场野生战斗之后，请调用 `finish_wild`，它会触发 `wild_victory`、`caught` 或 `fled`（因此也就有了进化）：

```python
diren = [game.pokemon_factory.create("pidgey", 4)]

jieguo = game.battle_engine.run(
    pokelib.BattleSetup.against_wild(player, diren),
    controller,
    observer,
)

game.exploration.finish_wild(player, jieguo, diren)
game.defeat.resolve(player, jieguo)
```

`battle_sessions.wild` 已经自己做了这一切。

对战训练家时，只有准备工作不同：

```python
duishou = game.trainer_factory.create_npc("rival_blue")
game.battle_engine.run(pokelib.BattleSetup.against_trainer(player, duishou), controller, observer)
```

（对于地图上的训练家，用 [`challenge`](11-places-and-people.md#地图上的训练家) 更方便，它还会记录胜利。）

## 玩家的行动

| 行动 | 做什么 | 备注 |
|---|---|---|
| `BattleAction.fight(geizi)` | 使用一个招式 | 至少需要 1 点 PP |
| `BattleAction.switch_to(weizhi)` | 更换宝可梦 | 被困住时不行 |
| `BattleAction.use_item(id, weizhi)` | 使用一个道具 | 对队伍的一个成员 |
| `BattleAction.throw_ball(id)` | 投出一个球 | 只限野生 |
| `BattleAction.run()` | 逃跑 | 只限野生 |

所有 PP 都用完之后，宝可梦会自己使用挣扎。

一个不可能的行动不会让你损失回合：引擎会再次询问。连续 8 次错误回答之后，它会抛出 `RuntimeError`，所以请仔细检查菜单。

## controller 能读取什么

```python
battle.active(0)  # 你场上的宝可梦
battle.active(1)  # 对手
battle.stage(0, pokelib.StageStat.ATTACK)  # 能力提升
battle.weather
battle.terrain
battle.turn
battle.kind  # 野生还是训练家
battle.history.last_move()  # 之前发生了什么
```

0 号一方是玩家，1 号一方是对手。

## 显示事件

发生的每件事都以 `BattleEvent` 的形式到来：一个键加上一些参数。要一段现成的文本，用 `describe_battle_event`。要做动画，就看这个键：

```python
def animate(e):
    if e.key == "damage":
        fang = e.number("side")
        hp = e.number("hp")
        zuida = e.number("maxHp")
        # 让血条下降
```

最有用的键：`send_out`、`switch_out`、`move_used`、`missed`、`damage`、`critical`、`super_effective`、`fainted`、`status_inflicted`、`stat_rose`、`stat_fell`、`ball_thrown`、`ball_shakes`、`caught`、`exp_gained`、`level_up`、`wants_to_learn`、`money_gained`、`battle_won`、`battle_lost`。完整的清单是 `data/locales/en.json` 里的 `battle.*` 条目。

## 在按帧运行的游戏里战斗

`run` 要等战斗结束才返回：在终端里很完美，但如果你每秒要绘制 60 次，就很不方便。请使用一个**会话**：战斗自己运行，你在每一帧去询问它。

```python
# 或者 wild(player, yesheng)
huihua = game.battle_sessions.trainer(player, "youngster_joey")

# 在你的绘制循环里：
xinxi = huihua.poll()

if isinstance(xinxi, pokelib.BattleStep):
    # bu.message：那句话
    # bu.change：要做动画的内容（登场、退场、失去 HP、倒下、攻击）
    ...
elif isinstance(xinxi, pokelib.BattlePrompt):
    # xuanze.menu：招式、后备、道具、能不能逃跑
    # xuanze.fighters：谁在场上
    # 当玩家选好之后
    huihua.answer(pokelib.BattleAction.fight(0))
elif isinstance(xinxi, pokelib.BattleFinished):
    # jieshu.outcome；如果出了问题，还有 jieshu.error
    ...
```

- `poll()` 从不等待：它返回下一条新消息，或者什么都不返回。
- 菜单已经准备好了：名字已翻译，只有有意义的道具，只有可能的更换。
- 战斗进行期间，**不要修改玩家**：引擎正在对它工作。等待 `BattleFinished`。
- 销毁会话会中断战斗。

## 对手：AI

每个训练家在文件里选择自己的 AI（`"ai": "smart"`）。

| Id | 怎么打 |
|---|---|
| `random` | 随机（野生宝可梦） |
| `greedy` | 选造成伤害最多的招式 |
| `smart` | 和 `greedy` 一样，但会更换宝可梦并使用治疗 |

想要你自己的？实现 `BattleAI`，并在启动时注册它：

```python
class Guzhi(pokelib.BattleAI):
    def choose_action(self, battle, side, slot):
        return pokelib.BattleAction.fight(0)

    def choose_switch(self, battle, side):
        return battle.first_able_index(side)


game.battle_ais.add("guzhi", Guzhi)
```

AI 也可以**代替玩家**来玩（演示、测试、自动战斗）：

```python
zidong = game.battle_ais.create_controller("greedy")

game.battle_engine.run(pokelib.BattleSetup.against_wild(player, wild_pokemon), zidong)
```

## 双打及更多的战斗

每一方有多少只宝可梦是一个数据：在 `config/battle.json` 里、在训练家的文件里，或者针对某一场战斗。

```python
setup = pokelib.BattleSetup.against_trainer(player, duishou, active_per_side=2)

game.battle_engine.run(setup, controller, observer)
```

- 你场上的每一只宝可梦，`chooseAction` 都会被调用一次；`battle.acting_slot` 告诉你是哪一只。
- 目标这样选择：`BattleAction.fight(0).at(1, 1)`（1 号一方，1 号位置）。
- 有些招式会打中所有人，对每个人造成的伤害更少。
- 对于野生宝可梦之间的双打战斗，把一个 `Pokemon` 的 list 传给 `againstWild`。

## 异常状态

灼伤、冰冻、麻痹、中毒、剧毒和睡眠都是**代码中的行为**，每个一个类，按 id 注册。引擎在每个回合，都会询问宝可梦身上的状态该怎么做。

```mermaid
flowchart TD
    turno["一只宝可梦的回合开始"] --> early{"状态的阶段是<br/>BeforeFlinch？"}
    early -- "是（睡眠、冰冻）" --> a1["before_action：能行动吗？"]
    early -- 否 --> flinch
    a1 -- 是 --> flinch["畏缩"]
    a1 -- 否 --> fine["跳过回合"]
    flinch --> late{"状态的阶段是<br/>AfterFlinch？"}
    late -- "是（麻痹）" --> a2["before_action：能行动吗？"]
    a2 -- 是 --> mossa["使用招式"]
    a2 -- 否 --> fine
    late -- 否 --> mossa
    mossa --> res["回合结束时：residual_damage"]
```

六个标准行为（灼伤、冰冻、麻痹、中毒、剧毒、睡眠）已经注册好了。**数值**（百分比、持续时间、伤害的比例）仍然在 JSON 里：就是 `battle.json` 里的那些，类从那里读取它们。

一个行为（`StatusEffect`）可以定义下面这些，全都是可选的：

| 方法 | 引擎什么时候调用它 | 默认 |
|---|---|---|
| `initial_counter(random, config)` | 应用状态时：持续时间或初始计数器 | 0 |
| `phase` | 回合开始的检查在畏缩之前还是之后 | `AfterFlinch` |
| `before_action(counter, random, config)` | 回合开始时：返回 `StatusTurn{acts, cure, event}`：能不能行动、要不要治愈、显示什么消息 | 行动 |
| `residual_damage(counter, maxHp, config)` | 回合结束时：要扣除的 HP（0 = 不扣） | 0 |
| `modify_speed(speed)` | 计算回合顺序时 | 不变 |
| `physical_attack_multiplier(config)` | 物理攻击时 | 1 |
| `catch_bonus(config)` | 投出精灵球时 | `catchOtherStatusBonus` |
| `cured_by(zhuangtai)` | 道具治疗时：解毒药也能治愈剧毒 | 只治愈自己的 |

### 替换一个标准状态

```python
class YanzhongZhuoshang(pokelib.StatusEffect):
    def id(self):
        return "burn"

    def physical_attack_multiplier(self, config):
        return 0.25

    def residual_damage(self, counter, max_hp, config):
        return max(1, max_hp // 4)


game.status_effects.replace(YanzhongZhuoshang())
```

从现在起，灼伤会扣掉四分之一的 HP，并把物理攻击降到 25%。如果你想保留基本规则再添加点什么，就在你的类里放一个 `BurnStatusEffect` 并调用它，就像事件那样。

### 添加一个新状态

需要三件事：在数据里**声明 id**、**编写行为**，以及**使用它**。

1. 在 `config/battle.json` 里，写 `"customStatuses": ["drowsy"]` 这个清单。id 不能为空、不能重复，也不能和标准的相同。你还要在各种语言里添加文本 `status.drowsy`，这样才能在界面上看到它。
2. 编写这个类并注册它。这个 id 必须已经被声明，否则 `add` 会抛出 `ValueError`：

```python
class Kunyi(pokelib.StatusEffect):
    def id(self):
        return "drowsy"

    def phase(self):
        return pokelib.StatusPhase.BEFORE_FLINCH

    def before_action(self, counter, random, config):
        if random.chance(50):
            return pokelib.StatusTurn(False, False, "dozing")
        return pokelib.StatusTurn()

    def modify_speed(self, speed):
        return speed * 3 // 4


game.status_effects.add(Kunyi())
```

3. 在一个招式、一个道具或一个特性里使用 `"status": "drowsy"`，和标准的状态一样。

`dozing` 是战斗事件的键，在宝可梦跳过回合时出现：你的界面可以把它显示出来（自带的那些键的清单在[显示事件](#显示事件)里）。

如果你声明了一个状态却忘了注册它的行为，**不会发生什么严重的事**：这个状态会被应用、被保存和读取，但什么都不做。`game.status_effects.missing()` 会列出那些没有行为的状态：请在启动时检查它。

存档把状态记成文本，所以新状态会自己保存和读取。但要记住，如果之后你把 `drowsy` 从 `customStatuses` 里去掉，带有 `drowsy` 的存档就会被**拒绝**。

在游戏里你可以监听 `status_applied` 和 `status_cured`（空事件，见[事件](02-events.md#从游戏中观察事件)）：`subject` 是状态的 id，`index` 是队伍里的那只宝可梦。它们只对**你的**宝可梦触发，并且在战斗线程上。

完整的示例：`status_effects_example`。

## 天气和场地

一场战斗可以带着某种氛围开始，比如在沙漠里：

```python
setup = pokelib.BattleSetup.against_wild(
    player,
    wild_pokemon,
    weather="sandstorm",    # rain, sun, sandstorm, hail
    terrain="grassy",       # grassy, electric, misty
)
```

战斗过程中，是招式在改变它们。你可以在数据里发明新的。

## 引擎负责什么

优先度和速度、会心一击、属性、状态、能力提升、天气、场地、特性、携带的道具、多段攻击的招式、需要两个回合的招式、会困住对手的招式、混乱、着迷、守住、屏障、变身、模仿、仿效、战斗中的形态、捕获、逃跑、经验值、基础点数和奖金。

`run` 自己**不会**做的事：战斗结束的事件（野生用 `finish_wild`，训练家用 `challenge`）和战败的后果（[`defeat`](10-world.md#战败)）。

示例：`battle_engine_example`、`battle_session_example`、`battle_mechanics_example`。

继续：[7. 文本和随机性](07-text-and-random.md)
