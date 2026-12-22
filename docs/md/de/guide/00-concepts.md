# 0. Wie die Bibliothek denkt

[Italiano](../../it/guide/00-concepts.md) · [English](../../en/guide/00-concepts.md) · [Français](../../fr/guide/00-concepts.md) · [Español](../../es/guide/00-concepts.md) · [Index](../00-index.md) · [Erste Schritte](01-first-steps.md)

Dieses Kapitel bringt dir keine Funktion bei: Es erklärt dir, **wie die Bibliothek aufgebaut ist**, welche Teile sie hat und wie diese miteinander sprechen. Wenn du es einmal liest, werden alle anderen Kapitel selbstverständlich. Wenn du alles überspringst und dich dann fragst „aber wo lebt dieses Datum?“ oder „aber wer führt diese Regel aus?“, steht die Antwort hier.

Es ist absichtlich lang. Jeder Abschnitt lässt sich für sich lesen.

## Die Karte auf einer Seite

Pokélib besteht aus **fünf Familien von Dingen**. Alles andere ist ein Sonderfall einer von ihnen.

| Familie | Beispiele | Wofür sie da ist | Wer sie erzeugt |
|---|---|---|---|
| **Kontext** | `IGameContext` | der einzige Einstiegspunkt: von ihm bekommst du alles andere | du, mit `createGameContext()` |
| **Daten** | `IDataRepository`, die JSON-Dateien | beschreiben die *mögliche Welt*: welche Arten, Attacken, Karten es gibt | die Bibliothek, beim Lesen von `data/` |
| **Modelle** | `Pokemon`, `Player`, `Bag`, `PcStorage`, `Pokedex`, `GameState` | beschreiben die *wirkliche Welt des Spielstands*: dieses Pokémon, dieser Beutel | die Services (manchmal du) |
| **Services** | `IShopService`, `ICenterService`, `IBattleEngine`... | **können die Dinge tun**: prüfen, ob etwas geht, und haben die reinen Aktionen | der Kontext |
| **Events** | `IGameEvent` und die 46 Standardklassen | **entscheiden, was passiert**, wenn etwas geschieht, und rufen dabei die Services auf | die Bibliothek (und du, wenn du sie ersetzt) |

```mermaid
flowchart TD
    tu["Dein Spiel"] -->|"ruft auf"| ctx["IGameContext"]
    ctx --> srv["Services<br/>(Prüfungen + Aktionen)"]
    srv -->|"liest"| dati["JSON-Daten<br/>(nur lesen)"]
    srv -->|"ändert"| mod["Modelle<br/>(Player, Pokemon, GameState...)"]
    srv -->|"startet"| ev["Events<br/>(die Regel)"]
    ev -->|"ruft die Aktionen auf von"| srv
    ev -.->|"benachrichtigt"| oss["Observer<br/>(dein Spiel)"]
```

Den Satz, den du dir merken solltest, lautet:

> **Die Services stellen die Logik bereit. Die Events führen sie aus, wenn der Moment kommt.**

Der Rest des Kapitels entwickelt ihn weiter.

## 1. Daten und Spielstand sind zwei verschiedene Welten

Das ist die wichtigste und am häufigsten vergessene Unterscheidung.

- Die **Daten** sind alles, was in den JSON-Dateien steht: „Die Art Glumanda existiert, hat diese Basiswerte, lernt Glut auf Level 7.“ Sie sind für alle Spieler gleich, ändern sich während des Spielens nicht, werden mit `game->data()` gelesen und **nicht gespeichert** (sie stehen schon in den Dateien des Spiels).
- Der **Spielstand** ist alles, was zu *diesem* Spieler gehört: „Er hat ein Glumanda auf Level 12 namens Flamme, 3 Tränke und hat Flint besiegt.“ Er ändert sich mit jedem Schritt, wird mit `newGame` erzeugt und **wird gespeichert**.

