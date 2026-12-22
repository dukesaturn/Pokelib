# 10. 世界

[Italiano](../../it/guide/10-world.md) · [English](../../en/guide/10-world.md) · [Français](../../fr/guide/10-world.md) · [Español](../../es/guide/10-world.md) · [Deutsch](../../de/guide/10-world.md) · [日本語](../../ja/guide/10-world.md) · [目录](../00-index.md)

地图是一张**网格**：每一格就是一步。玩家站在一格上，朝一个方向看（`Up`、`Down`、`Left`、`Right`），然后移动一格。库决定他能做什么；你负责绘制。

`x` 向右增加，`y` 向下增加，从左上角的 `(0, 0)` 开始。

## 要点

| 我想要…… | 使用 |
|---|---|
| 完整的一步 | `exploration().step(state, Direction::Up)` |
| 只是移动 | `world().move(player, Direction::Up)` |
| 一次遭遇 | `encounters().onStep(state)` |
| 钓鱼 | `encounters().fish(state, "old_rod")` |
| 让时间流逝 | `clock().advance(state, 1)` |
| 战败之后 | `defeat().resolve(player, jieguo)` |

- **会触发的事件：** `step_taken`、`map_enter`、`map_exit`、`building_enter`、`building_exit`、`fly_to`、`time_of_day_changed`、`defeat`
- **你可以改变：** 数据里的地图和 tile；每一步发生的事，用[事件](02-events.md)
- **全部细节：** [世界](../reference/04-world.md)

## 行走

```cpp
auto& world = game->world();
const pokelib::MoveCheck bu = world.move(player, pokelib::Direction::Right);

switch (bu.outcome) {
    case pokelib::MoveOutcome::Moved:
        break;   // 向前一步
    case pokelib::MoveOutcome::Warped:
        break;   // 出口：现在你在另一张地图上了
    case pokelib::MoveOutcome::Blocked:
        break;   // 墙：撞上去的声音
    case pokelib::MoveOutcome::NeedsMove:
        break;   // bu.requiredMove，例如 "surf"
}
```

即使这一步被挡住，玩家也会转向。`check` 只回答，不移动。

> 如果你想让门、野生宝可梦、事件和训练家自动触发，请使用 [`exploration().step`](12-game-loop.md)。

## 绘制地图

```cpp
const pokelib::MapData& ditu = game->world().currentMap(player);
for (int y = 0; y < ditu.height; ++y)
    for (int x = 0; x < ditu.width; ++x) {
        // tile.id 选择图形
        const pokelib::TileData& tile = game->world().tileAt(player, {x, y});
    }
```

`tileAt` 已经考虑了玩家砍掉的灌木。

## tile

tile 的种类在 `config/world.json` 里；想加多少就加多少。

```json
{ "id": "ground", "symbol": ".", "kind": "walkable" },
{
  "id": "grass",
  "symbol": ",",
  "kind": "walkable",
  "encounter": "grass",
  "encounterChance": 15
},
{
  "id": "water",
  "symbol": "~",
  "kind": "water",
  "requiresMove": "surf"
},
{
  "id": "bush",
  "symbol": "b",
  "kind": "breakable",
  "breakWith": "cut",
  "becomes": "ground"
}
```

| `kind` | 行为 |
|---|---|
| `walkable` | 可以走过去 |
| `blocked` | 过不去 |
| `water` | 如果一只有战斗能力的宝可梦会所需的招式，就能过去 |
| `air` | 同上，用于深坑 |
| `breakable` | 在你把它破坏之前一直挡着 |

```cpp
if (game->world().canDestroy(player))
    game->world().destroy(player);   // 面前的那个 tile
```

这个修改只对这局游戏有效，并且会被保存。

## 编写地图

```json
{
  "id": "dawnbrook",
  "nameKey": "map.name.dawnbrook",
  "width": 6,
  "height": 3,
  "rows": ["TTTTTT", "T..,,.", "TTTTTT"],
  "buildings": [
    { "building": "professor_lab", "x": 1, "y": 0 }
  ],
  "exits": [
    {
      "x": 5,
      "y": 1,
      "toMap": "route_1",
      "toX": 1,
      "toY": 8
    }
  ]
}
```

`rows` 里的每个字符都是某个 tile 的 `symbol`。这个片段展示的是形式：在真正的地图里，建筑必须放得进去。地图和起始的那一格是 `world.json` 里的 `startMap`、`startX`、`startY`。

一个**出口**把玩家从一张地图的边缘带到另一张地图的某一格：每个方向放一个。

## 建筑和室内

