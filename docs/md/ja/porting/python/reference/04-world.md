# 4. ワールド

[← リファレンス](00-index.md) · [Italiano](../../../../it/porting/python/reference/04-world.md) · [English](../../../../en/porting/python/reference/04-world.md) · [Français](../../../../fr/porting/python/reference/04-world.md) · [Español](../../../../es/porting/python/reference/04-world.md) · [Deutsch](../../../../de/porting/python/reference/04-world.md)

ガイドの章: [ワールド](../guide/10-world.md)、[ゲームループ](../guide/12-game-loop.md)。

**このページの内容**

| 項目 | 用途 |
|---|---|
| [ExplorationService: `exploration`](#explorationservice-exploration) | キー1回、呼び出し1回 |
| [WorldService: `world`](#worldservice-world) | 位置、マス、建物、そらをとぶ |
| [EncounterService: `encounters`](#encounterservice-encounters) | 野生ポケモン、釣り、むしよけ |
| [InteractionService: `interactions`](#interactionservice-interactions) | 話す、拾う |
| [ClockService: `clock`](#clockservice-clock) | ゲーム内の時刻 |
| [TimeOfDayService: `time_of_day`](#timeofdayservice-time_of_day) | 時間帯 |

## ExplorationService: `exploration`

高レベルのサービスです。キー1回に、呼び出し1回。

### メソッド

| メソッド | 内容 |
|---|---|
| `step(state, 方向)` | ドア、移動、イベント、トレーナー、遭遇 |
| `confirm(state)` | アクションボタン: ドア、会話、どうぐ、イベント |
| `view(player)` | 描画するための `WorldView` |
| `fly_to(player, マップ)` | そらをとぶ。そのイベントつき |
| `wild_battle(player, 野生ポケモン)` | 準備のできた `BattleSetup` |
| `finish_wild(player, 結果, 相手)` | `wild_victory`、`caught`、`fled` を実行する |

### 例

```python
result = game.exploration.step(state, pokelib.Direction.UP)
if result.outcome == pokelib.StepOutcome.NEEDS_MOVE:
    print(f"必要: {result.required_move}")
if result.wild_encounter:
    session = game.battle_sessions.wild(player, result.wild)
if result.trainer_id:
    session = game.battle_sessions.trainer(player, result.trainer_id)
view = game.exploration.view(player)
```

### できること

冒険のループ全体。2Dでも3Dでも。

### 置き換え

ルールの順序が気に入らなければ、`world`、`events`、`trainer_encounters`、`encounters` を使って自分のループを書いてください。その場合、`map_enter`、`talk`、`step_taken` などは自動では発動しないので、`events.run` で自分で実行します。

### ライブラリ内での利用元

なし。ラッパーで十分です。

## WorldService: `world`

低レベルです。位置とマスだけで、イベントはありません。

### メソッド

| メソッド | 内容 |
|---|---|
| `current_map`、`current_building`、`tile_at` | 自分がどこにいるか |
| `check(player, 方向)` | 何が起こるか |
| `move(player, 方向)` | 移動する |
| `can_destroy`、`destroy` | いあいぎり、いわくだき |
| `fly_destinations`、`can_fly`、`fly_to` | そらをとぶ |
| `can_enter`、`enter`、`can_leave`、`leave` | 建物 |
| `mark_visited(player, マップ)` | マップを訪れたと記録する(そらをとぶに役立つ)。`map_enter` イベントが行う |
| `turn(player, 方向)` | プレイヤーの向きを変える。`building_enter`、`building_exit`、`fly_to` が行う |
| `location_exists(player)`、`move_to_start(player)` | セーブされたマップがまだ存在するか。最初の位置に戻す。`game_loaded` が使う |

`MoveCheck` は、`Moved`、`Warped`、`Blocked`、`NeedsMove` のどれかを返します。シーンの間は、すべてがブロックされます。

### 例

```python
if game.world.can_destroy(player):
    game.world.destroy(player)
if game.world.check(player, pokelib.Direction.LEFT).allowed:
    game.world.move(player, pokelib.Direction.LEFT)
```

### できること

ミニマップ、自動の経路探索、行ける場所を示すカーソル。

### 置き換え

できません。マス、マップ、そらをとぶ地点は、JSON にあります。

### ライブラリ内での利用元

イベント、やりとり、探索、遭遇、ショップ、センター、トレーナー。

## EncounterService: `encounters`

### メソッド

| メソッド | 内容 |
|---|---|
| `table(マップ, 種類, 時刻)` | 誰に出会えるか(重みつき) |
| `roll(マップ, 種類, 時刻)` | 1匹を抽選する |
| `on_step(state)` | 一歩ごとの抽選: マス、とくせい、むしよけ |
| `can_fish`、`fish` | 釣り |
| `use_repel(player, どうぐ)` | むしよけ |

### 例

```python
for entry in game.encounters.table("route_1", "grass", 12):
    print(f"{entry.species_id} {entry.weight}")
if game.encounters.can_fish(player, "old_rod"):
    hooked = game.encounters.fish(state, "old_rod")
```

### できること

ポケモン図鑑の生息地のページ、ざわめく草むら、強制の遭遇。

### 置き換え

できません。誰がどこに現れるかは、種族の JSON の `encounters` で決めます。確率は `config/world.json` のマスにあります。

### ライブラリ内での利用元

探索。

## InteractionService: `interactions`

`pokelib.interact(player, 方向)` は目の前のマスを見ます。話す、拾う、またはイベントを見つけます。フラグを立て、地面のどうぐなら `item_found` イベントを発動させます。これはどうぐをバッグに入れ、いっぱいならPCに入れます(`InteractionKind.PICKUP_TO_PC`)。どこにも入らなければ(`PickupBagFull`)、マップに残ります。イベントの id を返しますが、**実行はしません**。実行するのは `exploration.confirm` です。

### 例

```python
found = game.interactions.interact(player)
if found.kind == pokelib.InteractionKind.TALK:
    print(game.localization.text(found.text_key))
```

### 置き換え

できません。人とどうぐは、マップの JSON にあります。

### ライブラリ内での利用元

探索。

## ClockService: `clock`

### メソッド

| メソッド | 内容 |
|---|---|
| `day`、`hour`、`minute`、`period` | ゲーム内の時刻を読む |
| `advance(state, 実時間の秒)` | 時間を進め、プレイ時間を数える |
| `skip_minutes(state, 分)` | 先に飛ばす |
| `set_time(state, 時, 分)` | 時刻を設定する |

`time_of_day_changed` を実行します。時計は、あなたが呼んだときだけ進みます。

### 例

```python
game.clock.advance(state, 1)
game.clock.set_time(state, 22)
print(game.clock.period(state).id)
```

### できること

昼夜の光、眠る、夜のイベント。

### 置き換え

速さと開始時刻は `config/world.json` にあります。`set_time` を呼べば、コンピューターの時刻を使えます。

### ライブラリ内での利用元

遭遇、探索。

## TimeOfDayService: `time_of_day`

`periods`、`period_at(時)`、`matches(時間帯のid, 時)`。

### 例

```python
now = game.time_of_day.period_at(21)
print(now.id)
```

### 置き換え

時間帯は `config/world.json` にあります。

### ライブラリ内での利用元

時計、遭遇。