```cpp
// Datum: immer gleich
const pokelib::SpeciesData& art = game->data().species("charmander");
// Spielstand: das ist DEIN Glumanda
pokelib::Pokemon flamme = game->pokemonFactory().create("charmander", 12);
```

Praktische Folgen:

- Eine Art hinzuzufügen heißt, ein JSON zu schreiben. Du musst weder neu kompilieren noch den Spielstand anfassen.
- Ein Spielstand enthält nicht die Werte von Glumanda: Er enthält nur „ein Glumanda auf Level 12 mit diesen IVs“. Deshalb werden alte Spielstände, die eine Art enthalten, abgelehnt, wenn du diese Art nach der Veröffentlichung des Spiels aus den Daten **entfernst** (siehe [Speichern und Laden](08-saving.md)).
- Alle Spielstand-Modelle halten eine Referenz auf die Daten. Deshalb muss der Kontext **länger leben** als jedes `Pokemon`, `Player` oder `GameState`, das er erzeugt hat. In der Praxis: Erzeuge den Kontext am Programmanfang und zerstöre ihn am Ende.

## 2. `IGameContext`: die Eingangstür

```cpp
#include "pokelib/Services.hpp"

auto game = pokelib::createGameContext();
```

`createGameContext()` tut drei Dinge in einem Zug:

1. findet die Daten (die in die Bibliothek eingebetteten oder einen eigenen Override-Ordner von dir: siehe [Deine Inhalte](09-your-content.md));
2. **liest und validiert sie alle**: Ist eine Datei falsch (eine Attacke, die es nicht gibt, ein negatives Level), schlägt die Erzeugung sofort mit einem `DataError` fehl, der Datei und Feld nennt. Ein laufendes Spiel stößt nie auf halb gültige Daten;
3. baut alle Services und registriert die 46 Standard-Events.

Du kannst Optionen übergeben:

```cpp
pokelib::GameOptions optionen;
optionen.language = "de";     // Sprache der Texte
optionen.randomSeed = 12345;  // wiederholbarer Zufall (nützlich in Tests)
// deine JSONs, die gegenüber den mitgelieferten gewinnen
optionen.dataOverrideDirectory = "mein_spiel/data";
auto game = pokelib::createGameContext(optionen);
```

`IGameContext` ist nur eine **Liste von Zugriffsmethoden**: `data()`, `localization()`, `random()`, `pokemonFactory()`, `itemService()`, `trainerFactory()`, `battleEngine()`, `battleSessions()`, `clock()`, `world()`, `exploration()`, `events()`, `shops()`, `center()`, `quests()`, `saveService()`, `pokedex()`, `obedience()`, `friendship()`, `evolutions()`, `gifts()` und so weiter. Er enthält keine Regeln: Die Regeln liegen in den Services und Events.

Warum ist er eine abstrakte Schnittstelle und keine Klasse? Weil du so deine Tests mit einem falschen Kontext schreiben kannst und weil die Bibliothek die Implementierung ändern kann, ohne dass dein Code es merkt. Aus demselben Grund **kannst du keinen Service innerhalb der Bibliothek ersetzen**: `createGameContext` erzeugt sie selbst. Was du ersetzen kannst, sind die **Events**, der richtige Ort, um die Regeln zu ändern (siehe [Events](02-events.md)).

## 3. Die Services: zwei Ebenen

Jeder Service (`IShopService`, `ICenterService`, `IFriendshipService`...) ist eine abstrakte Klasse mit Methoden auf **zwei Ebenen**:

| Ebene | Was sie tut | Beispiel | Wird ein Event ausgelöst? |
|---|---|---|---|
| **Prüfungen** | beantwortet „geht das?“, ohne etwas zu ändern | `shops().canBuy(...)`, `center().canHeal(...)`, `center().canUsePc(...)` | nein |
| **Reine Aktionen** | ändert die Modelle, ohne zu prüfen und ohne zu benachrichtigen | `shops().settlePurchase(...)`, `center().restore(...)`, `center().fetch(...)` | nein |
| **Einstiegspunkt** | prüft und **löst dann das Event aus** | `shops().buy(...)`, `center().heal(...)`, `center().withdraw(...)` | **ja** |

