# 8. Speichern und Laden

[Italiano](../../../../it/porting/python/guide/08-saving.md) · [English](../../../../en/porting/python/guide/08-saving.md) · [Français](../../../../fr/porting/python/guide/08-saving.md) · [Español](../../../../es/porting/python/guide/08-saving.md) · [Index](../00-index.md)

## Kurz gesagt

| Ich will... | Ich benutze |
|---|---|
| speichern | `save_service.save_game(state, file)` |
| laden | `save_service.load_state(file)` |
| mehrere Slots | `save_slots("saves").list()` |
| eigene Daten | `state.set_setting("schluessel", "wert")` |

- **Events, die ausgelöst werden:** `game_saved`, `game_loaded`
- **Das kannst du ändern:** wohin geschrieben wird, mit `serialize`; das Format nicht
- **Alle Details:** [Spielstände](../reference/01-context-data.md)

## Eine Zeile zum Speichern, eine zum Laden

```python
game.save_service.save(state, "spielstand.json")
fortsetzung = game.save_service.load_state("spielstand.json")
```

Es wird alles gespeichert: Team, PC, Beutel, Geld, Orden, Pokédex, Pension, Position, geschnittene Büsche, Story-Flags, Quests, Spielzeit, Uhr und Einstellungen. Die NPCs werden nicht gebraucht: Sie werden aus den Daten rekonstruiert. **Der laufende Kampf wird nicht gespeichert**: Speichere davor oder danach.

Das Schreiben ist atomar: Fällt der Strom aus, bleibt die alte Datei unversehrt.

Wenn du auf das Speichern reagieren willst (eine Meldung, einen Sound), benutze `save_game`: Es schreibt dieselbe Datei und führt das Event `game_saved` aus.

```python
game.save_service.save_game(state, "spielstand.json")
```

`save` und die Slots führen das Event nicht aus. Beim Laden wird immer `game_loaded` ausgelöst.

## Mehrere Slots

Für das klassische Menü „Fortsetzen / Neues Spiel“:

```python
slot = game.save_slots("spielstaende")
slot.save("eins", state)

for info in slot.list():  # vom neuesten an
    if not info.valid:
        continue  # info.error sagt, warum
    print(f"{info.slot}: {info.summary.player_name}, Orden {info.summary.badges}")

geladen = slot.load("eins")
slot.remove("eins")
```

`list()` lädt die Spielstände nicht: Es liest nur die Zusammenfassung (Name, Geld, Orden, Team, Gefangene, Zeit, Karte). Die Namen der Slots bestehen aus 1-32 Buchstaben, Ziffern, `_` oder `-`.

## Deine Einstellungen

`GameState` hat ein kleines Wörterbuch für das, was du dir merken willst:

```python
state.set_setting("textgeschwindigkeit", "hoch")
state.setting("textgeschwindigkeit", "normal")  # "normal", wenn es nicht existiert
```

## Wenn etwas schiefgeht

```python
try:
    spiel = game.save_service.load_state("save.json")
except pokelib.SaveError as fehler:
    print(fehler)    # sagt, welches Feld falsch ist
```

Die Datei wird vollständig geprüft: Ein manipulierter Spielstand oder einer mit Inhalten, die es nicht mehr gibt, wird abgelehnt, nicht halb geladen. Vorsicht, wenn du Arten, Attacken oder Items nach der Veröffentlichung des Spiels aus den Daten **entfernst**.

Die Spielstände der früheren Versionen des Formats (von 1 bis 5) lassen sich weiterhin lesen.

## Ohne Datei

Für die Cloud oder eine Konsole mit eigenen APIs arbeitest du mit Strings:

```python
text = game.save_service.serialize(state)
fortsetzung = game.save_service.deserialize_state(text)
```

Beispiele: `save_service_example`, `save_slots_example`, `game_state_example`.

Weiter: [9. Deine Inhalte](09-your-content.md)
