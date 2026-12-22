# 2. イベント: ゲームのルール

[Italiano](../../it/guide/02-events.md) · [English](../../en/guide/02-events.md) · [Français](../../fr/guide/02-events.md) · [Español](../../es/guide/02-events.md) · [Deutsch](../../de/guide/02-events.md) · [目次](../00-index.md) · [イベントのリファレンス](../reference/07-events.md)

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

```cpp
#include "pokelib/events/StandardEvents.hpp"

class YasashiiHaiboku final : public pokelib::IGameEvent {
public:
    std::string id() const override {
        return pokelib::DefeatEvent::kId;
    }

    void run(pokelib::EventContext& c) override {
        c.player.healAll();
    }
};
```

```cpp
game->events().replace(std::make_unique<YasashiiHaiboku>());
```

これからは、負けてもお金を失わず、場所も移動されません。

| メソッド | 使うとき |
|---|---|
| `replace` | すでに存在する id(標準のものはすべて) |
| `add` | あなた自身の新しい id。すでにあればエラー |
| `run(player, id, subject)` | 手動で発動するとき。id が存在しなければエラー |

自分のイベントは、**`createGameContext` の直後**、`newGame` やゲームのロードよりも前に登録してください。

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

```cpp
class MappuOngaku final : public pokelib::IGameEvent {
public:
    std::string id() const override {
        return pokelib::MapEnterEvent::kId;
    }

    void run(pokelib::EventContext& c) override {
        base_.run(c);
        std::cout << "マップの音楽: " << c.subject << '\n';
    }

private:
    pokelib::MapEnterEvent base_;
};
```

```cpp
game->events().replace(std::make_unique<MappuOngaku>());
```

どの id にも、**イベントは1つだけ**です。2つの反応が欲しければ、同じクラスの中に書いてください。

## イベントに必要なものを渡す

あなたのイベントはあなた自身のオブジェクトです。サウンドシステムやメニューなど、好きなものをコンストラクタで渡せます。

```cpp
struct Onkyou {
    void narasu(const std::string& namae) {
        std::cout << "再生: " << namae << '\n';
    }
};

class BajjiFanfaare final : public pokelib::IGameEvent {
public:
    explicit BajjiFanfaare(Onkyou& onkyou) : onkyou_(onkyou) {}

    std::string id() const override {
        return pokelib::BadgeEarnedEvent::kId;
    }

    void run(pokelib::EventContext& c) override {
        base_.run(c);
        onkyou_.narasu("badge_" + c.subject);
    }

private:
    Onkyou& onkyou_;
    pokelib::BadgeEarnedEvent base_;
};
```

```cpp
Onkyou onkyou;
game->events().replace(std::make_unique<BajjiFanfaare>(onkyou));
```

`onkyou` は `game` と同じだけ生きている必要があります。

## どんな場面があるか

id `shop_bought` はクラス `pokelib::ShopBoughtEvent` に対応し、定数 `kId` を持ちます。これはすべてに共通です。

### ルールを含むもの

置き換えると、**その処理はあなたがやる**ことになります。

