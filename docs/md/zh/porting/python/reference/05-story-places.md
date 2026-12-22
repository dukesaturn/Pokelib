# 5. 故事和地点

[← 参考](00-index.md) · [Italiano](../../../../it/porting/python/reference/05-story-places.md) · [English](../../../../en/porting/python/reference/05-story-places.md) · [Français](../../../../fr/porting/python/reference/05-story-places.md) · [Español](../../../../es/porting/python/reference/05-story-places.md) · [Deutsch](../../../../de/porting/python/reference/05-story-places.md) · [日本語](../../../../ja/porting/python/reference/05-story-places.md)

指南章节：[人物、地点和故事](../guide/11-places-and-people.md)。

**本页内容**

| 条目 | 用途 |
|---|---|
| [StoryService: `story`](#storyservice-story) | 剧情标记 |
| [QuestService: `quests`](#questservice-quests) | 任务和奖励 |
| [EventService: `events`](#eventservice-events) | 注册、替换和执行事件 |
| [DescriptiveEventService: `descriptive_events`](#descriptiveeventservice-descriptive_events) | 让世界停下来的场景 |
| [ShopService: `shops`](#shopservice-shops) | 购买和出售 |
| [CenterService: `center`](#centerservice-center) | 宝可梦中心和电脑 |
| [DefeatService: `defeat`](#defeatservice-defeat) | 输了会发生什么 |
| [TrainerEncounterService: `trainer_encounters`](#trainerencounterservice-trainer_encounters) | 地图上的训练家 |

## StoryService: `story`

### 方法

| 方法 | 作用 |
|---|---|
| `has`、`set`、`clear` | 一个标记 |
| `satisfied(player, tiaojian)` | 全部为真；`!flag` 表示「还没有」 |
| `defeated_flag(xunlianjiaId)` | 胜利标记的名字 |

`set` 和 `clear` 只接受在 `config/world.json` 里声明过的标记。新的标记会执行 `story_flag_set`。

### 示例

```python
if not game.story.satisfied(player, {"!hall_of_fame"}):
    "你是冠军\n"
```

### 你能用它做什么

被挡住的道路、关上的门、会变化的对话。

### 替换

不行。

### 库内部使用者

世界、交互、事件、任务、训练家。

## QuestService: `quests`

### 方法

| 方法 | 作用 |
|---|---|
| `status(player, id)` | `Unavailable`、`Available`、`Active`、`Completable`、`Completed` |
| `objectives(player, id)` | 各个目标以及是否完成 |
| `start`、`complete` | 手动：先检查，然后触发事件 |
| `mark_started`、`grant_rewards` | 纯动作，供事件 `quest_started` 和 `quest_completed` 使用：标记任务并发放奖励（金钱、道具、标记） |
| `available`、`active`、`completed` | 清单 |
| `advance(player)` | 开始并完成一切可能的任务 |

执行 `quest_started` 和 `quest_completed`。放不进背包的奖励会进入 `not_given`。

### 示例

```python
progress = game.quests.advance(player)

for quest_id in game.quests.active(player):
    for objective in game.quests.objectives(player, quest_id):
        mark = "[x] " if objective.done else "[ ] "

        print(mark + game.localization.text(objective.text_key))
```

### 你能用它做什么

任务日志、通知。如果不用 `advance`，你可以让任务由某个 NPC 手动交给玩家接受。

### 替换

任务在 `quests/*.json` 里。`complete` 检查能不能完成，然后由事件 `quest_completed` 发放奖励：想要不同的奖励就替换它。如果你替换了它又想保留标准奖励，调用 `quests.grant_rewards(player, id)`：它发放奖励并设置标记 `quest:<id>:completed`。

### 库内部使用者

无。一个包装器就够了。

## EventService: `events`

### 方法

| 方法 | 作用 |
|---|---|
| `add(shijian)` | 注册；如果 id 已存在则报错 |
| `replace(shijian)` | 注册或替换 |
| `has`、`missing()` | `missing` 列出地图用到但没有注册的事件 |
| `run(player, id, zhuti, suoyin)` 或 `run(player, id, EventPayload)` | 执行；如果 id 不存在则报错 |
| `on_step`、`on_interact` | 哪个地图事件会触发 |
| `has_run`、`text_key` | 是否已经发生过，以及文本的键 |
| `add_observer(hanshu)`、`remove_observer(jubing)` | 监听**每一个**事件，包括空事件。函数收到一个 `EventNotice`（`id`、`subject`、`index`、`amount`）和玩家，在事件完成它那部分**之后**。它运行在触发事件的线程上 |

### 替换

**替换一个事件：** 用 `replace`。见[事件](07-events.md)。

```python
for id in game.events.missing():
    print(f"缺少事件 {id}")
```

### 库内部使用者

几乎所有服务。服务本身不能替换，单个事件可以。

## DescriptiveEventService: `descriptive_events`

让世界停下来的场景，分两步进行。

### 方法

| 方法 | 作用 |
|---|---|
| `add(changjing)` | 注册；不能替换 |
| `start(player, id)` | 调用 `prepare` |
| `execute(player)` | 调用 `run` 然后 `finish` |
| `then(id)`、`has_next`、`start_next` | 场景链 |
| `cancel()` | 取消一切 |
| `active`、`phase`、`frozen`、`has_run` | 状态 |

### 示例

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

在 `start` 和 `execute` 之间世界是静止的：你可以从容地展示场景。

### 库内部使用者

`world`，用来阻止移动。

## ShopService: `shops`

### 方法

| 方法 | 作用 |
|---|---|
| `shop_here(player)` | 你所在建筑的商店 |
| `sell_price(daoju)` | 出售价 |
| `can_buy`、`buy`、`can_sell`、`sell` | 返回一个 `TradeResult` |
| `settle_purchase`、`settle_sale` | 纯动作：移动金钱和道具，没有检查也没有事件 |

`buy` 和 `sell` 做检查，然后金钱和物品的交换由事件 `shop_bought` 和 `shop_sold` 完成，它们调用 `settle_purchase` 和 `settle_sale`。因此你自己的事件可以直接调用它们，做「标准的工作再加点别的」。

### 示例

```python
shop = game.shops.shop_here(player)

if shop:
    for entry in shop.stock:
        print(entry.item_id, entry.price)

if game.shops.buy(player, "potion", 3) == pokelib.TradeResult.NOT_ENOUGH_MONEY:
    print("钱不够")
```

### 替换

商品和价格在 `shops/*.json`，出售百分比在 `config/world.json`。要改变交换过程，替换 `shop_bought` 和 `shop_sold`。要禁止某个动作，使用[包装器](00-index.md#包装器)。

例如，在游戏第 0 天半价，保存在一个标记里：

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

### 库内部使用者

无。一个包装器就够了。

## CenterService: `center`

和每个服务一样，它有**三个层次**的方法（[说明](../guide/00-concepts.md#3-服务两个层次)）。

### 方法

| 层次 | 方法 | 作用 |
|---|---|---|
| 检查 | `can_heal`、`can_use_pc` | 说明你是否在提供该服务的建筑里 |
| 入口 | `heal`、`open_pc`、`deposit`、`withdraw` | 做检查并**触发事件** |
| 纯动作 | `restore`、`store`、`fetch`、`open_storage`、`select_box` | 直接执行，没有检查也没有事件 |
| 读取 | `current_box`、`box_contents` | 不改变任何东西 |
| 物品 | `receive_item` | 把一个道具放进背包或电脑 |

| 入口 | 事件 | 它执行的动作 |
|---|---|---|
| `heal` | `center_healed` | `restore`：治疗队伍并记住中心 |
| `open_pc` | `pc_opened` | `open_storage`：选择有空位的盒子（当前的，然后是下一个） |
| `deposit(player, duiwuSuoyin)` | `pc_deposit` | `store`：把宝可梦移进一个盒子 |
| `withdraw(player, box, geizi)` | `pc_withdraw` | `fetch`：把宝可梦从盒子移到队伍 |

`receive_item(player, daoju, shuliang)` 返回一个 `ItemDestination`：`Bag`（在背包里）、`Pc`（在仓库 `player.pc_items` 里，因为背包满了）或 `None`（哪里都放不下）。事件 `item_found` 做的就是这件事。

要绘制电脑：`box_contents(player, box)` 给出一个 `list[PcSlotView]`，包含每个占用格子的 `slot`、`species_id`、`nickname` 和 `level`；`current_box` 说明打开的是哪个盒子，`select_box` 切换它（不存在则 `IndexError`）。

### 示例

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

### 替换

`heal`、`deposit` 和 `withdraw` 检查地点，然后由事件执行。想要收费治疗就替换 `center_healed`，想要电脑规则就替换 `pc_deposit` 或 `pc_withdraw`，想在打开时选别的盒子就替换 `pc_opened`，想给物品别的去处就替换 `item_found`。在 `pc_withdraw` 里，`index` 是盒子，`amount` 是格子。哪些建筑能治疗由 `buildings/*.json` 决定。

### 库内部使用者

探索（`view().can_heal`）以及事件 `item_found`。

## DefeatService: `defeat`

`resolve(player, jieguo)` 只在你输了时起作用。`handle_defeat(player)` 总是起作用。两者都执行事件 `defeat`，并说明你损失了多少、现在在哪里。

### 示例

```python
defeat = game.defeat.resolve(player, pokelib.BattleOutcome.LOST)
if defeat:
    print(defeat.money_lost)
```

### 替换

百分比、上限和目的地在 `config/world.json`。要别的规则，就替换事件 `defeat`。

### 库内部使用者

无。一个包装器就够了。

## TrainerEncounterService: `trainer_encounters`

### 方法

| 方法 | 作用 |
|---|---|
| `spotter(player)` | 谁看到了你 |
| `is_active`、`defeated`、`can_challenge` | 状态 |
| `challenge(player, id, controller, observer)` | 战斗，带 `trainer_challenged` 和 `victory` |

### 示例

```python
automatic = game.battle_ais.create_controller("greedy")
id = game.trainer_encounters.spotter(player)
if id:
    game.trainer_encounters.challenge(player, id, automatic)
```

### 替换

位置、视野、徽章和标记在地图里。要改变胜利之后发生的事，替换 `victory`。

### 库内部使用者

探索和战斗会话。
