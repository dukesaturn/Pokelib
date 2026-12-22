# Python: Beispiele und Tests

[Italiano](../../../it/porting/python/06-python-examples.md) · [English](../../../en/porting/python/06-python-examples.md) · [Français](../../../fr/porting/python/06-python-examples.md) · [Español](../../../es/porting/python/06-python-examples.md) · [Python](01-python.md) · [Index](../../00-index.md)

## Beispiele

`porting/Python/examples/` hat **ein Skript für jeden Service**, parallel zu `examples/` der C++-Bibliothek. Jedes läuft für sich und gibt aus, was es tut:

```bash
export PYTHONPATH=$PWD/porting/Python/build/Release/python
porting/Python/.venv/bin/python porting/Python/examples/exploration_example.py
```

Alle laden die Beispielwelt (`tests/data`: Karten, Trainer, ein Laden, eine Liga) mit `example_world.create_game()`, die Ausgabe ist also bei jedem Lauf dieselbe: Die Seeds sind fest.

| Skript | Service | Was es zeigt |
|---|---|---|
| `data_repository_example.py` | `data` | Typen, Wesen, Wachstumskurven, Arten und Attacken; ungültige Daten (übergib einen Ordner als Argument) |
| `random_example.py` | `random` | Generatoren mit Seed und wiederholbare Folgen |
| `localization_example.py` | `localization` | Sprachen, Texte mit Platzhaltern |
| `pokemon_factory_example.py` | `pokemon_factory` | Art und Level, `PokemonSpec`, Wiederherstellung eines gespeicherten Zustands |
| `item_service_example.py` | `item_service`, `Bag` | Trank, Gegengift, ein Entwicklungsstein und ein Sonderbonbon, aus dem Beutel benutzt |
| `trainer_factory_example.py` | `trainer_factory` | der Spieler und ein NPC aus den Daten |
| `battle_engine_example.py` | `battle_engine` | ein ganzer Kampf mit einem Controller und einem Observer |
| `battle_mechanics_example.py` | `battle_engine` | Wandler und Kampfverlauf, vom Controller gelesen |
| `battle_session_example.py` | `battle_sessions` | einen Kampf Einzelbild für Einzelbild abfragen |
| `status_effects_example.py` | `status_effects`, `events` | das Verhalten der Verbrennung ersetzen; ein Event-Observer |
| `save_service_example.py` | `save_service` | einen Spieler speichern und laden, die Zusammenfassung eines Spielstands, eine beschädigte Datei |
| `save_slots_example.py` | `save_slots` | benannte Slots, Liste, Löschen |
| `world_service_example.py` | `world` | laufen, Gebäude, Feld-Attacken, Fliegen |
| `time_of_day_example.py` | `time_of_day` | die Tageszeiten |
| `clock_example.py` | `clock` | die Spieluhr vorstellen |
| `encounter_service_example.py` | `encounters` | Begegnungstabellen und Würfe |
| `encounter_modifiers_example.py` | `encounters` | Begegnungen pro Schritt, mit und ohne Schutz-Item; Angeln |
| `shop_service_example.py` | `shops` | kaufen, verkaufen und die Fehlerergebnisse |
| `center_service_example.py` | `center` | Heilung und PC |
| `story_service_example.py` | `story` | Flags und Bedingungen |
| `quest_example.py` | `quests` | Aufträge starten, voranbringen und abschließen |
| `interaction_example.py` | `interactions` | sprechen und Gegenstände aufheben |
| `trainer_encounter_example.py` | `trainer_encounters` | bemerkt werden und einen Trainer herausfordern |
| `event_service_example.py` | `events` | Events hinzufügen und ersetzen, auslösen |
| `descriptive_event_example.py` | `descriptive_events` | eine Szene, die eine andere verkettet |
| `defeat_example.py` | `defeat` | was passiert, wenn der Spieler verliert |
| `game_state_example.py` | `GameState` | Spielzeit, Einstellungen, Spieluhr und ein gespeicherter Zustand |
| `trade_example.py` | `pokemon_trade` | ein Tausch mit Entwicklung und Entwicklungen durch Freundschaft |
| `breeding_example.py` | `breeding` | die Pension, die Eier, das Schlüpfen |
| `collection_example.py` | `Bag`, `item_service` | Items für Werte und AP, wiederholbare Attacken, ein schillerndes Pokémon |
| `exploration_example.py` | `exploration` | die Aufrufe der Spielschleife: step, view, confirm |
| `standard_rules_example.py` | `events`, `evolutions`, `obedience`, `center`, `pokedex` | die Standard-Events ersetzen und beobachten |

`console.py` enthält die Controller und den Observer, die die Kampfbeispiele teilen; `example_world.py` ist die Hilfe, die den Kontext auf `tests/data` zeigen lässt.

## Tests

```bash
ctest --test-dir porting/Python/build/Release --output-on-failure
```

startet `python -m unittest discover` auf `porting/Python/tests/`:

| Datei | Was sie prüft |
|---|---|
| `test_bindings.py` | jedes Beispiel läuft, Lebensdauer der Objekte, Team-Ansichten, verfallene Kampfansichten, Callbacks, die Exceptions auslösen, eine Python-KI, Kampfformen, Zustand der Verwandlung |
| `test_flow.py` | `Status` als Wert, ein eigener `StatusEffect`, Inhalt der Events und Observer, Erkundung, Kampfsitzungen (mit den integrierten Kämpfen, mit einem Python-Kampf, einem fehlschlagenden Kampf, einer verlassenen Sitzung), Geschenke, Entwicklungen, Freundschaft, Pokédex, Gehorsam, PC, Aufträge, Läden, Spielstände, Konfiguration |
| `test_docs.py` | jeder Codeblock des [Python-Leitfadens und der -Referenz](00-index.md) ist gültiges Python, auf Englisch, Italienisch, Französisch, Spanisch und Deutsch |

Wenn du ein Binding hinzufügst, füge das Beispiel hinzu (ein neuer Service hat immer eines), einen Test und die Zeile in den API-Seiten (führe `python3 scripts/build_python_stubs.py` aus, dann `python3 scripts/build_python_api.py`).
