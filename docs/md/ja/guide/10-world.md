# 10. ワールド

[Italiano](../../it/guide/10-world.md) · [English](../../en/guide/10-world.md) · [Français](../../fr/guide/10-world.md) · [Español](../../es/guide/10-world.md) · [Deutsch](../../de/guide/10-world.md) · [目次](../00-index.md)

マップは**グリッド**です。1マスが1歩です。プレイヤーはあるマスに立ち、ある方向(`Up`、`Down`、`Left`、`Right`)を向き、1マス進みます。何ができるかはライブラリが決め、描画はあなたが行います。

`x` は右に向かって増え、`y` は下に向かって増えます。左上が `(0, 0)` です。

## 要点

| やりたいこと | 使うもの |
|---|---|
| 完全な一歩 | `exploration().step(state, Direction::Up)` |
| 移動だけ | `world().move(player, Direction::Up)` |
| 遭遇 | `encounters().onStep(state)` |
| 釣り | `encounters().fish(state, "old_rod")` |
| 時間を進める | `clock().advance(state, 1)` |
| 負けたあと | `defeat().resolve(player, kekka)` |

- **発動するイベント:** `step_taken`、`map_enter`、`map_exit`、`building_enter`、`building_exit`、`fly_to`、`time_of_day_changed`、`defeat`
- **変えられるもの:** マップとタイルはデータで。一歩ごとに起こることは[イベント](02-events.md)で
- **詳細:** [ワールド](../reference/04-world.md)

## 歩く

```cpp
auto& world = game->world();
const pokelib::MoveCheck ippo = world.move(player, pokelib::Direction::Right);

switch (ippo.outcome) {
    case pokelib::MoveOutcome::Moved:
        break;   // 一歩進んだ
    case pokelib::MoveOutcome::Warped:
        break;   // 出口: 別のマップに移った
    case pokelib::MoveOutcome::Blocked:
        break;   // 壁: ぶつかる音
    case pokelib::MoveOutcome::NeedsMove:
        break;   // ippo.requiredMove。たとえば "surf"
}
```

一歩が阻まれても、プレイヤーは向きを変えます。`check` は、動かさずに答えます。

> ドア、野生ポケモン、イベント、トレーナーを自動で作動させたいなら、[`exploration().step`](12-game-loop.md)を使ってください。

## マップを描画する

```cpp
const pokelib::MapData& mappu = game->world().currentMap(player);
for (int y = 0; y < mappu.height; ++y)
    for (int x = 0; x < mappu.width; ++x) {
        // tile.id がグラフィックを選ぶ
        const pokelib::TileData& tile = game->world().tileAt(player, {x, y});
    }
```

`tileAt` は、プレイヤーが切った草むらをすでに考慮しています。

## タイル

タイルの種類は `config/world.json` にあります。好きなだけ追加できます。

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

| `kind` | 振る舞い |
|---|---|
| `walkable` | 歩ける |
| `blocked` | 通れない |
| `water` | 戦えるポケモンが、必要なわざを知っていれば通れる |
| `air` | 上と同じ。底なしの穴などのため |
| `breakable` | 壊すまで通れない |

```cpp
if (game->world().canDestroy(player))
    game->world().destroy(player);   // 目の前のタイル
```

この変更はそのゲームに有効で、セーブされます。

## マップを書く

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

`rows` の各文字は、タイルの `symbol` です。この断片は形を示すためのもので、本物のマップでは建物がその中に収まっていなければなりません。開始マップと開始マスは、`world.json` の `startMap`、`startX`、`startY` です。

**出口**は、マップの端から別のマップのあるマスにつなぎます。方向ごとに1つ置いてください。

## 建物と内部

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

建物は長方形の領域を占め、入れるのはドアからだけです。内部は普通のマップです。`facade`(任意)は外観をタイルで描いたもので、あなたのレンダラー専用です。

```cpp
auto& world = game->world();
if (world.canEnter(player))
    world.enter(player);
if (auto ie = world.currentBuilding(player))
    game->localization().text(ie->get().nameKey);
if (world.canLeave(player))
    world.leave(player);
```

