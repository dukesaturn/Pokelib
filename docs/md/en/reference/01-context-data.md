# 1. Context, data, text and saves

[Italiano](../../it/reference/01-context-data.md) · [← Reference](00-index.md)

**On this page**

| Entry | What it is for |
|---|---|
| [IGameContext](#igamecontext) | The entry point to every service |
| [IDataRepository: `data()`](#idatarepository-data) | Reads what is in the JSON files |
| [ILocalizationService: `localization()`](#ilocalizationservice-localization) | Translated texts and languages |
| [IRandom: `random()`](#irandom-random) | The game's random numbers |
| [ISaveService: `saveService()`](#isaveservice-saveservice) | Saves and loads the game |
| [ISaveSlotService: `saveSlots(dir)`](#isaveslotservice-saveslotsdir) | Several save slots in a folder |

## IGameContext

It is the front door. You create it with `createGameContext()` and ask it for the services. It must outlive everything you got from it.

### Methods

| Method | Returns |
|---|---|
| `newGame(id, name)` | a new `GameState`, after the `new_game` event |
| `saveSlots(dir)` | a new `ISaveSlotService`, yours |
| all the others | a reference to the service |

### Declaration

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

### Replace

No. The interface is public, but the library always uses its own context.

## IDataRepository: `data()`

It reads everything that lives in the JSON.

### Methods

| Content | List | Search (may not find) | Get (error if missing) |
|---|---|---|---|
| natures | `natures()` | `findNature` | `nature` |
| growth curves | `growthRates()` | `findGrowthRate` | `growthRate` |
| moves | `allMoves()` | `findMove` | `move` |
| abilities | `allAbilities()` | `findAbility` | `ability` |
| items | `allItems()` | `findItem` | `item` |
| species | `allSpecies()` | `findSpecies`, `findSpeciesByDex` | `species` |
| trainers | `allTrainers()` | `findTrainer` | `trainer` |
| buildings | `allBuildings()` | `findBuilding` | `building` |
| maps | `allMaps()` | `findMap` | `map` |
| quests | `allQuests()` | `findQuest` | `quest` |
| shops | `allShops()` | `findShop` | `shop` |

Then there are `types()`, `newGameConfig()`, `worldConfig()`, `gameConfig()`, `battleConfig()` and `isKnownFlag(flag)`.

### Declaration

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

### Example

```cpp
for (const SpeciesData& species : game.data().allSpecies())
    std::cout << species.dexNumber << " " << species.id << "\n";

const TypeChart& chart = game.data().types();
float multiplier = chart.effectiveness("water", "fire");

if (auto move = game.data().findMove("tackle"))
    std::cout << move->get().power << "\n";
```

### What you can do with it

- A complete Pokédex with stats and moves.
- A screen that explains an item or a move.
- Know in which maps a species lives, from `species.encounters`.
- A type chart.

### Replace

No. You change the data with `GameOptions::dataOverrideDirectory`. The formats are in the chapter [Your content](../guide/09-your-content.md). Wrong JSON throws `DataError` at startup.

### Used by the library in

Almost all the services.

## ILocalizationService: `localization()`

### Methods

| Method | Does |
|---|---|
| `text(key, params)` | the translated text, with `{name}` placeholders replaced |
| `has(key)` | tells whether the key exists |
| `language()`, `defaultLanguage()` | current and fallback language |
| `languages()`, `languageName(id)` | for the language menu |
| `setLanguage(id)` | changes language on the fly |

If a key is missing in the current language it uses English. If it is missing there too it returns the key itself.

### Declaration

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

### Example

```cpp
for (const std::string& id : game.localization().languages())
    std::cout << game.localization().languageName(id) << "\n";

game.localization().setLanguage("it");
std::string name = game.localization().text("species.pikachu");
```

### What you can do with it

A language menu, texts of your own in the same file as the library's, species and move names.

### Replace

No inside the library. You change the texts in `locales/`, even just some of them, or add a language. `describeBattleEvent`, however, accepts any `ILocalizationService`: there you can pass your own.

### Used by the library in

`itemService()` (messages), `battleSessions()` (sentences and menus).

## IRandom: `random()`

### Methods

| Method | Does |
|---|---|
| `nextInt(min, max)` | an integer, both ends included |
| `chance(percent)` | true with that probability |
| `nextDouble()` | between 0 and 1 |

### Declaration

```cpp
class IRandom {
public:
    int nextInt(int minInclusive, int maxInclusive);
    bool chance(int percent);
    double nextDouble();
};
```

### Example

```cpp
if (game.random().chance(10))
    std::cout << "Rare event!\n";
```

### What you can do with it

Random events of your own that respect the game's seed.

### Replace

No. You can set `GameOptions::randomSeed` to have repeatable games, useful in tests.

### Used by the library in

Pokémon factory, battle engine, AI, encounters, day care, exploration.

## ISaveService: `saveService()`

### Methods

| Method | Does | Runs the event |
|---|---|---|
| `save(state, file)` | writes the game | no |
| `saveGame(state, file)` | same as above | `game_saved` |
| `loadState(file)` | reads the game back | `game_loaded` |
| `serialize`, `deserializeState` | the same thing on a string | `game_loaded` when reading |
| `describe(file)` | a `SaveSummary` summary without loading | no |
| `save(player, file)`, `load`, `serialize(player)`, `deserialize` | the player only, without clock and settings | no |

Errors are `SaveError`.

### Declaration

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

### Example

```cpp
game.saveService().saveGame(state, "save.json");
GameState loaded = game.saveService().loadState("save.json");

std::string text = game.saveService().serialize(state);
SaveSummary summary = game.saveService().describe("save.json");
std::cout << summary.playerName << " " << summary.badges << "\n";
```

### What you can do with it

Autosave, cloud saves (with the string), a preview in the main menu.

### Replace

Not the format. To write elsewhere (cloud, database, encryption) use `serialize` and `deserializeState` and handle the transport yourself. For data of your own use `state.setSetting`.

### Used by the library in

`saveSlots()`.

## ISaveSlotService: `saveSlots(dir)`

### Methods

| Method | Does |
|---|---|
| `list()` | the slots, newest first, including the damaged ones (`valid == false`) |
| `save(slot, state)`, `load(slot)` | writes and reads |
| `exists(slot)`, `remove(slot)`, `path(slot)`, `directory()` | management |

A slot name has at most 32 characters: letters, digits, `_` and `-`. The slots' `save` does **not** run `game_saved`. `load` runs `game_loaded`.

### Declaration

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

### Example

```cpp
auto slots = game.saveSlots("saves");
slots->save("slot-1", state);
for (const SaveSlotInfo& info : slots->list())
    std::cout << info.slot << (info.valid ? "" : " (damaged)") << "\n";
```

### Replace

Yes, easily: it is an object of yours, you can write another implementation of `ISaveSlotService` on top of `serialize`.