```json
{
  "id": "marlow_museum",
  "nameKey": "building.name.marlow_museum",
  "kind": "museum",
  "width": 14,
  "height": 9,
  "door": { "x": 7, "y": 8 },
  "interior": {
    "map": "marlow_museum_inside",
    "x": 12,
    "y": 14
  }
}
```

建筑占据一个矩形；只能从门进入。室内是一张普通的地图。`facade`（可选）是外观的 tile 图案，只给你自己的渲染器使用。

```cpp
auto& world = game->world();
if (world.canEnter(player))
    world.enter(player);
if (auto fangzi = world.currentBuilding(player))
    game->localization().text(fangzi->get().nameKey);
if (world.canLeave(player))
    world.leave(player);
```

没有 `interior` 时，玩家停在门口，由你的游戏决定显示什么。

## 野生宝可梦

每个种类都会说明[它住在哪里](09-your-content.md#种类)。其余的是自动的：

```cpp
game->world().move(player, pokelib::Direction::Right);
if (auto yesheng = game->encounters().onStep(player, shike)) {
    game->battleEngine().run(pokelib::BattleSetup::againstWild(player, std::move(*yesheng)),
                             controller, observer);
}
```

- `onStep` 掷出该 tile 的概率：在草丛和水面之外，什么都不会发生。
- `roll("route_1", "grass", shike)` 总能找到点什么：用于会动的灌木，或者剧情遭遇。
- `table("route_1", "grass", shike)` 列出那里有谁：用于图鉴里的「在哪里能找到」页面。

### 群体

为了让有时会同时冒出两三只野生宝可梦，在 `world.json` 里：

```json
"encounterGroups": {
  "grass": [
    { "size": 1, "weight": 9 },
    { "size": 2, "weight": 1 }
  ]
}
```

群体由 [`exploration().step`](12-game-loop.md) 组成。

## 钓鱼和驱虫

```cpp
auto& zaoyu = game->encounters();
zaoyu.useRepel(player, "repel");        // 不会遇到比你的第一只更弱的宝可梦
if (zaoyu.canFish(player, "old_rod"))   // 你有钓竿，并且面朝水面
    if (auto yu = zaoyu.fish(player, "old_rod", shike)) {
        /* 上钩了 */
    }
```

对于钓竿，种类用钓竿所指定的名字作为 `kind`（`fishing_old`）。

## 飞行

玩家会记住去过的地图。目的地是 `world.json` 里的 `flyPoints`：

```json
"flyPoints": [
  { "map": "marlow", "x": 20, "y": 12 }
]
```

```cpp
if (game->world().canFly(player))
    for (const std::string& mudidi :
         game->world().flyDestinations(player)) {
             /* 飞行的地图 */
         }
```

然后是 `flyTo(player, mudidi)`。需要一只会 `fly` 的宝可梦，并且必须在室外。

## 时间

库不会读取电脑的时钟：时间由你来推进。

```cpp
game->clock().advance(state, 1);   // 过去了真实的一秒
game->clock().hour(state);
game->clock().period(state).id;             // "dawn"、"day"、"evening"、"night"
game->clock().skipMinutes(state, 8 * 60);   // 玩家睡觉
game->clock().setTime(state, 22, 30);
```

在 `world.json` 里：

```json
"clock": { "startHour": 8, "gameSecondsPerSecond": 60 },
"timeOfDay": [
  { "id": "day", "from": 6, "to": 20 },
  { "id": "night", "from": 20, "to": 6 }
]
```

设为 60 时，真实的一秒就是游戏里的一分钟。各个时间段必须没有空隙地覆盖 24 小时。如果你更喜欢真实的时间，就自己把它传给那些要求 `shike` 的函数，并使用 `timeOfDay().periodAt(shike)`。

## 战败

```cpp
const auto jieguo =
    game->battleEngine().run(pokelib::BattleSetup::againstWild(player, yesheng), controller);
if (auto shibai = game->defeat().resolve(player, jieguo)) {
    // shibai->moneyLost、shibai->atLastCenter：显示你自己的消息
}
```

它会扣钱、治疗队伍，并把玩家送回去。规则在 `world.json` 里：

```json
"defeat": {
  "moneyLossPercent": 50,
  "moneyLossMax": 5000,
  "returnTo": "lastCenter"
}
```

`returnTo`：`lastCenter`、`start`，或者 `building`（带 `"building": "<id>"`）。对于完全不同的规则，[替换事件 `defeat`](12-game-loop.md#改变标准规则)。

示例：`world_service_example`、`encounter_service_example`、`encounter_modifiers_example`、`clock_example`、`time_of_day_example`、`defeat_example`。

继续：[11. 人物、地点和故事](11-places-and-people.md)
