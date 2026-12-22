# 7. イベント

[← リファレンス](00-index.md) · [Italiano](../../it/reference/07-events.md) · [English](../../en/reference/07-events.md) · [Français](../../fr/reference/07-events.md) · [Español](../../es/reference/07-events.md) · [Deutsch](../../de/reference/07-events.md)

3つの種類があり、それぞれ性質が違います。

| 種類 | 何か | 何のために書くか |
|---|---|---|
| `IGameEvent` | ある瞬間に作動するルール | 起こることを変える |
| `BattleEvent` | バトルからのメッセージ | バトルを見せる |
| `IDescriptiveEvent` | ワールドが止まるシーン | 物語を語る |

**このページの内容**

| 項目 | 用途 |
|---|---|
| [IGameEvent](#igameevent) | アクションのルール(置き換えられる) |
| [バトルイベント](#バトルイベント) | `IBattleObserver` が受け取る |
| [シーン](#シーン) | [IDescriptiveEventService](05-story-places.md#idescriptiveeventservice-descriptiveevents) を見てください |

## IGameEvent

メソッドは2つ、`id()` と `run(context)` です。`EventContext` は、`game`、`player`、`subject`、`index`(手持ちの中の位置、または `kNoPartyIndex`)、`amount`(数量)を持ちます。

実行のたびに、プレイヤーにフラグ `event:<id>` が立ちます。

### 標準イベント

コンテキストを作ったときに、**すべてすでに登録されています**。`replace` で変えます。`add` は自分の id のためだけのものです。

イベントを置き換えるとは、そのルールを置き換えることです。`shop_bought` を書き直してお金を引かなければ、購入は無料になり、何も渡されません。

各イベントのクラスは、id にちなんだ名前(`shop_bought` なら `ShopBoughtEvent`)と、定数 `kId` を持ちます。すべて `pokelib/events/StandardEvents.hpp` でインクルードできます。

#### ゲームとバトル

| id | いつ | `subject` | 基本の動作 |
|---|---|---|---|
| `new_game` | `newGame` | | `newgame.json` の手持ち、バッグ、お金、フラグ、位置 |
| `defeat` | `defeat().resolve` | | お金を減らし、回復し、移動させる |
| `victory` | トレーナーに勝った | トレーナーid | 進化、フラグ、バッジ |
| `wild_victory`、`caught`、`fled` | 野生ポケモンとのバトルの終了 | 種族 | 進化 |
| `trainer_challenged` | 勝負の開始 | トレーナーid | なし |
| `level_up` | レベルアップ(`index`) | 種族 | なつき度 |
| `level_cap_reached` | 最大レベル(`index`) | 種族 | なし |
| `move_learn_requested` | バトル中に保留になったわざ | 種族 | なし |
| `pokemon_fainted` | 手持ちの1匹がひんし(`index`) | 種族 | なつき度 -1 |
| `evolution` | 進化のあと | 新しい種族 | ポケモン図鑑に記録 |
| `status_applied` | バトル中に手持ちが状態異常になる(`index`) | 状態の id | なし |
| `status_cured` | バトル中に手持ちが状態異常から治る(`index`) | 状態の id | なし |
| `badge_earned` | 新しいバッジ(`amount` = レベル) | バッジid | **言うことを聞く度合いを上げる** |

`wild_victory`、`caught`、`fled` は、`battleSessions().wild` または `exploration().finishWild` で発動します。

#### ワールド

| id | いつ | `subject` | 基本の動作 |
|---|---|---|---|
| `step_taken` | 一歩ごと | マップid | そだてやとタマゴ |
| `map_enter` | マップが変わる | マップid | 訪れたマップとして記録 |
| `map_exit` | マップが変わる | マップid | なし |
| `building_enter`、`building_exit` | 建物 | 建物id | プレイヤーを上または下に向ける |
| `talk` | 会話 | テキストのキー | なし |
| `item_found` | どうぐを拾った(`amount`) | どうぐid | **バッグ**。いっぱいならPC |
| `shiny_found` | 色違いの野生ポケモン | 種族 | なし |
| `field_move_used` | 移動のためのわざ | わざid | なし |
| `fly_to` | そらをとぶ | マップid | プレイヤーを目的地に移し、下に向ける |
| `time_of_day_changed` | 時間帯が変わる | 時間帯id | なし |

#### 場所、コレクション、ストーリー

| id | いつ | `subject` | 基本の動作 |
|---|---|---|---|
| `shop_bought` | `shops().buy`(`amount`) | どうぐid | **支払って渡す** |
| `shop_sold` | `shops().sell`(`amount`) | どうぐid | **取り除いて代金を受け取る** |
| `center_healed` | `center().heal` | マップid | **回復**し、そのセンターを記憶する |
| `pc_opened` | `center().openPc` | マップid | 空きのある**ボックスを開く** |
| `pc_deposit` | `center().deposit`(`index`) | 種族 | **預ける** |
| `pc_withdraw` | `center().withdraw`(`index` ボックス、`amount` マス) | 種族 | **引き取る** |
| `quest_started` | `quests().start` | クエストid | クエストを**開始する** |
| `quest_completed` | `quests().complete` | クエストid | **報酬**と完了 |
| `pokemon_received` | `gifts().give` | 種族 | ポケモン図鑑 |
| `starter_chosen` | `gifts().chooseStarter` | 種族 | フラグ `has_starter` |
| `trade_completed` | 交換。プレイヤーごとに1回 | 受け取った種族 | ポケモン図鑑 |
| `egg_hatched` | タマゴがかえった(`index`) | 種族 | ポケモン図鑑、なつき度120 |
| `item_used` | `useOnParty` | どうぐid | なし |
| `friendship_changed` | なつき度(`index`) | 種族 | なし |
| `story_flag_set` | 新しいフラグ | そのフラグ | なし |
| `game_won` | ポケモンリーグに優勝 | `champion` | なし |
| `game_saved` | `saveGame` | マップid | なし |
| `game_loaded` | ロード | | マップが存在しなければ、最初に戻す |
| `heal_party` | マップから | | 手持ちを回復する |
| `hall_of_fame` | マップから | | バッジ `champion`、20000、`game_won` |

「なし」のイベントは、あなたに埋めてもらうために存在します(テキスト、サウンド、シーン)。置き換えなくても、[観察](../guide/02-events.md#ゲームからイベントを観察する)できます。

### 宣言

```cpp
inline constexpr std::size_t kNoPartyIndex = static_cast<std::size_t>(-1);

struct EventPayload {
    std::string subject;
    std::size_t index = kNoPartyIndex;
    int amount = 0;
};

struct EventContext {
    IGameContext& game;
    Player& player;
    std::string subject;
    std::size_t index = kNoPartyIndex;
    int amount = 0;
};

class IGameEvent {
public:
    std::string id() const;
    void run(EventContext& context);
};
```

### 例

ゼロから置き換える:

```cpp
class YasashiiHaiboku final : public IGameEvent {
public:
    std::string id() const override {
        return DefeatEvent::kId;
    }

    void run(EventContext& context) override {
        context.player.healAll();
    }
};
```

```cpp
game.events().replace(std::make_unique<YasashiiHaiboku>());
```

基本のルールを残して、1つ足す:

```cpp
class ShouriToHoubi final : public IGameEvent {
public:
    std::string id() const override {
        return VictoryEvent::kId;
    }

    void run(EventContext& context) override {
        standard_.run(context);
        context.player.bag().add("potion", 1);
    }

private:
    VictoryEvent standard_;
};
```

```cpp
game.events().replace(std::make_unique<ShouriToHoubi>());
```

何もしないイベントに何かを足すには、置き換えるだけで十分です。

```cpp
class MappuOngaku final : public IGameEvent {
public:
    std::string id() const override {
        return MapEnterEvent::kId;
    }

    void run(EventContext& context) override {
        standard_.run(context);
        std::cout << "マップの音楽: " << context.subject << "\n";
    }

private:
    MapEnterEvent standard_;
};
```

```cpp
game.events().replace(std::make_unique<MappuOngaku>());
```

**id ごとにイベントは1つだけ**です。2つの反応が必要なら、同じクラスの中に書いてください。

### マップイベント

マップに書かれた、あなた自身の id を持つイベントです。歩いたとき、またはアクションボタンで作動します。テキストはキー `event.<id>` です。`events().missing()` が、書き忘れたものを列挙します。[ガイド](../guide/11-places-and-people.md#イベントを書く)を見てください。

### できること

目標、マップごとの音楽、統計、オートセーブ、独自の経済ルール。

## バトルイベント

`IBattleObserver` が受け取ります。`describeBattleEvent(event, localization)` が、それらを文章に変えます。

| 場面 | キー |
|---|---|
| 開始と終了 | `start_wild`、`start_trainer`、`battle_won`、`battle_lost`、`ran_away`、`cannot_escape`、`money_gained` |
| 場 | `send_out`、`switch_out`、`fainted`、`form_changed`、`transformed`、`move_copied` |
| わざ | `move_used`、`missed`、`no_effect`、`no_moves_left`、`charging`、`hit_count`、`one_hit_ko` |
| ダメージ | `damage`、`critical`、`super_effective`、`not_very_effective`、`drained`、`recoil`、`hurt_itself`、`residual_damage` |
| 状態 | `status_inflicted`、`status_failed`、`status_cured`、`asleep`、`woke_up`、`frozen_solid`、`thawed`、`full_paralysis`、`flinched` |
| 揮発性の状態 | `confusion_inflicted`、`confused`、`confusion_ended`、`infatuated`、`in_love`、`immobilized_by_love`、`trapped`、`trap_damage`、`trap_ended` |
| ステータス | `stat_rose`、`stat_rose_sharply`、`stat_fell`、`stat_fell_sharply`、`stat_cant_go_higher`、`stat_cant_go_lower` |
| 防御 | `protect_up`、`protected`、`protect_failed`、`screen_up`、`screen_ended` |
| 天気とフィールド | `weather_started`、`weather_ended`、`weather_damage`、`terrain_started`、`terrain_ended`、`terrain_heal`、`terrain_blocked` |
| とくせいとどうぐ | `ability_activated`、`ability_immune`、`ability_blocked`、`held_item_used`、`held_item_heal`、`held_item_survived`、`held_item_recoil`、`held_item_contact` |
| バッグと捕獲 | `item_used`、`foe_item_used`、`hp_restored`、`revived`、`ball_thrown`、`ball_shakes`、`broke_free`、`caught`、`sent_to_pc` |
| 成長 | `exp_gained`、`level_up`、`move_learned`、`wants_to_learn` |

最もよく使うパラメータは、`side`、`slot`、`index`、`species`、`nickname`、`hp`、`maxHp`、`move`、`amount` です。読む前に `has` で確認してください。

**置き換え:** 文章は、`locales/` の `battle.<キー>` の項目で変えます。キーは固定です。

## シーン

[IDescriptiveEventService](05-story-places.md#idescriptiveeventservice-descriptiveevents) を見てください。追加はできますが、置き換えはできません。標準のシーンはありません。
