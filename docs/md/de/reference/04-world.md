# 4. Welt

[← Referenz](00-index.md)

Kapitel des Leitfadens: [Die Welt](../guide/10-world.md), [Die Spielschleife](../guide/12-game-loop.md).

**Auf dieser Seite**

| Eintrag | Wofür |
|---|---|
| [IExplorationService: `exploration()`](#iexplorationservice-exploration) | Eine gedrückte Taste, ein Aufruf |
| [IWorldService: `world()`](#iworldservice-world) | Position, Felder, Gebäude und Fliegen |
| [IEncounterService: `encounters()`](#iencounterservice-encounters) | Wilde Pokémon, Angeln und Schutz-Items |
| [IInteractionService: `interactions()`](#iinteractionservice-interactions) | Sprechen und aufheben |
| [IClockService: `clock()`](#iclockservice-clock) | Die Spielzeit |
| [ITimeOfDayService: `timeOfDay()`](#itimeofdayservice-timeofday) | Die Tageszeiten |

## IExplorationService: `exploration()`

Er ist der Service auf hoher Ebene: eine gedrückte Taste, ein Aufruf.

### Methoden

| Methode | Tut |
|---|---|
| `step(state, richtung)` | Türen, Bewegung, Events, Trainer, Begegnungen |
| `confirm(state)` | die Aktionstaste: Türen, Dialoge, Gegenstände, Events |
| `view(player)` | eine `WorldView` zum Zeichnen |
| `flyTo(player, karte)` | Fliegen, mit seinen Events |
| `wildBattle(player, wilde)` | das fertige `BattleSetup` |
| `finishWild(player, ergebnis, gegner)` | führt `wild_victory`, `caught` oder `fled` aus |

### Deklaration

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

### Beispiel

```cpp
StepResult result = game.exploration().step(state, Direction::Up);
if (result.outcome == StepOutcome::NeedsMove)
    std::cout << "Benötigt " << result.requiredMove << "\n";
if (result.wildEncounter()) {
    auto session = game.battleSessions().wild(player, result.wild);
}
if (result.trainerId) {
    auto session = game.battleSessions().trainer(player, *result.trainerId);
}
WorldView view = game.exploration().view(player);
```

### Was du damit tun kannst

Den ganzen Ablauf eines Abenteuers, in 2D oder 3D.

### Ersetzen

Wenn dir die Reihenfolge der Regeln nicht gefällt, schreibe deine eigene Schleife mit `world()`, `events()`, `trainerEncounters()` und `encounters()`. Bedenke, dass dabei `map_enter`, `talk`, `step_taken` und Ähnliche nicht von selbst ausgelöst werden: Du führst sie selbst mit `events().run` aus.

### Von der Bibliothek benutzt in

Keinem. Eine Hülle genügt.

## IWorldService: `world()`

Er ist die niedrige Ebene: Position und Felder, ohne Events.

### Methoden

| Methode | Tut |
|---|---|
| `currentMap`, `currentBuilding`, `tileAt` | wo du bist |
| `check(player, richtung)` | was passieren würde |
| `move(player, richtung)` | bewegt sich |
| `canDestroy`, `destroy` | Zerschneider, Zertrümmerer |
| `flyDestinations`, `canFly`, `flyTo` | Fliegen |
| `canEnter`, `enter`, `canLeave`, `leave` | Gebäude |
| `markVisited(player, karte)` | markiert die Karte als besucht (nützlich für Fliegen): Das tut das Event `map_enter` |
| `turn(player, richtung)` | dreht den Spieler: Das tun `building_enter`, `building_exit` und `fly_to` |
| `locationExists(player)`, `moveToStart(player)` | existiert die gespeicherte Karte noch? und setze ihn an den Anfang zurück: Sie werden von `game_loaded` benutzt |

`MoveCheck` sagt `Moved`, `Warped`, `Blocked` oder `NeedsMove`. Während einer Szene ist alles blockiert.

### Deklaration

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

### Beispiel

```cpp
if (game.world().canDestroy(player))
    game.world().destroy(player);
if (game.world().check(player, Direction::Left).allowed())
    game.world().move(player, Direction::Left);
```

### Was du damit tun kannst

Minikarte, automatische Wege, ein Cursor, der zeigt, wohin man gehen kann.

### Ersetzen

Nein. Felder, Karten und Flugpunkte stehen in den JSONs.

### Von der Bibliothek benutzt in

Events, Interaktionen, Erkundung, Begegnungen, Läden, Center, Trainern.

## IEncounterService: `encounters()`

### Methoden

| Methode | Tut |
|---|---|
| `table(karte, art, uhrzeit)` | wer angetroffen werden kann, mit Gewichten |
| `roll(karte, art, uhrzeit)` | zieht eines |
| `onStep(state)` | der Wurf bei jedem Schritt: Feld, Fähigkeit, Schutz-Item |
| `canFish`, `fish` | Angeln |
| `useRepel(player, item)` | Schutz-Item |

### Deklaration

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

### Beispiel

```cpp
for (const EncounterEntry& entry : game.encounters().table("route_1", "grass", 12))
    std::cout << entry.speciesId << " " << entry.weight << "\n";
if (game.encounters().canFish(player, "old_rod")) {
    auto hooked = game.encounters().fish(state, "old_rod");
}
```

### Was du damit tun kannst

Habitat-Seite des Pokédex, raschelndes Gras, erzwungene Begegnungen.

### Ersetzen

Nein. Wer erscheint und wo, wird in `encounters` in den JSONs der Arten entschieden. Die Wahrscheinlichkeit in den Feldern von `config/world.json`.

### Von der Bibliothek benutzt in

Erkundung.

## IInteractionService: `interactions()`

`interact(player, richtung)` schaut auf das Feld davor: spricht, hebt auf oder findet ein Event. Setzt die Flags und löst bei einem Gegenstand am Boden das Event `item_found` aus, das ihn in den Beutel oder, wenn dieser voll ist, in den PC legt (`InteractionKind::PickupToPc`). Passt er nirgends hinein (`PickupBagFull`), bleibt er auf der Karte. Gibt die Id des Events zurück, **führt es aber nicht aus**: Das tut `exploration().confirm`.

### Deklaration

```cpp
class IInteractionService {
public:
    InteractionResult interact(Player& player, Direction direction) const;
    InteractionResult interact(Player& player) const;
};
```

### Beispiel

```cpp
InteractionResult found = game.interactions().interact(player);
if (found.kind == InteractionKind::Talk)
    std::cout << game.localization().text(found.textKey) << "\n";
```

### Ersetzen

Nein. Personen und Gegenstände stehen in den JSONs der Karten.

### Von der Bibliothek benutzt in

Erkundung.

## IClockService: `clock()`

### Methoden

| Methode | Tut |
|---|---|
| `day`, `hour`, `minute`, `period` | lesen die Spielzeit |
| `advance(state, echteSekunden)` | lässt die Zeit vergehen, zählt die Spielzeit |
| `skipMinutes(state, minuten)` | springt vorwärts |
| `setTime(state, stunde, minute)` | stellt die Uhrzeit ein |

Führt `time_of_day_changed` aus. Die Uhr schreitet nur voran, wenn du sie aufrufst.

### Deklaration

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

### Beispiel

```cpp
game.clock().advance(state, 1);
game.clock().setTime(state, 22);
std::cout << game.clock().period(state).id << "\n";
```

### Was du damit tun kannst

Tageslicht, schlafen, nächtliche Events.

### Ersetzen

Geschwindigkeit und Anfangsuhrzeit stehen in `config/world.json`. Du kannst die Uhrzeit des Computers benutzen, indem du `setTime` aufrufst.

### Von der Bibliothek benutzt in

Begegnungen, Erkundung.

## ITimeOfDayService: `timeOfDay()`

`periods()`, `periodAt(uhrzeit)`, `matches(zeitraumIds, uhrzeit)`.

### Deklaration

```cpp
class ITimeOfDayService {
public:
    const std::vector<TimePeriod>& periods() const;
    const TimePeriod& periodAt(int hour) const;
    bool matches(const std::vector<std::string>& periodIds, int hour) const;
};
```

### Beispiel

```cpp
const TimePeriod& now = game.timeOfDay().periodAt(21);
std::cout << now.id << "\n";
```

### Ersetzen

Die Tageszeiten stehen in `config/world.json`.

### Von der Bibliothek benutzt in

Uhr, Begegnungen.
