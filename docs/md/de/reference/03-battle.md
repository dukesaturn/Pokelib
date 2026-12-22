# 3. Kampf

[← Referenz](00-index.md)

Kapitel des Leitfadens: [Kämpfe](../guide/06-battles.md). Die Objekte `Battle` und `BattleAction` stehen in den [Modellen](06-models.md#kampf).

**Auf dieser Seite**

| Eintrag | Wofür |
|---|---|
| [IBattleEngine: `battleEngine()`](#ibattleengine-battleengine) | Führt einen ganzen Kampf aus |
| [IStatusRegistry: `statusEffects()`](#istatusregistry-statuseffects) | Registriert die Statusveränderungen |
| [IStatusEffect](#istatuseffect) | Das Verhalten eines Status |
| [IBattleController](#ibattlecontroller) | Die Entscheidungen des Spielers im Kampf (schreibst du selbst) |
| [IBattleObserver](#ibattleobserver) | Empfängt, was im Kampf passiert (schreibst du selbst) |
| [IBattleAI](#ibattleai) | Die Entscheidungen des Gegners |
| [IBattleAIRegistry: `battleAis()`](#ibattleairegistry-battleais) | Registriert die KIs |
| [IBattleSessionService: `battleSessions()`](#ibattlesessionservice-battlesessions) | Kämpfe in einer Einzelbild-Schleife |

## IBattleEngine: `battleEngine()`

`run(setup, controller, observer)` führt den ganzen Kampf aus und gibt das Ergebnis zurück: `Won`, `Lost`, `Caught`, `Escaped`. Der Observer kann weggelassen werden.

### Methoden

| `BattleSetup` | Tut |
|---|---|
| `againstWild(player, pokemon)` | Kampf gegen Wilde, auch mit einem Vektor |
| `againstTrainer(player, npc)` | Kampf gegen einen Trainer |
| `.withActivePerSide(n)` | Doppel-, Dreierkämpfe... |
| `.withWeather(id)`, `.withTerrain(id)` | anfängliches Wetter oder Feld |

### Deklaration

```cpp
class IBattleEngine {
public:
    BattleOutcome run(BattleSetup setup, IBattleController& controller,
                      IBattleObserver& observer) const;

    BattleOutcome run(BattleSetup setup, IBattleController& controller) const;
};
```

### Beispiel

```cpp
auto automatic = createAiController(game.battleAis().create("smart"));
auto setup = BattleSetup::againstWild(player, game.pokemonFactory().create("zubat", 10))
                 .withActivePerSide(1)
                 .withWeather("rain");
BattleOutcome outcome = game.battleEngine().run(std::move(setup), *automatic);
```

`run` führt die Events am Kampfende nicht aus. Rufe nach einem Kampf gegen Wilde `exploration().finishWild` auf. Rufe nach einer Niederlage `defeat().resolve` auf. Für Trainer auf der Karte benutze `trainerEncounters().challenge`, das sich auch um den Sieg kümmert.

### Was du damit tun kannst

Arenen, Testkämpfe, Simulationen KI gegen KI, Doppelkämpfe bei Regen.

### Ersetzen

Die Engine nein. Du änderst sie mit `config/battle.json` (Zahlen, Wetter, Felder), mit Attacken, Fähigkeiten und Items in JSON und mit den KIs.

### Von der Bibliothek benutzt in

Trainern auf der Karte und Kampfsitzungen.

## IStatusRegistry: `statusEffects()`

Hält das Verhalten jeder Statusveränderung. Die sechs Standardklassen sind schon registriert. Die Erklärung, die Tabellen und die Beispiele stehen in [Kämpfe: die Statusveränderungen](../guide/06-battles.md#statusveränderungen).

### Methoden

| Methode | Tut |
|---|---|
| `add(effekt)` | registriert ein Verhalten; `std::invalid_argument`, wenn die Id schon registriert oder nicht deklariert ist |
| `replace(effekt)` | registriert oder ersetzt |
| `has(id)` | gibt es ein Verhalten für diese Id? |
| `effect(status)` | das Verhalten eines Status (eines, das nichts tut, wenn es fehlt) |
| `missing()` | die deklarierten Status ohne Verhalten |

### Deklaration

```cpp
class IStatusRegistry {
public:
    void add(std::unique_ptr<IStatusEffect> effect);
    void replace(std::unique_ptr<IStatusEffect> effect);
    bool has(std::string_view id) const;
    const IStatusEffect& effect(const Status& status) const;
    std::vector<std::string> missing() const;
};
```

### Ersetzen

`replace`. Neue Status werden in `customStatuses` von `battle.json` deklariert.

### Von der Bibliothek benutzt in

Der Kampf-Engine, der Schadensberechnung, den heilenden Items und dem Speichern (um die Ids zu erkennen).

## IStatusEffect

Das Verhalten **einer** Statusveränderung. **Du schreibst es selbst**, wenn du einen neuen oder anderen Status willst, und registrierst es dann in `statusEffects()`.

Nur `id()` ist Pflicht: Jede andere Methode hat ein Standardverhalten, das nichts ändert.

### Methoden

| Methode | Entscheidet |
|---|---|
| `id()` | auf welchen Status es sich bezieht |
| `initialCounter` | den Anfangszähler (zum Beispiel die Schlafrunden) |
| `phase()` | ob es vor oder nach dem Zurückschrecken wirkt |
| `beforeAction` | ob das Pokémon handelt und ob es genest |
| `residualDamage` | den Schaden am Rundenende |
| `modifySpeed`, `physicalAttackMultiplier` | die Modifikatoren der Werte |
| `catchBonus` | wie sehr es beim Fang hilft |
| `curedBy(heilung)` | ob eine bestimmte Heilung ihn entfernt |

Die vollständigen Beispiele stehen in [Kämpfe: die Statusveränderungen](../guide/06-battles.md#statusveränderungen).

### Deklaration

```cpp
enum class StatusPhase { BeforeFlinch, AfterFlinch };

struct StatusTurn {
    bool acts = true;
    bool cure = false;
    std::string event;
};

class IStatusEffect {
public:
    std::string id() const;

    int initialCounter(IRandom&, const BattleConfig&) const;
    StatusPhase phase() const;
    StatusTurn beforeAction(int&, IRandom&, const BattleConfig&) const;
    int residualDamage(int&, int, const BattleConfig&) const;
    int modifySpeed(int speed) const;
    double physicalAttackMultiplier(const BattleConfig&) const;
    double catchBonus(const BattleConfig& config) const;
    bool curedBy(const Status& cure) const;
};
```

## IBattleController

Entscheidet, was der Spieler tut. **Du schreibst ihn selbst.**

### Methoden

| Methode | Wann |
|---|---|
| `chooseAction(battle)` | in jeder Runde, einmal pro aktivem Platz (`battle.actingSlot()`) |
| `chooseSwitch(battle)` | wenn du ein anderes Pokémon schicken musst |

Ist die Aktion nicht gültig, wird sie erneut angefordert. Nach 8 falschen Versuchen in Folge wirft die Engine einen Fehler.

### Deklaration

```cpp
class IBattleController {
public:
    BattleAction chooseAction(const Battle& battle);
    std::size_t chooseSwitch(const Battle& battle);
};

std::unique_ptr<IBattleController> createAiController(std::unique_ptr<IBattleAI> ai);
```

### Was du damit tun kannst

Menüs, Befehle über das Netzwerk, Replays, automatischer Spieler in den Tests.

### Ersetzen

Dafür ist er gemacht. `createAiController(ki)` verwandelt eine KI in einen Controller.

## IBattleObserver

`onEvent(event)` empfängt alles, was passiert. **Du schreibst ihn selbst.**

### Deklaration

```cpp
class IBattleObserver {
public:
    void onEvent(const BattleEvent& event);
};
```

### Beispiel

```cpp
class Sounds final : public IBattleObserver {
public:
    void onEvent(const BattleEvent& event) override {
        if (event.key() == "critical")
            std::cout << "BAM\n";
    }
};
```

### Was du damit tun kannst

Text, Animationen, Sounds, Logs, Statistiken. Die Liste der Schlüssel steht in den [Kampf-Events](07-events.md#kampf-events).

## IBattleAI

Entscheidet für den Gegner.

### Methoden

| Methode | Tut |
|---|---|
| `chooseAction(battle, seite, platz)` | die Attacke |
| `chooseSwitch(battle, seite)` | den Ersatz |

Enthalten sind `random`, `greedy` und `smart`.

### Deklaration

```cpp
class IBattleAI {
public:
    BattleAction chooseAction(const Battle& battle, std::size_t side, std::size_t slot);
    std::size_t chooseSwitch(const Battle& battle, std::size_t side);
};
```

## IBattleAIRegistry: `battleAis()`

### Methoden

| Methode | Tut |
|---|---|
| `add(id, factory)` | registriert und **ersetzt**, wenn die Id existiert |
| `has(id)`, `ids()` | um zu wissen, was es gibt |
| `create(id)` | eine neue KI |

### Deklaration

```cpp
using BattleAiFactory =
    std::function<std::unique_ptr<IBattleAI>(const IDataRepository&, IRandom&)>;

class IBattleAIRegistry {
public:
    void add(std::string id, BattleAiFactory factory);
    bool has(std::string_view id) const;
    std::vector<std::string> ids() const;
    std::unique_ptr<IBattleAI> create(std::string_view id) const;
};
```

### Ersetzen

**Eine KI ersetzen:** Schreibe die Klasse und registriere sie. Ein Trainer benutzt sie mit `"ai": "erste_attacke"` in seinem JSON. Wenn du `"smart"` registrierst, änderst du die KI aller, die sie benutzen.

```cpp
class ErsteAttackeKi final : public IBattleAI {
public:
    BattleAction chooseAction(const Battle& battle, std::size_t side,
                              std::size_t slot) override {
        const auto& moves = battle.active(side, slot).moves();
        for (std::size_t i = 0; i < moves.size(); ++i)
            if (moves[i].pp > 0)
                return BattleAction::fight(i);
        return BattleAction::fight(0);
    }

    std::size_t chooseSwitch(const Battle& battle, std::size_t side) override {
        return *battle.trainer(side).firstAbleIndex();
    }
};
```

```cpp
game.battleAis().add("erste_attacke", [](const IDataRepository&, IRandom&) {
    return std::make_unique<ErsteAttackeKi>();
});
```

Registriere sie gleich nach `createGameContext()`.

## IBattleSessionService: `battleSessions()`

Sie dient dazu, wenn dein Spiel eine Einzelbild-Schleife hat und nicht in `run` stehen bleiben kann.

### Methoden

| Methode | Tut |
|---|---|
| `wild(player, pokemon)` | Kampf gegen Wilde, mit Events am Kampfende |
| `trainer(player, id)` | Trainer auf der Karte, mit `victory` |
| `start(player, gegner, fight)` | ein Kampf, den du selbst baust |
| `menu(battle, platz, erzwungen)` | die zulässigen Wahlmöglichkeiten, nützlich auch in deinem Controller |

Die `IBattleSession` hat zwei Methoden: `poll()` und `answer(aktion)`. `poll` gibt `BattleStep` (ein Satz und eine zu animierende Änderung), `BattlePrompt` (du bist dran) oder `BattleFinished` zurück.

### Deklaration

```cpp
class IBattleSessionService {
public:
    std::unique_ptr<IBattleSession>
    start(const Player& player, const std::vector<Pokemon>& foes, BattleFight fight) const;
    std::unique_ptr<IBattleSession> wild(Player& player, std::vector<Pokemon> wild) const;
    std::unique_ptr<IBattleSession> trainer(Player& player, std::string trainerId) const;

    BattleMenu menu(const Battle& battle, std::size_t slot, bool forcedSwitch) const;
};
```

### Beispiel

```cpp
auto session = game.battleSessions().wild(player, {game.pokemonFactory().create("pidgey", 4)});
bool over = false;
while (!over) {
    auto update = session->poll();
    if (!update)
        continue;
    if (const auto* step = std::get_if<BattleStep>(&*update))
        std::cout << step->message << "\n";
    if (std::holds_alternative<BattlePrompt>(*update))
        session->answer(BattleAction::run());
    over = std::holds_alternative<BattleFinished>(*update);
}
```

Der Kampf läuft auf einem anderen Thread. Auch deine Events, die während des Kampfes ausgeführt werden, laufen dort. Solange die Sitzung offen ist, ändere den Spieler nicht von deinem Thread aus, außer um zu antworten. Die Sitzung zu zerstören bricht den Kampf ab.

### Ersetzen

Mit `start` übergibst du deine eigene Kampffunktion, zum Beispiel um Wetter hinzuzufügen:

```cpp
std::vector<Pokemon> foes{game.pokemonFactory().create("geodude", 12)};
auto rainy = game.battleSessions().start(
    player, foes,
    [&game, &player, foes](IBattleController& controller, IBattleObserver& observer) {
        return game.battleEngine().run(
            BattleSetup::againstWild(player, foes).withWeather("rain"), controller, observer);
    });
```

### Von der Bibliothek benutzt in

Keinem. Eine Hülle genügt.
