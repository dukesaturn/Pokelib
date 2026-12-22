# 10. Die Welt

[Italiano](../../it/guide/10-world.md) · [English](../../en/guide/10-world.md) · [Français](../../fr/guide/10-world.md) · [Español](../../es/guide/10-world.md) · [Index](../00-index.md)

Eine Karte ist ein **Raster**: Jedes Feld ist ein Schritt. Der Spieler steht auf einem Feld, schaut in eine Richtung (`Up`, `Down`, `Left`, `Right`) und bewegt sich um eins. Die Bibliothek entscheidet, was er tun kann; du zeichnest.

`x` wächst nach rechts, `y` nach unten, ab `(0, 0)` oben links.

## Kurz gesagt

| Ich will... | Ich benutze |
|---|---|
| einen vollständigen Schritt | `exploration().step(state, Direction::Up)` |
| nur bewegen | `world().move(player, Direction::Up)` |
| eine Begegnung | `encounters().onStep(state)` |
| angeln | `encounters().fish(state, "old_rod")` |
| Zeit vergehen lassen | `clock().advance(state, 1)` |
| nach einer Niederlage | `defeat().resolve(player, ergebnis)` |

- **Events, die ausgelöst werden:** `step_taken`, `map_enter`, `map_exit`, `building_enter`, `building_exit`, `fly_to`, `time_of_day_changed`, `defeat`
- **Das kannst du ändern:** Karten und Tiles in den Daten; was bei jedem Schritt passiert, mit den [Events](02-events.md)
- **Alle Details:** [Welt](../reference/04-world.md)

## Laufen

```cpp
auto& world = game->world();
const pokelib::MoveCheck schritt = world.move(player, pokelib::Direction::Right);

switch (schritt.outcome) {
    case pokelib::MoveOutcome::Moved:
        break;   // ein Schritt vorwärts
    case pokelib::MoveOutcome::Warped:
        break;   // Ausgang: jetzt bist du auf einer anderen Karte
    case pokelib::MoveOutcome::Blocked:
        break;   // Wand: Anstoß-Geräusch
    case pokelib::MoveOutcome::NeedsMove:
        break;   // schritt.requiredMove, zum Beispiel "surf"
}
```

Der Spieler dreht sich auch, wenn der Schritt blockiert ist. `check` antwortet, ohne zu bewegen.

> Wenn Türen, Wilde, Events und Trainer von selbst ausgelöst werden sollen, benutze [`exploration().step`](12-game-loop.md).

## Die Karte zeichnen

```cpp
const pokelib::MapData& karte = game->world().currentMap(player);
for (int y = 0; y < karte.height; ++y)
    for (int x = 0; x < karte.width; ++x) {
        // tile.id wählt die Grafik
        const pokelib::TileData& tile = game->world().tileAt(player, {x, y});
    }
```

`tileAt` berücksichtigt schon die Büsche, die der Spieler geschnitten hat.

## Die Tiles

Die Tile-Typen stehen in `config/world.json`; füge so viele hinzu, wie du willst.

```json
{ "id": "ground", "symbol": ".", "kind": "walkable" },
{
  "id": "grass",
  "symbol": ",",
  "kind": "walkable",
  "encounter": "grass",
  "encounterChance": 15
},
{
  "id": "water",
  "symbol": "~",
  "kind": "water",
  "requiresMove": "surf"
},
{
  "id": "bush",
  "symbol": "b",
  "kind": "breakable",
  "breakWith": "cut",
  "becomes": "ground"
}
```

| `kind` | Verhalten |
|---|---|
| `walkable` | du gehst darüber |
| `blocked` | du kommst nicht durch |
| `water` | du kommst durch, wenn ein kampffähiges Pokémon die verlangte Attacke kennt |
| `air` | wie oben, für Abgründe |
| `breakable` | blockiert, bis du es zerstörst |

```cpp
if (game->world().canDestroy(player))
    game->world().destroy(player);   // das Tile davor
```

Die Änderung gilt für diesen Spielstand und wird gespeichert.

## Eine Karte schreiben

```json
{
  "id": "dawnbrook",
  "nameKey": "map.name.dawnbrook",
  "width": 6,
  "height": 3,
  "rows": ["TTTTTT", "T..,,.", "TTTTTT"],
  "buildings": [
    { "building": "professor_lab", "x": 1, "y": 0 }
  ],
  "exits": [
    {
      "x": 5,
      "y": 1,
      "toMap": "route_1",
      "toX": 1,
      "toY": 8
    }
  ]
}
```

Jedes Zeichen von `rows` ist das `symbol` eines Tiles. Der Ausschnitt zeigt die Form: In echten Karten müssen die Gebäude hineinpassen. Die Startkarte und das Startfeld sind `startMap`, `startX`, `startY` in `world.json`.

Ein **Ausgang** führt vom Rand einer Karte zu einem Feld einer anderen: Setze einen pro Richtung.

## Gebäude und Innenräume

