# 4. 世界

[← 参考](00-index.md) · [Italiano](../../../../it/porting/python/reference/04-world.md) · [English](../../../../en/porting/python/reference/04-world.md) · [Français](../../../../fr/porting/python/reference/04-world.md) · [Español](../../../../es/porting/python/reference/04-world.md) · [Deutsch](../../../../de/porting/python/reference/04-world.md) · [日本語](../../../../ja/porting/python/reference/04-world.md)

指南章节：[世界](../guide/10-world.md)、[游戏循环](../guide/12-game-loop.md)。

**本页内容**

| 条目 | 用途 |
|---|---|
| [ExplorationService: `exploration`](#explorationservice-exploration) | 按一次键，一次调用 |
| [WorldService: `world`](#worldservice-world) | 位置、格子、建筑和飞行 |
| [EncounterService: `encounters`](#encounterservice-encounters) | 野生宝可梦、钓鱼和驱虫 |
| [InteractionService: `interactions`](#interactionservice-interactions) | 对话和拾取 |
| [ClockService: `clock`](#clockservice-clock) | 游戏里的时间 |
| [TimeOfDayService: `time_of_day`](#timeofdayservice-time_of_day) | 时间段 |

## ExplorationService: `exploration`

这是高层服务：按一次键，一次调用。

### 方法

| 方法 | 作用 |
|---|---|
| `step(state, fangxiang)` | 门、移动、事件、训练家、遭遇 |
| `confirm(state)` | 行动键：门、对话、物品、事件 |
| `view(player)` | 一个用于绘制的 `WorldView` |
| `fly_to(player, ditu)` | 飞行，连同它的事件 |
| `wild_battle(player, yesheng)` | 准备好的 `BattleSetup` |
| `finish_wild(player, jieguo, diren)` | 执行 `wild_victory`、`caught` 或 `fled` |

### 示例

```python
result = game.exploration.step(state, pokelib.Direction.UP)
if result.outcome == pokelib.StepOutcome.NEEDS_MOVE:
    print(f"需要 {result.required_move}")
if result.wild_encounter:
    session = game.battle_sessions.wild(player, result.wild)
if result.trainer_id:
    session = game.battle_sessions.trainer(player, result.trainer_id)
view = game.exploration.view(player)
```

### 你能用它做什么

一场冒险的整个循环，2D 或 3D 都行。

### 替换

如果规则的顺序不合你意，就用 `world`、`events`、`trainer_encounters` 和 `encounters` 写你自己的循环。要知道，这样一来 `map_enter`、`talk`、`step_taken` 之类不会自己触发：需要你用 `events.run` 来执行。

### 库内部使用者

无。一个包装器就够了。

## WorldService: `world`

这是底层：位置和格子，不带事件。

### 方法

| 方法 | 作用 |
|---|---|
| `current_map`、`current_building`、`tile_at` | 你在哪里 |
| `check(player, fangxiang)` | 会发生什么 |
| `move(player, fangxiang)` | 移动 |
| `can_destroy`、`destroy` | 居合斩、碎岩 |
| `fly_destinations`、`can_fly`、`fly_to` | 飞行 |
| `can_enter`、`enter`、`can_leave`、`leave` | 建筑 |
| `mark_visited(player, ditu)` | 把地图标记为已访问（对飞行有用）：事件 `map_enter` 做这件事 |
| `turn(player, fangxiang)` | 让玩家转向：`building_enter`、`building_exit` 和 `fly_to` 做这件事 |
| `location_exists(player)`、`move_to_start(player)` | 保存的地图还存在吗？以及把玩家放回起点：`game_loaded` 使用它们 |

`MoveCheck` 说明 `Moved`、`Warped`、`Blocked` 或 `NeedsMove`。场景进行期间一切都被锁住。

### 示例

```python
if game.world.can_destroy(player):
    game.world.destroy(player)
if game.world.check(player, pokelib.Direction.LEFT).allowed:
    game.world.move(player, pokelib.Direction.LEFT)
```

### 你能用它做什么

小地图、自动寻路、显示能走到哪里的光标。

### 替换

不行。格子、地图和飞行点在 JSON 里。

### 库内部使用者

事件、交互、探索、遭遇、商店、中心、训练家。

## EncounterService: `encounters`

### 方法

| 方法 | 作用 |
|---|---|
| `table(ditu, leixing, shike)` | 可能遇到谁，带权重 |
| `roll(ditu, leixing, shike)` | 抽取其中一只 |
| `on_step(state)` | 每一步的掷骰：格子、特性、驱虫喷雾 |
| `can_fish`、`fish` | 钓鱼 |
| `use_repel(player, daoju)` | 驱虫喷雾 |

### 示例

```python
for entry in game.encounters.table("route_1", "grass", 12):
    print(f"{entry.species_id} {entry.weight}")
if game.encounters.can_fish(player, "old_rod"):
    hooked = game.encounters.fish(state, "old_rod")
```

### 你能用它做什么

图鉴的栖息地页面、沙沙作响的草丛、强制遭遇。

### 替换

不行。谁在哪里出现由种类 JSON 里的 `encounters` 决定。概率在 `config/world.json` 的格子里。

### 库内部使用者

探索。

## InteractionService: `interactions`

`interact(player, fangxiang)` 查看面前的格子：对话、拾取，或者发现一个事件。它设置标记，对地上的物品则触发事件 `item_found`，把它放进背包，背包满了就放进电脑（`pokelib.InteractionKind.PICKUP_TO_PC`）。如果哪里都放不下（`PickupBagFull`），它就留在地图上。它返回事件的 id，但**不执行它**：执行由 `exploration.confirm` 完成。

### 示例

```python
found = game.interactions.interact(player)
if found.kind == pokelib.InteractionKind.TALK:
    print(game.localization.text(found.text_key))
```

### 替换

不行。人物和物品在地图的 JSON 里。

### 库内部使用者

探索。

## ClockService: `clock`

### 方法

| 方法 | 作用 |
|---|---|
| `day`、`hour`、`minute`、`period` | 读取游戏里的时间 |
| `advance(state, shijiMiao)` | 让时间流逝，累计游戏时间 |
| `skip_minutes(state, fenzhong)` | 向前跳 |
| `set_time(state, xiaoshi, fenzhong)` | 设置时间 |

执行 `time_of_day_changed`。只有你调用时时钟才走。

### 示例

```python
game.clock.advance(state, 1)
game.clock.set_time(state, 22)
print(game.clock.period(state).id)
```

### 你能用它做什么

白天的光照、睡觉、夜间事件。

### 替换

速度和起始时间在 `config/world.json`。调用 `set_time` 就可以用电脑的时间。

### 库内部使用者

遭遇、探索。

## TimeOfDayService: `time_of_day`

`periods`、`period_at(shike)`、`matches(shiduanId, shike)`。

### 示例

```python
now = game.time_of_day.period_at(21)
print(now.id)
```

### 替换

时间段在 `config/world.json`。

### 库内部使用者

时钟、遭遇。
