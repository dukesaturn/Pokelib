# 1. 第一步

[Italiano](../../it/guide/01-first-steps.md) · [English](../../en/guide/01-first-steps.md) · [Français](../../fr/guide/01-first-steps.md) · [Español](../../es/guide/01-first-steps.md) · [Deutsch](../../de/guide/01-first-steps.md) · [日本語](../../ja/guide/01-first-steps.md) · [目录](../00-index.md)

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
| `IBattleController` 和 `IBattleObserver`，或者一个会话 | 选择招式并展示战斗 | 是（[6](06-battles.md)） |
| 你自己的 JSON 数据 | 地图、城镇、商店、训练家、任务、初始宝可梦、文本 | 世界方面是必须的：`data/` 里有 151 个种类、招式和规则，但没有任何游戏内容（[9](09-your-content.md)） |
| 你自己的事件 | 改变游戏中某一时刻发生的事 | 否（[2](02-events.md)） |

每个动作都走同一条路：

```cpp
if (game->center().canHeal(player))
    game->center().heal(player);
```

**询问**能不能做，**去做**，然后库会执行包含这条规则的[事件](02-events.md)。

## 需要什么

一个 C++23 编译器（用 GCC 15 试过，目前只支持 Linux）、CMake 3.25+、Conan 2（提供 `nlohmann_json`）和 Ninja。

```bash
conan install . -s build_type=Debug -s compiler.cppstd=23 --build=missing
cmake --preset debug
cmake --build --preset debug
```

## 把它接入你的游戏

```cmake
set(POKELIB_BUILD_TESTS OFF)
set(POKELIB_BUILD_EXAMPLES OFF)
set(POKELIB_BUILD_TOOLS OFF)
add_subdirectory(pokelib)

add_executable(wode_youxi main.cpp)
target_link_libraries(wode_youxi PRIVATE pokelib::pokelib)
```

另一种方式是 `cmake --install`，然后 `find_package(pokelib 0.1 REQUIRED)`。

## 游戏上下文

一切都从一个对象开始：

```cpp
pokelib::GameOptions options;
options.language = "zh";   // 不写的话就是 "en"
options.randomSeed = 42;   // 去掉它，每局游戏就都不一样
auto game = pokelib::createGameContext(options);
```

`game` 是你通往一切的入口：你向它要一个**服务**，然后使用它。启动时它会加载并检查数据；如果某个文件有错，它会抛出 `pokelib::DataError`，告诉你是哪个文件、哪个字段。

> **要记住的规则：** 只要你还在使用从 `game` 里出来的东西（宝可梦、玩家、战斗），就要让 `game` 一直存活。

## 第一个程序

一个玩家、一只初始宝可梦，以及它的名字显示在屏幕上：

```cpp
#include <iostream>
#include "pokelib/Services.hpp"

int main() {
    auto game = pokelib::createGameContext();
    pokelib::GameState state = game->newGame("player", "红");

    state.player().receivePokemon(game->pokemonFactory().create("charmander", 5));

    const pokelib::Pokemon& starter = state.player().party()[0];
    std::cout << game->localization().text("species." + starter.species().id) << " Lv. "
              << starter.level() << "  HP " << starter.hp() << "/" << starter.maxHp() << '\n';
}
```

这里已经有了你会反复用到的三个动作：**取得一个服务**、**调用它**、在展示之前**翻译结果**。

`state` 就是你的游戏进程：里面有玩家、游戏时间、世界的时钟和设置。你要保存的就是它。

## 服务

| 服务 | 用来做什么 | 章 |
|---|---|---|
| `pokemonFactory()` | 创建宝可梦 | [3](03-pokemon.md) |
| `trainerFactory()` | 创建玩家和训练家 | [4](04-trainers.md) |
| `breeding()`、`pokemonTrade()` | 培育屋、蛋、交换 | [4](04-trainers.md) |
| `evolutions()`、`friendship()`、`gifts()` | 进化、亲密度、赠送的宝可梦 | [3](03-pokemon.md)、[4](04-trainers.md) |
| `events()` | [改变游戏的规则](02-events.md) | [2](02-events.md) |
| `itemService()` | 使用道具 | [5](05-items.md) |
| `battleEngine()`、`battleSessions()`、`battleAis()` | 战斗和 AI | [6](06-battles.md) |
| `localization()`、`random()` | 文本和随机数 | [7](07-text-and-random.md) |
| `saveService()`、`saveSlots(wenjianjia)` | 存档 | [8](08-saving.md) |
| `data()` | 读取种类、招式、道具…… | [9](09-your-content.md) |
| `world()`、`encounters()` | 地图和野生宝可梦 | [10](10-world.md) |
| `timeOfDay()`、`clock()`、`defeat()` | 一天中的时间、时钟、战败 | [10](10-world.md) |
| `shops()`、`center()` | 商店、治疗、电脑 | [11](11-places-and-people.md) |
| `trainerEncounters()`、`interactions()` | 训练家、人物、地上的物品 | [11](11-places-and-people.md) |
| `story()`、`quests()`、`events()`、`descriptiveEvents()` | 故事 | [11](11-places-and-people.md) |
| `exploration()` | 「我按了上」：它包办一切 | [12](12-game-loop.md) |

## 错误

| 异常 | 什么时候 |
|---|---|
| `DataError` | 数据缺失或有错、未知的 id |
| `SaveError` | 存档无法读取或无法写入 |
| `WorldError` | 你要求了不可能的事（在中心之外治疗） |

几乎每个可能失败的动作，前面都有一个可以先问的问题（`canEnter`、`canUse`、`canBuy`……）：用它来启用和禁用菜单项。

## 如果你迷路了

`examples/` 里为每项功能都准备了一个可运行的小程序，`game_template/` 里有一个完整的游戏可供复制。

继续：[2. 事件](02-events.md)