| id | 発動するとき | 標準のルール |
|---|---|---|
| `new_game` | `newGame` | `newgame.json` の初期装備 |
| `defeat` | `defeat().resolve` | お金を減らし、回復し、連れ戻す |
| `victory` | トレーナーに勝つ | 進化、フラグ、バッジ |
| `wild_victory`、`caught`、`fled` | 野生ポケモンとのバトルが終わる | 進化 |
| `level_up` | レベルが1つ上がる | なつき度が上がる |
| `pokemon_fainted` | 手持ちの1匹がひんしになる | なつき度 -1 |
| `evolution` | 進化 | ポケモン図鑑 |
| `step_taken` | 一歩 | そだてやとタマゴ |
| `egg_hatched` | タマゴがかえる | ポケモン図鑑、なつき度120 |
| `shop_bought`、`shop_sold` | `shops().buy`、`sell` | お金とどうぐが動く |
| `center_healed` | `center().heal` | 回復し、そのセンターを記憶する |
| `pc_deposit`、`pc_withdraw` | `center().deposit`、`withdraw` | ポケモンを移す |
| `quest_started`、`quest_completed` | `quests()` | 開始し、報酬を与え、終了する |
| `pokemon_received`、`trade_completed` | プレゼントと交換 | ポケモン図鑑 |
| `starter_chosen` | `gifts().chooseStarter` | フラグ `has_starter` |
| `map_enter` | マップに着く | 訪れたマップとして記録(そらをとぶに使う) |
| `building_enter`、`building_exit`、`fly_to` | 建物とそらをとぶ | プレイヤーの向きを変える。`fly_to` は目的地にも移動させる |
| `game_loaded` | ゲームをロードする | マップがもう存在しなければ、最初に戻る |
| `item_found` | 地面のどうぐを拾う | バッグに入れ、いっぱいならPCに入れる |
| `badge_earned` | 新しいバッジ | 言うことを聞く度合いを上げる(レベルはジムリーダーから) |
| `pc_opened` | `center().openPc` | 空きのあるボックスでPCを開く |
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

```cpp
const int handle = game->events().addObserver(
    [](const pokelib::EventNotice& notice, const pokelib::Player& player) {
        if (notice.id == "badge_earned")
            badgeHyouji(notice.subject);
        if (notice.id == "map_enter")
            ongakuKirikae(notice.subject);
    });
```

`removeObserver(handle)` で解除します。関数はイベントを発動したスレッドで動きます。`battleSessions()` を使うと、バトルのイベントはバトルのスレッドから発動するので、そこで描画せず、メッセージをキューに入れてください。

## なぜ自分のイベントが発動しないのか

イベントは**サービス**から発動します。モデルや低レベルのメソッドを呼ぶと、イベントは飛ばされます。

| これを呼ぶと | 発動しない | 代わりに呼ぶもの |
|---|---|---|
| `pokemon.evolveTo` | `evolution` | `evolutions().evolve` |
| `pokemon.changeFriendship` | `friendship_changed` | `friendship().change` |
| `player.receivePokemon` | `pokemon_received` | `gifts().give` |
| `player.depositToPc` | `pc_deposit` | `center().deposit` |
| `player.setFlag` | `story_flag_set` | `story().set` |
| `world().move` | `step_taken`、`map_enter` | `exploration().step` |
| `itemService().useFromBag` | `item_used` | `itemService().useOnParty` |
| 野生ポケモン相手の `battleEngine().run` | `wild_victory`、`caught`、`fled` | `exploration().finishWild` を追加する |
| `saveService().save` | `game_saved` | `saveService().saveGame` |

`battleSessions()` を使うと、バトルは別のスレッドで動き、バトル中に発動するイベントも同じスレッドで動きます。

## マップ上のイベント

マップのファイルに書かれた、あなた自身の id を持つイベントです。看板、ストーリー上の出会い、最初のポケモンなど。[人、場所、ストーリー](11-places-and-people.md#イベント)を見てください。

## ほかの2つの「イベント」

| 名前 | 何か | どこで |
|---|---|---|
| `BattleEvent` | 表示すべきバトルのメッセージ(「ひのこ を使った」) | [バトル](06-battles.md#バトルイベントを表示する) |
| `IDescriptiveEvent` | ワールドが止まるシーン(オープニング、式典) | [シーン](11-places-and-people.md#ワールドを止めるシーン) |

## そのほかを変える

イベントが扱うのはルールです。それ以外については:

| 変えたいもの | 方法 |
|---|---|
| 数値、種族、マップ、テキスト | [JSON データ](09-your-content.md) |
| バトルでの選択 | あなたの `IBattleController` |
| 対戦相手の AI | `battleAis().add`、[こちら](06-battles.md#対戦相手のai) |
| アクションが許可されるタイミング | [サービスを包む](../reference/00-index.md#ラッパー)あなた自身のクラス |

サービスをライブラリの中で置き換えることはできません。`createGameContext` が自分で作るからです。

次へ: [3. ポケモン](03-pokemon.md)
