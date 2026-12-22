# 4. ワールド

[← リファレンス](00-index.md) · [Italiano](../../it/reference/04-world.md) · [English](../../en/reference/04-world.md) · [Français](../../fr/reference/04-world.md) · [Español](../../es/reference/04-world.md) · [Deutsch](../../de/reference/04-world.md)

ガイドの章: [ワールド](../guide/10-world.md)、[ゲームループ](../guide/12-game-loop.md)。

**このページの内容**

| 項目 | 用途 |
|---|---|
| [IExplorationService: `exploration()`](#iexplorationservice-exploration) | キー1回、呼び出し1回 |
| [IWorldService: `world()`](#iworldservice-world) | 位置、マス、建物、そらをとぶ |
| [IEncounterService: `encounters()`](#iencounterservice-encounters) | 野生ポケモン、釣り、むしよけ |
| [IInteractionService: `interactions()`](#iinteractionservice-interactions) | 話す、拾う |
| [IClockService: `clock()`](#iclockservice-clock) | ゲーム内の時刻 |
| [ITimeOfDayService: `timeOfDay()`](#itimeofdayservice-timeofday) | 時間帯 |

## IExplorationService: `exploration()`

高レベルのサービスです。キー1回に、呼び出し1回。

### メソッド

| メソッド | 内容 |
|---|---|
| `step(state, 方向)` | ドア、移動、イベント、トレーナー、遭遇 |
| `confirm(state)` | アクションボタン: ドア、会話、どうぐ、イベント |
| `view(player)` | 描画するための `WorldView` |
| `flyTo(player, マップ)` | そらをとぶ。そのイベントつき |
| `wildBattle(player, 野生ポケモン)` | 準備のできた `BattleSetup` |
| `finishWild(player, 結果, 相手)` | `wild_victory`、`caught`、`fled` を実行する |

### 宣言

```cpp
enum class StepOutcome { Blocked, NeedsMove, Moved, EnteredBuilding, LeftBuilding };

struct TriggeredEvent {
    std::string id;
    std::string textKey;
};

struct StepResult {
    StepOutcome outcome = StepOutcome::Blocked;
    std::string requiredMove;
    std::optional<TriggeredEvent> event;
    std::optional<std::string> trainerId;
    std::vector<Pokemon> wild;

    bool moved() const noexcept {
        return outcome != StepOutcome::Blocked && outcome != StepOutcome::NeedsMove;
    }

    bool wildEncounter() const noexcept {
        return !wild.empty();
    }
};

enum class ConfirmOutcome {
    Nothing,
    EnteredBuilding,
    LeftBuilding,
    Talk,
    Pickup,
    PickupToPc,
    PickupBagFull,
    Event
};

struct ConfirmResult {
    ConfirmOutcome outcome = ConfirmOutcome::Nothing;
    std::string textKey;
    std::string itemId;
    int quantity = 0;
    std::optional<TriggeredEvent> event;
};

class IExplorationService {
public:
    StepResult step(GameState& state, Direction direction) const;
    ConfirmResult confirm(GameState& state) const;

    WorldView view(const Player& player) const;
    BattleSetup wildBattle(Player& player, std::vector<Pokemon> wild) const;
    void flyTo(Player& player, std::string_view mapId) const;
    void finishWild(Player& player, BattleOutcome outcome,
                    const std::vector<Pokemon>& foes) const;
};
```

### 例

```cpp
StepResult result = game.exploration().step(state, Direction::Up);
if (result.outcome == StepOutcome::NeedsMove)
    std::cout << "必要: " << result.requiredMove << "\n";
if (result.wildEncounter()) {
    auto session = game.battleSessions().wild(player, result.wild);
}
if (result.trainerId) {
    auto session = game.battleSessions().trainer(player, *result.trainerId);
}
WorldView view = game.exploration().view(player);
```

### できること

冒険のループ全体。2Dでも3Dでも。

### 置き換え

ルールの順序が気に入らなければ、`world()`、`events()`、`trainerEncounters()`、`encounters()` を使って自分のループを書いてください。その場合、`map_enter`、`talk`、`step_taken` などは自動では発動しないので、`events().run` で自分で実行します。

### ライブラリ内での利用元

なし。ラッパーで十分です。

## IWorldService: `world()`

低レベルです。位置とマスだけで、イベントはありません。

### メソッド

| メソッド | 内容 |
|---|---|
| `currentMap`、`currentBuilding`、`tileAt` | 自分がどこにいるか |
| `check(player, 方向)` | 何が起こるか |
| `move(player, 方向)` | 移動する |
| `canDestroy`、`destroy` | いあいぎり、いわくだき |
| `flyDestinations`、`canFly`、`flyTo` | そらをとぶ |
| `canEnter`、`enter`、`canLeave`、`leave` | 建物 |
| `markVisited(player, マップ)` | マップを訪れたと記録する(そらをとぶに役立つ)。`map_enter` イベントが行う |
| `turn(player, 方向)` | プレイヤーの向きを変える。`building_enter`、`building_exit`、`fly_to` が行う |
| `locationExists(player)`、`moveToStart(player)` | セーブされたマップがまだ存在するか。最初の位置に戻す。`game_loaded` が使う |

`MoveCheck` は、`Moved`、`Warped`、`Blocked`、`NeedsMove` のどれかを返します。シーンの間は、すべてがブロックされます。

### 宣言

```cpp
enum class MoveOutcome { Moved, Warped, Blocked, NeedsMove };

struct MoveCheck {
    MoveOutcome outcome = MoveOutcome::Blocked;
    std::string requiredMove;
    std::string usedMove;

    bool allowed() const noexcept {
        return outcome == MoveOutcome::Moved || outcome == MoveOutcome::Warped;
    }
};

class IWorldService {
public:
    const MapData& currentMap(const Player& player) const;
    OptionalRef<const BuildingData> currentBuilding(const Player& player) const;
    const TileData& tileAt(const Player& player, Position position) const;

    MoveCheck check(const Player& player, Direction direction) const;
    MoveCheck move(Player& player, Direction direction) const;

    bool canDestroy(const Player& player, Direction direction) const;
    void destroy(Player& player, Direction direction) const;

    MoveCheck check(const Player& player) const;
    bool canDestroy(const Player& player) const;
    void destroy(Player& player) const;

    std::vector<std::string> flyDestinations(const Player& player) const;
    bool canFly(const Player& player) const;
    void flyTo(Player& player, std::string_view mapId) const;
    void markVisited(Player& player, std::string_view mapId) const;
    void turn(Player& player, Direction direction) const;
    bool locationExists(const Player& player) const;
    void moveToStart(Player& player) const;

    bool canEnter(const Player& player) const;
    void enter(Player& player) const;

    bool canLeave(const Player& player) const;
    void leave(Player& player) const;
};
```

### 例

```cpp
if (game.world().canDestroy(player))
    game.world().destroy(player);
if (game.world().check(player, Direction::Left).allowed())
    game.world().move(player, Direction::Left);
```

### できること

ミニマップ、自動の経路探索、行ける場所を示すカーソル。

### 置き換え

できません。マス、マップ、そらをとぶ地点は、JSON にあります。

### ライブラリ内での利用元

イベント、やりとり、探索、遭遇、ショップ、センター、トレーナー。

## IEncounterService: `encounters()`

### メソッド

| メソッド | 内容 |
|---|---|
| `table(マップ, 種類, 時刻)` | 誰に出会えるか(重みつき) |
| `roll(マップ, 種類, 時刻)` | 1匹を抽選する |
| `onStep(state)` | 一歩ごとの抽選: マス、とくせい、むしよけ |
| `canFish`、`fish` | 釣り |
| `useRepel(player, どうぐ)` | むしよけ |

### 宣言

```cpp
struct EncounterEntry {
    std::string speciesId;
    int minLevel = 1;
    int maxLevel = 1;
    int weight = 1;
};

class IEncounterService {
public:
    std::vector<EncounterEntry> table(std::string_view mapId, std::string_view kind,
                                      int hour) const;

    std::optional<Pokemon> roll(std::string_view mapId, std::string_view kind, int hour) const;

    std::optional<Pokemon> onStep(Player& player, int hour) const;
    std::optional<Pokemon> onStep(GameState& state) const;

    bool canFish(const Player& player, std::string_view rodItemId) const;
    std::optional<Pokemon> fish(Player& player, std::string_view rodItemId, int hour) const;
    std::optional<Pokemon> fish(GameState& state, std::string_view rodItemId) const;

    bool useRepel(Player& player, std::string_view itemId) const;
};
```

### 例

```cpp
for (const EncounterEntry& entry : game.encounters().table("route_1", "grass", 12))
    std::cout << entry.speciesId << " " << entry.weight << "\n";
if (game.encounters().canFish(player, "old_rod")) {
    auto hooked = game.encounters().fish(state, "old_rod");
}
```

### できること

ポケモン図鑑の生息地のページ、ざわめく草むら、強制の遭遇。

### 置き換え

できません。誰がどこに現れるかは、種族の JSON の `encounters` で決めます。確率は `config/world.json` のマスにあります。

### ライブラリ内での利用元

探索。

## IInteractionService: `interactions()`

`interact(player, 方向)` は目の前のマスを見ます。話す、拾う、またはイベントを見つけます。フラグを立て、地面のどうぐなら `item_found` イベントを発動させます。これはどうぐをバッグに入れ、いっぱいならPCに入れます(`InteractionKind::PickupToPc`)。どこにも入らなければ(`PickupBagFull`)、マップに残ります。イベントの id を返しますが、**実行はしません**。実行するのは `exploration().confirm` です。

### 宣言

```cpp
class IInteractionService {
public:
    InteractionResult interact(Player& player, Direction direction) const;
    InteractionResult interact(Player& player) const;
};
```

### 例

```cpp
InteractionResult found = game.interactions().interact(player);
if (found.kind == InteractionKind::Talk)
    std::cout << game.localization().text(found.textKey) << "\n";
```

### 置き換え

できません。人とどうぐは、マップの JSON にあります。

### ライブラリ内での利用元

探索。

## IClockService: `clock()`

### メソッド

| メソッド | 内容 |
|---|---|
| `day`、`hour`、`minute`、`period` | ゲーム内の時刻を読む |
| `advance(state, 実時間の秒)` | 時間を進め、プレイ時間を数える |
| `skipMinutes(state, 分)` | 先に飛ばす |
| `setTime(state, 時, 分)` | 時刻を設定する |

`time_of_day_changed` を実行します。時計は、あなたが呼んだときだけ進みます。

### 宣言

```cpp
class IClockService {
public:
    int day(const GameState& state) const;
    int hour(const GameState& state) const;
    int minute(const GameState& state) const;
    const TimePeriod& period(const GameState& state) const;

    void advance(GameState& state, int realSeconds) const;
    void skipMinutes(GameState& state, int gameMinutes) const;
    void setTime(GameState& state, int hour, int minute = 0) const;
};
```

### 例

```cpp
game.clock().advance(state, 1);
game.clock().setTime(state, 22);
std::cout << game.clock().period(state).id << "\n";
```

### できること

昼夜の光、眠る、夜のイベント。

### 置き換え

速さと開始時刻は `config/world.json` にあります。`setTime` を呼べば、コンピューターの時刻を使えます。

### ライブラリ内での利用元

遭遇、探索。

## ITimeOfDayService: `timeOfDay()`

`periods()`、`periodAt(時)`、`matches(時間帯のid, 時)`。

### 宣言

```cpp
class ITimeOfDayService {
public:
    const std::vector<TimePeriod>& periods() const;
    const TimePeriod& periodAt(int hour) const;
    bool matches(const std::vector<std::string>& periodIds, int hour) const;
};
```

### 例

```cpp
const TimePeriod& now = game.timeOfDay().periodAt(21);
std::cout << now.id << "\n";
```

### 置き換え

時間帯は `config/world.json` にあります。

### ライブラリ内での利用元

時計、遭遇。
