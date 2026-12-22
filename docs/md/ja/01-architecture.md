# アーキテクチャ

[Italiano](../it/01-architecture.md) · [English](../en/01-architecture.md) · [Français](../fr/01-architecture.md) · [Español](../es/01-architecture.md) · [Deutsch](../de/01-architecture.md) · [目次](00-index.md)

ゲームを書いているなら、このページは要りません。[ガイド](guide/01-first-steps.md)から始めてください。このページは、ライブラリがどう作られているかを説明します。

## 目標

- **データ駆動:** ゲームのコンテンツは、コードではなく JSON です。上書き用フォルダを使えば、種族、わざ、翻訳を追加するのに再コンパイルは要りません。
- **置き換えられる部品:** すべてのサービスは、抽象インターフェースです。デフォルトの実装は変えられます(たとえば別の乱数生成器や、将来的には別のバトル AI)。
- **隠されたインフラ:** JSON ライブラリ(`nlohmann_json`)、ファイルのプロバイダ、埋め込みデータは内部のものです。Pokélib の上に書かれたゲームが、それらに触れることはありません。

## 2つのレベル: `core` と `pokelib`

コードは2つのレベルに分かれていて、それぞれに独自の CMake ターゲットがあります。

| | `core` (`pokelib_core`) | `pokelib` (アプリケーション) |
|---|---|---|
| 目的 | 技術的なインフラ | ゲームそのもの: ポケモン、どうぐ、バッグ、トレーナー、バトル |
| 誰が使うか | Pokélib の内部と、そのテストやサンプル | **あなた**。ゲームを書くために |
| 名前空間 | `pokelib::core` | `pokelib` |
| ヘッダー | `core/include/pokelib/core/` | `include/pokelib/` |
| 含むもの | `IJsonService`(読み書き)、`IResourceProvider`(埋め込み、ディレクトリ、層)、埋め込みの JSON データ、汎用プリミティブ(`Registry`、`TurnOrder`、`applyBounded`) | `IGameContext`、`IDataRepository`、`ILocalizationService`、`IRandom`、`IPokemonFactory`、`IItemService`、`ITrainerFactory`、`IBattleEngine`、`IBattleAIRegistry`、`IWorldService`、`ITimeOfDayService`、`IClockService`、`IDefeatService`、`IEncounterService`、`IStoryService`、`IEventService`、`IDescriptiveEventService`、`IInteractionService`、`IQuestService`、`IShopService`、`ICenterService`、`ITrainerEncounterService`、`ISaveService`、`Pokemon`、`Bag`、`Trainer`、`Player`、`GameState`、`Npc`、`PcStorage`、`Pokedex`、そしてデータモデル |

ルール:

- ゲームがリンクするのは `pokelib::pokelib` だけで、インクルードするのは `pokelib/Services.hpp` だけです(それが返すインターフェースとモデルのヘッダーも加わります)。`core` のヘッダーはそのインクルードパスに**入っておらず**、Pokélib の公開ヘッダーのどれもそれらの名前を挙げません。
- `core` が `pokelib` に依存することは決してありません。依存は一方向だけです。`pokelib` → `core`。
- ゲームのコードで `core` の何かが必要になったなら、それは Pokélib にアプリケーションの関数が足りないということです。Pokélib の側に追加してください。

```mermaid
flowchart TD
    app["あなたのゲーム / UI"]

    subgraph pokelib["Pokélib (アプリケーションのレベル: あなたが使うもの)"]
        ctx["IGameContext<br/>createGameContext()"]
        data["IDataRepository"]
        loc["ILocalizationService"]
        rnd["IRandom"]
        fac["IPokemonFactory"]
        item["IItemService"]
        trn["ITrainerFactory"]
        btl["IBattleEngine<br/>IBattleAIRegistry"]
        tod["ITimeOfDayService"]
        clk["IClockService"]
        dft["IDefeatService"]
        trd["IPokemonTradeService"]
        brd["IBreedingService"]
        slt["ISaveSlotService"]
        enc["IEncounterService"]
        sto["IStoryService"]
        evt["IEventService"]
        dev["IDescriptiveEventService"]
        itr["IInteractionService"]
        qst["IQuestService"]
        shp["IShopService"]
        ctr["ICenterService"]
        tre["ITrainerEncounterService"]
        wld["IWorldService"]
        sav["ISaveService"]
        model["Pokemon, Bag, GameState, データ型"]
    end

    subgraph core["core (内部のインフラ: 使わない、変更しない)"]
        json["IJsonService"]
        res["IResourceProvider<br/>埋め込み、ディレクトリ、層"]
        emb["埋め込みの JSON データ"]
    end

    app --> ctx
    ctx --> data
    ctx --> loc
    ctx --> rnd
    ctx --> fac
    ctx --> item
    ctx --> trn
    ctx --> btl
    ctx --> tod
    tod --> data
    ctx --> clk
    clk --> tod
    ctx --> dft
    ctx --> trd
    ctx --> brd
    ctx --> slt
    dft --> data
    trd --> data
    brd --> data
    ctx --> enc
    ctx --> sto
    ctx --> evt
    evt --> sto
    ctx --> dev
    ctx --> itr
    ctx --> qst
    qst --> sto
    itr --> evt
    wld -.->|frozen| dev
    evt --> wld
    ctx --> shp
    ctx --> ctr
    ctx --> tre
    wld --> sto
    shp --> wld
    ctr --> wld
    tre --> wld
    tre --> sto
    tre --> btl
    enc --> tod
    enc --> wld
    enc --> fac
    ctx --> wld
    wld --> data
    ctx --> sav
    sav --> fac
    sav --> trn
    sav --> json
    btl --> item
    btl --> rnd
    btl --> data
    trn --> fac
    trn --> data
    fac --> data
    fac --> rnd
    item --> data
    item --> loc
    data --> json
    data --> res
    loc --> json
    loc --> res
    res --> emb
```