Den Einstiegspunkt ruft normalerweise dein Spiel auf. Er tut immer dasselbe in drei Schritten:

```mermaid
flowchart LR
    a["buy(player, 'potion', 3)"] --> b{"canBuy?"}
    b -- nein --> c["gibt ein Ergebnis zurück, das sagt, warum nicht<br/>es passiert nichts"]
    b -- ja --> d["löst das Event aus<br/>shop_bought"]
    d --> e["das Event ruft<br/>shops().settlePurchase auf"]
    e --> f["Geld und Beutel ändern sich"]
```

Warum diese ganze Struktur statt einer einzigen Funktion, die alles tut? Aus drei Gründen:

1. **Eine Regel ändern, ohne die Prüfungen neu zu schreiben.** Du willst, dass Kaufen 10 % Rabatt gibt? Ersetze das Event `shop_bought`: Die Prüfungen („hast du genug Geld?“) bleiben die der Bibliothek.
2. **Die Aktionen wiederverwenden.** Dein Event kann `settlePurchase` aufrufen, um die Standardarbeit zu erledigen, und dann etwas hinzufügen (einen Sound, eine Statistik).
3. **Beobachten.** Weil jede wichtige Sache über ein Event läuft, kann dein Spiel alles über eine einzige Lauschstelle mitbekommen (Abschnitt 6).

