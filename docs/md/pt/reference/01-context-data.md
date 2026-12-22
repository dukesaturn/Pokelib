# 1. Contexto, dados, textos e salvamentos

[← Referência](00-index.md)

**Nesta página**

| Item | Para que serve |
|---|---|
| [IGameContext](#igamecontext) | A porta de entrada para todos os serviços |
| [IDataRepository: `data()`](#idatarepository-data) | Lê o que está nos JSONs |
| [ILocalizationService: `localization()`](#ilocalizationservice-localization) | Textos traduzidos e idiomas |
| [IRandom: `random()`](#irandom-random) | Os números aleatórios da partida |
| [ISaveService: `saveService()`](#isaveservice-saveservice) | Salva e recarrega a partida |
| [ISaveSlotService: `saveSlots(pasta)`](#isaveslotservice-saveslotspasta) | Vários salvamentos em uma pasta |

## IGameContext

É a porta de entrada. Você o cria com `createGameContext()` e pede os serviços a ele. Ele precisa viver mais que tudo o que você obteve dele.

### Métodos

| Método | Retorna |
|---|---|
| `newGame(id, nome)` | um `GameState` novo, depois do evento `new_game` |
| `saveSlots(pasta)` | um novo `ISaveSlotService`, seu |
| todos os outros | uma referência ao serviço |

### Declaração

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

### Substituir

Não. A interface é pública, mas a biblioteca sempre usa o próprio contexto.

## IDataRepository: `data()`

Lê tudo o que está nos JSONs.

### Métodos

| Conteúdo | Lista | Busca (pode não encontrar) | Pega (erro se faltar) |
|---|---|---|---|
| naturezas | `natures()` | `findNature` | `nature` |
| curvas de crescimento | `growthRates()` | `findGrowthRate` | `growthRate` |
| golpes | `allMoves()` | `findMove` | `move` |
| habilidades | `allAbilities()` | `findAbility` | `ability` |
| itens | `allItems()` | `findItem` | `item` |
| espécies | `allSpecies()` | `findSpecies`, `findSpeciesByDex` | `species` |
| treinadores | `allTrainers()` | `findTrainer` | `trainer` |
| prédios | `allBuildings()` | `findBuilding` | `building` |
| mapas | `allMaps()` | `findMap` | `map` |
| missões | `allQuests()` | `findQuest` | `quest` |
| lojas | `allShops()` | `findShop` | `shop` |

Há ainda `types()`, `newGameConfig()`, `worldConfig()`, `gameConfig()`, `battleConfig()` e `isKnownFlag(flag)`.

### Declaração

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

### Exemplo

```cpp
for (const SpeciesData& species : game.data().allSpecies())
    std::cout << species.dexNumber << " " << species.id << "\n";

const TypeChart& chart = game.data().types();
float multiplier = chart.effectiveness("water", "fire");

if (auto move = game.data().findMove("tackle"))
    std::cout << move->get().power << "\n";
```

### O que você pode fazer com ele

- Uma Pokédex completa com estatísticas e golpes.
- Uma tela que explica um item ou um golpe.
- Saber em quais mapas vive uma espécie, a partir de `species.encounters`.
- Uma tabela de tipos.

### Substituir

Não. Você muda os dados com `GameOptions::dataOverrideDirectory`. Os formatos estão no capítulo [O seu conteúdo](../guide/09-your-content.md). Um JSON errado lança `DataError` na inicialização.

### Usado pela biblioteca por

Quase todos os serviços.

## ILocalizationService: `localization()`

### Métodos

| Método | Faz |
|---|---|
| `text(chave, parametros)` | o texto traduzido, com `{nome}` substituídos |
| `has(chave)` | diz se a chave existe |
| `language()`, `defaultLanguage()` | idioma atual e de reserva |
| `languages()`, `languageName(id)` | para o menu de idiomas |
| `setLanguage(id)` | troca de idioma na hora |

Se uma chave faltar no idioma atual, usa o inglês. Se faltar lá também, retorna a própria chave.

### Declaração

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

### Exemplo

```cpp
for (const std::string& id : game.localization().languages())
    std::cout << game.localization().languageName(id) << "\n";

game.localization().setLanguage("it");
std::string name = game.localization().text("species.pikachu");
```

### O que você pode fazer com ele

Menu de idiomas, textos seus no mesmo arquivo dos da biblioteca, nomes de espécies e golpes.

### Substituir

Dentro da biblioteca, não. Você muda os textos em `locales/`, mesmo só alguns, ou adiciona um idioma. Mas `describeBattleEvent` aceita qualquer `ILocalizationService`: ali você pode passar o seu.

### Usado pela biblioteca por

`itemService()` (mensagens), `battleSessions()` (frases e menus).

## IRandom: `random()`

### Métodos

| Método | Faz |
|---|---|
| `nextInt(min, max)` | um inteiro, extremos incluídos |
| `chance(porcentagem)` | verdadeiro com essa probabilidade |
| `nextDouble()` | entre 0 e 1 |

### Declaração

```cpp
class IRandom {
public:
    int nextInt(int minInclusive, int maxInclusive);
    bool chance(int percent);
    double nextDouble();
};
```

### Exemplo

```cpp
if (game.random().chance(10))
    std::cout << "Evento raro!\n";
```

### O que você pode fazer com ele

Eventos aleatórios seus que respeitam a seed da partida.

### Substituir

Não. Você pode fixar `GameOptions::randomSeed` para ter partidas reproduzíveis, útil nos testes.

### Usado pela biblioteca por

Fábrica de Pokémon, motor de batalha, IA, encontros, creche, exploração.

## ISaveService: `saveService()`

### Métodos

| Método | Faz | Executa o evento |
|---|---|---|
| `save(state, file)` | grava a partida | não |
| `saveGame(state, file)` | como acima | `game_saved` |
| `loadState(file)` | relê a partida | `game_loaded` |
| `serialize`, `deserializeState` | o mesmo sobre uma string | `game_loaded` na leitura |
| `describe(file)` | um resumo `SaveSummary` sem carregar | não |
| `save(player, file)`, `load`, `serialize(player)`, `deserialize` | só o jogador, sem relógio nem configurações | não |

Os erros são `SaveError`.

### Declaração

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

### Exemplo

```cpp
game.saveService().saveGame(state, "save.json");
GameState loaded = game.saveService().loadState("save.json");

std::string text = game.saveService().serialize(state);
SaveSummary summary = game.saveService().describe("save.json");
std::cout << summary.playerName << " " << summary.badges << "\n";
```

### O que você pode fazer com ele

Salvamento automático, salvamento na nuvem (com a string), prévia no menu principal.

### Substituir

O formato, não. Para gravar em outro lugar (nuvem, banco de dados, criptografia), use `serialize` e `deserializeState` e cuide você do transporte. Para dados seus, use `state.setSetting`.

### Usado pela biblioteca por

`saveSlots()`.

## ISaveSlotService: `saveSlots(pasta)`

### Métodos

| Método | Faz |
|---|---|
| `list()` | os slots, do mais recente, inclusive os corrompidos (`valid == false`) |
| `save(slot, state)`, `load(slot)` | grava e lê |
| `exists(slot)`, `remove(slot)`, `path(slot)`, `directory()` | gerenciamento |

O nome de um slot tem no máximo 32 caracteres: letras, dígitos, `_` e `-`. O `save` dos slots **não** executa `game_saved`. `load` executa `game_loaded`.

### Declaração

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

### Exemplo

```cpp
auto slots = game.saveSlots("saves");
slots->save("slot-1", state);
for (const SaveSlotInfo& info : slots->list())
    std::cout << info.slot << (info.valid ? "" : " (corrompido)") << "\n";
```

### Substituir

Sim, facilmente: é um objeto seu, você pode escrever outra implementação de `ISaveSlotService` sobre `serialize`.
