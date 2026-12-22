# 1. Kontext, Daten, Texte und Spielstände

[← Referenz](00-index.md)

**Auf dieser Seite**

| Eintrag | Wofür |
|---|---|
| [IGameContext](#igamecontext) | Die Eingangstür zu allen Services |
| [IDataRepository: `data()`](#idatarepository-data) | Liest, was in den JSONs steht |
| [ILocalizationService: `localization()`](#ilocalizationservice-localization) | Übersetzte Texte und Sprachen |
| [IRandom: `random()`](#irandom-random) | Die Zufallszahlen des Spiels |
| [ISaveService: `saveService()`](#isaveservice-saveservice) | Speichert und lädt das Spiel |
| [ISaveSlotService: `saveSlots(Ordner)`](#isaveslotservice-saveslotsordner) | Mehrere Spielstände in einem Ordner |

## IGameContext

Er ist die Eingangstür. Du erzeugst ihn mit `createGameContext()` und fragst ihn nach den Services. Er muss länger leben als alles, was du von ihm bekommen hast.

### Methoden

| Methode | Gibt zurück |
|---|---|
| `newGame(id, name)` | einen neuen `GameState`, nach dem Event `new_game` |
| `saveSlots(ordner)` | einen neuen `ISaveSlotService`, deiner |
| alle anderen | eine Referenz auf den Service |

### Deklaration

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

### Ersetzen

Nein. Die Schnittstelle ist öffentlich, aber die Bibliothek benutzt immer ihren eigenen Kontext.

## IDataRepository: `data()`

Liest alles, was in den JSONs steht.

### Methoden

| Inhalt | Liste | Suchen (kann nichts finden) | Holen (Fehler, wenn es fehlt) |
|---|---|---|---|
| Wesen | `natures()` | `findNature` | `nature` |
| Wachstumskurven | `growthRates()` | `findGrowthRate` | `growthRate` |
| Attacken | `allMoves()` | `findMove` | `move` |
| Fähigkeiten | `allAbilities()` | `findAbility` | `ability` |
| Items | `allItems()` | `findItem` | `item` |
| Arten | `allSpecies()` | `findSpecies`, `findSpeciesByDex` | `species` |
| Trainer | `allTrainers()` | `findTrainer` | `trainer` |
| Gebäude | `allBuildings()` | `findBuilding` | `building` |
| Karten | `allMaps()` | `findMap` | `map` |
| Quests | `allQuests()` | `findQuest` | `quest` |
| Läden | `allShops()` | `findShop` | `shop` |

Dazu kommen `types()`, `newGameConfig()`, `worldConfig()`, `gameConfig()`, `battleConfig()` und `isKnownFlag(flag)`.

### Deklaration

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

### Beispiel

```cpp
for (const SpeciesData& species : game.data().allSpecies())
    std::cout << species.dexNumber << " " << species.id << "\n";

const TypeChart& chart = game.data().types();
float multiplier = chart.effectiveness("water", "fire");

if (auto move = game.data().findMove("tackle"))
    std::cout << move->get().power << "\n";
```

### Was du damit tun kannst

- Ein vollständiger Pokédex mit Werten und Attacken.
- Ein Bildschirm, der ein Item oder eine Attacke erklärt.
- Wissen, auf welchen Karten eine Art lebt, aus `species.encounters`.
- Eine Typentabelle.

### Ersetzen

Nein. Du änderst die Daten mit `GameOptions::dataOverrideDirectory`. Die Formate stehen im Kapitel [Deine Inhalte](../guide/09-your-content.md). Ein falsches JSON wirft beim Start `DataError`.

### Von der Bibliothek benutzt in

Fast allen Services.

## ILocalizationService: `localization()`

### Methoden

| Methode | Tut |
|---|---|
| `text(schluessel, parameter)` | den übersetzten Text, mit ersetzten `{name}` |
| `has(schluessel)` | sagt, ob der Schlüssel existiert |
| `language()`, `defaultLanguage()` | aktuelle Sprache und Ersatzsprache |
| `languages()`, `languageName(id)` | für das Sprachmenü |
| `setLanguage(id)` | wechselt die Sprache im laufenden Betrieb |

Fehlt ein Schlüssel in der aktuellen Sprache, wird Englisch benutzt. Fehlt er auch dort, gibt es den Schlüssel selbst zurück.

### Deklaration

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

### Beispiel

```cpp
for (const std::string& id : game.localization().languages())
    std::cout << game.localization().languageName(id) << "\n";

game.localization().setLanguage("de");
std::string name = game.localization().text("species.pikachu");
```

### Was du damit tun kannst

Sprachmenü, eigene Texte in derselben Datei wie die der Bibliothek, Namen von Arten und Attacken.

### Ersetzen

Nicht innerhalb der Bibliothek. Du änderst die Texte in `locales/`, auch nur einige, oder fügst eine Sprache hinzu. `describeBattleEvent` akzeptiert aber jeden `ILocalizationService`: Dort kannst du deinen eigenen übergeben.

### Von der Bibliothek benutzt in

`itemService()` (Meldungen), `battleSessions()` (Sätze und Menüs).

## IRandom: `random()`

### Methoden

| Methode | Tut |
|---|---|
| `nextInt(min, max)` | eine ganze Zahl, Grenzen eingeschlossen |
| `chance(prozent)` | wahr mit dieser Wahrscheinlichkeit |
| `nextDouble()` | zwischen 0 und 1 |

### Deklaration

```cpp
class IRandom {
public:
    int nextInt(int minInclusive, int maxInclusive);
    bool chance(int percent);
    double nextDouble();
};
```

### Beispiel

```cpp
if (game.random().chance(10))
    std::cout << "Seltenes Ereignis!\n";
```

### Was du damit tun kannst

Eigene Zufallsereignisse, die den Seed des Spiels respektieren.

### Ersetzen

Nein. Du kannst `GameOptions::randomSeed` festlegen, um wiederholbare Spiele zu haben, nützlich in Tests.

### Von der Bibliothek benutzt in

Pokémon-Factory, Kampf-Engine, KI, Begegnungen, Pension, Erkundung.

## ISaveService: `saveService()`

### Methoden

| Methode | Tut | Führt das Event aus |
|---|---|---|
| `save(state, file)` | schreibt das Spiel | nein |
| `saveGame(state, file)` | wie oben | `game_saved` |
| `loadState(file)` | liest das Spiel wieder ein | `game_loaded` |
| `serialize`, `deserializeState` | dasselbe auf einem String | `game_loaded` beim Lesen |
| `describe(file)` | eine Zusammenfassung `SaveSummary`, ohne zu laden | nein |
| `save(player, file)`, `load`, `serialize(player)`, `deserialize` | nur der Spieler, ohne Uhr und Einstellungen | nein |

Die Fehler sind `SaveError`.

### Deklaration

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

### Beispiel

```cpp
game.saveService().saveGame(state, "save.json");
GameState loaded = game.saveService().loadState("save.json");

std::string text = game.saveService().serialize(state);
SaveSummary summary = game.saveService().describe("save.json");
std::cout << summary.playerName << " " << summary.badges << "\n";
```

### Was du damit tun kannst

Automatisches Speichern, Speichern in der Cloud (mit dem String), Vorschau im Hauptmenü.

### Ersetzen

Das Format nicht. Um woanders zu schreiben (Cloud, Datenbank, Verschlüsselung), benutze `serialize` und `deserializeState` und kümmere dich selbst um den Transport. Für eigene Daten benutze `state.setSetting`.

### Von der Bibliothek benutzt in

`saveSlots()`.

## ISaveSlotService: `saveSlots(Ordner)`

### Methoden

| Methode | Tut |
|---|---|
| `list()` | die Slots, vom neuesten an, auch die beschädigten (`valid == false`) |
| `save(slot, state)`, `load(slot)` | schreibt und liest |
| `exists(slot)`, `remove(slot)`, `path(slot)`, `directory()` | Verwaltung |

Der Name eines Slots hat höchstens 32 Zeichen: Buchstaben, Ziffern, `_` und `-`. Das `save` der Slots führt `game_saved` **nicht** aus. `load` führt `game_loaded` aus.

### Deklaration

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

### Beispiel

```cpp
auto slots = game.saveSlots("saves");
slots->save("slot-1", state);
for (const SaveSlotInfo& info : slots->list())
    std::cout << info.slot << (info.valid ? "" : " (beschädigt)") << "\n";
```

### Ersetzen

Ja, leicht: Es ist ein Objekt von dir, du kannst eine andere Implementierung von `ISaveSlotService` auf Basis von `serialize` schreiben.
