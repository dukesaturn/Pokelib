# 4. Welt

[← Referenz](00-index.md)

Kapitel des Leitfadens: [Die Welt](../guide/10-world.md), [Die Spielschleife](../guide/12-game-loop.md).

**Auf dieser Seite**

| Eintrag | Wofür |
|---|---|
| [ExplorationService: `exploration`](#explorationservice-exploration) | Eine gedrückte Taste, ein Aufruf |
| [WorldService: `world`](#worldservice-world) | Position, Felder, Gebäude und Fliegen |
| [EncounterService: `encounters`](#encounterservice-encounters) | Wilde Pokémon, Angeln und Schutz-Items |
| [InteractionService: `interactions`](#interactionservice-interactions) | Sprechen und aufsammeln |
| [ClockService: `clock`](#clockservice-clock) | Die Spielzeit |
| [TimeOfDayService: `time_of_day`](#timeofdayservice-time_of_day) | Die Tageszeiten |

## ExplorationService: `exploration`

Er ist der Service auf hoher Ebene: eine gedrückte Taste, ein Aufruf.

### Methoden

| Methode | Tut |
|---|---|
| `step(state, richtung)` | Türen, Bewegung, Events, Trainer, Begegnungen |
| `confirm(state)` | die Aktionstaste: Türen, Dialoge, Gegenstände, Events |
| `view(player)` | eine `WorldView` zum Zeichnen |
| `fly_to(player, karte)` | Fliegen, mit seinen Events |
| `wild_battle(player, wilde)` | das fertige `BattleSetup` |
| `finish_wild(player, ergebnis, gegner)` | führt `wild_victory`, `caught` oder `fled` aus |

### Beispiel

```python
result = game.exploration.step(state, pokelib.Direction.UP)
if result.outcome == pokelib.StepOutcome.NEEDS_MOVE:
    print(f"Es braucht {result.required_move}")
if result.wild_encounter:
    session = game.battle_sessions.wild(player, result.wild)
if result.trainer_id:
    session = game.battle_sessions.trainer(player, result.trainer_id)
view = game.exploration.view(player)
```

### Was du damit tun kannst

Die ganze Schleife eines Abenteuers, in 2D oder 3D.

### Ersetzen

Wenn dir die Reihenfolge der Regeln nicht gefällt, schreibe deine eigene Schleife mit `world`, `events`, `trainer_encounters` und `encounters`. Beachte, dass dann `map_enter`, `talk`, `step_taken` und ähnliche nicht von selbst starten: Du führst sie mit `events.run` aus.

### Von der Bibliothek benutzt in

Keinem. Eine Hülle genügt.

## WorldService: `world`

Er ist die niedrige Ebene: Position und Felder, ohne Events.

### Methoden

| Methode | Tut |
|---|---|
| `current_map`, `current_building`, `tile_at` | wo du bist |
| `check(player, richtung)` | was passieren würde |
| `move(player, richtung)` | bewegt sich |
| `can_destroy`, `destroy` | Zerschneider, Zertrümmerer |
| `fly_destinations`, `can_fly`, `fly_to` | Fliegen |
| `can_enter`, `enter`, `can_leave`, `leave` | Gebäude |
| `mark_visited(player, karte)` | markiert die Karte als besucht (nützlich fürs Fliegen): Das tut das Event `map_enter` |
| `turn(player, richtung)` | dreht den Spieler: Das tun `building_enter`, `building_exit` und `fly_to` |
| `location_exists(player)`, `move_to_start(player)` | gibt es die gespeicherte Karte noch? und stell ihn an den Anfang zurück: Sie werden von `game_loaded` benutzt |

`MoveCheck` sagt `Moved`, `Warped`, `Blocked` oder `NeedsMove`. Während einer Szene ist alles gesperrt.

### Beispiel

```python
if game.world.can_destroy(player):
    game.world.destroy(player)
if game.world.check(player, pokelib.Direction.LEFT).allowed:
    game.world.move(player, pokelib.Direction.LEFT)
```

### Was du damit tun kannst

Minikarte, automatische Wege, ein Cursor, der zeigt, wohin man gehen kann.

### Ersetzen

Nein. Felder, Karten und Flugpunkte stehen in den JSONs.

### Von der Bibliothek benutzt in

Events, Interaktionen, Erkundung, Begegnungen, Läden, Center, Trainer.

## EncounterService: `encounters`

### Methoden

| Methode | Tut |
|---|---|
| `table(karte, typ, uhrzeit)` | wem man begegnen kann, mit Gewichten |
| `roll(karte, typ, uhrzeit)` | zieht eines |
| `on_step(state)` | der Wurf bei jedem Schritt: Feld, Fähigkeit, Schutz-Item |
| `can_fish`, `fish` | Angeln |
| `use_repel(player, item)` | Schutz-Item |

### Beispiel

```python
for entry in game.encounters.table("route_1", "grass", 12):
    print(f"{entry.species_id} {entry.weight}")
if game.encounters.can_fish(player, "old_rod"):
    hooked = game.encounters.fish(state, "old_rod")
```

### Was du damit tun kannst

Habitat-Seite des Pokédex, raschelndes Gras, erzwungene Begegnungen.

### Ersetzen

Nein. Wer wo erscheint, entscheidest du in `encounters` in den JSONs der Arten. Die Wahrscheinlichkeit in den Feldern von `config/world.json`.

### Von der Bibliothek benutzt in

Erkundung.

## InteractionService: `interactions`

`interact(player, richtung)` schaut auf das Feld davor: Er spricht, sammelt auf oder findet ein Event. Er setzt die Flags und löst bei einem Gegenstand am Boden das Event `item_found` aus, das ihn in den Beutel legt oder, wenn der voll ist, in den PC (`pokelib.InteractionKind.PICKUP_TO_PC`). Passt er nirgends hinein (`PickupBagFull`), bleibt er auf der Karte. Er gibt die Id des Events zurück, **führt es aber nicht aus**: Das tut `exploration.confirm`.

### Beispiel

```python
found = game.interactions.interact(player)
if found.kind == pokelib.InteractionKind.TALK:
    print(game.localization.text(found.text_key))
```

### Ersetzen

Nein. Personen und Gegenstände stehen in den JSONs der Karten.

### Von der Bibliothek benutzt in

Erkundung.

## ClockService: `clock`

### Methoden

| Methode | Tut |
|---|---|
| `day`, `hour`, `minute`, `period` | lesen die Spielzeit |
| `advance(state, realeSekunden)` | lässt die Zeit vergehen, zählt die Spielzeit |
| `skip_minutes(state, minuten)` | springt vor |
| `set_time(state, stunde, minute)` | stellt die Uhrzeit ein |

Er führt `time_of_day_changed` aus. Die Uhr schreitet nur voran, wenn du sie aufrufst.

### Beispiel

```python
game.clock.advance(state, 1)
game.clock.set_time(state, 22)
print(game.clock.period(state).id)
```

### Was du damit tun kannst

Tageslicht, Schlafen, nächtliche Events.

### Ersetzen

Geschwindigkeit und Startzeit in `config/world.json`. Du kannst die Uhrzeit des Computers benutzen, indem du `set_time` aufrufst.

### Von der Bibliothek benutzt in

Begegnungen, Erkundung.

## TimeOfDayService: `time_of_day`

`periods`, `period_at(uhrzeit)`, `matches(periodenId, uhrzeit)`.

### Beispiel

```python
now = game.time_of_day.period_at(21)
print(now.id)
```

### Ersetzen

Die Tageszeiten stehen in `config/world.json`.

### Von der Bibliothek benutzt in

Uhr, Begegnungen.
