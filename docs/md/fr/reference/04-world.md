# 4. Monde

[← Référence](00-index.md)

Chapitres du guide : [Le monde](../guide/10-world.md), [La boucle de jeu](../guide/12-game-loop.md).

**Dans cette page**

| Entrée | À quoi elle sert |
|---|---|
| [IExplorationService : `exploration()`](#iexplorationservice--exploration) | Une touche appuyée, un appel |
| [IWorldService : `world()`](#iworldservice--world) | Position, cases, bâtiments et Vol |
| [IEncounterService : `encounters()`](#iencounterservice--encounters) | Pokémon sauvages, pêche et repousses |
| [IInteractionService : `interactions()`](#iinteractionservice--interactions) | Parler et ramasser |
| [IClockService : `clock()`](#iclockservice--clock) | L'heure de jeu |
| [ITimeOfDayService : `timeOfDay()`](#itimeofdayservice--timeofday) | Les plages horaires |

## IExplorationService : `exploration()`

C'est le service de haut niveau : une touche appuyée, un appel.

### Méthodes

| Méthode | Fait |
|---|---|
| `step(state, direction)` | portes, mouvement, événements, dresseurs, rencontres |
| `confirm(state)` | la touche action : portes, dialogues, objets, événements |
| `view(player)` | une `WorldView` à dessiner |
| `flyTo(player, carte)` | Vol, avec ses événements |
| `wildBattle(player, sauvages)` | le `BattleSetup` prêt |
| `finishWild(player, issue, ennemis)` | exécute `wild_victory`, `caught` ou `fled` |

### Déclaration

```cpp
enum class StepOutcome { Blocked, NeedsMove, Moved, EnteredBuilding, LeftBuilding };

struct TriggeredEvent {
    std::string id;
    std::string textKey;
};

struct StepResult {
    StepOutcome outcome = StepOutcome::Blocked;
    std::string requiredMove;
    std::optional<TriggeredEvent> event;
    std::optional<std::string> trainerId;
    std::vector<Pokemon> wild;

    bool moved() const noexcept {
        return outcome != StepOutcome::Blocked && outcome != StepOutcome::NeedsMove;
    }

    bool wildEncounter() const noexcept {
        return !wild.empty();
    }
};

enum class ConfirmOutcome {
    Nothing,
    EnteredBuilding,
    LeftBuilding,
    Talk,
    Pickup,
    PickupToPc,
    PickupBagFull,
    Event
};

struct ConfirmResult {
    ConfirmOutcome outcome = ConfirmOutcome::Nothing;
    std::string textKey;
    std::string itemId;
    int quantity = 0;
    std::optional<TriggeredEvent> event;
};

class IExplorationService {
public:
    StepResult step(GameState& state, Direction direction) const;
    ConfirmResult confirm(GameState& state) const;

    WorldView view(const Player& player) const;
    BattleSetup wildBattle(Player& player, std::vector<Pokemon> wild) const;
    void flyTo(Player& player, std::string_view mapId) const;
    void finishWild(Player& player, BattleOutcome outcome,
                    const std::vector<Pokemon>& foes) const;
};
```

### Exemple

```cpp
StepResult result = game.exploration().step(state, Direction::Up);
if (result.outcome == StepOutcome::NeedsMove)
    std::cout << "Il faut " << result.requiredMove << "\n";
if (result.wildEncounter()) {
    auto session = game.battleSessions().wild(player, result.wild);
}
if (result.trainerId) {
    auto session = game.battleSessions().trainer(player, *result.trainerId);
}
WorldView view = game.exploration().view(player);
```

### Ce que tu peux en faire

Tout le cycle d'une aventure, en 2D ou 3D.

### Remplacer

Si l'ordre des règles ne te plaît pas, écris ta propre boucle en utilisant `world()`, `events()`, `trainerEncounters()` et `encounters()`. Sache que de cette façon `map_enter`, `talk`, `step_taken` et similaires ne partent pas tout seuls : tu les exécutes toi avec `events().run`.

### Utilisé par la bibliothèque dans

Personne. Une enveloppe suffit.

## IWorldService : `world()`

C'est le bas niveau : position et cases, sans événements.

### Méthodes

| Méthode | Fait |
|---|---|
| `currentMap`, `currentBuilding`, `tileAt` | où tu es |
| `check(player, direction)` | ce qui se passerait |
| `move(player, direction)` | bouge |
| `canDestroy`, `destroy` | Coupe, Éclate-Roc |
| `flyDestinations`, `canFly`, `flyTo` | Vol |
| `canEnter`, `enter`, `canLeave`, `leave` | bâtiments |
| `markVisited(player, carte)` | note la carte comme visitée (utile pour Vol) : c'est l'événement `map_enter` qui le fait |
| `turn(player, direction)` | tourne le joueur : le font `building_enter`, `building_exit` et `fly_to` |
| `locationExists(player)`, `moveToStart(player)` | la carte sauvegardée existe-t-elle encore ? et remets-le au début : les utilise `game_loaded` |

`MoveCheck` dit `Moved`, `Warped`, `Blocked` ou `NeedsMove`. Pendant une scène tout est bloqué.

### Déclaration

```cpp
enum class MoveOutcome { Moved, Warped, Blocked, NeedsMove };

struct MoveCheck {
    MoveOutcome outcome = MoveOutcome::Blocked;
    std::string requiredMove;
    std::string usedMove;

    bool allowed() const noexcept {
        return outcome == MoveOutcome::Moved || outcome == MoveOutcome::Warped;
    }
};

class IWorldService {
public:
    const MapData& currentMap(const Player& player) const;
    OptionalRef<const BuildingData> currentBuilding(const Player& player) const;
    const TileData& tileAt(const Player& player, Position position) const;

    MoveCheck check(const Player& player, Direction direction) const;
    MoveCheck move(Player& player, Direction direction) const;

    bool canDestroy(const Player& player, Direction direction) const;
    void destroy(Player& player, Direction direction) const;

    MoveCheck check(const Player& player) const;
    bool canDestroy(const Player& player) const;
    void destroy(Player& player) const;

    std::vector<std::string> flyDestinations(const Player& player) const;
    bool canFly(const Player& player) const;
    void flyTo(Player& player, std::string_view mapId) const;
    void markVisited(Player& player, std::string_view mapId) const;
    void turn(Player& player, Direction direction) const;
    bool locationExists(const Player& player) const;
    void moveToStart(Player& player) const;

    bool canEnter(const Player& player) const;
    void enter(Player& player) const;

    bool canLeave(const Player& player) const;
    void leave(Player& player) const;
};
```

### Exemple

```cpp
if (game.world().canDestroy(player))
    game.world().destroy(player);
if (game.world().check(player, Direction::Left).allowed())
    game.world().move(player, Direction::Left);
```

### Ce que tu peux en faire

Mini-carte, parcours automatiques, curseur qui montre où l'on peut aller.

### Remplacer

Non. Cases, cartes et points de Vol sont dans les JSON.

### Utilisé par la bibliothèque dans

Événements, interactions, exploration, rencontres, boutiques, Centre, dresseurs.

## IEncounterService : `encounters()`

### Méthodes

| Méthode | Fait |
|---|---|
| `table(carte, type, heure)` | qui on peut rencontrer, avec poids |
| `roll(carte, type, heure)` | en tire un |
| `onStep(state)` | le tirage à chaque pas : case, talent, repousse |
| `canFish`, `fish` | pêche |
| `useRepel(player, objet)` | repousse |

### Déclaration

```cpp
struct EncounterEntry {
    std::string speciesId;
    int minLevel = 1;
    int maxLevel = 1;
    int weight = 1;
};

class IEncounterService {
public:
    std::vector<EncounterEntry> table(std::string_view mapId, std::string_view kind,
                                      int hour) const;

    std::optional<Pokemon> roll(std::string_view mapId, std::string_view kind, int hour) const;

    std::optional<Pokemon> onStep(Player& player, int hour) const;
    std::optional<Pokemon> onStep(GameState& state) const;

    bool canFish(const Player& player, std::string_view rodItemId) const;
    std::optional<Pokemon> fish(Player& player, std::string_view rodItemId, int hour) const;
    std::optional<Pokemon> fish(GameState& state, std::string_view rodItemId) const;

    bool useRepel(Player& player, std::string_view itemId) const;
};
```

### Exemple

```cpp
for (const EncounterEntry& entry : game.encounters().table("route_1", "grass", 12))
    std::cout << entry.speciesId << " " << entry.weight << "\n";
if (game.encounters().canFish(player, "old_rod")) {
    auto hooked = game.encounters().fish(state, "old_rod");
}
```

### Ce que tu peux en faire

Page habitat du Pokédex, herbe qui bruisse, rencontres forcées.

### Remplacer

Non. Qui apparaît et où se décide dans `encounters` dans les JSON des espèces. La probabilité dans les cases de `config/world.json`.

### Utilisé par la bibliothèque dans

Exploration.

## IInteractionService : `interactions()`

`interact(player, direction)` regarde la case devant : parle, ramasse ou trouve un événement. Positionne les drapeaux et, pour un objet par terre, fait partir l'événement `item_found`, qui le met dans le sac ou, s'il est plein, dans le PC (`InteractionKind::PickupToPc`). S'il ne rentre nulle part (`PickupBagFull`), il reste sur la carte. Renvoie l'id de l'événement mais **ne l'exécute pas** : c'est `exploration().confirm` qui le fait.

### Déclaration

```cpp
class IInteractionService {
public:
    InteractionResult interact(Player& player, Direction direction) const;
    InteractionResult interact(Player& player) const;
};
```

### Exemple

```cpp
InteractionResult found = game.interactions().interact(player);
if (found.kind == InteractionKind::Talk)
    std::cout << game.localization().text(found.textKey) << "\n";
```

### Remplacer

Non. Personnages et objets sont dans les JSON des cartes.

### Utilisé par la bibliothèque dans

Exploration.

## IClockService : `clock()`

### Méthodes

| Méthode | Fait |
|---|---|
| `day`, `hour`, `minute`, `period` | lisent l'heure de jeu |
| `advance(state, secondesRéelles)` | fait passer le temps, compte le temps de jeu |
| `skipMinutes(state, minutes)` | saute en avant |
| `setTime(state, heure, minute)` | règle l'heure |

Exécute `time_of_day_changed`. L'horloge n'avance que si c'est toi qui l'appelles.

### Déclaration

```cpp
class IClockService {
public:
    int day(const GameState& state) const;
    int hour(const GameState& state) const;
    int minute(const GameState& state) const;
    const TimePeriod& period(const GameState& state) const;

    void advance(GameState& state, int realSeconds) const;
    void skipMinutes(GameState& state, int gameMinutes) const;
    void setTime(GameState& state, int hour, int minute = 0) const;
};
```

### Exemple

```cpp
game.clock().advance(state, 1);
game.clock().setTime(state, 22);
std::cout << game.clock().period(state).id << "\n";
```

### Ce que tu peux en faire

Lumière du jour, dormir, événements nocturnes.

### Remplacer

Vitesse et heure initiale dans `config/world.json`. Tu peux utiliser l'heure de l'ordinateur en appelant `setTime`.

### Utilisé par la bibliothèque dans

Rencontres, exploration.

## ITimeOfDayService : `timeOfDay()`

`periods()`, `periodAt(heure)`, `matches(idPlages, heure)`.

### Déclaration

```cpp
class ITimeOfDayService {
public:
    const std::vector<TimePeriod>& periods() const;
    const TimePeriod& periodAt(int hour) const;
    bool matches(const std::vector<std::string>& periodIds, int hour) const;
};
```

### Exemple

```cpp
const TimePeriod& now = game.timeOfDay().periodAt(21);
std::cout << now.id << "\n";
```

### Remplacer

Les plages sont dans `config/world.json`.

### Utilisé par la bibliothèque dans

Horloge, rencontres.
