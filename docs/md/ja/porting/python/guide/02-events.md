# 2. イベント: ゲームのルール

[Italiano](../../../../it/porting/python/guide/02-events.md) · [English](../../../../en/porting/python/guide/02-events.md) · [Français](../../../../fr/porting/python/guide/02-events.md) · [Español](../../../../es/porting/python/guide/02-events.md) · [Deutsch](../../../../de/porting/python/guide/02-events.md) · [目次](../00-index.md) · [イベントのリファレンス](../reference/07-events.md)

イベントは、**ある瞬間に何が起こるか**を表す小さなクラスです。勝ったとき、買い物をしたとき、マップに入ったとき。ライブラリはすでに46個を登録しています。それらを置き換えたり、拡張したり、自分のものと並べたりできます。

ライブラリに手を入れずにゲームを自分のものにするための、主要な手段です。

## 仕組み

```mermaid
flowchart LR
    tu["あなたのゲーム: shops().buy"] --> servizio["サービスが可能かチェックする"]
    servizio --> evento["shop_bought イベント"]
    evento --> effetto["お金とどうぐが動く"]
```

サービスがチェックします。イベントが行動します。イベントを変えれば、ルールが変わります。

## はじめてのイベント

3ステップです。クラスを書く、起動時に登録する、あとは発動を待つ。

```python
import pokelib


class YasashiiHaiboku(pokelib.GameEvent):
    def id(self):
        return "defeat"

    def run(self, context):
        context.player.heal_all()
```

```python
game.events.replace(YasashiiHaiboku())
```

これからは、負けてもお金を失わず、場所も移動されません。

| メソッド | 使うとき |
|---|---|
| `replace` | すでに存在する id(標準のものはすべて) |
| `add` | あなた自身の新しい id。すでにあればエラー |
| `run(player, id, subject)` | 手動で発動するとき。id が存在しなければエラー |

自分のイベントは、**`create_game_context` の直後**、`new_game` やゲームのロードよりも前に登録してください。

## `run` に渡されるもの

| フィールド | 中身 |
|---|---|
| `c.game` | すべてのサービス |
| `c.player` | プレイヤー |
| `c.subject` | 話題になっているもの: 種族、どうぐ、マップ、トレーナー |
| `c.index` | 必要な場合の手持ちの位置 |
| `c.amount` | 数量。たとえば何個買ったか |

## 基本のルールを残したまま足す

`replace` は標準のルールを捨てます。残したければ、自分のイベントから呼びます。

```python
class MappuOngaku(pokelib.GameEvent):
    def __init__(self):
        self.base = pokelib.StandardEvent("map_enter")

    def id(self):
        return "map_enter"

    def run(self, context):
        self.base.run(context)
        print("マップの音楽:", context.subject)
```

```python
game.events.replace(MappuOngaku())
```

どの id にも、**イベントは1つだけ**です。2つの反応が欲しければ、同じクラスの中に書いてください。

## イベントに必要なものを渡す

あなたのイベントはあなた自身のオブジェクトです。`__init__` に、サウンドシステムやメニューなど、好きなものを渡せます。

```python
class Onkyou:
    def narasu(self, name):
        print("suono", name)


class BajjiFanfaare(pokelib.GameEvent):
    def __init__(self, onkyou):
        self.suoni = onkyou
        self.base = pokelib.StandardEvent("badge_earned")

    def id(self):
        return "badge_earned"

    def run(self, context):
        self.base.run(context)
        self.suoni.suona("badge_" + context.subject)
```

```python
onkyou = Onkyou()
game.events.replace(BajjiFanfaare(onkyou))
```

`onkyou` は `game` と同じだけ生きている必要があります。

## どんな場面があるか

どの id も、標準のルールとして使えます。`pokelib.StandardEvent("shop_bought")` がそれを作り、その `run(context)` はライブラリがすることをそのまま行います。これはすべてに共通です。

### ルールを含むもの

置き換えると、**その処理はあなたがやる**ことになります。

| id | 発動するとき | 標準のルール |
|---|---|---|
| `new_game` | `new_game` | `newgame.json` の初期装備 |
| `defeat` | `defeat.resolve` | お金を減らし、回復し、連れ戻す |
| `victory` | トレーナーに勝つ | 進化、フラグ、バッジ |
| `wild_victory`、`caught`、`fled` | 野生ポケモンとのバトルが終わる | 進化 |
| `level_up` | レベルが1つ上がる | なつき度が上がる |
| `pokemon_fainted` | 手持ちの1匹がひんしになる | なつき度 -1 |
| `evolution` | 進化 | ポケモン図鑑 |
| `step_taken` | 一歩 | そだてやとタマゴ |
| `egg_hatched` | タマゴがかえる | ポケモン図鑑、なつき度120 |
| `shop_bought`、`shop_sold` | `shops.buy`、`sell` | お金とどうぐが動く |
| `center_healed` | `center.heal` | 回復し、そのセンターを記憶する |
| `pc_deposit`、`pc_withdraw` | `center.deposit`、`withdraw` | ポケモンを移す |
| `quest_started`、`quest_completed` | `quests` | 開始し、報酬を与え、終了する |
| `pokemon_received`、`trade_completed` | プレゼントと交換 | ポケモン図鑑 |
| `starter_chosen` | `gifts.choose_starter` | フラグ `has_starter` |
| `map_enter` | マップに着く | 訪れたマップとして記録(そらをとぶに使う) |
| `building_enter`、`building_exit`、`fly_to` | 建物とそらをとぶ | プレイヤーの向きを変える。`fly_to` は目的地にも移動させる |
| `game_loaded` | ゲームをロードする | マップがもう存在しなければ、最初に戻る |
| `item_found` | 地面のどうぐを拾う | バッグに入れ、いっぱいならPCに入れる |
| `badge_earned` | 新しいバッジ | 言うことを聞く度合いを上げる(レベルはジムリーダーから) |
| `pc_opened` | `center.open_pc` | 空きのあるボックスでPCを開く |
| `heal_party`、`hall_of_fame` | マップに置く | 回復。ポケモンリーグの報酬 |

