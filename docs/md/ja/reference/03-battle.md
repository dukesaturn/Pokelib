# 3. バトル

[← リファレンス](00-index.md) · [Italiano](../../it/reference/03-battle.md) · [English](../../en/reference/03-battle.md) · [Français](../../fr/reference/03-battle.md) · [Español](../../es/reference/03-battle.md) · [Deutsch](../../de/reference/03-battle.md)

ガイドの章: [バトル](../guide/06-battles.md)。`Battle` と `BattleAction` のオブジェクトは、[モデル](06-models.md#バトル)にあります。

**このページの内容**

| 項目 | 用途 |
|---|---|
| [IBattleEngine: `battleEngine()`](#ibattleengine-battleengine) | バトルを最後まで実行する |
| [IStatusRegistry: `statusEffects()`](#istatusregistry-statuseffects) | 状態異常を登録する |
| [IStatusEffect](#istatuseffect) | 状態の振る舞い |
| [IBattleController](#ibattlecontroller) | バトル中のプレイヤーの選択(あなたが書く) |
| [IBattleObserver](#ibattleobserver) | バトル中に起きることを受け取る(あなたが書く) |
| [IBattleAI](#ibattleai) | 対戦相手の選択 |
| [IBattleAIRegistry: `battleAis()`](#ibattleairegistry-battleais) | AI を登録する |
| [IBattleSessionService: `battleSessions()`](#ibattlesessionservice-battlesessions) | フレーム単位のループの中でのバトル |

## IBattleEngine: `battleEngine()`

`run(setup, controller, observer)` はバトルをすべて実行し、結果を返します。`Won`、`Lost`、`Caught`、`Escaped` のどれかです。observer は省略できます。

### メソッド

| `BattleSetup` | 内容 |
|---|---|
| `againstWild(player, pokemon)` | 野生ポケモンとのバトル。ベクターでも可 |
| `againstTrainer(player, npc)` | トレーナーとのバトル |
| `.withActivePerSide(n)` | ダブル、トリプル... |
| `.withWeather(id)`、`.withTerrain(id)` | 最初の天気またはフィールド |

### 宣言

```cpp
class IBattleEngine {
public:
    BattleOutcome run(BattleSetup setup, IBattleController& controller,
                      IBattleObserver& observer) const;

    BattleOutcome run(BattleSetup setup, IBattleController& controller) const;
};
```

### 例

```cpp
auto automatic = createAiController(game.battleAis().create("smart"));
auto setup = BattleSetup::againstWild(player, game.pokemonFactory().create("zubat", 10))
                 .withActivePerSide(1)
                 .withWeather("rain");
BattleOutcome outcome = game.battleEngine().run(std::move(setup), *automatic);
```

`run` は、バトル終了時のイベントを実行しません。野生ポケモンとのバトルのあとは `exploration().finishWild` を呼びます。負けたあとは `defeat().resolve` を呼びます。マップ上のトレーナーには `trainerEncounters().challenge` を使います。これは勝利の処理も行います。

### できること

アリーナ、練習試合、AI 対 AI のシミュレーション、雨の中のダブルバトル。

### 置き換え

エンジンは置き換えられません。`config/battle.json`(数値、天気、フィールド)、JSON のわざ、とくせい、どうぐ、そして AI で変えます。

### ライブラリ内での利用元

マップ上のトレーナーとバトルセッション。

## IStatusRegistry: `statusEffects()`

それぞれの状態異常の振る舞いを保持します。標準の6つのクラスは、すでに登録されています。説明、表、例は、[バトル: 状態異常](../guide/06-battles.md#状態異常)にあります。

### メソッド

| メソッド | 内容 |
|---|---|
| `add(effect)` | 振る舞いを登録する。id がすでに登録済みか、宣言されていなければ `std::invalid_argument` |
| `replace(effect)` | 登録する、または置き換える |
| `has(id)` | その id の振る舞いがあるか |
| `effect(状態)` | 状態の振る舞い(なければ何もしないもの) |
| `missing()` | 振る舞いのない、宣言済みの状態 |

### 宣言

```cpp
class IStatusRegistry {
public:
    void add(std::unique_ptr<IStatusEffect> effect);
    void replace(std::unique_ptr<IStatusEffect> effect);
    bool has(std::string_view id) const;
    const IStatusEffect& effect(const Status& status) const;
    std::vector<std::string> missing() const;
};
```

### 置き換え

`replace`。新しい状態は、`battle.json` の `customStatuses` に宣言します。

### ライブラリ内での利用元

バトルエンジン、ダメージの計算、治すどうぐ、セーブ(id を認識するため)。

## IStatusEffect

**1つの**状態異常の振る舞いです。新しい状態、または違う状態が欲しければ**あなたが書き**、`statusEffects()` に登録します。

必須なのは `id()` だけです。ほかのメソッドは、何も変えないデフォルトの振る舞いを持っています。

### メソッド

| メソッド | 決めること |
|---|---|
| `id()` | どの状態に対応するか |
| `initialCounter` | 初期のカウンター(たとえばねむりのターン数) |
| `phase()` | ひるみの前に働くか後に働くか |
| `beforeAction` | ポケモンが行動するか、治るか |
| `residualDamage` | ターン終了時のダメージ |
| `modifySpeed`、`physicalAttackMultiplier` | ステータスの修正 |
| `catchBonus` | 捕獲への助けの大きさ |
| `curedBy(治療)` | ある治療で消えるか |

完全な例は、[バトル: 状態異常](../guide/06-battles.md#状態異常)にあります。

### 宣言

```cpp
enum class StatusPhase { BeforeFlinch, AfterFlinch };

struct StatusTurn {
    bool acts = true;
    bool cure = false;
    std::string event;
};

class IStatusEffect {
public:
    std::string id() const;

    int initialCounter(IRandom&, const BattleConfig&) const;
    StatusPhase phase() const;
    StatusTurn beforeAction(int&, IRandom&, const BattleConfig&) const;
    int residualDamage(int&, int, const BattleConfig&) const;
    int modifySpeed(int speed) const;
    double physicalAttackMultiplier(const BattleConfig&) const;
    double catchBonus(const BattleConfig& config) const;
    bool curedBy(const Status& cure) const;
};
```

## IBattleController

プレイヤーが何をするかを決めます。**あなたが書きます。**

### メソッド

| メソッド | いつ |
|---|---|
| `chooseAction(battle)` | 毎ターン、場にいる位置ごとに1回(`battle.actingSlot()`) |
| `chooseSwitch(battle)` | 別のポケモンを出さなければならないとき |

アクションが有効でなければ、もう一度求められます。連続8回間違うと、エンジンはエラーを投げます。

### 宣言

```cpp
class IBattleController {
public:
    BattleAction chooseAction(const Battle& battle);
    std::size_t chooseSwitch(const Battle& battle);
};

std::unique_ptr<IBattleController> createAiController(std::unique_ptr<IBattleAI> ai);
```

### できること

メニュー、ネットワークからの操作、リプレイ、テストでの自動プレイヤー。

### 置き換え

そのために作られています。`createAiController(ai)` は、AI を controller に変えます。

## IBattleObserver

`onEvent(event)` は、起きることをすべて受け取ります。**あなたが書きます。**

### 宣言

```cpp
class IBattleObserver {
public:
    void onEvent(const BattleEvent& event);
};
```

### 例

```cpp
class Saundo final : public IBattleObserver {
public:
    void onEvent(const BattleEvent& event) override {
        if (event.key() == "critical")
            std::cout << "ドカーン\n";
    }
};
```

### できること

テキスト、アニメーション、効果音、ログ、統計。キーの一覧は、[バトルイベント](07-events.md#バトルイベント)にあります。

## IBattleAI

対戦相手のために決めます。

### メソッド

| メソッド | 内容 |
|---|---|
| `chooseAction(battle, 側, 位置)` | わざ |
| `chooseSwitch(battle, 側)` | 交代するポケモン |

`random`、`greedy`、`smart` が含まれています。

### 宣言

```cpp
class IBattleAI {
public:
    BattleAction chooseAction(const Battle& battle, std::size_t side, std::size_t slot);
    std::size_t chooseSwitch(const Battle& battle, std::size_t side);
};
```

## IBattleAIRegistry: `battleAis()`

### メソッド

| メソッド | 内容 |
|---|---|
| `add(id, ファクトリー)` | 登録する。id がすでにあれば**置き換える** |
| `has(id)`、`ids()` | 何があるか調べる |
| `create(id)` | 新しい AI |

### 宣言

```cpp
using BattleAiFactory =
    std::function<std::unique_ptr<IBattleAI>(const IDataRepository&, IRandom&)>;

class IBattleAIRegistry {
public:
    void add(std::string id, BattleAiFactory factory);
    bool has(std::string_view id) const;
    std::vector<std::string> ids() const;
    std::unique_ptr<IBattleAI> create(std::string_view id) const;
};
```

### 置き換え

**AI を置き換える:** クラスを書いて、登録します。トレーナーは、その JSON の `"ai": "saisho_no_waza"` で使います。`"smart"` を登録すれば、それを使うすべてのトレーナーの AI が変わります。

```cpp
class SaishoNoWazaAi final : public IBattleAI {
public:
    BattleAction chooseAction(const Battle& battle, std::size_t side,
                              std::size_t slot) override {
        const auto& moves = battle.active(side, slot).moves();
        for (std::size_t i = 0; i < moves.size(); ++i)
            if (moves[i].pp > 0)
                return BattleAction::fight(i);
        return BattleAction::fight(0);
    }

    std::size_t chooseSwitch(const Battle& battle, std::size_t side) override {
        return *battle.trainer(side).firstAbleIndex();
    }
};
```

```cpp
game.battleAis().add("saisho_no_waza", [](const IDataRepository&, IRandom&) {
    return std::make_unique<SaishoNoWazaAi>();
});
```

`createGameContext()` の直後に登録してください。

## IBattleSessionService: `battleSessions()`

あなたのゲームがフレーム単位のループを持っていて、`run` の中で止まっていられないときに使います。

### メソッド

| メソッド | 内容 |
|---|---|
| `wild(player, pokemon)` | 野生ポケモンとのバトル。終了時のイベントつき |
| `trainer(player, id)` | マップ上のトレーナー。`victory` つき |
| `start(player, 対戦相手, fight)` | あなたが組み立てるバトル |
| `menu(battle, 位置, 強制)` | 選べる選択肢。自分の controller でも役立つ |

`IBattleSession` には2つのメソッドがあります。`poll()` と `answer(アクション)` です。`poll` は、`BattleStep`(文章とアニメーションさせる変化)、`BattlePrompt`(あなたの番)、`BattleFinished` のどれかを返します。

### 宣言

```cpp
class IBattleSessionService {
public:
    std::unique_ptr<IBattleSession>
    start(const Player& player, const std::vector<Pokemon>& foes, BattleFight fight) const;
    std::unique_ptr<IBattleSession> wild(Player& player, std::vector<Pokemon> wild) const;
    std::unique_ptr<IBattleSession> trainer(Player& player, std::string trainerId) const;

    BattleMenu menu(const Battle& battle, std::size_t slot, bool forcedSwitch) const;
};
```

### 例

```cpp
auto session = game.battleSessions().wild(player, {game.pokemonFactory().create("pidgey", 4)});
bool over = false;
while (!over) {
    auto update = session->poll();
    if (!update)
        continue;
    if (const auto* step = std::get_if<BattleStep>(&*update))
        std::cout << step->message << "\n";
    if (std::holds_alternative<BattlePrompt>(*update))
        session->answer(BattleAction::run());
    over = std::holds_alternative<BattleFinished>(*update);
}
```

バトルは別のスレッドで動きます。バトル中に実行されるあなたのイベントも、そこで動きます。セッションが開いている間は、答えるとき以外、あなたのスレッドからプレイヤーを変更しないでください。セッションを破棄すると、バトルは中断されます。

### 置き換え

`start` で、自分のバトル関数を渡します。たとえば天気を加えるために:

```cpp
std::vector<Pokemon> foes{game.pokemonFactory().create("geodude", 12)};
auto rainy = game.battleSessions().start(
    player, foes,
    [&game, &player, foes](IBattleController& controller, IBattleObserver& observer) {
        return game.battleEngine().run(
            BattleSetup::againstWild(player, foes).withWeather("rain"), controller, observer);
    });
```

### ライブラリ内での利用元

なし。ラッパーで十分です。
