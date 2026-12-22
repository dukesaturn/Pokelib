# 1. 上下文、数据、文本和存档

[← 参考](00-index.md) · [Italiano](../../it/reference/01-context-data.md) · [English](../../en/reference/01-context-data.md) · [Français](../../fr/reference/01-context-data.md) · [Español](../../es/reference/01-context-data.md) · [Deutsch](../../de/reference/01-context-data.md) · [日本語](../../ja/reference/01-context-data.md)

**本页内容**

| 条目 | 用途 |
|---|---|
| [IGameContext](#igamecontext) | 通往所有服务的入口 |
| [IDataRepository: `data()`](#idatarepository-data) | 读取 JSON 里的内容 |
| [ILocalizationService: `localization()`](#ilocalizationservice-localization) | 翻译好的文本和语言 |
| [IRandom: `random()`](#irandom-random) | 游戏进程的随机数 |
| [ISaveService: `saveService()`](#isaveservice-saveservice) | 保存和重新读取游戏进程 |
| [ISaveSlotService: `saveSlots(文件夹)`](#isaveslotservice-saveslots文件夹) | 一个文件夹里的多个存档 |

## IGameContext

这是入口。用 `createGameContext()` 创建它，然后向它要服务。它必须比你从它那里得到的一切都活得更久。

### 方法

| 方法 | 返回 |
|---|---|
| `newGame(id, mingzi)` | 一个新的 `GameState`，在事件 `new_game` 之后 |
| `saveSlots(wenjianjia)` | 一个新的 `ISaveSlotService`，归你所有 |
| 其他所有 | 对服务的引用 |

### 声明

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

### 替换

不行。接口是公开的，但库总是使用它自己的上下文。

## IDataRepository: `data()`

读取 JSON 里的一切。

### 方法

| 内容 | 列表 | 查找（可能找不到） | 获取（缺少则报错） |
|---|---|---|---|
| 性格 | `natures()` | `findNature` | `nature` |
| 成长曲线 | `growthRates()` | `findGrowthRate` | `growthRate` |
| 招式 | `allMoves()` | `findMove` | `move` |
| 特性 | `allAbilities()` | `findAbility` | `ability` |
| 道具 | `allItems()` | `findItem` | `item` |
| 种类 | `allSpecies()` | `findSpecies`、`findSpeciesByDex` | `species` |
| 训练家 | `allTrainers()` | `findTrainer` | `trainer` |
| 建筑 | `allBuildings()` | `findBuilding` | `building` |
| 地图 | `allMaps()` | `findMap` | `map` |
| 任务 | `allQuests()` | `findQuest` | `quest` |
| 商店 | `allShops()` | `findShop` | `shop` |

另外还有 `types()`、`newGameConfig()`、`worldConfig()`、`gameConfig()`、`battleConfig()` 和 `isKnownFlag(flag)`。

### 声明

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

### 示例

```cpp
for (const SpeciesData& species : game.data().allSpecies())
    std::cout << species.dexNumber << " " << species.id << "\n";

const TypeChart& chart = game.data().types();
float multiplier = chart.effectiveness("water", "fire");

if (auto move = game.data().findMove("tackle"))
    std::cout << move->get().power << "\n";
```

### 你能用它做什么

- 一个带能力值和招式的完整图鉴。
- 一个讲解道具或招式的界面。
- 通过 `species.encounters` 知道一个种类住在哪些地图里。
- 一张属性相克表。

### 替换

不行。用 `GameOptions::dataOverrideDirectory` 更换数据。格式见[你自己的内容](../guide/09-your-content.md)一章。错误的 JSON 会在启动时抛出 `DataError`。

### 库内部使用者

几乎所有服务。

## ILocalizationService: `localization()`

### 方法

| 方法 | 作用 |
|---|---|
| `text(jian, canshu)` | 翻译好的文本，其中的 `{name}` 会被替换 |
| `has(jian)` | 说明键是否存在 |
| `language()`、`defaultLanguage()` | 当前语言和后备语言 |
| `languages()`、`languageName(id)` | 用于语言菜单 |
| `setLanguage(id)` | 即时切换语言 |

如果当前语言里缺少某个键，就用英语。如果英语里也缺，就返回键本身。

### 声明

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

### 示例

```cpp
for (const std::string& id : game.localization().languages())
    std::cout << game.localization().languageName(id) << "\n";

game.localization().setLanguage("it");
std::string name = game.localization().text("species.pikachu");
```

### 你能用它做什么

语言菜单、和库的文本放在同一个文件里的你自己的文本、种类和招式的名字。

### 替换

在库内部不行。你可以修改 `locales/` 里的文本（哪怕只改一部分），或者添加一种语言。不过 `describeBattleEvent` 接受任何 `ILocalizationService`：在那里可以传入你自己的。

### 库内部使用者

`itemService()`（消息）、`battleSessions()`（句子和菜单）。

## IRandom: `random()`

### 方法

| 方法 | 作用 |
|---|---|
| `nextInt(min, max)` | 一个整数，包含两端 |
| `chance(baifenbi)` | 以该概率返回 true |
| `nextDouble()` | 0 到 1 之间 |

### 声明

```cpp
class IRandom {
public:
    int nextInt(int minInclusive, int maxInclusive);
    bool chance(int percent);
    double nextDouble();
};
```

### 示例

```cpp
if (game.random().chance(10))
    std::cout << "稀有事件！\n";
```

### 你能用它做什么

你自己的随机事件，同时遵守游戏进程的种子。

### 替换

不行。你可以固定 `GameOptions::randomSeed` 来得到可重复的游戏进程，对测试很有用。

### 库内部使用者

宝可梦工厂、战斗引擎、AI、遭遇、培育屋、探索。

## ISaveService: `saveService()`

### 方法

| 方法 | 作用 | 执行事件 |
|---|---|---|
| `save(state, file)` | 写入游戏进程 | 否 |
| `saveGame(state, file)` | 同上 | `game_saved` |
| `loadState(file)` | 重新读取游戏进程 | `game_loaded` |
| `serialize`、`deserializeState` | 对字符串做同样的事 | 读取时 `game_loaded` |
| `describe(file)` | 不加载而得到一个 `SaveSummary` 摘要 | 否 |
| `save(player, file)`、`load`、`serialize(player)`、`deserialize` | 只处理玩家，没有时钟和设置 | 否 |

错误是 `SaveError`。

### 声明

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

### 示例

```cpp
game.saveService().saveGame(state, "save.json");
GameState loaded = game.saveService().loadState("save.json");

std::string text = game.saveService().serialize(state);
SaveSummary summary = game.saveService().describe("save.json");
std::cout << summary.playerName << " " << summary.badges << "\n";
```

### 你能用它做什么

自动存档、云存档（用字符串）、主菜单里的预览。

### 替换

格式不能改。要写到别处（云端、数据库、加密），使用 `serialize` 和 `deserializeState`，传输由你自己处理。你自己的数据用 `state.setSetting`。

### 库内部使用者

`saveSlots()`。

## ISaveSlotService: `saveSlots(文件夹)`

### 方法

| 方法 | 作用 |
|---|---|
| `list()` | 存档位，从最新的开始，包括损坏的（`valid == false`） |
| `save(slot, state)`、`load(slot)` | 写入和读取 |
| `exists(slot)`、`remove(slot)`、`path(slot)`、`directory()` | 管理 |

存档位的名字最多 32 个字符：字母、数字、`_` 和 `-`。存档位的 `save` **不**执行 `game_saved`。`load` 执行 `game_loaded`。

### 声明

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

### 示例

```cpp
auto slots = game.saveSlots("saves");
slots->save("slot-1", state);
for (const SaveSlotInfo& info : slots->list())
    std::cout << info.slot << (info.valid ? "" : "（已损坏）") << "\n";
```

### 替换

可以，而且很容易：它是你的一个对象，你可以在 `serialize` 之上写另一个 `ISaveSlotService` 实现。
