# 5. ストーリーと場所

[← リファレンス](00-index.md) · [Italiano](../../it/reference/05-story-places.md) · [English](../../en/reference/05-story-places.md) · [Français](../../fr/reference/05-story-places.md) · [Español](../../es/reference/05-story-places.md) · [Deutsch](../../de/reference/05-story-places.md)

ガイドの章: [人、場所、ストーリー](../guide/11-places-and-people.md)。

**このページの内容**

| 項目 | 用途 |
|---|---|
| [IStoryService: `story()`](#istoryservice-story) | ストーリーのフラグ |
| [IQuestService: `quests()`](#iquestservice-quests) | ミッションと報酬 |
| [IEventService: `events()`](#ieventservice-events) | イベントを登録し、置き換え、実行する |
| [IDescriptiveEventService: `descriptiveEvents()`](#idescriptiveeventservice-descriptiveevents) | ワールドを止めるシーン |
| [IShopService: `shops()`](#ishopservice-shops) | 買う、売る |
| [ICenterService: `center()`](#icenterservice-center) | ポケモンセンターとPC |
| [IDefeatService: `defeat()`](#idefeatservice-defeat) | 負けたときに起こること |
| [ITrainerEncounterService: `trainerEncounters()`](#itrainerencounterservice-trainerencounters) | マップ上のトレーナー |

## IStoryService: `story()`

### メソッド

| メソッド | 内容 |
|---|---|
| `has`、`set`、`clear` | フラグ1つ |
| `satisfied(player, 条件)` | すべてが真。`!flag` は「まだ〜でない」の意味 |
| `defeatedFlag(トレーナーid)` | 勝利のフラグの名前 |

`set` と `clear` は、`config/world.json` に宣言されたフラグしか受け付けません。新しいフラグは、`story_flag_set` を実行します。

### 宣言

```cpp
class IStoryService {
public:
    bool has(const Player& player, std::string_view flag) const;
    void set(Player& player, std::string_view flag) const;
    void clear(Player& player, std::string_view flag) const;

    bool satisfied(const Player& player, const std::vector<std::string>& requirements) const;

    std::string defeatedFlag(std::string_view trainerId) const;
};
```

### 例

```cpp
if (!game.story().satisfied(player, {"!hall_of_fame"}))
    std::cout << "あなたはチャンピオンです\n";
```

### できること

通れない道、閉まったドア、変化するセリフ。

### 置き換え

できません。

### ライブラリ内での利用元

ワールド、やりとり、イベント、クエスト、トレーナー。

## IQuestService: `quests()`

### メソッド

| メソッド | 内容 |
|---|---|
| `status(player, id)` | `Unavailable`、`Available`、`Active`、`Completable`、`Completed` |
| `objectives(player, id)` | 目標と、達成したか |
| `start`、`complete` | 手動で。チェックしてから、イベントを発動する |
| `markStarted`、`grantRewards` | 純粋なアクション。`quest_started` と `quest_completed` のイベントが使う。クエストを記録し、報酬(お金、どうぐ、フラグ)を渡す |
| `available`、`active`、`completed` | 一覧 |
| `advance(player)` | できることをすべて開始し、完了させる |

`quest_started` と `quest_completed` を実行します。バッグに入りきらない報酬は、`notGiven` に入ります。

### 宣言

```cpp
enum class QuestStatus { Unavailable, Available, Active, Completable, Completed };

struct ObjectiveState {
    std::string id;
    std::string textKey;
    bool done = false;
};

struct QuestReward {
    int money = 0;
    std::vector<QuestItemReward> items;
    std::vector<QuestItemReward> notGiven;
};

struct CompletedQuest {
    std::string id;
    QuestReward reward;
};

struct QuestProgress {
    std::vector<std::string> started;
    std::vector<CompletedQuest> completed;

    bool empty() const noexcept {
        return started.empty() && completed.empty();
    }
};

class IQuestService {
public:
    QuestStatus status(const Player& player, std::string_view questId) const;
    std::vector<ObjectiveState> objectives(const Player& player,
                                           std::string_view questId) const;

    void start(Player& player, std::string_view questId) const;
    QuestReward complete(Player& player, std::string_view questId) const;
    void markStarted(Player& player, std::string_view questId) const;
    void grantRewards(Player& player, std::string_view questId) const;

    std::vector<std::string> available(const Player& player) const;
    std::vector<std::string> active(const Player& player) const;
    std::vector<std::string> completed(const Player& player) const;

    QuestProgress advance(Player& player) const;
};
```

### 例

```cpp
QuestProgress progress = game.quests().advance(player);
for (const std::string& id : game.quests().active(player))
    for (const ObjectiveState& objective : game.quests().objectives(player, id))
        std::cout << (objective.done ? "[x] " : "[ ] ")
                  << game.localization().text(objective.textKey) << "\n";
```

### できること

ミッションの日誌、通知。`advance` を使わなければ、NPC に手動で受けさせることもできます。

### 置き換え

クエストは `quests/*.json` にあります。`complete` は可能かをチェックし、報酬は `quest_completed` イベントが渡します。違う報酬にしたければ、それを置き換えてください。置き換えたうえで標準の報酬を残したければ、`quests().grantRewards(player, id)` を呼びます。報酬を渡し、フラグ `quest:<id>:completed` を立てます。

### ライブラリ内での利用元

なし。ラッパーで十分です。

## IEventService: `events()`

### メソッド

| メソッド | 内容 |
|---|---|
| `add(イベント)` | 登録する。id がすでにあればエラー |
| `replace(イベント)` | 登録する、または置き換える |
| `has`、`missing()` | `missing` は、マップが使っているのに登録されていないイベントを列挙する |
| `run(player, id, subject, index)` または `run(player, id, EventPayload)` | 実行する。id が存在しなければエラー |
| `onStep`、`onInteract` | どのマップイベントが発動するか |
| `hasRun`、`textKey` | すでに起きたか。テキストのキー |
| `addObserver(関数)`、`removeObserver(ハンドル)` | **すべての**イベントを聞く。空のものも。関数は `EventNotice`(`id`、`subject`、`index`、`amount`)とプレイヤーを受け取り、イベントがその役目を終えた**あと**に呼ばれる。イベントを発動したスレッドで動く |

### 宣言

```cpp
struct EventNotice {
    std::string id;
    std::string subject;
    std::size_t index = kNoPartyIndex;
    int amount = 0;
};

using EventObserver = std::function<void(const EventNotice&, const Player&)>;

class IEventService {
public:
    void add(std::unique_ptr<IGameEvent> event);
    void replace(std::unique_ptr<IGameEvent> event);
    bool has(std::string_view eventId) const;
    std::vector<std::string> missing() const;

    std::optional<std::string> onStep(const Player& player) const;
    std::optional<std::string> onInteract(const Player& player, Direction direction) const;

    std::optional<std::string> onInteract(const Player& player) const;

    void run(Player& player, std::string_view eventId, EventPayload payload);
    void run(Player& player, std::string_view eventId);
    void run(Player& player, std::string_view eventId, std::string subject);
    void run(Player& player, std::string_view eventId, std::string subject, std::size_t index);
    std::string textKey(std::string_view eventId) const;
    int addObserver(EventObserver observer);
    void removeObserver(int handle);
    bool hasRun(const Player& player, std::string_view eventId) const;
};
```

### 置き換え

**イベントを置き換える:** `replace`。[イベント](07-events.md)を見てください。

```cpp
for (const std::string& id : game.events().missing())
    std::cout << "イベントがありません: " << id << "\n";
```

### ライブラリ内での利用元

ほとんどすべてのサービス。サービスは置き換えられませんが、個々のイベントは置き換えられます。

## IDescriptiveEventService: `descriptiveEvents()`

ワールドを止めるシーンで、2段階で動きます。

### メソッド

| メソッド | 内容 |
|---|---|
| `add(シーン)` | 登録する。置き換えはできない |
| `start(player, id)` | `prepare` を呼ぶ |
| `execute(player)` | `run` のあと `finish` を呼ぶ |
| `then(id)`、`hasNext`、`startNext` | シーンの連鎖 |
| `cancel()` | すべてを取り消す |
| `active()`、`phase()`、`frozen()`、`hasRun` | 状態 |

### 宣言

```cpp
enum class DescriptivePhase { Idle, Prepared };

class IDescriptiveEventService {
public:
    void add(std::unique_ptr<IDescriptiveEvent> event);
    bool has(std::string_view eventId) const;

    void start(Player& player, std::string_view eventId);
    void execute(Player& player);
    void cancel();

    void then(std::string_view eventId);
    bool hasNext() const;
    void startNext(Player& player);

    DescriptivePhase phase() const;
    std::optional<std::string> active() const;
    bool frozen() const;

    bool hasRun(const Player& player, std::string_view eventId) const;
};
```

### 例

```cpp
class Opuningu final : public IDescriptiveEvent {
public:
    std::string id() const override {
        return "intro";
    }

    void run(DescriptiveContext& context) override {
        context.player.addMoney(100);
    }
};
```

```cpp
game.descriptiveEvents().add(std::make_unique<Opuningu>());
game.descriptiveEvents().start(player, "intro");
game.descriptiveEvents().execute(player);
```

`start` と `execute` の間、ワールドは止まっています。シーンをゆっくり見せてください。

### ライブラリ内での利用元

`world()`。移動を止めるために。

## IShopService: `shops()`

### メソッド

| メソッド | 内容 |
|---|---|
| `shopHere(player)` | いる建物のショップ |
| `sellPrice(どうぐ)` | 売値 |
| `canBuy`、`buy`、`canSell`、`sell` | `TradeResult` を返す |
| `settlePurchase`、`settleSale` | 純粋なアクション。チェックもイベントもなしで、お金とどうぐを動かす |

`buy` と `sell` はチェックし、お金とどうぐのやりとりは `shop_bought` と `shop_sold` のイベントが行います。それらが `settlePurchase` と `settleSale` を呼びます。そのため、あなたのイベントは、まさにそれらを呼ぶことで「標準の処理をして、そのあとで別のことをする」ことができます。

### 宣言

```cpp
enum class TradeResult {
    Ok,
    NotHere,
    NotInStock,
    NotEnoughMoney,
    BagFull,
    NotSellable,
    NotInBag,
    InvalidQuantity
};

class IShopService {
public:
    OptionalRef<const ShopData> shopHere(const Player& player) const;

    int sellPrice(std::string_view itemId) const;

    TradeResult canBuy(const Player& player, std::string_view itemId, int quantity) const;
    TradeResult buy(Player& player, std::string_view itemId, int quantity) const;

    TradeResult canSell(const Player& player, std::string_view itemId, int quantity) const;
    TradeResult sell(Player& player, std::string_view itemId, int quantity) const;
    void settlePurchase(Player& player, std::string_view itemId, int quantity) const;
    void settleSale(Player& player, std::string_view itemId, int quantity) const;
};
```

### 例

```cpp
if (auto shop = game.shops().shopHere(player))
    for (const ShopEntry& entry : shop->get().stock)
        std::cout << entry.itemId << " " << entry.price << "\n";
if (game.shops().buy(player, "potion", 3) == TradeResult::NotEnoughMoney)
    std::cout << "お金が足りません\n";
```

### 置き換え

品ぞろえと価格は `shops/*.json` に、売値のパーセントは `config/world.json` にあります。やりとりは、`shop_bought` と `shop_sold` を置き換えて変えます。アクションを禁止するには、[ラッパー](00-index.md#ラッパー)を使います。

たとえば、ゲーム内の0日目は半額で、それをフラグに保存する場合:

```cpp
class Waribiki final : public IGameEvent {
public:
    std::string id() const override {
        return ShopBoughtEvent::kId;
    }

    void run(EventContext& context) override {
        const auto shop = context.game.shops().shopHere(context.player);
        if (!shop)
            return;
        for (const ShopEntry& entry : shop->get().stock)
            if (entry.itemId == context.subject) {
                const int price = entry.price * context.amount;
                context.player.spendMoney(context.player.hasFlag("baagen") ? price / 2 : price);
                context.player.bag().add(context.subject, context.amount);
            }
    }
};
```

```cpp
game.events().replace(std::make_unique<Waribiki>());
player.setFlag("baagen");
```

### ライブラリ内での利用元

なし。ラッパーで十分です。

## ICenterService: `center()`

ほかのサービスと同じく、メソッドには**3つのレベル**があります([説明](../guide/00-concepts.md#3-サービス-2つのレベル))。

### メソッド

| レベル | メソッド | 内容 |
|---|---|---|
| チェック | `canHeal`、`canUsePc` | そのサービスのある建物にいるかを返す |
| エントリーポイント | `heal`、`openPc`、`deposit`、`withdraw` | チェックして、**イベントを発動する** |
| 純粋なアクション | `restore`、`store`、`fetch`、`openStorage`、`selectBox` | チェックもイベントもなしで動く |
| 読み取り | `currentBox`、`boxContents` | 何も変えない |
| どうぐ | `receiveItem` | どうぐをバッグかPCに入れる |

| エントリーポイント | イベント | 実行するアクション |
|---|---|---|
| `heal` | `center_healed` | `restore`: 手持ちを回復し、そのセンターを記憶する |
| `openPc` | `pc_opened` | `openStorage`: 空きのあるボックスを選ぶ(現在のもの、次にその次) |
| `deposit(player, 手持ちのインデックス)` | `pc_deposit` | `store`: ポケモンをボックスに移す |
| `withdraw(player, ボックス, マス)` | `pc_withdraw` | `fetch`: ポケモンをボックスから手持ちに移す |

`receiveItem(player, どうぐ, 個数)` は `ItemDestination` を返します。`Bag`(バッグに入った)、`Pc`(バッグがいっぱいだったので、`player.pcItems()` の預かりに入った)、`None`(どこにも入らなかった)です。これが `item_found` イベントの行うことです。

PCを描画するには: `boxContents(player, box)` が、埋まっている各マスの `slot`、`speciesId`、`nickname`、`level` を持つ `std::vector<PcSlotView>` を返します。`currentBox` はどのボックスが開いているかを教え、`selectBox` はそれを変えます(存在しなければ `std::out_of_range`)。

### 宣言

```cpp
class ICenterService {
public:
    bool canHeal(const Player& player) const;
    void heal(Player& player) const;

    bool canUsePc(const Player& player) const;
    void openPc(Player& player) const;
    bool deposit(Player& player, std::size_t partyIndex) const;
    bool withdraw(Player& player, std::size_t box, std::size_t slot) const;

    void restore(Player& player) const;
    bool store(Player& player, std::size_t partyIndex) const;
    bool fetch(Player& player, std::size_t box, std::size_t slot) const;
    std::size_t currentBox(const Player& player) const;
    void selectBox(Player& player, std::size_t box) const;
    std::vector<PcSlotView> boxContents(const Player& player, std::size_t box) const;
    void openStorage(Player& player) const;
    ItemDestination receiveItem(Player& player, std::string_view itemId, int quantity) const;
};
```

### 例

```cpp
if (game.center().canHeal(player))
    game.center().heal(player);
if (game.center().canUsePc(player)) {
    game.center().openPc(player);
    const std::size_t box = game.center().currentBox(player);
    for (const PcSlotView& slot : game.center().boxContents(player, box))
        std::cout << slot.slot << ": " << slot.nickname << " Lv." << slot.level << "\n";
    game.center().withdraw(player, box, 0);
}
```

### 置き換え

`heal`、`deposit`、`withdraw` は空きをチェックし、そのあとイベントが働きます。有料の回復には `center_healed` を、PCのルールには `pc_deposit` や `pc_withdraw` を、開いたときに別のボックスを選ぶには `pc_opened` を、どうぐの行き先を変えるには `item_found` を置き換えてください。`pc_withdraw` では、`index` がボックス、`amount` がマスです。どの建物が回復するかは、`buildings/*.json` で決まります。

### ライブラリ内での利用元

探索(`view().canHeal`)と、`item_found` イベント。

## IDefeatService: `defeat()`

`resolve(player, 結果)` は、負けたときだけ働きます。`handleDefeat(player)` は常に働きます。どちらも `defeat` イベントを実行し、いくら失ったか、どこにいるかを教えます。

### 宣言

```cpp
struct DefeatResult {
    int moneyLost = 0;
    Location destination;
    bool atLastCenter = false;
};

class IDefeatService {
public:
    DefeatResult handleDefeat(Player& player) const;
    std::optional<DefeatResult> resolve(Player& player, BattleOutcome outcome) const;
};
```

### 例

```cpp
if (auto defeat = game.defeat().resolve(player, BattleOutcome::Lost))
    std::cout << defeat->moneyLost << "\n";
```

### 置き換え

割合、上限、行き先は `config/world.json` にあります。ほかのルールにするには、`defeat` イベントを置き換えます。

### ライブラリ内での利用元

なし。ラッパーで十分です。

## ITrainerEncounterService: `trainerEncounters()`

### メソッド

| メソッド | 内容 |
|---|---|
| `spotter(player)` | 誰に見つかったか |
| `isActive`、`defeated`、`canChallenge` | 状態 |
| `challenge(player, id, controller, observer)` | バトル。`trainer_challenged` と `victory` つき |

### 宣言

```cpp
class ITrainerEncounterService {
public:
    bool isActive(const Player& player, const TrainerPlacement& placement) const;
    bool defeated(const Player& player, std::string_view trainerId) const;

    std::optional<std::string> spotter(const Player& player) const;

    bool canChallenge(const Player& player, std::string_view trainerId) const;
    BattleOutcome challenge(Player& player, std::string_view trainerId,
                            IBattleController& controller, IBattleObserver& observer) const;
    BattleOutcome challenge(Player& player, std::string_view trainerId,
                            IBattleController& controller) const;
};
```

### 例

```cpp
auto automatic = createAiController(game.battleAis().create("greedy"));
if (auto id = game.trainerEncounters().spotter(player))
    game.trainerEncounters().challenge(player, *id, *automatic);
```

### 置き換え

位置、視線、バッジ、フラグは、マップの中にあります。勝利のあとに起こることを変えるには、`victory` を置き換えます。

### ライブラリ内での利用元

探索とバトルセッション。
