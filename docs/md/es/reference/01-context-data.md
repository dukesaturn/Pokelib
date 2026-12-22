# 1. Contexto, datos, textos y guardados

[← Referencia](00-index.md)

**En esta página**

| Entrada | Para qué sirve |
|---|---|
| [IGameContext](#igamecontext) | La puerta de entrada a todos los servicios |
| [IDataRepository: `data()`](#idatarepository-data) | Lee lo que hay en los JSON |
| [ILocalizationService: `localization()`](#ilocalizationservice-localization) | Textos traducidos e idiomas |
| [IRandom: `random()`](#irandom-random) | Los números aleatorios de la partida |
| [ISaveService: `saveService()`](#isaveservice-saveservice) | Guarda y vuelve a cargar la partida |
| [ISaveSlotService: `saveSlots(carpeta)`](#isaveslotservice-saveslotscarpeta) | Varios guardados en una carpeta |

## IGameContext

Es la puerta de entrada. Lo creas con `createGameContext()` y le pides los servicios. Debe vivir más que todo lo que hayas obtenido de él.

### Métodos

| Método | Devuelve |
|---|---|
| `newGame(id, nombre)` | un `GameState` nuevo, después del evento `new_game` |
| `saveSlots(carpeta)` | un nuevo `ISaveSlotService`, tuyo |
| todos los demás | una referencia al servicio |

### Declaración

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

### Sustituir

No. La interfaz es pública, pero la biblioteca usa siempre su propio contexto.

## IDataRepository: `data()`

Lee todo lo que hay en los JSON.

### Métodos

| Contenido | Lista | Busca (puede no encontrar) | Toma (error si falta) |
|---|---|---|---|
| naturalezas | `natures()` | `findNature` | `nature` |
| curvas de crecimiento | `growthRates()` | `findGrowthRate` | `growthRate` |
| movimientos | `allMoves()` | `findMove` | `move` |
| habilidades | `allAbilities()` | `findAbility` | `ability` |
| objetos | `allItems()` | `findItem` | `item` |
| especies | `allSpecies()` | `findSpecies`, `findSpeciesByDex` | `species` |
| entrenadores | `allTrainers()` | `findTrainer` | `trainer` |
| edificios | `allBuildings()` | `findBuilding` | `building` |
| mapas | `allMaps()` | `findMap` | `map` |
| misiones | `allQuests()` | `findQuest` | `quest` |
| tiendas | `allShops()` | `findShop` | `shop` |

Además están `types()`, `newGameConfig()`, `worldConfig()`, `gameConfig()`, `battleConfig()` e `isKnownFlag(flag)`.

### Declaración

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

### Ejemplo

```cpp
for (const SpeciesData& species : game.data().allSpecies())
    std::cout << species.dexNumber << " " << species.id << "\n";

const TypeChart& chart = game.data().types();
float multiplier = chart.effectiveness("water", "fire");

if (auto move = game.data().findMove("tackle"))
    std::cout << move->get().power << "\n";
```

### Qué puedes hacer

- Una Pokédex completa con estadísticas y movimientos.
- Una pantalla que explique un objeto o un movimiento.
- Saber en qué mapas vive una especie, a partir de `species.encounters`.
- Una tabla de tipos.

### Sustituir

No. Cambias los datos con `GameOptions::dataOverrideDirectory`. Los formatos están en el capítulo [Tus contenidos](../guide/09-your-content.md). Un JSON incorrecto lanza `DataError` al arrancar.

### Usado por la biblioteca en

Casi todos los servicios.

## ILocalizationService: `localization()`

### Métodos

| Método | Hace |
|---|---|
| `text(clave, parámetros)` | el texto traducido, con los `{nombre}` sustituidos |
| `has(clave)` | dice si la clave existe |
| `language()`, `defaultLanguage()` | idioma actual y de reserva |
| `languages()`, `languageName(id)` | para el menú de idiomas |
| `setLanguage(id)` | cambia de idioma al vuelo |

Si falta una clave en el idioma actual usa el inglés. Si falta también allí devuelve la propia clave.

### Declaración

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

### Ejemplo

```cpp
for (const std::string& id : game.localization().languages())
    std::cout << game.localization().languageName(id) << "\n";

game.localization().setLanguage("it");
std::string name = game.localization().text("species.pikachu");
```

### Qué puedes hacer

Menú de idioma, textos tuyos en el mismo archivo que los de la biblioteca, nombres de especies y movimientos.

### Sustituir

No dentro de la biblioteca. Cambias los textos en `locales/`, aunque sean solo algunos, o añades un idioma. `describeBattleEvent` acepta sin embargo cualquier `ILocalizationService`: ahí puedes pasar el tuyo.

### Usado por la biblioteca en

`itemService()` (mensajes), `battleSessions()` (frases y menús).

## IRandom: `random()`

### Métodos

| Método | Hace |
|---|---|
| `nextInt(min, max)` | un entero, extremos incluidos |
| `chance(porcentaje)` | verdadero con esa probabilidad |
| `nextDouble()` | entre 0 y 1 |

### Declaración

```cpp
class IRandom {
public:
    int nextInt(int minInclusive, int maxInclusive);
    bool chance(int percent);
    double nextDouble();
};
```

### Ejemplo

```cpp
if (game.random().chance(10))
    std::cout << "¡Evento raro!\n";
```

### Qué puedes hacer

Eventos aleatorios tuyos que respeten el seed de la partida.

### Sustituir

No. Puedes fijar `GameOptions::randomSeed` para tener partidas repetibles, útil en los tests.

### Usado por la biblioteca en

Fábrica de Pokémon, motor de combate, IA, encuentros, guardería, exploración.

## ISaveService: `saveService()`

### Métodos

| Método | Hace | Ejecuta el evento |
|---|---|---|
| `save(state, file)` | escribe la partida | no |
| `saveGame(state, file)` | igual que el anterior | `game_saved` |
| `loadState(file)` | vuelve a leer la partida | `game_loaded` |
| `serialize`, `deserializeState` | lo mismo sobre una cadena | `game_loaded` al leer |
| `describe(file)` | un resumen `SaveSummary` sin cargar | no |
| `save(player, file)`, `load`, `serialize(player)`, `deserialize` | solo el jugador, sin reloj ni ajustes | no |

Los errores son `SaveError`.

### Declaración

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

### Ejemplo

```cpp
game.saveService().saveGame(state, "save.json");
GameState loaded = game.saveService().loadState("save.json");

std::string text = game.saveService().serialize(state);
SaveSummary summary = game.saveService().describe("save.json");
std::cout << summary.playerName << " " << summary.badges << "\n";
```

### Qué puedes hacer

Guardado automático, guardado en la nube (con la cadena), vista previa en el menú principal.

### Sustituir

El formato no. Para escribir en otro sitio (nube, base de datos, cifrado) usa `serialize` y `deserializeState` y gestiona tú el transporte. Para datos tuyos usa `state.setSetting`.

### Usado por la biblioteca en

`saveSlots()`.

## ISaveSlotService: `saveSlots(carpeta)`

### Métodos

| Método | Hace |
|---|---|
| `list()` | los slots, del más reciente, también los estropeados (`valid == false`) |
| `save(slot, state)`, `load(slot)` | escribe y lee |
| `exists(slot)`, `remove(slot)`, `path(slot)`, `directory()` | gestión |

El nombre de un slot tiene como máximo 32 caracteres: letras, cifras, `_` y `-`. El `save` de los slots **no** ejecuta `game_saved`. `load` ejecuta `game_loaded`.

### Declaración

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

### Ejemplo

```cpp
auto slots = game.saveSlots("saves");
slots->save("slot-1", state);
for (const SaveSlotInfo& info : slots->list())
    std::cout << info.slot << (info.valid ? "" : " (estropeado)") << "\n";
```

### Sustituir

Sí, fácilmente: es un objeto tuyo, puedes escribir otra implementación de `ISaveSlotService` sobre `serialize`.
