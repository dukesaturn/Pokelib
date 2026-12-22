# 3. バトル

[← リファレンス](00-index.md) · [Italiano](../../../../it/porting/python/reference/03-battle.md) · [English](../../../../en/porting/python/reference/03-battle.md) · [Français](../../../../fr/porting/python/reference/03-battle.md) · [Español](../../../../es/porting/python/reference/03-battle.md) · [Deutsch](../../../../de/porting/python/reference/03-battle.md)

ガイドの章: [バトル](../guide/06-battles.md)。`Battle` と `BattleAction` のオブジェクトは、[モデル](06-models.md#バトル)にあります。

**このページの内容**

| 項目 | 用途 |
|---|---|
| [BattleEngine: `battle_engine`](#battleengine-battle_engine) | バトルを最後まで実行する |
| [StatusRegistry: `status_effects`](#statusregistry-status_effects) | 状態異常を登録する |
| [StatusEffect](#statuseffect) | 状態の振る舞い |
| [BattleController](#battlecontroller) | バトル中のプレイヤーの選択(あなたが書く) |
| [BattleObserver](#battleobserver) | バトル中に起きることを受け取る(あなたが書く) |
| [BattleAI](#battleai) | 対戦相手の選択 |
| [BattleAIRegistry: `battle_ais`](#battleairegistry-battle_ais) | AI を登録する |
| [BattleSessionService: `battle_sessions`](#battlesessionservice-battle_sessions) | フレーム単位のループの中でのバトル |

## BattleEngine: `battle_engine`

`run(setup, controller, observer)` はバトルをすべて実行し、結果を返します。`Won`、`Lost`、`Caught`、`Escaped` のどれかです。observer は省略できます。

### メソッド

| `BattleSetup` | 内容 |
|---|---|
| `against_wild(player, pokemon)` | 野生ポケモンとのバトル。ベクターでも可 |
| `against_trainer(player, npc)` | トレーナーとのバトル |
| `.with_active_per_side(n)` | ダブル、トリプル... |
| `.with_weather(id)`、`.with_terrain(id)` | 最初の天気またはフィールド |

### 例

```python
automatic = game.battle_ais.create_controller("smart")
setup = pokelib.BattleSetup.against_wild(
    player,
    game.pokemon_factory.create("zubat", 10),
    active_per_side=1,
    weather="rain",
)

outcome = game.battle_engine.run(setup, automatic)
```

`run` は、バトル終了時のイベントを実行しません。野生ポケモンとのバトルのあとは `exploration.finish_wild` を呼びます。負けたあとは `defeat.resolve` を呼びます。マップ上のトレーナーには `trainer_encounters.challenge` を使います。これは勝利の処理も行います。

### できること

アリーナ、練習試合、AI 対 AI のシミュレーション、雨の中のダブルバトル。

### 置き換え

エンジンは置き換えられません。`config/battle.json`(数値、天気、フィールド)、JSON のわざ、とくせい、どうぐ、そして AI で変えます。

### ライブラリ内での利用元

マップ上のトレーナーとバトルセッション。

## StatusRegistry: `status_effects`

それぞれの状態異常の振る舞いを保持します。標準の6つのクラスは、すでに登録されています。説明、表、例は、[バトル: 状態異常](../guide/06-battles.md#状態異常)にあります。

### メソッド

| メソッド | 内容 |
|---|---|
| `add(effect)` | 振る舞いを登録する。id がすでに登録済みか、宣言されていなければ `ValueError` |
| `replace(effect)` | 登録する、または置き換える |
| `has(id)` | その id の振る舞いがあるか |
| `effect(状態)` | 状態の振る舞い(なければ何もしないもの) |
| `missing()` | 振る舞いのない、宣言済みの状態 |

### 置き換え

`replace`。新しい状態は、`battle.json` の `custom_statuses` に宣言します。

### ライブラリ内での利用元

バトルエンジン、ダメージの計算、治すどうぐ、セーブ(id を認識するため)。

## StatusEffect

**1つの**状態異常の振る舞いです。新しい状態、または違う状態が欲しければ**あなたが書き**、`status_effects` に登録します。

必須なのは `id` だけです。ほかのメソッドは、何も変えないデフォルトの振る舞いを持っています。

### メソッド

| メソッド | 決めること |
|---|---|
| `id` | どの状態に対応するか |
| `initial_counter` | 初期のカウンター(たとえばねむりのターン数) |
| `phase` | ひるみの前に働くか後に働くか |
| `before_action` | ポケモンが行動するか、治るか |
| `residual_damage` | ターン終了時のダメージ |
| `modify_speed`、`physical_attack_multiplier` | ステータスの修正 |
| `catch_bonus` | 捕獲への助けの大きさ |
| `cured_by(治療)` | ある治療で消えるか |

完全な例は、[バトル: 状態異常](../guide/06-battles.md#状態異常)にあります。

## BattleController

プレイヤーが何をするかを決めます。**あなたが書きます。**

### メソッド

| メソッド | いつ |
|---|---|
| `choose_action(battle)` | 毎ターン、場にいる位置ごとに1回(`battle.acting_slot`) |
| `choose_switch(battle)` | 別のポケモンを出さなければならないとき |

アクションが有効でなければ、もう一度求められます。連続8回間違うと、エンジンはエラーを投げます。

### できること

メニュー、ネットワークからの操作、リプレイ、テストでの自動プレイヤー。

### 置き換え

そのために作られています。`create_ai_controller(ai)` は、AI を controller に変えます。

## BattleObserver

`on_event(event)` は、起きることをすべて受け取ります。**あなたが書きます。**

### 例

```python
class Saundo(pokelib.BattleObserver):
    def on_event(self, event):
        if event.key == "critical":
            print("ドカーン")
```

### できること

テキスト、アニメーション、効果音、ログ、統計。キーの一覧は、[バトルイベント](07-events.md#バトルイベント)にあります。

## BattleAI

対戦相手のために決めます。

### メソッド

| メソッド | 内容 |
|---|---|
| `choose_action(battle, 側, 位置)` | わざ |
| `choose_switch(battle, 側)` | 交代するポケモン |

`random`、`greedy`、`smart` が含まれています。

## BattleAIRegistry: `battle_ais`

### メソッド

| メソッド | 内容 |
|---|---|
| `add(id, ファクトリー)` | 登録する。id がすでにあれば**置き換える** |
| `has(id)`、`ids` | 何があるか調べる |
| `create(id)` | 新しい AI |

### 置き換え

**AI を置き換える:** クラスを書いて、登録します。トレーナーは、その JSON の `"ai": "saisho_no_waza"` で使います。`"smart"` を登録すれば、それを使うすべてのトレーナーの AI が変わります。

```python
class SaishoNoWazaAi(pokelib.BattleAI):
    def choose_action(self, battle, side, slot):
        moves = battle.active(side, slot).moves

        for index, move in enumerate(moves):
            if move.pp > 0:
                return pokelib.BattleAction.fight(index)

        return pokelib.BattleAction.fight(0)

    def choose_switch(self, battle, side):
        return battle.first_able_index(side)
```

```python
game.battle_ais.add("saisho_no_waza", SaishoNoWazaAi)
```

`create_game_context()` の直後に登録してください。

## BattleSessionService: `battle_sessions`

あなたのゲームがフレーム単位のループを持っていて、`run` の中で止まっていられないときに使います。

### メソッド

| メソッド | 内容 |
|---|---|
| `wild(player, pokemon)` | 野生ポケモンとのバトル。終了時のイベントつき |
| `trainer(player, id)` | マップ上のトレーナー。`victory` つき |
| `start(player, 対戦相手, fight)` | あなたが組み立てるバトル |
| `menu(battle, 位置, 強制)` | 選べる選択肢。自分の controller でも役立つ |

`BattleSession` には2つのメソッドがあります。`poll()` と `answer(アクション)` です。`poll` は、`BattleStep`(文章とアニメーションさせる変化)、`BattlePrompt`(あなたの番)、`BattleFinished` のどれかを返します。

### 例

```python
session = game.battle_sessions.wild(player, [game.pokemon_factory.create("pidgey", 4)])
over = False

while not over:
    update = session.poll()

    if update is None:
        continue

    if isinstance(update, pokelib.BattleStep):
        print(update.message)

    if isinstance(update, pokelib.BattlePrompt):
        session.answer(pokelib.BattleAction.run())

    over = isinstance(update, pokelib.BattleFinished)
```

バトルは別のスレッドで動きます。バトル中に実行されるあなたのイベントも、そこで動きます。セッションが開いている間は、答えるとき以外、あなたのスレッドからプレイヤーを変更しないでください。セッションを破棄すると、バトルは中断されます。

### 置き換え

`start` で、自分のバトル関数を渡します。たとえば天気を加えるために:

```python
foes = [game.pokemon_factory.create("geodude", 12)]


def fight(controller, observer):
    setup = pokelib.BattleSetup.against_wild(player, foes, weather="rain")

    return game.battle_engine.run(setup, controller, observer)


rainy = game.battle_sessions.start(player, foes, fight)
```

### ライブラリ内での利用元

なし。ラッパーで十分です。
