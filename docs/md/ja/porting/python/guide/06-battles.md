# 6. バトル

[Italiano](../../../../it/porting/python/guide/06-battles.md) · [English](../../../../en/porting/python/guide/06-battles.md) · [Français](../../../../fr/porting/python/guide/06-battles.md) · [Español](../../../../es/porting/python/guide/06-battles.md) · [Deutsch](../../../../de/porting/python/guide/06-battles.md) · [目次](../00-index.md)

バトルのループは、すでに書かれています。あなたが答えるのは2つの問いだけです。**プレイヤーは何をするか。** そして、**起きたことをどう見せるか。**

```mermaid
sequenceDiagram
    participant G as あなたのゲーム
    participant M as バトルエンジン
    G->>M: run(setup, controller, observer)
    loop 毎ターン
        M->>G: chooseAction (controller)
        M->>G: onEvent, onEvent... (observer)
    end
    M-->>G: 結果: 勝ち、負け、捕獲、逃走
```

## 要点

| やりたいこと | 使うもの |
|---|---|
| ターミナルまたはテスト用のバトル | `battle_engine.run(setup, controller, observer)` |
| フレーム単位のゲームでのバトル | `battle_sessions.wild(player, yasei_gun)` |
| マップ上のトレーナー | `trainer_encounters.challenge(player, id, controller, observer)` |
| 自動で動くプレイヤー | `battle_ais.create_controller("smart")` |

- **発動するイベント:** `level_up`、`pokemon_fainted`、`move_learn_requested`。終了時に `victory`、`wild_victory`、`caught`、`fled`
- **変えられるもの:** controller、observer、AI は自分のクラスで。数値と天気は `battle.json` で
- **詳細:** [バトル](../reference/03-battle.md)

## いちばん単純なバトル

決定は **controller** に、見せ方は **observer** に置きます。

```python
import pokelib


class SaishoNoWaza(pokelib.BattleController):
    def choose_action(self, battle):
        return pokelib.BattleAction.fight(0)

    def choose_switch(self, battle):
        return battle.first_able_index(0)


class Hyouji(pokelib.BattleObserver):
    def __init__(self, text):
        self.text = text

    def on_event(self, event):
        print(pokelib.describe_battle_event(event, self.text))


game = pokelib.create_game_context()
state = game.new_game("player", "レッド")
state.player.receive_pokemon(game.pokemon_factory.create("charmander", 8))

wild = game.pokemon_factory.create("pidgey", 4)
setup = pokelib.BattleSetup.against_wild(state.player, wild)
outcome = game.battle_engine.run(setup, SaishoNoWaza(), Hyouji(game.localization))

# 負けたなら、その結果を適用する
game.defeat.resolve(state.player, outcome)
```

これは最も低レベルの制御です。`run` はバトルを実行するだけです。野生ポケモンとのバトルのあとは `finish_wild` を呼びます。これが `wild_victory`、`caught`、`fled` を発動させます(したがって進化も起こります)。

```python
teki = [game.pokemon_factory.create("pidgey", 4)]

kekka = game.battle_engine.run(
    pokelib.BattleSetup.against_wild(player, teki),
    controller,
    observer,
)

game.exploration.finish_wild(player, kekka, teki)
game.defeat.resolve(player, kekka)
```

`battle_sessions.wild` は、これをすでに自分で行います。

トレーナー相手なら、変わるのは準備だけです。

```python
raibaru = game.trainer_factory.create_npc("rival_blue")
game.battle_engine.run(pokelib.BattleSetup.against_trainer(player, raibaru), controller, observer)
```