```json
{
  "id": "marlow_museum",
  "nameKey": "building.name.marlow_museum",
  "kind": "museum",
  "width": 14,
  "height": 9,
  "door": { "x": 7, "y": 8 },
  "interior": {
    "map": "marlow_museum_inside",
    "x": 12,
    "y": 14
  }
}
```

Das Gebäude nimmt ein Rechteck ein; man betritt es nur durch die Tür. Der Innenraum ist eine normale Karte. `facade` (optional) ist eine Tile-Zeichnung der Außenseite, nur für deinen Renderer.

```cpp
auto& world = game->world();
if (world.canEnter(player))
    world.enter(player);
if (auto haus = world.currentBuilding(player))
    game->localization().text(haus->get().nameKey);
if (world.canLeave(player))
    world.leave(player);
```

Ohne `interior` bleibt der Spieler an der Tür, und dein Spiel entscheidet, was es zeigt.

## Wilde Pokémon

Jede Art sagt, [wo sie lebt](09-your-content.md#arten). Der Rest geschieht automatisch:

```cpp
game->world().move(player, pokelib::Direction::Right);
if (auto wildes = game->encounters().onStep(player, uhrzeit)) {
    game->battleEngine().run(pokelib::BattleSetup::againstWild(player, std::move(*wildes)),
                             controller, observer);
}
```

- `onStep` würfelt die Wahrscheinlichkeit des Tiles: Außerhalb von Gras und Wasser passiert nichts.
- `roll("route_1", "grass", uhrzeit)` findet immer etwas: für sich bewegende Büsche oder Story-Begegnungen.
- `table("route_1", "grass", uhrzeit)` listet auf, wer da ist: für die Seite „wo man es findet“ des Pokédex.

### Gruppen

Damit manchmal zwei oder drei Wilde zusammen auftauchen, in `world.json`:

```json
"encounterGroups": {
  "grass": [
    { "size": 1, "weight": 9 },
    { "size": 2, "weight": 1 }
  ]
}
```

Die Gruppen stellt [`exploration().step`](12-game-loop.md) zusammen.

## Angeln und Schutz-Items

```cpp
auto& begegnungen = game->encounters();
begegnungen.useRepel(player, "repel");        // keine Pokémon, die schwächer sind als dein erstes
if (begegnungen.canFish(player, "old_rod"))   // du hast die Angel und schaust aufs Wasser
    if (auto fisch = begegnungen.fish(player, "old_rod", uhrzeit)) {
        /* es hat angebissen */
    }
```

Für die Angel benutzen die Arten als `kind` den Namen, den die Angel angibt (`fishing_old`).

## Fliegen

Der Spieler merkt sich die besuchten Karten. Die Ziele sind die `flyPoints` aus `world.json`:

```json
"flyPoints": [
  { "map": "marlow", "x": 20, "y": 12 }
]
```

```cpp
if (game->world().canFly(player))
    for (const std::string& ziel :
         game->world().flyDestinations(player)) {
             /* die Karte des Flugs */
         }
```

Dann `flyTo(player, ziel)`. Es braucht ein Pokémon, das `fly` kennt, und man muss im Freien sein.

## Die Zeit

Die Bibliothek liest nicht die Uhr des Computers: Die Zeit lässt du selbst voranschreiten.

```cpp
game->clock().advance(state, 1);   // eine echte Sekunde ist vergangen
game->clock().hour(state);
game->clock().period(state).id;             // "dawn", "day", "evening", "night"
game->clock().skipMinutes(state, 8 * 60);   // der Spieler schläft
game->clock().setTime(state, 22, 30);
```

In `world.json`:

```json
"clock": { "startHour": 8, "gameSecondsPerSecond": 60 },
"timeOfDay": [
  { "id": "day", "from": 6, "to": 20 },
  { "id": "night", "from": 20, "to": 6 }
]
```

Mit 60 ist eine echte Sekunde eine Spielminute. Die Tageszeiten müssen die 24 Stunden ohne Lücken abdecken. Wenn du die echte Uhrzeit bevorzugst, übergib sie selbst an die Funktionen, die `uhrzeit` verlangen, und benutze `timeOfDay().periodAt(uhrzeit)`.

## Niederlage

```cpp
const auto ergebnis =
    game->battleEngine().run(pokelib::BattleSetup::againstWild(player, wildes), controller);
if (auto niederlage = game->defeat().resolve(player, ergebnis)) {
    // niederlage->moneyLost, niederlage->atLastCenter: zeige deine Meldung
}
```

Es nimmt Geld, heilt das Team und bringt den Spieler zurück. Die Regel steht in `world.json`:

```json
"defeat": {
  "moneyLossPercent": 50,
  "moneyLossMax": 5000,
  "returnTo": "lastCenter"
}
```

`returnTo`: `lastCenter`, `start` oder `building` (mit `"building": "<id>"`). Für ganz andere Regeln [ersetze das Event `defeat`](12-game-loop.md#die-standardregeln-ändern).

Beispiele: `world_service_example`, `encounter_service_example`, `encounter_modifiers_example`, `clock_example`, `time_of_day_example`, `defeat_example`.

Weiter: [11. Menschen, Orte und Geschichte](11-places-and-people.md)
