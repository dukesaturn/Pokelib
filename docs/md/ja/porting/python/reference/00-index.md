# 0. リファレンス

[← ドキュメントの目次](../00-index.md) · [Italiano](../../../../it/porting/python/reference/00-index.md) · [English](../../../../en/porting/python/reference/00-index.md) · [Français](../../../../fr/porting/python/reference/00-index.md) · [Español](../../../../es/porting/python/reference/00-index.md) · [Deutsch](../../../../de/porting/python/reference/00-index.md)

[ガイド](../00-index.md#ガイド)は、ゲームの作り方を説明します。リファレンスは、それぞれの部品について、何を公開しているか、それで何ができるか、置き換えられるかどうかを示します。

| # | ページ | 内容 |
|---|---|---|
| 1 | [コンテキスト、データ、テキスト、セーブ](01-context-data.md) | `GameContext`、`data`、`localization`、`random`、`save_service`、`save_slots()` |
| 2 | [ポケモンとトレーナー](02-pokemon-trainers.md) | ファクトリー、進化、なつき度、プレゼント、どうぐ、そだてや、交換 |
| 3 | [バトル](03-battle.md) | エンジン、controller、observer、AI、セッション |
| 4 | [ワールド](04-world.md) | 移動、探索、遭遇、やりとり、時計 |
| 5 | [ストーリーと場所](05-story-places.md) | フラグ、クエスト、イベント、シーン、ショップ、センター、敗北、マップ上のトレーナー |
| 6 | [モデル](06-models.md) | `Pokemon`、`Player`、`Bag`、`GameState`、ゲームデータ、バトル、ワールド |
| 7 | [イベント](07-events.md) | 標準イベント、バトルイベント、シーン |

## 名前で探す

| 名前 | ページ |
|---|---|
| [`BattleAI`](03-battle.md#battleai) | 3. バトル |
| [`BattleAIRegistry`](03-battle.md#battleairegistry-battle_ais) | 3. バトル |
| [`BattleController`](03-battle.md#battlecontroller) | 3. バトル |
| [`BattleEngine`](03-battle.md#battleengine-battle_engine) | 3. バトル |
| [`BattleObserver`](03-battle.md#battleobserver) | 3. バトル |
| [`BattleSessionService`](03-battle.md#battlesessionservice-battle_sessions) | 3. バトル |
| [`BreedingService`](02-pokemon-trainers.md#breedingservice-breeding) | 2. ポケモンとトレーナー |
| [`CenterService`](05-story-places.md#centerservice-center) | 5. ストーリーと場所 |
| [`ClockService`](04-world.md#clockservice-clock) | 4. ワールド |
| [`DataRepository`](01-context-data.md#datarepository-data) | 1. コンテキスト、データ、テキスト、セーブ |
| [`DefeatService`](05-story-places.md#defeatservice-defeat) | 5. ストーリーと場所 |
| [`DescriptiveEventService`](05-story-places.md#descriptiveeventservice-descriptive_events) | 5. ストーリーと場所 |
| [`EncounterService`](04-world.md#encounterservice-encounters) | 4. ワールド |
| [`EventService`](05-story-places.md#eventservice-events) | 5. ストーリーと場所 |
| [`EvolutionService`](02-pokemon-trainers.md#evolutionservice-evolutions) | 2. ポケモンとトレーナー |
| [`ExplorationService`](04-world.md#explorationservice-exploration) | 4. ワールド |
| [`FriendshipService`](02-pokemon-trainers.md#friendshipservice-friendship) | 2. ポケモンとトレーナー |
| [`GameContext`](01-context-data.md#gamecontext) | 1. コンテキスト、データ、テキスト、セーブ |
| [`GameEvent`](07-events.md#gameevent) | 7. イベント |
| [`GameState`](06-models.md#gamestate) | 6. モデル |
| [`GiftService`](02-pokemon-trainers.md#giftservice-gifts) | 2. ポケモンとトレーナー |
| [`LocalizationService`](01-context-data.md#localizationservice-localization) | 1. コンテキスト、データ、テキスト、セーブ |
| [`InteractionService`](04-world.md#interactionservice-interactions) | 4. ワールド |
| [`ObedienceService`](02-pokemon-trainers.md#obedienceservice-obedience) | 2. ポケモンとトレーナー |
| [`PokedexService`](02-pokemon-trainers.md#pokedexservice-pokedex) | 2. ポケモンとトレーナー |
| [`Pokemon`](06-models.md#pokemon) | 6. モデル |
| [`PokemonFactory`](02-pokemon-trainers.md#pokemonfactory-pokemon_factory) | 2. ポケモンとトレーナー |
| [`PokemonTradeService`](02-pokemon-trainers.md#pokemontradeservice-pokemon_trade) | 2. ポケモンとトレーナー |
| [`QuestService`](05-story-places.md#questservice-quests) | 5. ストーリーと場所 |
| [`Random`](01-context-data.md#random-random) | 1. コンテキスト、データ、テキスト、セーブ |
| [`SaveService`](01-context-data.md#saveservice-save_service) | 1. コンテキスト、データ、テキスト、セーブ |
| [`SaveSlotService`](01-context-data.md#saveslotservice-save_slotsフォルダ) | 1. コンテキスト、データ、テキスト、セーブ |
| [`ShopService`](05-story-places.md#shopservice-shops) | 5. ストーリーと場所 |
| [`StatusEffect`](03-battle.md#statuseffect) | 3. バトル |
| [`StatusRegistry`](03-battle.md#statusregistry-status_effects) | 3. バトル |
| [`StoryService`](05-story-places.md#storyservice-story) | 5. ストーリーと場所 |
| [`ItemService`](02-pokemon-trainers.md#itemservice-item_service) | 2. ポケモンとトレーナー |
| [`TimeOfDayService`](04-world.md#timeofdayservice-time_of_day) | 4. ワールド |
| [`TrainerEncounterService`](05-story-places.md#trainerencounterservice-trainer_encounters) | 5. ストーリーと場所 |
| [`TrainerFactory`](02-pokemon-trainers.md#trainerfactory-trainer_factory) | 2. ポケモンとトレーナー |
| [`WorldService`](04-world.md#worldservice-world) | 4. ワールド |

## 置き換えられるもの

Pokélib には **DI コンテナがありません**。`create_game_context()` がサービスを作り、互いにつなぎます。外から自分のものを渡すことはできません。ただし、次の方法で振る舞いを変えられます。

| 方法 | 変わるもの | ライブラリはあなたのコードを使うか |
|---|---|---|
| **注入**: 自分のオブジェクトをメソッドに渡す | `BattleController`、`BattleObserver`、`BattleFight` | はい |
| **レジストリ**: 自分のオブジェクトに名前をつけて登録する | `BattleAI`、`GameEvent`、`DescriptiveEvent` | はい |
| **イベント**: アクション(買う、回復する、報酬を与えるなど)のルールを置き換える | [ほぼすべてのアクション](07-events.md) | はい |
| **データ**: JSON ファイルを変える | 種族、わざ、マップ、数値のルール、テキスト | はい |
| **ラッパー**: サービスを自分のクラスで包む | あらゆるサービスのインターフェース | いいえ、あなたのゲームだけ |

### エンティティごとに

| エンティティ | 置き換えられるか | 方法 |
|---|---|---|
| `BattleController` | はい | `battle_engine.run` または `trainer_encounters.challenge` に渡す |
| `BattleObserver` | はい | 同上 |
| `BattleAI` | はい。標準のものも | `battle_ais.add(id, ファクトリー)` |
| `GameEvent` | はい。標準のものも | `events.add` または `events.replace` |
| `DescriptiveEvent` | 追加のみ | `descriptive_events.add` |
| `DataRepository` | いいえ | JSON を変える |
| `LocalizationService` | いいえ | `locales/` の JSON を変える |
| `Random` | いいえ | シードを固定するだけ |
| そのほかのすべてのサービス | いいえ | イベント、データ、またはラッパー |
| モデル(`Pokemon`、`Player`、...) | いいえ | ライブラリが作る。フラグと `settings` で自分のデータを足す |

多くのサービスは、アクションが許されるかだけをチェックし、ルールはイベントに任せます。そのイベントを置き換えるのが、サービスを変える最も強力な方法です。各ページがそれを示しています。

## 起動オプション

```python
game = pokelib.create_game_context(
    data_override_directory="mai_geemu/data",
    language="it",
    random_seed=42,
)
```

| フィールド | なければ |
|---|---|
| `data_override_directory` | ライブラリに含まれるデータだけを使う |
| `language` | `"en"` |
| `random_seed` | 毎回違うゲームになる |

あなたのファイルは、含まれているファイルを**1つずつ**上書きします。変えたものだけを残せば十分です。

## ラッパー

サービスの前に自分のルールを足したいときに使います。同じインターフェースを持ち、元のものに処理を委譲するクラスを書きます。

```python
class MasutaaBooruWoNokosu:
    def __init__(self, inner):
        self.inner = inner

    def __getattr__(self, name):
        return getattr(self.inner, name)

    def can_sell(self, player, item_id, quantity):
        if item_id == "master_ball":
            return pokelib.TradeResult.NOT_SELLABLE

        return self.inner.can_sell(player, item_id, quantity)

    def sell(self, player, item_id, quantity):
        if item_id == "master_ball":
            return pokelib.TradeResult.NOT_SELLABLE

        return self.inner.sell(player, item_id, quantity)
```

あなたのゲームは、サービスの代わりにこのラッパーを使います。

```python
shops = MasutaaBooruWoNokosu(game.shops)

shops.sell(player, "master_ball", 1)
```

知っておくことが3つあります。

- `game.shops` は、今までどおり元のものを返します。ラッパーは、たとえばコンストラクタで、自分のクラスに渡してください。
- ライブラリのサービス同士が使い合うときは、ラッパーを無視します。各ページには**ライブラリ内での利用元**の行があります。そこが空でなければ、あなたのコードはそこまで届きません。
- イベントの中では、`context.game` は元のコンテキストです。ラッパーが必要なら、イベントのコンストラクタに渡してください。

ライブラリに、内部から自分のサービスを使わせたいなら、現状では `src/impl/GameContext.cpp` を変更する必要があります。
