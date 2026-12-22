# 7. 文本、语言和随机性

[Italiano](../../../../it/porting/python/guide/07-text-and-random.md) · [English](../../../../en/porting/python/guide/07-text-and-random.md) · [Français](../../../../fr/porting/python/guide/07-text-and-random.md) · [Español](../../../../es/porting/python/guide/07-text-and-random.md) · [Deutsch](../../../../de/porting/python/guide/07-text-and-random.md) · [日本語](../../../../ja/porting/python/guide/07-text-and-random.md) · [目录](../00-index.md)

## 要点

| 我想要…… | 使用 |
|---|---|
| 一段翻译好的文本 | `localization.text("move.ember")` |
| 切换语言 | `localization.set_language("zh")` |
| 掷一个骰子 | `random.next_int(1, 6)` |

- **会触发的事件：** 无
- **你可以改变：** `locales/*.json` 里的文本；用 `random_seed` 改变种子
- **全部细节：** [文本和随机性](../reference/01-context-data.md)

## 输入 id，输出文本

代码里没有给玩家看的句子。对象给你 id（`charmander`、`ember`），由本地化把它们翻译出来。

```python
loc = game.localization

loc.text("species." + pokemon.species.id)
loc.text("move.thunderbolt")
loc.text("message.item.hp_restored", pokemon="皮卡丘", amount="20")

loc.language = "en"    # 你想什么时候切换都行
```

对于语言菜单：`loc.languages()` 和 `loc.language_name("zh")`。

## 键

| 什么 | 键 |
|---|---|
| 种类、招式、道具 | `species.<id>`、`move.<id>`、`item.<id>` |
| 种类的描述、蛋组 | `species_description.<id>`、`egg_group.<id>` |
| 特性 | `ability.<id>`、`ability_description.<id>` |
| 属性、性格、能力、状态、性别 | `type.<id>`、`nature.<id>`、`stat.<id>`、`status.<id>`、`gender.<id>` |
| 背包的口袋 | `category.<id>` |
| 地图、建筑、tile | `map.name.<id>`、`building.name.<id>`、`building_kind.<类型>`、`tile.<id>` |
| 一天中的时间、天气、场地 | `time_of_day.<id>`、`weather.<id>`、`terrain.<id>` |
| 训练家 | `trainer.name.<id>`、`trainer_class.<职业>` |
| 任务 | `quest.name.<id>`、`quest.description.<id>`、`quest.objective.<id>.<目标>` |
| 商店 | `shop.name.<id>` |

你可以在同样的文件里添加**你自己的键**（菜单、对话），并用 `text` 读取它们。

如果所选语言里缺少某个键，就使用英语；如果英语里也缺，屏幕上就显示这个键。不会崩溃，而且错误一眼就能看到。

## 随机性

所有的偶然都经过同一个服务。你自己的东西也请用它：

```python
suiji = game.random
suiji.next_int(1, 6)  # 包含两端
suiji.chance(25)  # 四次里有一次为真
suiji.next_double()  # 0 到 1 之间
```

只要 `random_seed` 相同、选择相同，游戏就会一模一样地重现：对测试、回放和重现一个 bug 都很宝贵。

示例：`localization_example`、`random_example`。

继续：[8. 保存](08-saving.md)