`interior` がなければ、プレイヤーはドアの上に残り、何を見せるかはあなたのゲームが決めます。

## 野生ポケモン

各種族が[どこに住んでいるか](09-your-content.md#種族)を示します。残りは自動です。

```cpp
game->world().move(player, pokelib::Direction::Right);
if (auto yasei = game->encounters().onStep(player, jikoku)) {
    game->battleEngine().run(pokelib::BattleSetup::againstWild(player, std::move(*yasei)),
                             controller, observer);
}
```

- `onStep` はそのタイルの確率で抽選します。草むらや水の外では何も起きません。
- `roll("route_1", "grass", jikoku)` は必ず何かを見つけます。動く茂みや、ストーリー上の遭遇のためのものです。
- `table("route_1", "grass", jikoku)` は、誰がいるかを列挙します。ポケモン図鑑の「どこにいるか」のページのためのものです。

### グループ

野生ポケモンが2匹や3匹いっしょに現れることがあるようにするには、`world.json` に書きます。

```json
"encounterGroups": {
  "grass": [
    { "size": 1, "weight": 9 },
    { "size": 2, "weight": 1 }
  ]
}
```

グループは[`exploration().step`](12-game-loop.md)が組み立てます。

## つりざおとむしよけ

```cpp
auto& soguu = game->encounters();
soguu.useRepel(player, "repel");        // 先頭のポケモンより弱いポケモンは出ない
if (soguu.canFish(player, "old_rod"))   // つりざおを持っていて、水を向いている
    if (auto sakana = soguu.fish(player, "old_rod", jikoku)) {
        /* かかった */
    }
```

つりざおでは、種族は `kind` に、つりざおが示す名前(`fishing_old`)を使います。

## そらをとぶ

プレイヤーは、訪れたマップを覚えています。目的地は `world.json` の `flyPoints` です。

```json
"flyPoints": [
  { "map": "marlow", "x": 20, "y": 12 }
]
```

```cpp
if (game->world().canFly(player))
    for (const std::string& mokuteki :
         game->world().flyDestinations(player)) {
             /* そらをとぶ先のマップ */
         }
```

そのあと `flyTo(player, mokuteki)` です。`fly` を知っているポケモンが必要で、屋外にいなければなりません。

## 時間

ライブラリはコンピューターの時計を読みません。時間を進めるのはあなたです。

```cpp
game->clock().advance(state, 1);   // 実時間で1秒経った
game->clock().hour(state);
game->clock().period(state).id;             // "dawn", "day", "evening", "night"
game->clock().skipMinutes(state, 8 * 60);   // プレイヤーが眠る
game->clock().setTime(state, 22, 30);
```

`world.json` では:

```json
"clock": { "startHour": 8, "gameSecondsPerSecond": 60 },
"timeOfDay": [
  { "id": "day", "from": 6, "to": 20 },
  { "id": "night", "from": 20, "to": 6 }
]
```

60 にすると、実時間の1秒がゲーム内の1分です。時間帯は、24時間を隙間なく覆わなければなりません。現実の時刻のほうがよければ、`jikoku` を求める関数にあなたが渡し、`timeOfDay().periodAt(jikoku)` を使ってください。

## 敗北

```cpp
const auto kekka =
    game->battleEngine().run(pokelib::BattleSetup::againstWild(player, yasei), controller);
if (auto haiboku = game->defeat().resolve(player, kekka)) {
    // haiboku->moneyLost、haiboku->atLastCenter: あなたのメッセージを表示する
}
```

お金を減らし、手持ちを回復し、プレイヤーを連れ戻します。ルールは `world.json` にあります。

```json
"defeat": {
  "moneyLossPercent": 50,
  "moneyLossMax": 5000,
  "returnTo": "lastCenter"
}
```

`returnTo`: `lastCenter`、`start`、または `building`(`"building": "<id>"` つき)。まったく違うルールにするには、[`defeat` イベントを置き換えてください](12-game-loop.md#標準ルールを変える)。

例: `world_service_example`、`encounter_service_example`、`encounter_modifiers_example`、`clock_example`、`time_of_day_example`、`defeat_example`。

次へ: [11. 人、場所、ストーリー](11-places-and-people.md)