(マップ上のトレーナーには、勝利も記録する[`challenge`](11-places-and-people.md#マップ上のトレーナー)のほうが便利です。)

## プレイヤーのアクション

| アクション | 内容 | 備考 |
|---|---|---|
| `BattleAction.fight(casella)` | わざを使う | PPが1以上必要 |
| `BattleAction.switch_to(posto)` | ポケモンを交代する | 逃げられない状態では不可 |
| `BattleAction.use_item(id, posto)` | どうぐを使う | 手持ちの1匹に |
| `BattleAction.throw_ball(id)` | ボールを投げる | 野生のみ |
| `BattleAction.run()` | 逃げる | 野生のみ |

すべてのPPがなくなると、ポケモンは自動でわるあがきを使います。

不可能なアクションでターンが失われることはありません。エンジンがもう一度尋ねます。連続8回間違った答えが返ると `RuntimeError` を投げるので、メニューをよく確認してください。

## controller が読み取れるもの

```python
battle.active(0)  # 場に出ている自分のポケモン
battle.active(1)  # 相手
battle.stage(0, pokelib.StageStat.ATTACK)  # 能力ランク
battle.weather
battle.terrain
battle.turn
battle.kind  # 野生かトレーナーか
battle.history.last_move()  # 直前に起きたこと
```

側0はプレイヤー、側1は対戦相手です。

## バトルイベントを表示する

起きたことはすべて `BattleEvent` として届きます。キー1つと、いくつかのパラメータです。そのまま使えるテキストには `describe_battle_event` があります。アニメーションにはキーを見ます。

```python
def animate(e):
    if e.key == "damage":
        gawa = e.number("side")
        hp = e.number("hp")
        saidai = e.number("maxHp")
        # バーを減らす
```

特に役立つキー: `send_out`、`switch_out`、`move_used`、`missed`、`damage`、`critical`、`super_effective`、`fainted`、`status_inflicted`、`stat_rose`、`stat_fell`、`ball_thrown`、`ball_shakes`、`caught`、`exp_gained`、`level_up`、`wants_to_learn`、`money_gained`、`battle_won`、`battle_lost`。完全な一覧は、`data/locales/ja.json` の `battle.*` の項目です。

## フレーム単位のゲームでのバトル

`run` はバトルが終わるまで戻りません。ターミナルなら申し分ありませんが、毎秒60回描画しなければならないときには不便です。**セッション**を使ってください。バトルは独立して進み、あなたはフレームごとにそれに問い合わせます。

```python
# または wild(player, yasei_gun)
sesshon = game.battle_sessions.trainer(player, "youngster_joey")

# 描画ループの中で:
shinchoku = sesshon.poll()

if isinstance(shinchoku, pokelib.BattleStep):
    # suteppu.message: 文章
    # suteppu.change: アニメーションさせるもの(登場、退場、HP減少、ひんし、攻撃)
    ...
elif isinstance(shinchoku, pokelib.BattlePrompt):
    # sentaku.menu: わざ、控え、どうぐ、逃げられるか
    # sentaku.fighters: 場に出ているのは誰か
    # プレイヤーが選んだとき
    sesshon.answer(pokelib.BattleAction.fight(0))
elif isinstance(shinchoku, pokelib.BattleFinished):
    # shuuryou.outcome。何か問題があれば shuuryou.error
    ...
```

- `poll()` は決して待ちません。次の進展か、何もなしかを返します。
- メニューはすでに用意されています。翻訳済みの名前、意味のあるどうぐだけ、可能な交代だけ。
- バトルが進行している間は、**プレイヤーを変更しないでください**。エンジンが作業中です。`BattleFinished` を待ってください。
- セッションを破棄すると、バトルは中断されます。

## 対戦相手のAI

各トレーナーは、ファイルの中で自分のAIを選びます(`"ai": "smart"`)。

| id | 戦い方 |
|---|---|
| `random` | でたらめ(野生ポケモン) |
| `greedy` | 最もダメージの大きいわざ |
| `smart` | `greedy` と同じだが、交代し、回復も使う |

自分のものが欲しいですか。`BattleAI` を実装し、起動時に登録します。

```python
class Ganko(pokelib.BattleAI):
    def choose_action(self, battle, side, slot):
        return pokelib.BattleAction.fight(0)

    def choose_switch(self, battle, side):
        return battle.first_able_index(side)


game.battle_ais.add("ganko", Ganko)
```

AI は**プレイヤーの代わりに**戦うこともできます(デモ、テスト、自動バトル)。

```python
pairotto = game.battle_ais.create_controller("greedy")

game.battle_engine.run(pokelib.BattleSetup.against_wild(player, wild_pokemon), pairotto)
```

## ダブルバトルとそれ以上

1つの側に何匹のポケモンが出るかはデータです。`config/battle.json` に、トレーナーのファイルに、あるいは個々のバトルに指定します。

```python
setup = pokelib.BattleSetup.against_trainer(player, raibaru, active_per_side=2)

game.battle_engine.run(setup, controller, observer)
```

- `chooseAction` は、場に出ているあなたのポケモン1匹につき1回呼ばれます。どれの番かは `battle.acting_slot` が教えます。
- 対象は次のように選びます。`BattleAction.fight(0).at(1, 1)`(側1、位置1)。
- 全員に当たるわざもあり、1匹あたりのダメージは小さくなります。
- 野生ポケモン同士のダブルバトルにするには、`againstWild` に `Pokemon` のリストを渡します。

## 状態異常

やけど、こおり、まひ、どく、もうどく、ねむりは、1クラスにつき1つの**コード上の振る舞い**で、id で登録されています。エンジンは毎ターン、ポケモンにかかっている状態に何をすべきか尋ねます。

```mermaid
flowchart TD
    turno["ポケモンのターン開始"] --> early{"状態のフェーズは<br/>BeforeFlinch?"}
    early -- "はい (ねむり、こおり)" --> a1["beforeAction: 行動できるか"]
    early -- いいえ --> flinch
    a1 -- はい --> flinch["ひるみ"]
    a1 -- いいえ --> fine["ターンを飛ばす"]
    flinch --> late{"状態のフェーズは<br/>AfterFlinch?"}
    late -- "はい (まひ)" --> a2["beforeAction: 行動できるか"]
    a2 -- はい --> mossa["わざを使う"]
    a2 -- いいえ --> fine
    late -- いいえ --> mossa
    mossa --> res["ターン終了時: residualDamage"]
```

標準の6つ(やけど、こおり、まひ、どく、もうどく、ねむり)は、すでに登録されています。**数値**(割合、継続ターン、ダメージの割合)は JSON に残ります。`battle.json` にあるもので、クラスはそこから読みます。

振る舞い(`StatusEffect`)は、次のものを定義できます。すべて任意です。

| メソッド | エンジンが呼ぶとき | デフォルト |
|---|---|---|
| `initial_counter(random, config)` | 状態が適用されたとき: 継続ターンまたは初期カウンター | 0 |
| `phase` | ターン開始時のチェックが、ひるみの前か後か | `AfterFlinch` |
| `before_action(counter, random, config)` | ターン開始時: `StatusTurn{acts, cure, event}` を返す。行動できるか、治すか、どのメッセージを見せるか | 行動する |
| `residual_damage(counter, maxHp, config)` | ターン終了時: 減らすHP(0 = なし) | 0 |
| `modify_speed(speed)` | ターン順を計算するとき | 変えない |
| `physical_attack_multiplier(config)` | 物理わざで攻撃するとき | 1 |
| `catch_bonus(config)` | モンスターボールを投げるとき | `catchOtherStatusBonus` |
| `cured_by(stato)` | どうぐで治すとき: どくけしは、もうどくも治す | 自分自身だけを治す |

### 標準の状態を置き換える

```python
class OmoiYakedo(pokelib.StatusEffect):
    def id(self):
        return "burn"

    def physical_attack_multiplier(self, config):
        return 0.25

    def residual_damage(self, counter, max_hp, config):
        return max(1, max_hp // 4)


game.status_effects.replace(OmoiYakedo())
```

これからは、やけどはHPの4分の1を奪い、物理攻撃を25%にします。基本のルールを残して何かを足したいなら、自分のクラスの中に `BurnStatusEffect` を持ち、イベントのときと同じように呼び出してください。

### 新しい状態を追加する

必要なのは3つです。データで**id を宣言**し、**振る舞いを書き**、**使う**。

1. `config/battle.json` に、リスト `"customStatuses": ["drowsy"]` を書きます。id は、空、重複、標準のものと同じは許されません。画面に表示されるよう、各言語にテキスト `status.drowsy` も追加してください。
2. クラスを書いて登録します。id が宣言済みでないと、`add` は `ValueError` を投げます。

```python
class Nemuke(pokelib.StatusEffect):
    def id(self):
        return "drowsy"

    def phase(self):
        return pokelib.StatusPhase.BEFORE_FLINCH

    def before_action(self, counter, random, config):
        if random.chance(50):
            return pokelib.StatusTurn(False, False, "dozing")
        return pokelib.StatusTurn()

    def modify_speed(self, speed):
        return speed * 3 // 4


game.status_effects.add(Nemuke())
```

3. わざ、どうぐ、とくせいの中で、標準のものと同じように `"status": "drowsy"` を使います。

`dozing` は、ポケモンがターンを飛ばしたときに現れるバトルイベントのキーです。あなたのインターフェースがそれを表示できます(標準のキーの一覧は[バトルイベントを表示する](#バトルイベントを表示する)にあります)。

状態を宣言して振る舞いを登録し忘れても、**深刻なことは起こりません**。状態は適用され、セーブされ、ロードされますが、何もしません。`game.status_effects.missing()` が、振る舞いのないものを列挙してくれるので、起動時に確認してください。

セーブは状態をテキストとして記憶するので、新しい状態も自動でセーブされ、ロードされます。ただし、`drowsy` を含むセーブは、あとで `customStatuses` から `drowsy` を外すと**拒否される**ことを覚えておいてください。

ゲームからは `status_applied` と `status_cured`(空のイベント。[イベント](02-events.md#ゲームからイベントを観察する)を参照)を聞けます。`subject` は状態の id、`index` は手持ちのポケモンです。**あなたの**ポケモンに対してだけ、バトルのスレッドで発動します。

完全な例: `status_effects_example`。

## 天気とフィールド

バトルは、ある雰囲気の中で始められます。たとえば砂漠で。

```python
setup = pokelib.BattleSetup.against_wild(
    player,
    wild_pokemon,
    weather="sandstorm",    # rain, sun, sandstorm, hail
    terrain="grassy",       # grassy, electric, misty
)
```

バトル中にそれらを変えるのは、わざです。データの中で新しいものを作ることもできます。

## エンジンが扱うもの

優先度とすばやさ、急所、タイプ、状態、能力ランク、天気、フィールド、とくせい、持たせたどうぐ、連続攻撃のわざ、2ターンのわざ、逃げられなくするわざ、こんらん、メロメロ、まもる、壁、へんしん、ものまね、まねっこ、バトル中のフォルム、捕獲、逃走、経験値、基礎ポイント、賞金。

`run` が単独では**行わない**こと: バトル終了時のイベント(野生には `finish_wild`、トレーナーには `challenge`)と、敗北の結果([`defeat`](10-world.md#敗北))。

例: `battle_engine_example`、`battle_session_example`、`battle_mechanics_example`。

次へ: [7. テキストと乱数](07-text-and-random.md)