## インターフェースと実装

どのレベルの中でも、同じ構成です。

- **`interfaces/`**(アプリケーション)と `core` の `I*.hpp` ヘッダーには、抽象クラスと、それらがやりとりする小さな struct だけがあります。
- **`src/impl/`**(アプリケーション)と `core/src/` には、具象クラスがあり、ライブラリの利用者からは隠されています。
- **`model/`** には、データ型(`SpeciesData`、`MoveData`、`ItemData`、`Nature`、`TypeChart`...)と、本物の振る舞いを持つドメインのクラスがあります。`Pokemon`、`Bag`、`Trainer`(`Player` と `Npc` を含む)、`PcStorage`、`Pokedex` です。

アプリケーション内部の組み立て関数(`createDataRepository`、`createPokemonFactory`...)は、非公開のヘッダー `src/impl/Components.hpp` にあります。公開されているのは `createGameContext()` だけです。

## ゲームコンテキスト

`createGameContext()` が唯一の入口です。次の順に作ります。

1. JSON サービス(core)
2. リソースプロバイダ(core): まず上書き用フォルダ(あれば)、次に埋め込みデータ
3. データリポジトリ。起動時に **すべての** JSON を読み込んで検証する
4. ローカライズサービス
5. 乱数生成器
6. ポケモンのファクトリー
7. どうぐのサービス
8. トレーナーのファクトリー
9. バトル AI のレジストリ
10. バトルエンジン
11. セーブのサービス

データファイルが足りなかったり、矛盾していたりすると、作成はファイルと問題を示す `DataError` ですぐに失敗します。動作中のゲームが、中途半端に有効なデータに出会うことはありません。コンテキストが公開するのは、アプリケーションのサービスだけです(`data()`、`localization()`、`random()`、`pokemonFactory()`、`itemService()`、`trainerFactory()`、`battleAis()`、`battleEngine()`、`saveService()`)。

## データがプログラムに入る道筋

```mermaid
flowchart LR
    files["data/**/*.json"]
    embed["cmake/embed_data.cmake<br/>(ビルド時)"]
    bin["pokelib_core に埋め込まれたバイト"]
    over["上書き用フォルダ(任意)"]
    layered["Layered IResourceProvider"]
    repo["IDataRepository<br/>パース + 検証"]
    err["DataError"]
    ok["型付きのオブジェクト: 種族、わざ、どうぐ..."]

    files --> embed --> bin --> layered
    over -->|最初に参照される| layered
    layered --> repo
    repo -->|有効| ok
    repo -->|無効| err
```

1. ビルド時に、`cmake/embed_data.cmake` がすべての `data/**/*.json` を、`pokelib_core` にコンパイルされるバイト配列に変換します。新しい JSON ファイルは、次の CMake の configure で検出されます。
2. 実行時には、core の `IResourceProvider` が、相対パス(`config/types.json`)でファイルを提供します。実装は3つあります。埋め込み、ディレクトリ、層です(そのファイルを持つ最初の層が勝ちます)。
3. `IDataRepository` は、`IJsonService` を通してそれらのファイルを読み、検証し、型付きのオブジェクトとして公開します。

層になったプロバイダは、まず上書き用フォルダを調べるので、MOD は1つのファイルだけを置き換えて、ほかをすべて引き継げます。

## 設計のルール

- **ローカライズ:** アプリケーションは、ユーザーに見えるテキストをコードの中に書きません。id(UI が翻訳する)を返すか、どうぐの使用の場合は、`ILocalizationService` で作られたローカライズ済みのメッセージを返します。
- **決定性:** すべての偶然は `IRandom` を通ります。固定のシード(`GameOptions::randomSeed`)があれば、ゲームのコア全体が再現でき、テストはこれに基づいています。
- **エラー:** 不正なデータは `DataError`、不正な JSON のアクセスは `core::JsonError`、モデルへの不正な引数は `std::invalid_argument` または `std::out_of_range` を投げます。
- **生ポインタなし:** 所有しない参照は `T&` または `std::reference_wrapper`、省略可能なものは `OptionalRef<T>`、所有は `std::unique_ptr` です(`prompts/09-no-raw-pointers.md` を参照)。残っている唯一の `char**` は、サンプルの `main` の `argv` です。
- **オブジェクトの寿命:** `Pokemon`、`Bag`、`Trainer`、`PcStorage`、`Pokedex` は、データリポジトリへの参照を保持します。そのため `IGameContext`(少なくともそのリポジトリ)は、どの `Pokemon`、`Bag`、`Trainer`、`PcStorage`、`Pokedex` よりも長く生きていなければなりません。
