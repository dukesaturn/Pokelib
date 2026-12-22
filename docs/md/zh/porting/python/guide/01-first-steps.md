# 1. 第一步

[Italiano](../../../../it/porting/python/guide/01-first-steps.md) · [English](../../../../en/porting/python/guide/01-first-steps.md) · [Français](../../../../fr/porting/python/guide/01-first-steps.md) · [Español](../../../../es/porting/python/guide/01-first-steps.md) · [Deutsch](../../../../de/porting/python/guide/01-first-steps.md) · [日本語](../../../../ja/porting/python/guide/01-first-steps.md) · [目录](../00-index.md)

## 库做什么，你做什么

| Pokélib 负责 | 你负责 |
|---|---|
| 能力值、经验值、进化 | 图形、动画、声音 |
| 整场战斗，一个回合接一个回合 | 玩家做选择的菜单 |
| 碰撞、门、野生遭遇 | 摄像机和操作 |
| 商店、任务、存档 | 什么时候、怎样展示这一切 |

你不需要编写规则，也不需要编写战斗的循环。你要提供两样东西：玩家的**决定**，以及对所发生之事的**呈现**。

## 一分钟了解思路

**Pokélib 来决定，你来询问和绘制。** 你的全部代码都在四个地方：

| 你编写 | 用来 | 必须吗？ |
|---|---|---|
| 游戏循环 | 读取按键、调用服务、绘制 | 是（[12](12-game-loop.md)） |
| `BattleController` 和 `BattleObserver`，或者一个会话 | 选择招式并展示战斗 | 是（[6](06-battles.md)） |
| 你自己的 JSON 数据 | 地图、城镇、商店、训练家、任务、初始宝可梦、文本 | 世界方面是必须的：`data/` 里有 151 个种类、招式和规则，但没有任何游戏内容（[9](09-your-content.md)） |
| 你自己的事件 | 改变游戏中某一时刻发生的事 | 否（[2](02-events.md)） |

每个动作都走同一条路：

```python
if game.center.can_heal(player):
    game.center.heal(player)
```

**询问**能不能做，**去做**，然后库会执行包含这条规则的[事件](02-events.md)。

## 需要什么

一个 C++23 编译器（用 GCC 15 试过，目前只支持 Linux）、CMake 3.25+、Conan 2、Ninja，以及带开发头文件的 Python 3.10 或更高版本。C++ 只需编译一次；之后你只写 Python。

```bash
cd porting/Python
uv venv -p 3.13 .venv
conan install . -s build_type=Release -s compiler.cppstd=23 --build=missing
cmake --preset conan-release -DPython_EXECUTABLE=$PWD/.venv/bin/python
cmake --build --preset conan-release
```

## 在你的游戏里使用它

包会生成在 `porting/Python/build/Release/python/pokelib`。把包含它的文件夹放进搜索路径，然后导入它：

```bash
export PYTHONPATH=$PWD/build/Release/python
python wode_youxi.py
```

包里还带有 `_native.pyi` 和 `py.typed`：编辑器会补全名字并检查类型。C++ 名字怎样变成 Python 名字，见 [Python](../01-python.md)。

## 游戏上下文

一切都从一个对象开始：

```python
game = pokelib.create_game_context(language="zh", random_seed=42)
```

`game` 是你通往一切的入口：你向它要一个**服务**，然后使用它。启动时它会加载并检查数据；如果某个文件有错，它会抛出 `pokelib.DataError`，告诉你是哪个文件、哪个字段。

> **要记住的规则：** 只要你还在使用从 `game` 里出来的东西（宝可梦、玩家、战斗），就要让 `game` 一直存活。

## 第一个程序

一个玩家、一只初始宝可梦，以及它的名字显示在屏幕上：

```python
import pokelib

game = pokelib.create_game_context()
state = game.new_game("player", "红")

state.player.receive_pokemon(game.pokemon_factory.create("charmander", 5))

starter = state.player.party[0]
name = game.localization.text("species." + starter.species.id)

print(f"{name} Lv. {starter.level}  HP {starter.hp}/{starter.max_hp}")
```

这里已经有了你会反复用到的三个动作：**取得一个服务**、**调用它**、在展示之前**翻译结果**。

`state` 就是你的游戏进程：里面有玩家、游戏时间、世界的时钟和设置。你要保存的就是它。

## 服务

| 服务 | 用来做什么 | 章 |
|---|---|---|
| `pokemon_factory` | 创建宝可梦 | [3](03-pokemon.md) |
| `trainer_factory` | 创建玩家和训练家 | [4](04-trainers.md) |
| `breeding`、`pokemon_trade` | 培育屋、蛋、交换 | [4](04-trainers.md) |
| `evolutions`、`friendship`、`gifts` | 进化、亲密度、赠送的宝可梦 | [3](03-pokemon.md)、[4](04-trainers.md) |
| `events` | [改变游戏的规则](02-events.md) | [2](02-events.md) |
| `item_service` | 使用道具 | [5](05-items.md) |
| `battle_engine`、`battle_sessions`、`battle_ais` | 战斗和 AI | [6](06-battles.md) |
| `localization`、`random` | 文本和随机数 | [7](07-text-and-random.md) |
| `save_service`、`save_slots(wenjianjia)` | 存档 | [8](08-saving.md) |
| `data` | 读取种类、招式、道具…… | [9](09-your-content.md) |
| `world`、`encounters` | 地图和野生宝可梦 | [10](10-world.md) |
| `time_of_day`、`clock`、`defeat` | 一天中的时间、时钟、战败 | [10](10-world.md) |
| `shops`、`center` | 商店、治疗、电脑 | [11](11-places-and-people.md) |
| `trainer_encounters`、`interactions` | 训练家、人物、地上的物品 | [11](11-places-and-people.md) |
| `story`、`quests`、`events`、`descriptive_events` | 故事 | [11](11-places-and-people.md) |
| `exploration` | 「我按了上」：它包办一切 | [12](12-game-loop.md) |

## 错误

| 异常 | 什么时候 |
|---|---|
| `DataError` | 数据缺失或有错、未知的 id |
| `SaveError` | 存档无法读取或无法写入 |
| `WorldError` | 你要求了不可能的事（在中心之外治疗） |

几乎每个可能失败的动作，前面都有一个可以先问的问题（`can_enter`、`can_use`、`can_buy`……）：用它来启用和禁用菜单项。

## 如果你迷路了

`examples/` 里为每项功能都准备了一个可运行的小程序，`game_template/` 里有一个完整的游戏可供复制。

继续：[2. 事件](02-events.md)
