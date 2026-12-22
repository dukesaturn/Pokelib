# 1. Kontext, Daten, Texte und Spielstände

[← Referenz](00-index.md)

**Auf dieser Seite**

| Eintrag | Wofür |
|---|---|
| [GameContext](#gamecontext) | Die Eingangstür zu allen Services |
| [DataRepository: `data`](#datarepository-data) | Liest, was in den JSONs steht |
| [LocalizationService: `localization`](#localizationservice-localization) | Übersetzte Texte und Sprachen |
| [Random: `random`](#random-random) | Die Zufallszahlen des Spiels |
| [SaveService: `save_service`](#saveservice-save_service) | Speichert und lädt das Spiel |
| [SaveSlotService: `save_slots(ordner)`](#saveslotservice-save_slotsordner) | Mehrere Spielstände in einem Ordner |

## GameContext

Er ist die Eingangstür. Du erzeugst ihn mit `create_game_context()` und fragst ihn nach den Services. Er muss länger leben als alles, was du von ihm bekommen hast.

### Methoden

| Methode | Gibt zurück |
|---|---|
| `new_game(id, name)` | einen neuen `GameState`, nach dem Event `new_game` |
| `save_slots(ordner)` | einen neuen `SaveSlotService`, deinen eigenen |
| alle anderen | eine Referenz auf den Service |

### Ersetzen

Nein. Die Schnittstelle ist öffentlich, aber die Bibliothek benutzt immer ihren eigenen Kontext.

## DataRepository: `data`

Liest alles, was in den JSONs steht.

### Methoden

| Inhalt | Liste | Suchen (kann nichts finden) | Holen (Fehler, wenn es fehlt) |
|---|---|---|---|
| Wesen | `natures()` | `find_nature` | `nature` |
| Wachstumskurven | `growth_rates()` | `find_growth_rate` | `growth_rate` |
| Attacken | `all_moves` | `find_move` | `move` |
| Fähigkeiten | `all_abilities()` | `find_ability` | `ability` |
| Items | `all_items()` | `find_item` | `item` |
| Arten | `all_species()` | `find_species`, `find_species_by_dex` | `species` |
| Trainer | `all_trainers()` | `find_trainer` | `trainer` |
| Gebäude | `all_buildings()` | `find_building` | `building` |
| Karten | `all_maps()` | `find_map` | `map` |
| Quests | `all_quests()` | `find_quest` | `quest` |
| Läden | `all_shops()` | `find_shop` | `shop` |

Dazu kommen `types`, `new_game_config()`, `world_config()`, `game_config()`, `battle_config()` und `is_known_flag(flag)`.

### Beispiel

```python
for species in game.data.all_species():
    print(f"{species.dex_number} {species.id}")

chart = game.data.types
multiplier = chart.effectiveness("water", "fire")

move = game.data.find_move("tackle")
if move:
    print(move.power)
```

### Was du damit tun kannst

- Einen vollständigen Pokédex mit Werten und Attacken.
- Einen Bildschirm, der ein Item oder eine Attacke erklärt.
- Wissen, auf welchen Karten eine Art lebt, aus `species.encounters`.
- Eine Typentabelle.

### Ersetzen

Nein. Du änderst die Daten mit `data_override_directory`. Die Formate stehen im Kapitel [Deine Inhalte](../guide/09-your-content.md). Ein falsches JSON löst beim Start `DataError` aus.

### Von der Bibliothek benutzt in

Fast alle Services.

## LocalizationService: `localization`

### Methoden

| Methode | Tut |
|---|---|
| `text(schluessel, parameter)` | den übersetzten Text, mit ersetzten `{name}` |
| `has(schluessel)` | sagt, ob der Schlüssel existiert |
| `language()`, `default_language` | aktuelle Sprache und Ersatzsprache |
| `languages()`, `language_name(id)` | für das Sprachmenü |
| `set_language(id)` | wechselt die Sprache im laufenden Betrieb |

Fehlt ein Schlüssel in der aktuellen Sprache, wird Englisch benutzt. Fehlt er auch dort, wird der Schlüssel selbst zurückgegeben.

### Beispiel

```python
for id in game.localization.languages():
    print(game.localization.language_name(id))

game.localization.set_language("de")
name = game.localization.text("species.pikachu")
```

### Was du damit tun kannst

Sprachmenü, eigene Texte in derselben Datei wie die der Bibliothek, Namen von Arten und Attacken.

### Ersetzen

Nicht innerhalb der Bibliothek. Du änderst die Texte in `locales/`, auch nur einige, oder fügst eine Sprache hinzu. `describe_battle_event` akzeptiert aber jeden `LocalizationService`: Dort kannst du deinen eigenen übergeben.

### Von der Bibliothek benutzt in

`item_service` (Meldungen), `battle_sessions` (Sätze und Menüs).

## Random: `random`

### Methoden

| Methode | Tut |
|---|---|
| `next_int(min, max)` | eine ganze Zahl, Grenzen eingeschlossen |
| `chance(prozent)` | wahr mit dieser Wahrscheinlichkeit |
| `next_double()` | zwischen 0 und 1 |

### Beispiel

```python
if game.random.chance(10):
    "Seltenes Event!\n"
```

### Was du damit tun kannst

Eigene Zufalls-Events, die den Seed des Spiels respektieren.

### Ersetzen

Nein. Du kannst `random_seed` festlegen, um wiederholbare Spiele zu haben, nützlich in Tests.

### Von der Bibliothek benutzt in

Pokémon-Factory, Kampf-Engine, KI, Begegnungen, Pension, Erkundung.

## SaveService: `save_service`

### Methoden

| Methode | Tut | Führt das Event aus |
|---|---|---|
| `save(state, file)` | schreibt das Spiel | nein |
| `save_game(state, file)` | wie oben | `game_saved` |
| `load_state(file)` | liest das Spiel wieder ein | `game_loaded` |
| `serialize`, `deserialize_state` | dasselbe auf einem String | `game_loaded` beim Lesen |
| `describe(file)` | eine Zusammenfassung `SaveSummary`, ohne zu laden | nein |
| `save(player, file)`, `load`, `serialize(player)`, `deserialize` | nur der Spieler, ohne Uhr und Einstellungen | nein |

Die Fehler sind `SaveError`.

### Beispiel

```python
game.save_service.save_game(state, "save.json")
loaded = game.save_service.load_state("save.json")

text = game.save_service.serialize(state)
summary = game.save_service.describe("save.json")
print(f"{summary.player_name} {summary.badges}")
```

### Was du damit tun kannst

Automatisches Speichern, Speichern in der Cloud (mit dem String), Vorschau im Hauptmenü.

### Ersetzen

Das Format nicht. Um woanders zu schreiben (Cloud, Datenbank, Verschlüsselung), benutze `serialize` und `deserialize_state` und kümmere dich selbst um den Transport. Für eigene Daten benutze `state.set_setting`.

### Von der Bibliothek benutzt in

`save_slots()`.

## SaveSlotService: `save_slots(ordner)`

### Methoden

| Methode | Tut |
|---|---|
| `list()` | die Slots, vom neuesten an, auch die beschädigten (`valid == false`) |
| `save(slot, state)`, `load(slot)` | schreibt und liest |
| `exists(slot)`, `remove(slot)`, `path(slot)`, `directory` | Verwaltung |

Der Name eines Slots hat höchstens 32 Zeichen: Buchstaben, Ziffern, `_` und `-`. Das `save` der Slots führt `game_saved` **nicht** aus. `load` führt `game_loaded` aus.

### Beispiel

```python
slots = game.save_slots("saves")
slots.save("slot-1", state)

for info in slots.list():
    print(info.slot, "" if info.valid else " (beschädigt)")
```

### Ersetzen

Ja, ganz einfach: Es ist ein eigenes Objekt von dir, du kannst eine andere Implementierung von `SaveSlotService` über `serialize` schreiben.
