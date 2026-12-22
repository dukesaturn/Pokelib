# 1. Contexte, données, textes et sauvegardes

[← Référence](00-index.md)

**Dans cette page**

| Entrée | À quoi elle sert |
|---|---|
| [IGameContext](#igamecontext) | La porte d'entrée vers tous les services |
| [IDataRepository : `data()`](#idatarepository--data) | Lit ce qui est dans les JSON |
| [ILocalizationService : `localization()`](#ilocalizationservice--localization) | Textes traduits et langues |
| [IRandom : `random()`](#irandom--random) | Les nombres aléatoires de la partie |
| [ISaveService : `saveService()`](#isaveservice--saveservice) | Sauvegarde et recharge la partie |
| [ISaveSlotService : `saveSlots(dossier)`](#isaveslotservice--saveslotsdossier) | Plusieurs sauvegardes dans un dossier |

## IGameContext

C'est la porte d'entrée. Tu le crées avec `createGameContext()` et tu lui demandes les services. Il doit vivre plus longtemps que tout ce que tu as obtenu de lui.

### Méthodes

| Méthode | Renvoie |
|---|---|
| `newGame(id, nom)` | un nouveau `GameState`, après l'événement `new_game` |
| `saveSlots(dossier)` | un nouvel `ISaveSlotService`, à toi |
| toutes les autres | une référence au service |

### Déclaration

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

### Remplacer

Non. L'interface est publique, mais la bibliothèque utilise toujours son propre contexte.

## IDataRepository : `data()`

Lit tout ce qui est dans les JSON.

### Méthodes

| Contenu | Liste | Cherche (peut ne pas trouver) | Prends (erreur s'il manque) |
|---|---|---|---|
| natures | `natures()` | `findNature` | `nature` |
| courbes de croissance | `growthRates()` | `findGrowthRate` | `growthRate` |
| capacités | `allMoves()` | `findMove` | `move` |
| talents | `allAbilities()` | `findAbility` | `ability` |
| objets | `allItems()` | `findItem` | `item` |
| espèces | `allSpecies()` | `findSpecies`, `findSpeciesByDex` | `species` |
| dresseurs | `allTrainers()` | `findTrainer` | `trainer` |
| bâtiments | `allBuildings()` | `findBuilding` | `building` |
| cartes | `allMaps()` | `findMap` | `map` |
| quêtes | `allQuests()` | `findQuest` | `quest` |
| boutiques | `allShops()` | `findShop` | `shop` |

Il y a ensuite `types()`, `newGameConfig()`, `worldConfig()`, `gameConfig()`, `battleConfig()` et `isKnownFlag(flag)`.

### Déclaration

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

### Exemple

```cpp
for (const SpeciesData& species : game.data().allSpecies())
    std::cout << species.dexNumber << " " << species.id << "\n";

const TypeChart& chart = game.data().types();
float multiplier = chart.effectiveness("water", "fire");

if (auto move = game.data().findMove("tackle"))
    std::cout << move->get().power << "\n";
```

### Ce que tu peux en faire

- Un Pokédex complet avec statistiques et capacités.
- Un écran qui explique un objet ou une capacité.
- Savoir dans quelles cartes vit une espèce, à partir de `species.encounters`.
- Un tableau des types.

### Remplacer

Non. Tu changes les données avec `GameOptions::dataOverrideDirectory`. Les formats sont dans le chapitre [Tes contenus](../guide/09-your-content.md). Un JSON faux lève `DataError` au démarrage.

### Utilisé par la bibliothèque dans

Presque tous les services.

## ILocalizationService : `localization()`

### Méthodes

| Méthode | Fait |
|---|---|
| `text(clé, paramètres)` | le texte traduit, avec les `{nom}` remplacés |
| `has(clé)` | dit si la clé existe |
| `language()`, `defaultLanguage()` | langue actuelle et de secours |
| `languages()`, `languageName(id)` | pour le menu des langues |
| `setLanguage(id)` | change de langue à la volée |

Si une clé manque dans la langue actuelle, elle utilise l'anglais. Si elle manque aussi là, elle renvoie la clé elle-même.

### Déclaration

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

### Exemple

```cpp
for (const std::string& id : game.localization().languages())
    std::cout << game.localization().languageName(id) << "\n";

game.localization().setLanguage("it");
std::string name = game.localization().text("species.pikachu");
```

### Ce que tu peux en faire

Menu de langue, textes à toi dans le même fichier que ceux de la bibliothèque, noms d'espèces et de capacités.

### Remplacer

Non à l'intérieur de la bibliothèque. Tu changes les textes dans `locales/`, même seulement quelques-uns, ou tu ajoutes une langue. `describeBattleEvent` accepte cependant n'importe quel `ILocalizationService` : là tu peux passer le tien.

### Utilisé par la bibliothèque dans

`itemService()` (messages), `battleSessions()` (phrases et menus).

## IRandom : `random()`

### Méthodes

| Méthode | Fait |
|---|---|
| `nextInt(min, max)` | un entier, bornes comprises |
| `chance(pourcentage)` | vrai avec cette probabilité |
| `nextDouble()` | entre 0 et 1 |

### Déclaration

```cpp
class IRandom {
public:
    int nextInt(int minInclusive, int maxInclusive);
    bool chance(int percent);
    double nextDouble();
};
```

### Exemple

```cpp
if (game.random().chance(10))
    std::cout << "Événement rare !\n";
```

### Ce que tu peux en faire

Des événements aléatoires à toi qui respectent le seed de la partie.

### Remplacer

Non. Tu peux fixer `GameOptions::randomSeed` pour avoir des parties reproductibles, utile dans les tests.

### Utilisé par la bibliothèque dans

Fabrique de Pokémon, moteur de combat, IA, rencontres, pension, exploration.

## ISaveService : `saveService()`

### Méthodes

| Méthode | Fait | Exécute l'événement |
|---|---|---|
| `save(state, file)` | écrit la partie | non |
| `saveGame(state, file)` | comme ci-dessus | `game_saved` |
| `loadState(file)` | relit la partie | `game_loaded` |
| `serialize`, `deserializeState` | la même chose sur une chaîne | `game_loaded` en lecture |
| `describe(file)` | un résumé `SaveSummary` sans charger | non |
| `save(player, file)`, `load`, `serialize(player)`, `deserialize` | seulement le joueur, sans horloge ni réglages | non |

Les erreurs sont des `SaveError`.

### Déclaration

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

### Exemple

```cpp
game.saveService().saveGame(state, "save.json");
GameState loaded = game.saveService().loadState("save.json");

std::string text = game.saveService().serialize(state);
SaveSummary summary = game.saveService().describe("save.json");
std::cout << summary.playerName << " " << summary.badges << "\n";
```

### Ce que tu peux en faire

Sauvegarde automatique, sauvegarde dans le cloud (avec la chaîne), aperçu dans le menu principal.

### Remplacer

Le format non. Pour écrire ailleurs (cloud, base de données, chiffrement), utilise `serialize` et `deserializeState` et gère toi-même le transport. Pour des données à toi, utilise `state.setSetting`.

### Utilisé par la bibliothèque dans

`saveSlots()`.

## ISaveSlotService : `saveSlots(dossier)`

### Méthodes

| Méthode | Fait |
|---|---|
| `list()` | les slots, du plus récent, même les abîmés (`valid == false`) |
| `save(slot, state)`, `load(slot)` | écrit et lit |
| `exists(slot)`, `remove(slot)`, `path(slot)`, `directory()` | gestion |

Le nom d'un slot fait au maximum 32 caractères : lettres, chiffres, `_` et `-`. Le `save` des slots n'exécute **pas** `game_saved`. `load` exécute `game_loaded`.

### Déclaration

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

### Exemple

```cpp
auto slots = game.saveSlots("saves");
slots->save("slot-1", state);
for (const SaveSlotInfo& info : slots->list())
    std::cout << info.slot << (info.valid ? "" : " (abîmé)") << "\n";
```

### Remplacer

Oui, facilement : c'est un objet à toi, tu peux écrire une autre implémentation d'`ISaveSlotService` au-dessus de `serialize`.
