# 5. 道具和背包

[Italiano](../../../../it/porting/python/guide/05-items.md) · [English](../../../../en/porting/python/guide/05-items.md) · [Français](../../../../fr/porting/python/guide/05-items.md) · [Español](../../../../es/porting/python/guide/05-items.md) · [Deutsch](../../../../de/porting/python/guide/05-items.md) · [日本語](../../../../ja/porting/python/guide/05-items.md) · [目录](../00-index.md)

## 要点

| 我想要…… | 使用 |
|---|---|
| 添加到背包 | `player.bag.add("potion", 3)` |
| 知道它有没有用 | `item_service.can_use(item, pokemon)` |
| 对队伍成员使用 | `item_service.use_on_party(player, "potion", 0)` |
| 让宝可梦携带 | `pokemon.set_held_item("leftovers")` |

- **会触发的事件：** `item_used`，必要时还有 `level_up` 和 `evolution`
- **你可以改变：** 在 `items/*.json` 里添加新道具
- **全部细节：** [`item_service`](../reference/02-pokemon-trainers.md)

## 背包

```python
player.bag.add("potion", 3)  # 告诉你实际放进去了多少个
player.bag.remove("potion")  # 如果数量不够就返回 False
player.bag.count("potion")
player.bag.has("town_map")  # 对关键道具很方便
```

对于背包菜单，每次请求一个**口袋**：

```python
for tiaomu in player.bag.pocket(pokelib.ItemCategory.MEDICINE):
    name = game.localization.text("item." + tiaomu.item_id)

    print(f"{name} x{tiaomu.quantity}")
```

口袋有：`Medicine`、`Ball`、`Machine`（TM）、`HiddenMachine`（HM）、`Evolution`、`Battle`、`Berry`、`Key`、`Misc`。

## 使用一个道具

```python
items = game.item_service
shangyao = game.data.item("potion")

if items.can_use(shangyao, pokemon):
    jieguo = items.use_from_bag(player.bag, "potion", pokemon)
    for yuju in jieguo.messages:
        print(yuju)
```

- `can_use` 不会改变任何东西：用它把无用的选项变灰。
- `use_from_bag` **只有在真的起了作用时**才会消耗道具。
- 消息已经翻译好了。
- `jieguo.level_up` 和 `jieguo.evolved_into` 告诉你是否要显示动画。

对于队伍里的宝可梦，在游戏进行中请优先使用 `use_on_party`：它做同样的事，并且也会执行事件（`item_used`、`level_up`、`evolution`）。

```python
jieguo = game.item_service.use_on_party(player, "rare_candy", 0)
```

**TM 和 HM 只对能学的宝可梦有效：** 只有当宝可梦的种类在 `machines` 里列出了这个招式时，TM 或 HM 才能用在它身上（见[你自己的内容](09-your-content.md#种类)）。请先用 `pokemon.can_learn_by_machine("thunderbolt")` 或 `item_service.can_use` 检查：如果这个种类学不了、已经会了，或者没有空位而你又没有选择要遗忘的招式，它就会告诉你 `false`。

有些道具要求选择一个招式（PP 回复药、PP 提升剂、对有四个招式的宝可梦使用的 TM）：

```python
xuanze = pokelib.ItemUseContext()
xuanze.move_slot = 1  # 恢复哪个招式
xuanze.replace_move_slot = 3  # 遗忘哪个招式
game.item_service.use_from_bag(player.bag, "ether", pokemon, xuanze)
```

## 一个道具能做什么

你在它的 JSON 文件里决定，不需要代码：

| 效果 | 例子 |
|---|---|
| 恢复 HP | 伤药 |
| 治疗一种状态 | 解毒药、万能药 |
| 复活 | 活力碎片 |
| 恢复 PP | PP 单项回复、PP 多项回复 |
| 提升等级 | 神奇糖果 |
| 给予基础点数 | 蛋白质 |
| 提高最大 PP | PP 提升剂 |
| 让宝可梦进化 | 进化石 |
| 教一个招式 | TM（会消耗）、HM（保留） |
| 捕获 | 球（只在战斗中） |

其他道具有别的用途：[钓竿和驱虫喷雾](10-world.md#钓鱼和驱虫)，以及**携带**的那些。

## 携带的道具

```python
pokemon.set_held_item("leftovers")  # 吃剩的东西
pokemon.set_held_item("")  # 拿走
```

它们在战斗中自己起作用：在恰当的时候吃下的树果、吃剩的东西、木炭、讲究头带、生命宝珠、气势头带、学习装置等等。在背包和宝可梦之间移动道具，是你的菜单的工作（先 `remove`，再 `set_held_item`）。

购买和出售：[商店](11-places-and-people.md#商店)。

示例：`item_service_example`。

继续：[6. 战斗](06-battles.md)
