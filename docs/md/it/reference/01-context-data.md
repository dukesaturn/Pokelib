# 1. Contesto, dati, testi e salvataggi

[← Reference](00-index.md)

**In questa pagina**

| Voce | A cosa serve |
|---|---|
| [IGameContext](#igamecontext) | La porta d'ingresso a tutti i servizi |
| [IDataRepository: `data()`](#idatarepository-data) | Legge ciò che sta nei JSON |
| [ILocalizationService: `localization()`](#ilocalizationservice-localization) | Testi tradotti e lingue |
| [IRandom: `random()`](#irandom-random) | I numeri casuali della partita |
| [ISaveService: `saveService()`](#isaveservice-saveservice) | Salva e ricarica la partita |
| [ISaveSlotService: `saveSlots(cartella)`](#isaveslotservice-saveslotscartella) | Più salvataggi in una cartella |

## IGameContext

È la porta d'ingresso. Lo crei con `createGameContext()` e gli chiedi i servizi. Deve vivere più a lungo di tutto ciò che hai ottenuto da lui.

### Metodi

| Metodo | Restituisce |
|---|---|
| `newGame(id, nome)` | un `GameState` nuovo, dopo l'evento `new_game` |
| `saveSlots(cartella)` | un nuovo `ISaveSlotService`, tuo |
| tutti gli altri | un riferimento al servizio |

### Dichiarazione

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

### Sostituire

No. L'interfaccia è pubblica, ma la libreria usa sempre il suo contesto.

## IDataRepository: `data()`

Legge tutto ciò che sta nei JSON.

### Metodi

| Contenuto | Elenco | Cerca (può non trovare) | Prendi (errore se manca) |
|---|---|---|---|
| nature | `natures()` | `findNature` | `nature` |
| curve di crescita | `growthRates()` | `findGrowthRate` | `growthRate` |
| mosse | `allMoves()` | `findMove` | `move` |
| abilità | `allAbilities()` | `findAbility` | `ability` |
| strumenti | `allItems()` | `findItem` | `item` |
| specie | `allSpecies()` | `findSpecies`, `findSpeciesByDex` | `species` |
| allenatori | `allTrainers()` | `findTrainer` | `trainer` |
| edifici | `allBuildings()` | `findBuilding` | `building` |
| mappe | `allMaps()` | `findMap` | `map` |
| quest | `allQuests()` | `findQuest` | `quest` |
| negozi | `allShops()` | `findShop` | `shop` |

Poi ci sono `types()`, `newGameConfig()`, `worldConfig()`, `gameConfig()`, `battleConfig()` e `isKnownFlag(flag)`.

### Dichiarazione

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

### Esempio

```cpp
for (const SpeciesData& species : game.data().allSpecies())
    std::cout << species.dexNumber << " " << species.id << "\n";

const TypeChart& chart = game.data().types();
float multiplier = chart.effectiveness("water", "fire");

if (auto move = game.data().findMove("tackle"))
    std::cout << move->get().power << "\n";
```

### Cosa puoi farci

- Un Pokédex completo con statistiche e mosse.
- Una schermata che spiega uno strumento o una mossa.
- Sapere in quali mappe vive una specie, da `species.encounters`.
- Una tabella dei tipi.

### Sostituire

No. Cambi i dati con `GameOptions::dataOverrideDirectory`. I formati sono nel capitolo [I tuoi contenuti](../guide/09-your-content.md). Un JSON sbagliato lancia `DataError` all'avvio.

### Usato dalla libreria da

Quasi tutti i servizi.

## ILocalizationService: `localization()`

### Metodi

| Metodo | Fa |
|---|---|
| `text(chiave, parametri)` | il testo tradotto, con `{nome}` sostituiti |
| `has(chiave)` | dice se la chiave esiste |
| `language()`, `defaultLanguage()` | lingua attuale e di riserva |
| `languages()`, `languageName(id)` | per il menu delle lingue |
| `setLanguage(id)` | cambia lingua al volo |

Se una chiave manca nella lingua attuale usa l'inglese. Se manca anche lì restituisce la chiave stessa.

### Dichiarazione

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

### Esempio

```cpp
for (const std::string& id : game.localization().languages())
    std::cout << game.localization().languageName(id) << "\n";

game.localization().setLanguage("it");
std::string name = game.localization().text("species.pikachu");
```

### Cosa puoi farci

Menu lingua, testi tuoi nello stesso file di quelli della libreria, nomi di specie e mosse.

### Sostituire

No dentro la libreria. Cambi i testi in `locales/`, anche solo alcuni, o aggiungi una lingua. `describeBattleEvent` accetta però qualsiasi `ILocalizationService`: lì puoi passare il tuo.

### Usato dalla libreria da

`itemService()` (messaggi), `battleSessions()` (frasi e menu).

## IRandom: `random()`

### Metodi

| Metodo | Fa |
|---|---|
| `nextInt(min, max)` | un intero, estremi compresi |
| `chance(percentuale)` | vero con quella probabilità |
| `nextDouble()` | tra 0 e 1 |

### Dichiarazione

```cpp
class IRandom {
public:
    int nextInt(int minInclusive, int maxInclusive);
    bool chance(int percent);
    double nextDouble();
};
```

### Esempio

```cpp
if (game.random().chance(10))
    std::cout << "Evento raro!\n";
```

### Cosa puoi farci

Eventi casuali tuoi che rispettano il seme della partita.

### Sostituire

No. Puoi fissare `GameOptions::randomSeed` per avere partite ripetibili, utile nei test.

### Usato dalla libreria da

Fabbrica Pokémon, motore di lotta, IA, incontri, pensione, esplorazione.

## ISaveService: `saveService()`

### Metodi

| Metodo | Fa | Esegue l'evento |
|---|---|---|
| `save(state, file)` | scrive la partita | no |
| `saveGame(state, file)` | come sopra | `game_saved` |
| `loadState(file)` | rilegge la partita | `game_loaded` |
| `serialize`, `deserializeState` | la stessa cosa su una stringa | `game_loaded` in lettura |
| `describe(file)` | un riassunto `SaveSummary` senza caricare | no |
| `save(player, file)`, `load`, `serialize(player)`, `deserialize` | solo il giocatore, senza orologio e impostazioni | no |

Gli errori sono `SaveError`.

### Dichiarazione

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

### Esempio

```cpp
game.saveService().saveGame(state, "save.json");
GameState loaded = game.saveService().loadState("save.json");

std::string text = game.saveService().serialize(state);
SaveSummary summary = game.saveService().describe("save.json");
std::cout << summary.playerName << " " << summary.badges << "\n";
```

### Cosa puoi farci

Salvataggio automatico, salvataggio in cloud (con la stringa), anteprima nel menu principale.

### Sostituire

Il formato no. Per scrivere altrove (cloud, database, cifratura) usa `serialize` e `deserializeState` e gestisci tu il trasporto. Per dati tuoi usa `state.setSetting`.

### Usato dalla libreria da

`saveSlots()`.

## ISaveSlotService: `saveSlots(cartella)`

### Metodi

| Metodo | Fa |
|---|---|
| `list()` | gli slot, dal più recente, anche quelli rovinati (`valid == false`) |
| `save(slot, state)`, `load(slot)` | scrive e legge |
| `exists(slot)`, `remove(slot)`, `path(slot)`, `directory()` | gestione |

Il nome di uno slot ha al massimo 32 caratteri: lettere, cifre, `_` e `-`. Il `save` degli slot **non** esegue `game_saved`. `load` esegue `game_loaded`.

### Dichiarazione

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

### Esempio

```cpp
auto slots = game.saveSlots("saves");
slots->save("slot-1", state);
for (const SaveSlotInfo& info : slots->list())
    std::cout << info.slot << (info.valid ? "" : " (rovinato)") << "\n";
```

### Sostituire

Sì, facilmente: è un oggetto tuo, puoi scrivere un'altra implementazione di `ISaveSlotService` sopra `serialize`.
