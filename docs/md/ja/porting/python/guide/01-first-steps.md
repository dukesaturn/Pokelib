# 1. はじめの一歩

[Italiano](../../../../it/porting/python/guide/01-first-steps.md) · [English](../../../../en/porting/python/guide/01-first-steps.md) · [Français](../../../../fr/porting/python/guide/01-first-steps.md) · [Español](../../../../es/porting/python/guide/01-first-steps.md) · [Deutsch](../../../../de/porting/python/guide/01-first-steps.md) · [目次](../00-index.md)

## ライブラリがすることと、あなたがすること

| Pokélib が担当 | あなたが担当 |
|---|---|
| ステータス、経験値、進化 | グラフィック、アニメーション、サウンド |
| ターンごとのバトルの全体 | プレイヤーが選ぶメニュー |
| 衝突判定、ドア、野生ポケモンとの遭遇 | カメラと操作 |
| ショップ、クエスト、セーブ | それらをいつ、どう見せるか |

ルールもバトルのループも、あなたが書く必要はありません。あなたが用意するのは2つです。プレイヤーの**決定**と、起きたことの**見せ方**です。

## 1分でわかる考え方

**Pokélib が決め、あなたは尋ねて描く。** あなたのコードは4か所に収まります。

| あなたが書くもの | 用途 | 必須か |
|---|---|---|
| ゲームループ | キー入力を読み、サービスを呼び、描画する | はい([12](12-game-loop.md)) |
| `BattleController` と `BattleObserver`、またはセッション | わざを選び、バトルを見せる | はい([6](06-battles.md)) |
| あなたの JSON データ | マップ、街、ショップ、トレーナー、クエスト、最初のポケモン、テキスト | ワールドには必須。`data/` には151種族、わざ、ルールがあるが、ゲームのコンテンツはない([9](09-your-content.md)) |
| あなたのイベント | ゲームのある場面で起こることを変える | いいえ([2](02-events.md)) |

どのアクションも同じ道筋をたどります。

```python
if game.center.can_heal(player):
    game.center.heal(player)
```

できるか**尋ね**、**実行**すると、ライブラリがそのルールを含む[イベント](02-events.md)を実行します。

## 必要なもの

C++23 コンパイラ(GCC 15 で確認。現時点では Linux のみ)、CMake 3.25 以上、Conan 2、Ninja、そして開発用ヘッダーつきの Python 3.10 以降。C++ は一度コンパイルするだけで、そのあとは Python だけを書きます。

```bash
cd porting/Python
uv venv -p 3.13 .venv
conan install . -s build_type=Release -s compiler.cppstd=23 --build=missing
cmake --preset conan-release -DPython_EXECUTABLE=$PWD/.venv/bin/python
cmake --build --preset conan-release
```

## ゲームの中で使う

パッケージは `porting/Python/build/Release/python/pokelib` に作られます。それを含むフォルダを検索パスに入れて、インポートします。

```bash
export PYTHONPATH=$PWD/build/Release/python
python mai_geemu.py
```

パッケージには `_native.pyi` と `py.typed` も含まれます。エディタが名前を補完し、型を検査します。C++ の名前が Python の名前にどう変わるかは、[Python](../01-python.md)を見てください。

## ゲームコンテキスト

すべては1つのオブジェクトから始まります。

```python
game = pokelib.create_game_context(language="it", random_seed=42)
```

`game` はすべてへの入口です。**サービス**を尋ねて、それを使います。起動時にデータを読み込んで検査し、ファイルに誤りがあれば `pokelib.DataError` を投げて、どのファイルのどのフィールドかを教えてくれます。

> **覚えておくルール:** `game` から出てきたもの(ポケモン、プレイヤー、バトル)を使っている間は、`game` を生かしておくこと。

## はじめてのプログラム

プレイヤー1人、最初のポケモン1匹、その名前を画面に出します。

```python
import pokelib

game = pokelib.create_game_context()
state = game.new_game("player", "レッド")

state.player.receive_pokemon(game.pokemon_factory.create("charmander", 5))

starter = state.player.party[0]
name = game.localization.text("species." + starter.species.id)

print(f"{name} Lv. {starter.level}  HP {starter.hp}/{starter.max_hp}")
```

ここには、これから何度も繰り返す3つの動作がもう揃っています。**サービスを尋ねる**、**呼ぶ**、表示する前に**結果を翻訳する**。

`state` はあなたのゲームです。中にはプレイヤー、プレイ時間、ワールドの時計、設定が入っています。セーブするのはこれです。

## サービス

| サービス | 用途 | 章 |
|---|---|---|
| `pokemon_factory` | ポケモンを作る | [3](03-pokemon.md) |
| `trainer_factory` | プレイヤーとトレーナーを作る | [4](04-trainers.md) |
| `breeding`、`pokemon_trade` | そだてや、タマゴ、交換 | [4](04-trainers.md) |
| `evolutions`、`friendship`、`gifts` | 進化、なつき度、プレゼントされるポケモン | [3](03-pokemon.md)、[4](04-trainers.md) |
| `events` | [ゲームのルールを変える](02-events.md) | [2](02-events.md) |
| `item_service` | どうぐを使う | [5](05-items.md) |
| `battle_engine`、`battle_sessions`、`battle_ais` | バトルと AI | [6](06-battles.md) |
| `localization`、`random` | テキストと乱数 | [7](07-text-and-random.md) |
| `save_service`、`save_slots(cartella)` | セーブ | [8](08-saving.md) |
| `data` | 種族、わざ、どうぐなどを読む | [9](09-your-content.md) |
| `world`、`encounters` | マップと野生ポケモン | [10](10-world.md) |
| `time_of_day`、`clock`、`defeat` | 時間帯、時計、敗北 | [10](10-world.md) |
| `shops`、`center` | ショップ、回復、PC | [11](11-places-and-people.md) |
| `trainer_encounters`、`interactions` | トレーナー、人、地面のどうぐ | [11](11-places-and-people.md) |
| `story`、`quests`、`events`、`descriptive_events` | ストーリー | [11](11-places-and-people.md) |
| `exploration` | 「上を押した」: 全部やってくれる | [12](12-game-loop.md) |

## エラー

| 例外 | いつ |
|---|---|
| `DataError` | データが足りない、または間違っている、未知の id |
| `SaveError` | セーブデータが読めない、または書き込めない |
| `WorldError` | 不可能なことを頼んだ(センターの外で回復するなど) |

失敗しうるアクションのほとんどには、事前に尋ねる問い(`can_enter`、`can_use`、`can_buy`...)があります。メニューの項目を有効にしたり無効にしたりするのに使いましょう。

## 迷ったら

`examples/` には機能ごとに小さな実行可能プログラムがあり、`game_template/` にはコピーして使える完成したゲームがあります。

次へ: [2. イベント](02-events.md)
