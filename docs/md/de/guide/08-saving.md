# 8. Speichern und Laden

[Italiano](../../it/guide/08-saving.md) · [English](../../en/guide/08-saving.md) · [Français](../../fr/guide/08-saving.md) · [Español](../../es/guide/08-saving.md) · [Index](../00-index.md)

## Kurz gesagt

| Ich will... | Ich benutze |
|---|---|
| speichern | `saveService().saveGame(state, file)` |
| laden | `saveService().loadState(file)` |
| mehrere Slots | `saveSlots("saves")->list()` |
| eigene Daten | `state.setSetting("schluessel", "wert")` |

- **Events, die ausgelöst werden:** `game_saved`, `game_loaded`
- **Das kannst du ändern:** wohin geschrieben wird, mit `serialize`; das Format nicht
- **Alle Details:** [Spielstände](../reference/01-context-data.md)

## Eine Zeile zum Speichern, eine zum Laden

```cpp
game->saveService().save(state, "spielstand.json");
pokelib::GameState fortsetzung = game->saveService().loadState("spielstand.json");
```

Es wird alles gespeichert: Team, PC, Beutel, Geld, Orden, Pokédex, Pension, Position, geschnittene Büsche, Story-Flags, Quests, Spielzeit, Uhr und Einstellungen. Die NPCs werden nicht gebraucht: Sie werden aus den Daten rekonstruiert. **Der laufende Kampf wird nicht gespeichert**: Speichere davor oder danach.

Das Schreiben ist atomar: Fällt der Strom aus, bleibt die alte Datei unversehrt.

Wenn du auf das Speichern reagieren willst (eine Meldung, einen Sound), benutze `saveGame`: Es schreibt dieselbe Datei und führt das Event `game_saved` aus.

```cpp
game->saveService().saveGame(state, "spielstand.json");
```

`save` und die Slots führen das Event nicht aus. Beim Laden wird immer `game_loaded` ausgelöst.

## Mehrere Slots

Für das klassische Menü „Fortsetzen / Neues Spiel“:

```cpp
auto slot = game->saveSlots("spielstaende");
slot->save("eins", state);

for (const pokelib::SaveSlotInfo& info : slot->list()) {   // vom neuesten an
    if (!info.valid)
        continue;   // info.error sagt, warum
    std::cout << info.slot << ": " << info.summary.playerName << ", Orden "
              << info.summary.badges << '\n';
}

pokelib::GameState geladen = slot->load("eins");
slot->remove("eins");
```

`list()` lädt die Spielstände nicht: Es liest nur die Zusammenfassung (Name, Geld, Orden, Team, Gefangene, Zeit, Karte). Die Namen der Slots bestehen aus 1-32 Buchstaben, Ziffern, `_` oder `-`.

## Deine Einstellungen

`GameState` hat ein kleines Wörterbuch für das, was du dir merken willst:

```cpp
state.setSetting("textgeschwindigkeit", "hoch");
state.setting("textgeschwindigkeit", "normal");   // "normal", wenn es nicht existiert
```

## Wenn etwas schiefgeht

```cpp
try {
    auto spiel = game->saveService().loadState("spielstand.json");
} catch (const pokelib::SaveError& fehler) {
    std::cerr << fehler.what() << '\n';   // sagt, welches Feld falsch ist
}
```

Die Datei wird vollständig geprüft: Ein manipulierter Spielstand oder einer mit Inhalten, die es nicht mehr gibt, wird abgelehnt, nicht halb geladen. Vorsicht, wenn du Arten, Attacken oder Items nach der Veröffentlichung des Spiels aus den Daten **entfernst**.

Die Spielstände der früheren Versionen des Formats (von 1 bis 5) lassen sich weiterhin lesen.

## Ohne Datei

Für die Cloud oder eine Konsole mit eigenen APIs arbeitest du mit Strings:

```cpp
const std::string text = game->saveService().serialize(state);
auto fortsetzung = game->saveService().deserializeState(text);
```

Beispiele: `save_service_example`, `save_slots_example`, `game_state_example`.

Weiter: [9. Deine Inhalte](09-your-content.md)
