# 0. リファレンス

[← ドキュメントの目次](../00-index.md) · [Italiano](../../it/reference/00-index.md) · [English](../../en/reference/00-index.md) · [Français](../../fr/reference/00-index.md) · [Español](../../es/reference/00-index.md) · [Deutsch](../../de/reference/00-index.md)

[ガイド](../00-index.md#ガイド)は、ゲームの作り方を説明します。リファレンスは、それぞれの部品について、何を公開しているか、それで何ができるか、置き換えられるかどうかを示します。

| # | ページ | 内容 |
|---|---|---|
| 1 | [コンテキスト、データ、テキスト、セーブ](01-context-data.md) | `IGameContext`、`data()`、`localization()`、`random()`、`saveService()`、`saveSlots()` |
| 2 | [ポケモンとトレーナー](02-pokemon-trainers.md) | ファクトリー、進化、なつき度、プレゼント、どうぐ、そだてや、交換 |
| 3 | [バトル](03-battle.md) | エンジン、controller、observer、AI、セッション |
| 4 | [ワールド](04-world.md) | 移動、探索、遭遇、やりとり、時計 |
| 5 | [ストーリーと場所](05-story-places.md) | フラグ、クエスト、イベント、シーン、ショップ、センター、敗北、マップ上のトレーナー |
| 6 | [モデル](06-models.md) | `Pokemon`、`Player`、`Bag`、`GameState`、ゲームデータ、バトル、ワールド |
| 7 | [イベント](07-events.md) | 標準イベント、バトルイベント、シーン |

## 名前で探す

| 名前 | ページ |
|---|---|
| [`IBattleAI`](03-battle.md#ibattleai) | 3. バトル |
| [`IBattleAIRegistry`](03-battle.md#ibattleairegistry-battleais) | 3. バトル |
| [`IBattleController`](03-battle.md#ibattlecontroller) | 3. バトル |
| [`IBattleEngine`](03-battle.md#ibattleengine-battleengine) | 3. バトル |
| [`IBattleObserver`](03-battle.md#ibattleobserver) | 3. バトル |
| [`IBattleSessionService`](03-battle.md#ibattlesessionservice-battlesessions) | 3. バトル |
| [`IBreedingService`](02-pokemon-trainers.md#ibreedingservice-breeding) | 2. ポケモンとトレーナー |
| [`ICenterService`](05-story-places.md#icenterservice-center) | 5. ストーリーと場所 |
| [`IClockService`](04-world.md#iclockservice-clock) | 4. ワールド |
| [`IDataRepository`](01-context-data.md#idatarepository-data) | 1. コンテキスト、データ、テキスト、セーブ |
| [`IDefeatService`](05-story-places.md#idefeatservice-defeat) | 5. ストーリーと場所 |
| [`IDescriptiveEventService`](05-story-places.md#idescriptiveeventservice-descriptiveevents) | 5. ストーリーと場所 |
| [`IEncounterService`](04-world.md#iencounterservice-encounters) | 4. ワールド |
| [`IEventService`](05-story-places.md#ieventservice-events) | 5. ストーリーと場所 |
| [`IEvolutionService`](02-pokemon-trainers.md#ievolutionservice-evolutions) | 2. ポケモンとトレーナー |
| [`IExplorationService`](04-world.md#iexplorationservice-exploration) | 4. ワールド |
| [`IFriendshipService`](02-pokemon-trainers.md#ifriendshipservice-friendship) | 2. ポケモンとトレーナー |
| [`IGameContext`](01-context-data.md#igamecontext) | 1. コンテキスト、データ、テキスト、セーブ |
| [`IGameEvent`](07-events.md#igameevent) | 7. イベント |
| [`GameState`](06-models.md#gamestate) | 6. モデル |
| [`IGiftService`](02-pokemon-trainers.md#igiftservice-gifts) | 2. ポケモンとトレーナー |
| [`ILocalizationService`](01-context-data.md#ilocalizationservice-localization) | 1. コンテキスト、データ、テキスト、セーブ |
| [`IInteractionService`](04-world.md#iinteractionservice-interactions) | 4. ワールド |
| [`IObedienceService`](02-pokemon-trainers.md#iobedienceservice-obedience) | 2. ポケモンとトレーナー |
| [`IPokedexService`](02-pokemon-trainers.md#ipokedexservice-pokedex) | 2. ポケモンとトレーナー |
| [`Pokemon`](06-models.md#pokemon) | 6. モデル |
| [`IPokemonFactory`](02-pokemon-trainers.md#ipokemonfactory-pokemonfactory) | 2. ポケモンとトレーナー |
| [`IPokemonTradeService`](02-pokemon-trainers.md#ipokemontradeservice-pokemontrade) | 2. ポケモンとトレーナー |
| [`IQuestService`](05-story-places.md#iquestservice-quests) | 5. ストーリーと場所 |
| [`IRandom`](01-context-data.md#irandom-random) | 1. コンテキスト、データ、テキスト、セーブ |
| [`ISaveService`](01-context-data.md#isaveservice-saveservice) | 1. コンテキスト、データ、テキスト、セーブ |
| [`ISaveSlotService`](01-context-data.md#isaveslotservice-saveslotsフォルダ) | 1. コンテキスト、データ、テキスト、セーブ |
| [`IShopService`](05-story-places.md#ishopservice-shops) | 5. ストーリーと場所 |
| [`IStatusEffect`](03-battle.md#istatuseffect) | 3. バトル |
| [`IStatusRegistry`](03-battle.md#istatusregistry-statuseffects) | 3. バトル |
| [`IStoryService`](05-story-places.md#istoryservice-story) | 5. ストーリーと場所 |
| [`IItemService`](02-pokemon-trainers.md#iitemservice-itemservice) | 2. ポケモンとトレーナー |
| [`ITimeOfDayService`](04-world.md#itimeofdayservice-timeofday) | 4. ワールド |
| [`ITrainerEncounterService`](05-story-places.md#itrainerencounterservice-trainerencounters) | 5. ストーリーと場所 |
| [`ITrainerFactory`](02-pokemon-trainers.md#itrainerfactory-trainerfactory) | 2. ポケモンとトレーナー |
| [`IWorldService`](04-world.md#iworldservice-world) | 4. ワールド |

## 置き換えられるもの

Pokélib には **DI コンテナがありません**。`createGameContext()` がサービスを作り、互いにつなぎます。外から自分のものを渡すことはできません。ただし、次の方法で振る舞いを変えられます。

| 方法 | 変わるもの | ライブラリはあなたのコードを使うか |
|---|---|---|
| **注入**: 自分のオブジェクトをメソッドに渡す | `IBattleController`、`IBattleObserver`、`BattleFight` | はい |
| **レジストリ**: 自分のオブジェクトに名前をつけて登録する | `IBattleAI`、`IGameEvent`、`IDescriptiveEvent` | はい |
| **イベント**: アクション(買う、回復する、報酬を与えるなど)のルールを置き換える | [ほぼすべてのアクション](07-events.md) | はい |
| **データ**: JSON ファイルを変える | 種族、わざ、マップ、数値のルール、テキスト | はい |
| **ラッパー**: サービスを自分のクラスで包む | あらゆるサービスのインターフェース | いいえ、あなたのゲームだけ |

### エンティティごとに

| エンティティ | 置き換えられるか | 方法 |
|---|---|---|
| `IBattleController` | はい | `battleEngine().run` または `trainerEncounters().challenge` に渡す |
| `IBattleObserver` | はい | 同上 |
| `IBattleAI` | はい。標準のものも | `battleAis().add(id, ファクトリー)` |
| `IGameEvent` | はい。標準のものも | `events().add` または `events().replace` |
| `IDescriptiveEvent` | 追加のみ | `descriptiveEvents().add` |
| `IDataRepository` | いいえ | JSON を変える |
| `ILocalizationService` | いいえ | `locales/` の JSON を変える |
| `IRandom` | いいえ | シードを固定するだけ |
| そのほかのすべてのサービス | いいえ | イベント、データ、またはラッパー |
| モデル(`Pokemon`、`Player`、...) | いいえ | ライブラリが作る。フラグと `settings` で自分のデータを足す |

多くのサービスは、アクションが許されるかだけをチェックし、ルールはイベントに任せます。そのイベントを置き換えるのが、サービスを変える最も強力な方法です。各ページがそれを示しています。

## 起動オプション

```cpp
GameOptions options;
options.dataOverrideDirectory = "mai_geemu/data";
options.language = "ja";
options.randomSeed = 42;
auto game = createGameContext(options);
```

| フィールド | なければ |
|---|---|
| `dataOverrideDirectory` | ライブラリに含まれるデータだけを使う |
| `language` | `"en"` |
| `randomSeed` | 毎回違うゲームになる |

あなたのファイルは、含まれているファイルを**1つずつ**上書きします。変えたものだけを残せば十分です。

## ラッパー

サービスの前に自分のルールを足したいときに使います。同じインターフェースを持ち、元のものに処理を委譲するクラスを書きます。

```cpp
class MasutaaBooruWoNokosu final : public IShopService {
public:
    explicit MasutaaBooruWoNokosu(IShopService& inner) : inner_(inner) {}

    OptionalRef<const ShopData> shopHere(const Player& player) const override {
        return inner_.shopHere(player);
    }

    int sellPrice(std::string_view itemId) const override {
        return inner_.sellPrice(itemId);
    }

    TradeResult canBuy(const Player& player, std::string_view itemId,
                       int quantity) const override {
        return inner_.canBuy(player, itemId, quantity);
    }

    TradeResult buy(Player& player, std::string_view itemId, int quantity) const override {
        return inner_.buy(player, itemId, quantity);
    }

    TradeResult canSell(const Player& player, std::string_view itemId,
                        int quantity) const override {
        return itemId == "master_ball" ? TradeResult::NotSellable
                                       : inner_.canSell(player, itemId, quantity);
    }

    TradeResult sell(Player& player, std::string_view itemId, int quantity) const override {
        return itemId == "master_ball" ? TradeResult::NotSellable
                                       : inner_.sell(player, itemId, quantity);
    }

private:
    IShopService& inner_;
};
```

あなたのゲームは、サービスの代わりにこのラッパーを使います。

```cpp
MasutaaBooruWoNokosu shops(game.shops());
shops.sell(player, "master_ball", 1);
```

知っておくことが3つあります。

- `game.shops()` は、今までどおり元のものを返します。ラッパーは、たとえばコンストラクタで、自分のクラスに渡してください。
- ライブラリのサービス同士が使い合うときは、ラッパーを無視します。各ページには**ライブラリ内での利用元**の行があります。そこが空でなければ、あなたのコードはそこまで届きません。
- イベントの中では、`context.game` は元のコンテキストです。ラッパーが必要なら、イベントのコンストラクタに渡してください。

ライブラリに、内部から自分のサービスを使わせたいなら、現状では `src/impl/GameContext.cpp` を変更する必要があります。
