# 4. World

[Italiano](../../it/reference/04-world.md) · [← Reference](00-index.md)

Guide chapters: [The world](../guide/10-world.md), [The game loop](../guide/12-game-loop.md).

**On this page**

| Entry | What it is for |
|---|---|
| [IExplorationService: `exploration()`](#iexplorationservice-exploration) | One key press, one call |
| [IWorldService: `world()`](#iworldservice-world) | Position, tiles, buildings and Fly |
| [IEncounterService: `encounters()`](#iencounterservice-encounters) | Wild Pokémon, fishing and repels |
| [IInteractionService: `interactions()`](#iinteractionservice-interactions) | Talking and picking up |
| [IClockService: `clock()`](#iclockservice-clock) | The game time |
| [ITimeOfDayService: `timeOfDay()`](#itimeofdayservice-timeofday) | The periods of the day |

## IExplorationService: `exploration()`

It is the high-level service: one key pressed, one call.

### Methods

| Method | Does |
|---|---|
| `step(state, direction)` | doors, movement, events, trainers, encounters |
| `confirm(state)` | the action key: doors, dialogues, items, events |
| `view(player)` | a `WorldView` to draw |
| `flyTo(player, map)` | Fly, with its events |
| `wildBattle(player, wildPokemon)` | the ready `BattleSetup` |
| `finishWild(player, outcome, enemies)` | runs `wild_victory`, `caught` or `fled` |

### Declaration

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

### Example

```cpp
StepResult result = game.exploration().step(state, Direction::Up);
if (result.outcome == StepOutcome::NeedsMove)
    std::cout << "Needs " << result.requiredMove << "\n";
if (result.wildEncounter()) {
    auto session = game.battleSessions().wild(player, result.wild);
}
if (result.trainerId) {
    auto session = game.battleSessions().trainer(player, *result.trainerId);
}
WorldView view = game.exploration().view(player);
```

### What you can do with it

The whole loop of an adventure, in 2D or 3D.

### Replace

If you do not like the order of the rules, write your own loop using `world()`, `events()`, `trainerEncounters()` and `encounters()`. Be aware that this way `map_enter`, `talk`, `step_taken` and the like do not fire by themselves: you run them with `events().run`.

### Used by the library in

Nobody. A wrapper is enough.

## IWorldService: `world()`

It is the low level: position and squares, without events.

### Methods

| Method | Does |
|---|---|
| `currentMap`, `currentBuilding`, `tileAt` | where you are |
| `check(player, direction)` | what would happen |
| `move(player, direction)` | moves |
| `canDestroy`, `destroy` | Cut, Rock Smash |
| `flyDestinations`, `canFly`, `flyTo` | Fly |
| `canEnter`, `enter`, `canLeave`, `leave` | buildings |
| `markVisited(player, map)` | marks the map as visited (useful for Fly): the `map_enter` event does it |
| `turn(player, direction)` | turns the player: `building_enter`, `building_exit` and `fly_to` do it |
| `locationExists(player)`, `moveToStart(player)` | does the saved map still exist? and put them back at the start: `game_loaded` uses them |

`MoveCheck` says `Moved`, `Warped`, `Blocked` or `NeedsMove`. During a scene everything is blocked.

### Declaration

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

### Example

```cpp
if (game.world().canDestroy(player))
    game.world().destroy(player);
if (game.world().check(player, Direction::Left).allowed())
    game.world().move(player, Direction::Left);
```

### What you can do with it

A minimap, automatic paths, a cursor that shows where you can go.

### Replace

No. Squares, maps and Fly points are in the JSON.

### Used by the library in

Events, interactions, exploration, encounters, shops, Center, trainers.

## IEncounterService: `encounters()`

### Methods

| Method | Does |
|---|---|
| `table(map, kind, hour)` | who can be met, with weights |
| `roll(map, kind, hour)` | draws one |
| `onStep(state)` | the roll at every step: square, ability, repel |
| `canFish`, `fish` | fishing |
| `useRepel(player, item)` | repel |

### Declaration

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

### Example

```cpp
for (const EncounterEntry& entry : game.encounters().table("route_1", "grass", 12))
    std::cout << entry.speciesId << " " << entry.weight << "\n";
if (game.encounters().canFish(player, "old_rod")) {
    auto hooked = game.encounters().fish(state, "old_rod");
}
```

### What you can do with it

The Pokédex habitat page, rustling grass, forced encounters.

### Replace

No. Who appears and where is decided in `encounters` in the species JSON. The probability in the squares of `config/world.json`.

### Used by the library in

Exploration.

## IInteractionService: `interactions()`

`interact(player, direction)` looks at the square in front: it talks, picks up or finds an event. It sets the flags and, for an item on the ground, fires the `item_found` event, which puts it in the bag or, if it is full, in the PC (`InteractionKind::PickupToPc`). If it fits nowhere (`PickupBagFull`) it stays on the map. It returns the id of the event but does **not run it**: `exploration().confirm` does.

### Declaration

```cpp
class IInteractionService {
public:
    InteractionResult interact(Player& player, Direction direction) const;
    InteractionResult interact(Player& player) const;
};
```

### Example

```cpp
InteractionResult found = game.interactions().interact(player);
if (found.kind == InteractionKind::Talk)
    std::cout << game.localization().text(found.textKey) << "\n";
```

### Replace

No. People and items are in the map JSON.

### Used by the library in

Exploration.

## IClockService: `clock()`

### Methods

| Method | Does |
|---|---|
| `day`, `hour`, `minute`, `period` | read the game time |
| `advance(state, realSeconds)` | lets time pass, counts the play time |
| `skipMinutes(state, minutes)` | skips ahead |
| `setTime(state, hour, minute)` | sets the time |

It runs `time_of_day_changed`. The clock advances only if you call it.

### Declaration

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

### Example

```cpp
game.clock().advance(state, 1);
game.clock().setTime(state, 22);
std::cout << game.clock().period(state).id << "\n";
```

### What you can do with it

Daylight, sleeping, night events.

### Replace

Speed and starting time in `config/world.json`. You can use the computer's time by calling `setTime`.

### Used by the library in

Encounters, exploration.

## ITimeOfDayService: `timeOfDay()`

`periods()`, `periodAt(hour)`, `matches(periodIds, hour)`.

### Declaration

```cpp
class ITimeOfDayService {
public:
    const std::vector<TimePeriod>& periods() const;
    const TimePeriod& periodAt(int hour) const;
    bool matches(const std::vector<std::string>& periodIds, int hour) const;
};
```

### Example

```cpp
const TimePeriod& now = game.timeOfDay().periodAt(21);
std::cout << now.id << "\n";
```

### Replace

The slots are in `config/world.json`.

### Used by the library in

Clock, encounters.