### 埋めてもらうために用意されたもの

初期状態では何もしません。テキスト、サウンド、シーン、目標のための場所で、[観察](#ゲームからイベントを観察する)もできます。

| id | 発動するとき |
|---|---|
| `map_exit` | マップを離れる |
| `talk` | 誰かに話しかける |
| `status_applied`、`status_cured` | バトル中に手持ちのポケモンが状態異常になる/治る(`subject` は状態の id) |
| `shiny_found` | 色違いが現れる |
| `trainer_challenged` | 勝負が始まる |
| `game_won` | ポケモンリーグに優勝 |
| `level_cap_reached`、`move_learn_requested` | 最大レベル、わざの習得待ち |
| `friendship_changed`、`item_used` | なつき度、どうぐを使った |
| `field_move_used` | なみのりなど |
| `time_of_day_changed` | 時間帯が変わる |
| `story_flag_set`、`game_saved` | 新しいフラグ、セーブ |

## ゲームからイベントを観察する

空のイベントも観察できます。ゲームが購読すると、どのイベントでも、実行された**あと**に、id、`subject`、`index`、`amount` つきの通知を受け取ります。

```python
def on_notice(notice, player):
    if notice.id == "badge_earned":
        badge_hyouji(notice.subject)

    if notice.id == "map_enter":
        ongaku_kirikae(notice.subject)


handle = game.events.add_observer(on_notice)
```

`remove_observer(handle)` で解除します。関数はイベントを発動したスレッドで動きます。`battle_sessions` を使うと、バトルのイベントはバトルのスレッドから発動するので、そこで描画せず、メッセージをキューに入れてください。

## なぜ自分のイベントが発動しないのか

イベントは**サービス**から発動します。モデルや低レベルのメソッドを呼ぶと、イベントは飛ばされます。

| これを呼ぶと | 発動しない | 代わりに呼ぶもの |
|---|---|---|
| `pokemon.evolve_to` | `evolution` | `evolutions.evolve` |
| `pokemon.change_friendship` | `friendship_changed` | `friendship.change` |
| `player.receive_pokemon` | `pokemon_received` | `gifts.give` |
| `player.deposit_to_pc` | `pc_deposit` | `center.deposit` |
| `player.set_flag` | `story_flag_set` | `story.set` |
| `world.move` | `step_taken`、`map_enter` | `exploration.step` |
| `item_service.use_from_bag` | `item_used` | `item_service.use_on_party` |
| 野生ポケモン相手の `battle_engine.run` | `wild_victory`、`caught`、`fled` | `exploration.finish_wild` を追加する |
| `save_service.save` | `game_saved` | `save_service.save_game` |

`battle_sessions` を使うと、バトルは別のスレッドで動き、バトル中に発動するイベントも同じスレッドで動きます。

## マップ上のイベント

マップのファイルに書かれた、あなた自身の id を持つイベントです。看板、ストーリー上の出会い、最初のポケモンなど。[人、場所、ストーリー](11-places-and-people.md#イベント)を見てください。

## ほかの2つの「イベント」

| 名前 | 何か | どこで |
|---|---|---|
| `BattleEvent` | 表示すべきバトルのメッセージ(「ひのこ を使った」) | [バトル](06-battles.md#バトルイベントを表示する) |
| `DescriptiveEvent` | ワールドが止まるシーン(オープニング、式典) | [シーン](11-places-and-people.md#ワールドを止めるシーン) |

## そのほかを変える

イベントが扱うのはルールです。それ以外については:

| 変えたいもの | 方法 |
|---|---|
| 数値、種族、マップ、テキスト | [JSON データ](09-your-content.md) |
| バトルでの選択 | あなたの `BattleController` |
| 対戦相手の AI | `battle_ais.add`、[こちら](06-battles.md#対戦相手のai) |
| アクションが許可されるタイミング | サービスを持ち、先にチェックしてから呼ぶ、あなた自身のクラス |

サービスをライブラリの中で置き換えることはできません。`create_game_context` が自分で作るからです。

次へ: [3. ポケモン](03-pokemon.md)
