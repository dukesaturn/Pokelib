# 4. Mundo

[← Referencia](00-index.md)

Capítulos de la guía: [El mundo](../guide/10-world.md), [El bucle de juego](../guide/12-game-loop.md).

**En esta página**

| Entrada | Para qué sirve |
|---|---|
| [IExplorationService: `exploration()`](#iexplorationservice-exploration) | Una tecla pulsada, una llamada |
| [IWorldService: `world()`](#iworldservice-world) | Posición, casillas, edificios y Vuelo |
| [IEncounterService: `encounters()`](#iencounterservice-encounters) | Pokémon salvajes, pesca y repelentes |
| [IInteractionService: `interactions()`](#iinteractionservice-interactions) | Hablar y recoger |
| [IClockService: `clock()`](#iclockservice-clock) | La hora de juego |
| [ITimeOfDayService: `timeOfDay()`](#itimeofdayservice-timeofday) | Las franjas horarias |

## IExplorationService: `exploration()`

Es el servicio de alto nivel: una tecla pulsada, una llamada.

### Métodos

| Método | Hace |
|---|---|
| `step(state, dirección)` | puertas, movimiento, eventos, entrenadores, encuentros |
| `confirm(state)` | la tecla de acción: puertas, diálogos, objetos, eventos |
| `view(player)` | una `WorldView` que dibujar |
| `flyTo(player, mapa)` | Vuelo, con sus eventos |
| `wildBattle(player, salvajes)` | el `BattleSetup` listo |
| `finishWild(player, resultado, enemigos)` | ejecuta `wild_victory`, `caught` o `fled` |

### Declaración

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

### Ejemplo

```cpp
StepResult result = game.exploration().step(state, Direction::Up);
if (result.outcome == StepOutcome::NeedsMove)
    std::cout << "Hace falta " << result.requiredMove << "\n";
if (result.wildEncounter()) {
    auto session = game.battleSessions().wild(player, result.wild);
}
if (result.trainerId) {
    auto session = game.battleSessions().trainer(player, *result.trainerId);
}
WorldView view = game.exploration().view(player);
```

### Qué puedes hacer

Todo el bucle de una aventura, en 2D o 3D.

### Sustituir

Si el orden de las reglas no te gusta, escribe tu propio bucle usando `world()`, `events()`, `trainerEncounters()` y `encounters()`. Ten en cuenta que así `map_enter`, `talk`, `step_taken` y similares no se lanzan solos: los ejecutas tú con `events().run`.

### Usado por la biblioteca en

Nadie. Un envoltorio basta.

## IWorldService: `world()`

Es el nivel bajo: posición y casillas, sin eventos.

### Métodos

| Método | Hace |
|---|---|
| `currentMap`, `currentBuilding`, `tileAt` | dónde estás |
| `check(player, dirección)` | qué ocurriría |
| `move(player, dirección)` | se mueve |
| `canDestroy`, `destroy` | Corte, Rompe Rocas |
| `flyDestinations`, `canFly`, `flyTo` | Vuelo |
| `canEnter`, `enter`, `canLeave`, `leave` | edificios |
| `markVisited(player, mapa)` | marca el mapa como visitado (útil para Vuelo): lo hace el evento `map_enter` |
| `turn(player, dirección)` | gira al jugador: lo hacen `building_enter`, `building_exit` y `fly_to` |
| `locationExists(player)`, `moveToStart(player)` | ¿el mapa guardado sigue existiendo? y devuélvelo al inicio: los usa `game_loaded` |

`MoveCheck` dice `Moved`, `Warped`, `Blocked` o `NeedsMove`. Durante una escena todo está bloqueado.

### Declaración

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

### Ejemplo

```cpp
if (game.world().canDestroy(player))
    game.world().destroy(player);
if (game.world().check(player, Direction::Left).allowed())
    game.world().move(player, Direction::Left);
```

### Qué puedes hacer

Minimapa, rutas automáticas, cursor que muestra adónde se puede ir.

### Sustituir

No. Casillas, mapas y puntos de Vuelo están en los JSON.

### Usado por la biblioteca en

Eventos, interacciones, exploración, encuentros, tiendas, Centro, entrenadores.

## IEncounterService: `encounters()`

### Métodos

| Método | Hace |
|---|---|
| `table(mapa, tipo, hora)` | quién se puede encontrar, con pesos |
| `roll(mapa, tipo, hora)` | extrae uno |
| `onStep(state)` | la tirada en cada paso: casilla, habilidad, repelente |
| `canFish`, `fish` | pesca |
| `useRepel(player, objeto)` | repelente |

### Declaración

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

### Ejemplo

```cpp
for (const EncounterEntry& entry : game.encounters().table("route_1", "grass", 12))
    std::cout << entry.speciesId << " " << entry.weight << "\n";
if (game.encounters().canFish(player, "old_rod")) {
    auto hooked = game.encounters().fish(state, "old_rod");
}
```

### Qué puedes hacer

Página de hábitat de la Pokédex, hierba que susurra, encuentros forzados.

### Sustituir

No. Quién aparece y dónde se decide en `encounters` en los JSON de las especies. La probabilidad en las casillas de `config/world.json`.

### Usado por la biblioteca en

Exploración.

## IInteractionService: `interactions()`

`interact(player, dirección)` mira la casilla de delante: habla, recoge o encuentra un evento. Establece los flags y, para un objeto del suelo, lanza el evento `item_found`, que lo mete en la mochila o, si está llena, en el PC (`InteractionKind::PickupToPc`). Si no cabe en ningún sitio (`PickupBagFull`) se queda en el mapa. Devuelve el id del evento pero **no lo ejecuta**: lo hace `exploration().confirm`.

### Declaración

```cpp
class IInteractionService {
public:
    InteractionResult interact(Player& player, Direction direction) const;
    InteractionResult interact(Player& player) const;
};
```

### Ejemplo

```cpp
InteractionResult found = game.interactions().interact(player);
if (found.kind == InteractionKind::Talk)
    std::cout << game.localization().text(found.textKey) << "\n";
```

### Sustituir

No. Personas y objetos están en los JSON de los mapas.

### Usado por la biblioteca en

Exploración.

## IClockService: `clock()`

### Métodos

| Método | Hace |
|---|---|
| `day`, `hour`, `minute`, `period` | leen la hora de juego |
| `advance(state, segundosReales)` | pasa el tiempo, cuenta el tiempo de juego |
| `skipMinutes(state, minutos)` | salta hacia delante |
| `setTime(state, hora, minuto)` | fija la hora |

Ejecuta `time_of_day_changed`. El reloj avanza solo si lo llamas tú.

### Declaración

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

### Ejemplo

```cpp
game.clock().advance(state, 1);
game.clock().setTime(state, 22);
std::cout << game.clock().period(state).id << "\n";
```

### Qué puedes hacer

Luz del día, dormir, eventos nocturnos.

### Sustituir

Velocidad y hora inicial en `config/world.json`. Puedes usar la hora del ordenador llamando a `setTime`.

### Usado por la biblioteca en

Encuentros, exploración.

## ITimeOfDayService: `timeOfDay()`

`periods()`, `periodAt(hora)`, `matches(idsFranjas, hora)`.

### Declaración

```cpp
class ITimeOfDayService {
public:
    const std::vector<TimePeriod>& periods() const;
    const TimePeriod& periodAt(int hour) const;
    bool matches(const std::vector<std::string>& periodIds, int hour) const;
};
```

### Ejemplo

```cpp
const TimePeriod& now = game.timeOfDay().periodAt(21);
std::cout << now.id << "\n";
```

### Sustituir

Las franjas están en `config/world.json`.

### Usado por la biblioteca en

Reloj, encuentros.