Wenn du stattdessen direkt die reinen Aktionen oder die Methoden der Modelle aufrufst (`player.depositToPc(...)`, `pokemon.evolveTo(...)`), **wird das Event nicht ausgelöst**. Das ist nützlich, wenn du etwas „heimlich“ tun willst, und es ist die häufigste Ursache für „warum wird mein Event nicht ausgelöst?“: Die Liste steht [hier](02-events.md#warum-wird-mein-event-nicht-ausgelöst).

### Die Service-Familien

| Service | Zugriff | Zuständig für |
|---|---|---|
| Daten | `data()` | Arten, Attacken, Items, Karten, Trainer lesen |
| Texte | `localization()` | die Schlüssel in die gewählte Sprache übersetzen |
| Zufall | `random()` | die einzige Quelle von Zufallszahlen (wiederholbar mit einem Seed) |
| Factories | `pokemonFactory()`, `trainerFactory()` | Pokémon, Spieler, Gegner erzeugen |
| Items | `itemService()` | Items an Pokémon benutzen |
| Kampf | `battleEngine()`, `battleSessions()`, `battleAis()`, `statusEffects()` | kämpfen lassen, blockweise oder in Einzelbildern; was die Statusveränderungen bewirken |
| Welt | `world()`, `exploration()`, `encounters()`, `interactions()` | sich bewegen, Türen, Begegnungen, sprechen, aufsammeln |
| Zeit | `clock()`, `timeOfDay()` | Weltzeit und Tageszeiten |
| Orte und Personen | `shops()`, `center()`, `quests()`, `trainerEncounters()` | Läden, Center und PC, Quests, Herausforderungen |
| Kreaturen | `evolutions()`, `friendship()`, `breeding()`, `pokemonTrade()`, `gifts()`, `pokedex()`, `obedience()` | Entwicklungen, Freundschaft, Eier, Tausch, Geschenke, Pokédex, Gehorsam |
| Geschichte | `story()`, `events()`, `descriptiveEvents()` | Flags, Events, Szenen |
| Niederlage und Speichern | `defeat()`, `saveService()`, `saveSlots(...)` | was bei einer Niederlage passiert, in Dateien schreiben |

## 4. Die Modelle: die Objekte des Spielstands

Die Modelle sind **Objekte mit Daten und ein wenig Verhalten**, sie haben keine komplexen Spielregeln. `Pokemon` kann seine Werte berechnen und eine Attacke lernen, weiß aber nicht, *wann* es sich entwickeln soll: Das entscheidet `evolutions()`.

```mermaid
flowchart TD
    gs["GameState<br/>der ganze Spielstand"] --> pl["Player<br/>der Spieler"]
    gs --> tempo["Spielzeit<br/>Weltzeit"]
    gs --> imp["deine Einstellungen"]
    pl --> party["Team: Pokemon (max. 6)"]
    pl --> bag["Bag: Beutel"]
    pl --> pc["PcStorage: die Boxen"]
    pl --> pci["pcItems: Items im PC"]
    pl --> dex["Pokedex"]
    pl --> dc["DayCare: Pension"]
    pl --> misc["Geld, Orden, Flags,<br/>Position, Gehorsam..."]
```

### `Player` und `Trainer`

`Trainer` ist die Basis: eine Id, Geld, ein Beutel, ein Team. `Player` fügt hinzu, was nur der Protagonist braucht: Name, PC, Pokédex, Pension, Orden, Story-Flags, Position auf der Karte, besuchte Karten, das letzte Pokémon-Center, Schutz-Items (Repel), veränderte Tiles (die geschnittenen Büsche), Gehorsamslevel und Items im PC. Die Gegner (`Npc`) sind ein `Trainer` plus die Daten aus ihrem JSON.

Der Spieler hat außerdem eine **Id** (`player.id()`), das ist der String, der an `newGame` übergeben wird. Sie dient dazu, den ursprünglichen Trainer eines Pokémon zu erkennen (`pokemon.originalTrainerId()`), was für Tausch und Gehorsam zählt.

### Der Beutel, der PC und die Items im PC

Es gibt **zwei** Orte, an denen Items liegen:

| Wo | Was es ist | Limit | Wie du dorthin kommst |
|---|---|---|---|
| `player.bag()` | der Beutel, den du jeden Tag benutzt | ein Maximum pro Stapel (`maxStack`), laut Daten | `bag().add`, `bag().canAdd` |
| `player.pcItems()` | das Item-Lager des PCs | dasselbe Limit pro Stapel | `center().receiveItem`, wenn der Beutel voll ist |

Wenn du ein Item vom Boden aufhebst, ruft das Event `item_found` `center().receiveItem` auf, das dir sagt, wo es gelandet ist (`ItemDestination::Bag`, `Pc` oder `None`): zuerst in den Beutel und nur, wenn es dort nicht hineinpasst, in den PC. Passt es nirgends hinein, **bleibt das Item auf der Karte**.

Die **Pokémon** dagegen kommen ins Team (maximal `maxPartySize`) und dann in die Boxen des PCs. `center().boxContents(player, box)` liefert dir eine fertig zeichenbare Ansicht; `center().currentBox`, `selectBox` und `openStorage` verwalten, welche Box offen ist. Das Öffnen des PCs (`pc_opened`) wählt die Box mit freiem Platz.

### `GameState`: der ganze Spielstand

`GameState` ist **das, was gespeichert und geladen wird**. Er ist ein Container, der alles sammelt, was „diesen Spielstand, jetzt“ definiert:

| Enthält | Wie du es benutzt | Hinweise |
|---|---|---|
| den **Spieler** | `state.player()` | Team, Beutel, PC, Geld, Orden, Flags, Position, Pokédex... |
| die **Spielzeit** | `state.playTimeSeconds()` | reale Sekunden; `clock().advance` erhöht sie |
| die **Weltzeit** | `state.gameSeconds()` | Spielsekunden seit dem Beginn; daraus ergeben sich Tag, Stunde, Minute und Tageszeit |
| **deine Einstellungen** | `state.setSetting`, `state.setting`, `state.clearSetting` | ein kleines Wörterbuch Text → Text, zusammen mit dem Rest gespeichert |

Warum gibt es ihn, wenn es schon `Player` gibt? Weil der Spieler **nicht ausreicht**, um einen Spielstand zu beschreiben: Die Spielzeit und die Weltzeit gehören nicht zur Figur, sondern zur Welt, und die Einstellungen (Textgeschwindigkeit, Schwierigkeit, Sprache) gehören weder zum einen noch zum anderen. Alles in einem Objekt zu halten bedeutet, dass **Speichern eine Zeile ist** und du kein Stück vergessen kannst.

So erzeugst du ihn:

```cpp
pokelib::GameState state = game->newGame("player", "Rot");
```

`newGame` erzeugt einen `Player`, führt das Event `new_game` aus (das ihm Team, Beutel, Geld und Startposition aus `config/newgame.json` gibt) und hüllt ihn in einen `GameState`. Baue ihn nicht von Hand, außer du schreibst einen Test.

Wer ihn benutzt und wer nicht:

| Wenn du aufrufst... | Brauchst du... |
|---|---|
| `exploration().step`, `confirm` | `GameState&` (weil sie manchmal die Uhr vorstellen und die Schritte zählen) |
| `clock().advance`, `skipMinutes`, `setTime`, `day`, `hour`, `period` | `GameState&` |
| `saveService().saveGame`, `loadState`, `serialize`, `deserializeState` | `GameState` |
| `shops()`, `center()`, `quests()`, `battleEngine()`, `evolutions()`... | nur `Player&`: du bekommst ihn mit `state.player()` |

Die Faustregel: **Wenn eine Funktion die Weltzeit braucht oder speichern muss, will sie `GameState`; sonst will sie `Player`.**

Die Uhr funktioniert so: Du rufst `clock().advance(state, realeSekunden)` in jedem Einzelbild oder bei jedem Schritt auf. Das erhöht die Spielzeit und lässt die Weltzeit laufen (so schnell, wie `gameSecondsPerSecond` in `world.json` angibt). Wenn die Tageszeit wechselt (Morgendämmerung, Tag, Abend, Nacht), wird das Event `time_of_day_changed` ausgelöst.

```cpp
game->clock().advance(state, 1);   // eine Sekunde ist vergangen
std::cout << game->clock().hour(state) << ':' << game->clock().minute(state) << '\n';
std::cout << game->clock().period(state).id << '\n';   // "dawn", "day", "evening", "night"
state.setSetting("textgeschwindigkeit", "hoch");       // dein eigenes Datum, wird von selbst gespeichert
```

Die Einstellungen sind **nur Text**: Brauchst du eine Zahl, wandle sie selbst um. Der Schlüssel darf nicht leer sein.

### Ein Modell führt keine Events aus

Wiederholen wir es, weil es Verwirrung stiftet: Die Methoden der Modelle (`addMoney`, `receivePokemon`, `evolveTo`, `setFlag`...) tun **nur**, was ihr Name sagt. Kein Event, keine Regelprüfung. Um auch die Regeln zu bekommen, geh über die Services. Beispiel:

| Wenn du direkt aufrufst | Passiert | Wenn du den Service benutzt | Passiert zusätzlich |
|---|---|---|---|
| `player.receivePokemon(p)` | das Pokémon ist im Team | `gifts().give(player, pokemon)` | Event `pokemon_received`, Pokédex |
| `pokemon.evolveTo("charmeleon")` | die Art wechselt | `evolutions().evolve(player, i)` | Event `evolution`, Pokédex |
| `player.setFlag("x")` | das Flag ist gesetzt | `story().set(player, "x")` | Event `story_flag_set` |

## 5. Die Events: wo die Regeln leben

Ein **Event** ist eine Klasse mit einer Id und einer Methode `run`. Zum Beispiel die Niederlage, der Sieg, Kaufen, Heilen, eine Karte betreten.

```cpp
class IGameEvent {
public:
    virtual std::string id() const = 0;
    virtual void run(EventContext& context) = 0;
};
```

`EventContext` gibt dir alles, was du brauchst: `game` (den Kontext, um die Services aufzurufen), `player` und drei Angaben darüber, *was* geschehen ist:

| Feld | Was es enthält | Beispiel |
|---|---|---|
| `subject` | der Protagonist des Events, als Text | die Id des gekauften Items, der Karte, der Art |
| `index` | eine Position, meistens im Team (`kNoPartyIndex`, wenn nicht gebraucht) | welches Pokémon ein Level aufgestiegen ist |
| `amount` | eine Zahl | wie viele Items, das Gehorsamslevel, das Feld im PC |

Die Bibliothek registriert **46 Standard-Events**, alles C++-Klassen in `include/pokelib/events/` (die Ordner `src/events/` enthalten die Rümpfe). Sie sind in zwei Gruppen geteilt:

- **mit einer Standardregel** (31): Sie tun, was ein Pokémon-Spiel tun würde. `shop_bought` bezahlt und liefert; `defeat` nimmt Geld, heilt und bringt dich zum Center zurück; `item_found` legt das Item in den Beutel oder, wenn dieser voll ist, in den PC; `badge_earned` erhöht das Gehorsamslevel; `pc_opened` öffnet die Box, die Platz hat.
- **leere** (15): Sie existieren, damit du sie füllst. `talk`, `shiny_found`, `map_exit`, `game_saved`... Für diese gibt es keine „Standardregel“ von Pokémon, daher **tun sie standardmäßig nichts**, sind aber registriert und beobachtbar.

Ein Standard-Event **fasst die Modelle nicht direkt an: Es ruft die Aktionen des Services auf**. Zum Beispiel ist `ShopBoughtEvent` eine Zeile: `shops().settlePurchase(...)`. Das ermöglicht dir, ein eigenes Event zu schreiben, das etwas *hinzufügt* und die Grundregel beibehält, oder das alles *ersetzt*.

Siehe Kapitel [2. Events](02-events.md) für vollständige Beispiele zum Ersetzen.

### Statusveränderungen sind Services, keine Events

Gift, Verbrennung, Schlaf und die anderen haben ein Verhalten, das im Lauf der Runde **Fragen beantworten muss**: „Kann es sich bewegen?“, „Wie viel Initiative hat es?“, „Wie viele KP verliert es am Rundenende?“ Ein Event gibt nichts zurück, deshalb liegt die Regel hier in einer Klasse `IStatusEffect`, die über die Id registriert wird und die du mit `game->statusEffects()` bekommst. Die sechs Standardklassen (`BurnStatusEffect`, `FreezeStatusEffect`, `ParalysisStatusEffect`, `PoisonStatusEffect`, `BadPoisonStatusEffect`, `SleepStatusEffect`) liegen in `include/pokelib/status/`, und du kannst sie mit `replace` ersetzen oder neue hinzufügen. Die Zahlen (Schadensbruchteile, Wahrscheinlichkeiten, Dauer) bleiben im JSON. Die Events `status_applied` und `status_cured` dienen nur zum **Beobachten**. Das Kapitel [Kämpfe](06-battles.md#statusveränderungen) erklärt, wie du deine eigene schreibst.

## 6. Beobachten: wie dein Spiel alles mitbekommt

Dein Spiel muss reagieren: die Musik wechseln, wenn du eine Höhle betrittst, eine Meldung zeigen, wenn du einen Orden bekommst, einen Sound abspielen, wenn ein Pokémon ein Level aufsteigt. Dafür musst du die Events nicht ersetzen: **du abonnierst sie**.

```cpp
const int eintrag = game->events().addObserver(
    [&](const pokelib::EventNotice& meldung, const pokelib::Player& spieler) {
        if (meldung.id == "map_enter")
            musikWechseln(meldung.subject);
        if (meldung.id == "badge_earned")
            ordenZeigen(meldung.subject);
        if (meldung.id == "level_up")
            sound("level");
    });

game->events().removeObserver(eintrag);
```

`EventNotice` hat `id`, `subject`, `index` und `amount`: dieselben Daten wie das Event. Deine Funktion wird **aufgerufen, nachdem** das Event seine Logik ausgeführt hat, die Modelle sind also schon aktualisiert.

Drei Dinge, die du wissen solltest:

1. Es gilt für **alle** Events, auch die 15 leeren. Deshalb gibt es sie: Sie tun nichts, benachrichtigen dich aber.
2. Ein Observer **ändert** das Ergebnis nicht: Er schaut nur zu. Willst du ändern, was passiert, ersetze das Event.
3. Die Funktion läuft **auf dem Thread, der das Event ausgelöst hat**. Wenn du `battleSessions()` benutzt, läuft der Kampf auf einem eigenen Thread, und die Events des Kampfes (`level_up`, `pokemon_fainted`, `victory`...) kommen von dort. In einem Spiel mit Einzelbildern **zeichne also nicht im Observer**: Lege die Meldung in eine Warteschlange und leere sie in der Hauptschleife.

## 7. Wie aus einem Schritt ein Spiel wird

Setzen wir die Teile an einem konkreten Beispiel zusammen: Der Spieler drückt die Pfeiltaste nach oben und gelangt auf ein Tile mit hohem Gras.

```mermaid
sequenceDiagram
    participant G as Dein Spiel
    participant E as exploration()
    participant W as world()
    participant V as events()
    participant B as breeding()
    G->>E: step(state, Up)
    E->>W: move(player, Up)
    W-->>E: der Spieler hat sich bewegt
    E->>V: run "step_taken"
    V->>B: Pension und Eier schreiten voran
    E->>E: prüft die Trainer, die dich sehen
    E->>E: würfelt die wilden Begegnungen
    E-->>G: StepResult { wild: [...] }
    G->>G: startet den Kampf
```

Wer was tut:

- **`exploration().step`** ist ein *Koordinator*: Er hat keine eigenen Regeln, er reiht Bewegung, Events, Trainer und Begegnungen aneinander.
- **`world().move`** ist ein Service: Er weiß, ob das Tile begehbar ist (und sagt `NeedsMove`, wenn Surfer nötig ist), benachrichtigt aber niemanden.
- **`step_taken`** ist ein Event: Es enthält die Regel „jeder Schritt lässt Pension und Eier voranschreiten“ und führt sie aus, indem es `breeding()` aufruft.
- **Dein Spiel** entscheidet, was mit dem Ergebnis geschieht: zeichnen, den Kampf starten, eine Meldung zeigen.

Dasselbe Schema gilt für alles, was passiert. Wenn du suchst, wo eine Regel liegt, frage dich: *Ist es eine Prüfung (Service), eine Aktion (Service) oder eine Entscheidung darüber, wann sie ausgeführt wird (Event)?*

## 8. Die Kämpfe: blockweise oder in Einzelbildern

Ein Kampf lässt sich auf zwei Arten steuern:

| Modus | Wie | Wann |
|---|---|---|
| **blockweise** | `battleEngine().run(kampf, controller)`: kehrt zurück, wenn der Kampf zu Ende ist | Textspiele, Tests, Kommandozeilen-Tools |
| **in Einzelbildern** | `battleSessions().trainer(...)` oder `.wild(...)`: der Kampf läuft auf einem internen Thread und du hörst ihm zu | Spiele mit Grafik, die nicht blockieren dürfen |

In beiden Fällen trifft ein `IBattleController` die Wahl der Attacken: Das kann eine KI sein (`createAiController`), eine eigene Klasse von dir, die die Menüs liest, oder ein falscher Controller in den Tests. Am Ende des Kampfes geht das Ergebnis (`BattleOutcome`) bei einer Niederlage an `defeat().resolve`, und die Events `victory`, `wild_victory`, `caught`, `fled` vergeben Belohnungen, Entwicklungen und Orden. Details im Kapitel [6. Kämpfe](06-battles.md).

## 9. Die Daten unter der Haube

Der Vollständigkeit halber, was mit den JSON-Dateien geschieht:

1. Bei jedem Build liest CMake alle `data/**/*.json` und **bettet sie in die ausführbare Datei ein**: Du musst keine Ordner mitliefern;
2. `data/` ist die **Basis**: Arten, Attacken, Fähigkeiten, Items, Typen, Regeln und Texte. Es enthält keine Spielinhalte (Karten, Läden, Quests, Trainer, Starter) außer einer leeren Karte `start`, die das Laden verlangt; die fügst du im Override-Ordner selbst hinzu. Eine vollständige Beispielwelt liegt in `tests/data/`;
3. Zur Laufzeit schaut die Bibliothek, wenn du einen Override-Ordner angegeben hast, zuerst dort und dann in den eingebetteten Daten nach. Du kannst also **eine einzelne Datei ersetzen** (eine Art, eine Karte) und alles Übrige erben;
4. `IDataRepository` liest die JSONs, **validiert** sie und wandelt sie in typisierte Objekte um.

Die Validierung ist absichtlich streng. Jede Referenz muss existieren (eine Art, die eine Attacke nennt, eine Karte, die einen Trainer nennt, ein Laden, der ein Item verkauft), jede Zahl muss in den Grenzen liegen. Ein Fehler nennt dir immer **Datei und Feld**. Ein Beispiel aus dem Inhalte-Leitfaden: Eine Art darf `"machines": ["thunderbolt"]` nur haben, wenn es eine TM oder VM gibt, die `thunderbolt` lehrt.

Die Texte stehen nicht in den JSONs der Inhalte: Jeder Name oder Dialog ist ein **Schlüssel** (`species.name.charmander`), der mit `localization()` je nach Sprache übersetzt wird. So ist eine neue Sprache eine zusätzliche Datei, keine Änderung am Code.

## 10. Fehler und goldene Regeln

| Situation | Was passiert |
|---|---|
| eine Datendatei ist falsch | `DataError` bei der Erzeugung des Kontexts, mit Datei und Feld |
| ein Spielstand ist falsch oder manipuliert | `SaveError`, und **nichts wird halb geladen** |
| du übergibst einem Modell ein unmögliches Argument (`level` -1, Index außerhalb des Teams) | `std::invalid_argument` oder `std::out_of_range` |
| ein Service kann die Aktion nicht ausführen (zu wenig Geld, volles Team) | die Methode gibt ein Ergebnis zurück (`TradeResult`, `false`...), das sagt, warum, **ohne Exception**: Das ist eine normale Spielsituation |

Die goldenen Regeln:

1. **Geh über die Services**, nicht über die Modelle, wenn die Regeln gelten sollen.
2. **Ändere die Regeln mit den Events**, versuche nicht, die Services zu ersetzen.
3. **Dein Kontext lebt länger als alles, was er erzeugt hat.**
4. **Immer nur ein Thread fasst den Spielstand an.** Die Bibliothek ist nicht dafür gedacht, von mehreren Threads gleichzeitig aufgerufen zu werden; die einzige Ausnahme ist der Kampf von `battleSessions()`, der auf einem eigenen Thread läuft, dir aber sagt, wann du die Ergebnisse lesen kannst.
5. **Kein Text im Code**: Jede Beschriftung läuft über `localization()`.
6. **Du weißt, wo du suchen musst**: „was passiert, wenn X“ → Kapitel [Events](02-events.md); „wie ist Y aufgebaut“ → [Referenz](../reference/00-index.md); „wie erstelle ich Inhalte“ → [Deine Inhalte](09-your-content.md).

Weiter: [1. Erste Schritte](01-first-steps.md)
