# 1. 上下文、数据、文本和存档

[← 参考](00-index.md) · [Italiano](../../../../it/porting/python/reference/01-context-data.md) · [English](../../../../en/porting/python/reference/01-context-data.md) · [Français](../../../../fr/porting/python/reference/01-context-data.md) · [Español](../../../../es/porting/python/reference/01-context-data.md) · [Deutsch](../../../../de/porting/python/reference/01-context-data.md) · [日本語](../../../../ja/porting/python/reference/01-context-data.md)

**本页内容**

| 条目 | 用途 |
|---|---|
| [GameContext](#gamecontext) | 通往所有服务的入口 |
| [DataRepository: `data`](#datarepository-data) | 读取 JSON 里的内容 |
| [LocalizationService: `localization`](#localizationservice-localization) | 翻译好的文本和语言 |
| [Random: `random`](#random-random) | 游戏进程的随机数 |
| [SaveService: `save_service`](#saveservice-save_service) | 保存和重新读取游戏进程 |
| [SaveSlotService: `save_slots(文件夹)`](#saveslotservice-save_slots文件夹) | 一个文件夹里的多个存档 |

## GameContext

这是入口。用 `create_game_context()` 创建它，然后向它要服务。它必须比你从它那里得到的一切都活得更久。

### 方法

| 方法 | 返回 |
|---|---|
| `new_game(id, mingzi)` | 一个新的 `GameState`，在事件 `new_game` 之后 |
| `save_slots(wenjianjia)` | 一个新的 `SaveSlotService`，归你所有 |
| 其他所有 | 对服务的引用 |

### 替换

不行。接口是公开的，但库总是使用它自己的上下文。

## DataRepository: `data`

读取 JSON 里的一切。

### 方法

| 内容 | 列表 | 查找（可能找不到） | 获取（缺少则报错） |
|---|---|---|---|
| 性格 | `natures()` | `find_nature` | `nature` |
| 成长曲线 | `growth_rates()` | `find_growth_rate` | `growth_rate` |
| 招式 | `all_moves` | `find_move` | `move` |
| 特性 | `all_abilities()` | `find_ability` | `ability` |
| 道具 | `all_items()` | `find_item` | `item` |
| 种类 | `all_species()` | `find_species`、`find_species_by_dex` | `species` |
| 训练家 | `all_trainers()` | `find_trainer` | `trainer` |
| 建筑 | `all_buildings()` | `find_building` | `building` |
| 地图 | `all_maps()` | `find_map` | `map` |
| 任务 | `all_quests()` | `find_quest` | `quest` |
| 商店 | `all_shops()` | `find_shop` | `shop` |

另外还有 `types`、`new_game_config()`、`world_config()`、`game_config()`、`battle_config()` 和 `is_known_flag(flag)`。

### 示例

```python
for species in game.data.all_species():
    print(f"{species.dex_number} {species.id}")

chart = game.data.types
multiplier = chart.effectiveness("water", "fire")

move = game.data.find_move("tackle")
if move:
    print(move.power)
```

### 你能用它做什么

- 一个带能力值和招式的完整图鉴。
- 一个讲解道具或招式的界面。
- 通过 `species.encounters` 知道一个种类住在哪些地图里。
- 一张属性相克表。

### 替换

不行。用 `data_override_directory` 更换数据。格式见[你自己的内容](../guide/09-your-content.md)一章。错误的 JSON 会在启动时抛出 `DataError`。

### 库内部使用者

几乎所有服务。

## LocalizationService: `localization`

### 方法

| 方法 | 作用 |
|---|---|
| `text(jian, canshu)` | 翻译好的文本，其中的 `{name}` 会被替换 |
| `has(jian)` | 说明键是否存在 |
| `language()`、`default_language` | 当前语言和后备语言 |
| `languages()`、`language_name(id)` | 用于语言菜单 |
| `set_language(id)` | 即时切换语言 |

如果当前语言里缺少某个键，就用英语。如果英语里也缺，就返回键本身。

### 示例

```python
for id in game.localization.languages():
    print(game.localization.language_name(id))

game.localization.set_language("zh")
name = game.localization.text("species.pikachu")
```

### 你能用它做什么

语言菜单、和库的文本放在同一个文件里的你自己的文本、种类和招式的名字。

### 替换

在库内部不行。你可以修改 `locales/` 里的文本（哪怕只改一部分），或者添加一种语言。不过 `describe_battle_event` 接受任何 `LocalizationService`：在那里可以传入你自己的。

### 库内部使用者

`item_service`（消息）、`battle_sessions`（句子和菜单）。

## Random: `random`

### 方法

| 方法 | 作用 |
|---|---|
| `next_int(min, max)` | 一个整数，包含两端 |
| `chance(baifenbi)` | 以该概率返回 true |
| `next_double()` | 0 到 1 之间 |

### 示例

```python
if game.random.chance(10):
    "稀有事件！\n"
```

### 你能用它做什么

你自己的随机事件，同时遵守游戏进程的种子。

### 替换

不行。你可以固定 `random_seed` 来得到可重复的游戏进程，对测试很有用。

### 库内部使用者

宝可梦工厂、战斗引擎、AI、遭遇、培育屋、探索。

## SaveService: `save_service`

### 方法

| 方法 | 作用 | 执行事件 |
|---|---|---|
| `save(state, file)` | 写入游戏进程 | 否 |
| `save_game(state, file)` | 同上 | `game_saved` |
| `load_state(file)` | 重新读取游戏进程 | `game_loaded` |
| `serialize`、`deserialize_state` | 对字符串做同样的事 | 读取时 `game_loaded` |
| `describe(file)` | 不加载而得到一个 `SaveSummary` 摘要 | 否 |
| `save(player, file)`、`load`、`serialize(player)`、`deserialize` | 只处理玩家，没有时钟和设置 | 否 |

错误是 `SaveError`。

### 示例

```python
game.save_service.save_game(state, "save.json")
loaded = game.save_service.load_state("save.json")

text = game.save_service.serialize(state)
summary = game.save_service.describe("save.json")
print(f"{summary.player_name} {summary.badges}")
```

### 你能用它做什么

自动存档、云存档（用字符串）、主菜单里的预览。

### 替换

格式不能改。要写到别处（云端、数据库、加密），使用 `serialize` 和 `deserialize_state`，传输由你自己处理。你自己的数据用 `state.set_setting`。

### 库内部使用者

`save_slots()`。

## SaveSlotService: `save_slots(文件夹)`

### 方法

| 方法 | 作用 |
|---|---|
| `list()` | 存档位，从最新的开始，包括损坏的（`valid == false`） |
| `save(slot, state)`、`load(slot)` | 写入和读取 |
| `exists(slot)`、`remove(slot)`、`path(slot)`、`directory` | 管理 |

存档位的名字最多 32 个字符：字母、数字、`_` 和 `-`。存档位的 `save` **不**执行 `game_saved`。`load` 执行 `game_loaded`。

### 示例

```python
slots = game.save_slots("saves")
slots.save("slot-1", state)

for info in slots.list():
    print(info.slot, "" if info.valid else "（已损坏）")
```

### 替换

可以，而且很容易：它是你的一个对象，你可以在 `serialize` 之上写另一个 `SaveSlotService` 实现。
