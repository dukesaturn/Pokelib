# 1. コンテキスト、データ、テキスト、セーブ

[← リファレンス](00-index.md) · [Italiano](../../it/reference/01-context-data.md) · [English](../../en/reference/01-context-data.md) · [Français](../../fr/reference/01-context-data.md) · [Español](../../es/reference/01-context-data.md) · [Deutsch](../../de/reference/01-context-data.md)

**このページの内容**

| 項目 | 用途 |
|---|---|
| [IGameContext](#igamecontext) | すべてのサービスへの入口 |
| [IDataRepository: `data()`](#idatarepository-data) | JSON の中身を読む |
| [ILocalizationService: `localization()`](#ilocalizationservice-localization) | 翻訳されたテキストと言語 |
| [IRandom: `random()`](#irandom-random) | ゲームの乱数 |
| [ISaveService: `saveService()`](#isaveservice-saveservice) | ゲームをセーブし、ロードする |
| [ISaveSlotService: `saveSlots(フォルダ)`](#isaveslotservice-saveslotsフォルダ) | 1つのフォルダに複数のセーブ |

## IGameContext

入口です。`createGameContext()` で作り、サービスを尋ねます。そこから得たすべてのものよりも長く生きていなければなりません。

### メソッド

| メソッド | 返すもの |
|---|---|
| `newGame(id, 名前)` | `new_game` イベントのあとの、新しい `GameState` |
| `saveSlots(フォルダ)` | 新しい `ISaveSlotService`(あなたのもの) |
| そのほかすべて | サービスへの参照 |

### 宣言

```cpp
struct GameOptions {
    std::optional<std::filesystem::path> dataOverrideDirectory;
    std::string language = "en";
    std::optional<std::uint64_t> randomSeed;
};

class IGameContext {
public:
    IDataRepository& data();
    ILocalizationService& localization();
    IRandom& random();
    IPokemonFactory& pokemonFactory();
    IItemService& itemService();
    ITrainerFactory& trainerFactory();
    IBattleAIRegistry& battleAis();
    IBattleEngine& battleEngine();
    IBattleSessionService& battleSessions();
    ITimeOfDayService& timeOfDay();
    IClockService& clock();
    IDefeatService& defeat();
    IPokemonTradeService& pokemonTrade();
    IBreedingService& breeding();
    IEvolutionService& evolutions();
    IGiftService& gifts();
    IFriendshipService& friendship();
    IPokedexService& pokedex();
    IObedienceService& obedience();
    IStatusRegistry& statusEffects();
    GameState newGame(TrainerId id, std::string name);
    IWorldService& world();
    IEncounterService& encounters();
    IStoryService& story();
    IEventService& events();
    IDescriptiveEventService& descriptiveEvents();
    IInteractionService& interactions();
    IExplorationService& exploration();
    IQuestService& quests();
    IShopService& shops();
    ICenterService& center();
    ITrainerEncounterService& trainerEncounters();
    ISaveService& saveService();
    std::unique_ptr<ISaveSlotService> saveSlots(std::filesystem::path directory);
};
```

### 置き換え

できません。インターフェースは公開されていますが、ライブラリは常に自分のコンテキストを使います。

## IDataRepository: `data()`

JSON の中にあるものをすべて読みます。

### メソッド

| 内容 | 一覧 | 探す(見つからないことがある) | 取る(なければエラー) |
|---|---|---|---|
| せいかく | `natures()` | `findNature` | `nature` |
| 成長曲線 | `growthRates()` | `findGrowthRate` | `growthRate` |
| わざ | `allMoves()` | `findMove` | `move` |
| とくせい | `allAbilities()` | `findAbility` | `ability` |
| どうぐ | `allItems()` | `findItem` | `item` |
| 種族 | `allSpecies()` | `findSpecies`、`findSpeciesByDex` | `species` |
| トレーナー | `allTrainers()` | `findTrainer` | `trainer` |
| 建物 | `allBuildings()` | `findBuilding` | `building` |
| マップ | `allMaps()` | `findMap` | `map` |
| クエスト | `allQuests()` | `findQuest` | `quest` |
| ショップ | `allShops()` | `findShop` | `shop` |

そのほかに、`types()`、`newGameConfig()`、`worldConfig()`、`gameConfig()`、`battleConfig()`、`isKnownFlag(flag)` があります。

### 宣言

```cpp
class DataError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class IDataRepository {
public:
    const TypeChart& types() const;

    const std::vector<Nature>& natures() const;
    OptionalRef<const Nature> findNature(std::string_view id) const;

    const Nature& nature(std::string_view id) const;

    const std::vector<GrowthRate>& growthRates() const;
    OptionalRef<const GrowthRate> findGrowthRate(std::string_view id) const;

    const GrowthRate& growthRate(std::string_view id) const;

    const std::vector<MoveData>& allMoves() const;
    OptionalRef<const MoveData> findMove(std::string_view id) const;
    const MoveData& move(std::string_view id) const;

    const std::vector<AbilityData>& allAbilities() const;
    OptionalRef<const AbilityData> findAbility(std::string_view id) const;
    const AbilityData& ability(std::string_view id) const;

    const std::vector<ItemData>& allItems() const;
    OptionalRef<const ItemData> findItem(std::string_view id) const;
    const ItemData& item(std::string_view id) const;

    const std::vector<SpeciesData>& allSpecies() const;
    OptionalRef<const SpeciesData> findSpecies(std::string_view id) const;
    OptionalRef<const SpeciesData> findSpeciesByDex(int dexNumber) const;
    const SpeciesData& species(std::string_view id) const;

    const std::vector<TrainerData>& allTrainers() const;
    OptionalRef<const TrainerData> findTrainer(std::string_view id) const;
    const TrainerData& trainer(std::string_view id) const;

    const std::vector<BuildingData>& allBuildings() const;
    OptionalRef<const BuildingData> findBuilding(std::string_view id) const;
    const BuildingData& building(std::string_view id) const;

    const std::vector<MapData>& allMaps() const;
    OptionalRef<const MapData> findMap(std::string_view id) const;
    const MapData& map(std::string_view id) const;

    const std::vector<QuestData>& allQuests() const;
    OptionalRef<const QuestData> findQuest(std::string_view id) const;
    const QuestData& quest(std::string_view id) const;

    const std::vector<ShopData>& allShops() const;
    OptionalRef<const ShopData> findShop(std::string_view id) const;
    const ShopData& shop(std::string_view id) const;

    const NewGameConfig& newGameConfig() const;

    bool isKnownFlag(std::string_view flag) const;

    const WorldConfig& worldConfig() const;

    const GameConfig& gameConfig() const;
    const BattleConfig& battleConfig() const;
    IStatusRegistry& statusEffects() const;
};
```

### 例

```cpp
for (const SpeciesData& species : game.data().allSpecies())
    std::cout << species.dexNumber << " " << species.id << "\n";

const TypeChart& chart = game.data().types();
float multiplier = chart.effectiveness("water", "fire");

if (auto move = game.data().findMove("tackle"))
    std::cout << move->get().power << "\n";
```

### できること

- 種族値とわざを備えた完全なポケモン図鑑。
- どうぐやわざを説明する画面。
- `species.encounters` から、ある種族がどのマップにいるかを知る。
- タイプ相性表。

### 置き換え

できません。データは `GameOptions::dataOverrideDirectory` で変えます。形式は、[あなたのコンテンツ](../guide/09-your-content.md)の章にあります。誤った JSON は、起動時に `DataError` を投げます。

### ライブラリ内での利用元

ほとんどすべてのサービス。

## ILocalizationService: `localization()`

### メソッド

| メソッド | 内容 |
|---|---|
| `text(キー, パラメータ)` | `{名前}` を置き換えた、翻訳済みのテキスト |
| `has(キー)` | キーが存在するか |
| `language()`、`defaultLanguage()` | 現在の言語と予備の言語 |
| `languages()`、`languageName(id)` | 言語のメニュー用 |
| `setLanguage(id)` | その場で言語を切り替える |

現在の言語にキーがなければ、英語を使います。英語にもなければ、キーそのものを返します。

### 宣言

```cpp
using TextParams = std::vector<std::pair<std::string, std::string>>;

class ILocalizationService {
public:
    const std::string& language() const;
    const std::string& defaultLanguage() const;
    std::vector<std::string> languages() const;
    std::string languageName(std::string_view language) const;
    void setLanguage(std::string_view language);

    bool has(std::string_view key) const;
    std::string text(std::string_view key, const TextParams& params = {}) const;
};
```

### 例

```cpp
for (const std::string& id : game.localization().languages())
    std::cout << game.localization().languageName(id) << "\n";

game.localization().setLanguage("ja");
std::string name = game.localization().text("species.pikachu");
```

### できること

言語のメニュー、ライブラリのテキストと同じファイルに入れた自分のテキスト、種族やわざの名前。

### 置き換え

ライブラリの内部ではできません。`locales/` のテキストを変えるか(一部だけでも)、言語を追加します。ただし `describeBattleEvent` は任意の `ILocalizationService` を受け取るので、そこには自分のものを渡せます。

### ライブラリ内での利用元

`itemService()`(メッセージ)、`battleSessions()`(文章とメニュー)。

## IRandom: `random()`

### メソッド

| メソッド | 内容 |
|---|---|
| `nextInt(min, max)` | 両端を含む整数 |
| `chance(パーセント)` | その確率で真 |
| `nextDouble()` | 0 から 1 の間 |

### 宣言

```cpp
class IRandom {
public:
    int nextInt(int minInclusive, int maxInclusive);
    bool chance(int percent);
    double nextDouble();
};
```

### 例

```cpp
if (game.random().chance(10))
    std::cout << "レアなイベント!\n";
```

### できること

ゲームのシードを尊重する、あなた独自の乱数イベント。

### 置き換え

できません。`GameOptions::randomSeed` を固定すれば、ゲームを再現できます。テストに便利です。

### ライブラリ内での利用元

ポケモンのファクトリー、バトルエンジン、AI、遭遇、そだてや、探索。

## ISaveService: `saveService()`

### メソッド

| メソッド | 内容 | 実行するイベント |
|---|---|---|
| `save(state, file)` | ゲームを書き込む | なし |
| `saveGame(state, file)` | 上と同じ | `game_saved` |
| `loadState(file)` | ゲームを読み直す | `game_loaded` |
| `serialize`、`deserializeState` | 同じことを文字列で | 読み込み時に `game_loaded` |
| `describe(file)` | ロードせずに `SaveSummary`(要約)を得る | なし |
| `save(player, file)`、`load`、`serialize(player)`、`deserialize` | プレイヤーだけ。時計と設定なし | なし |

エラーは `SaveError` です。

### 宣言

```cpp
inline constexpr int kSaveFormatVersion = 5;

class SaveError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

struct SaveSummary {
    int version = 0;
    std::string playerName;
    int money = 0;
    int badges = 0;
    int partySize = 0;
    int pokedexCaught = 0;
    long long playTimeSeconds = 0;
    std::string mapId;
};

class ISaveService {
public:
    std::string serialize(const Player& player) const;
    Player deserialize(std::string_view text) const;

    void save(const Player& player, const std::filesystem::path& file) const;
    Player load(const std::filesystem::path& file) const;

    std::string serialize(const GameState& state) const;
    GameState deserializeState(std::string_view text) const;

    void save(const GameState& state, const std::filesystem::path& file) const;
    void saveGame(GameState& state, const std::filesystem::path& file) const;
    GameState loadState(const std::filesystem::path& file) const;

    SaveSummary describe(const std::filesystem::path& file) const;
};
```

### 例

```cpp
game.saveService().saveGame(state, "save.json");
GameState loaded = game.saveService().loadState("save.json");

std::string text = game.saveService().serialize(state);
SaveSummary summary = game.saveService().describe("save.json");
std::cout << summary.playerName << " " << summary.badges << "\n";
```

### できること

オートセーブ、クラウドへのセーブ(文字列で)、メインメニューのプレビュー。

### 置き換え

形式は変えられません。ほかの場所(クラウド、データベース、暗号化)に書き込むには、`serialize` と `deserializeState` を使い、転送は自分で扱ってください。自分のデータには `state.setSetting` を使います。

### ライブラリ内での利用元

`saveSlots()`。

## ISaveSlotService: `saveSlots(フォルダ)`

### メソッド

| メソッド | 内容 |
|---|---|
| `list()` | スロットを新しい順に。壊れたもの(`valid == false`)も含む |
| `save(slot, state)`、`load(slot)` | 書き込みと読み込み |
| `exists(slot)`、`remove(slot)`、`path(slot)`、`directory()` | 管理 |

スロットの名前は最大32文字で、英字、数字、`_`、`-` が使えます。スロットの `save` は `game_saved` を実行**しません**。`load` は `game_loaded` を実行します。

### 宣言

```cpp
struct SaveSlotInfo {
    std::string slot;
    std::filesystem::path file;
    bool valid = false;
    std::string error;
    SaveSummary summary;
    std::filesystem::file_time_type modified;
};

class ISaveSlotService {
public:
    const std::filesystem::path& directory() const noexcept;
    std::filesystem::path path(std::string_view slot) const;
    bool exists(std::string_view slot) const;
    std::vector<SaveSlotInfo> list() const;

    void save(std::string_view slot, const GameState& state) const;
    GameState load(std::string_view slot) const;
    bool remove(std::string_view slot) const;
};
```

### 例

```cpp
auto slots = game.saveSlots("saves");
slots->save("slot-1", state);
for (const SaveSlotInfo& info : slots->list())
    std::cout << info.slot << (info.valid ? "" : " (破損)") << "\n";
```

### 置き換え

はい、簡単にできます。あなたのオブジェクトなので、`serialize` の上に別の `ISaveSlotService` の実装を書けます。
