# 1. Erste Schritte

[Italiano](../../../../it/porting/python/guide/01-first-steps.md) · [English](../../../../en/porting/python/guide/01-first-steps.md) · [Français](../../../../fr/porting/python/guide/01-first-steps.md) · [Español](../../../../es/porting/python/guide/01-first-steps.md) · [Index](../00-index.md)

## Was die Bibliothek tut und was du tust

| Pokélib übernimmt | Du übernimmst |
|---|---|
| Werte, Erfahrung, Entwicklungen | Grafik, Animationen, Sound |
| den ganzen Kampf, Runde für Runde | die Menüs, in denen der Spieler wählt |
| Kollisionen, Türen, wilde Begegnungen | die Kamera und die Steuerung |
| Läden, Quests, Spielstände | wann und wie alles gezeigt wird |

Du musst weder Regeln noch die Kampfschleife schreiben. Du lieferst zwei Dinge: die **Entscheidungen** des Spielers und die **Darstellung** dessen, was passiert.

## Die Idee in einer Minute

**Pokélib entscheidet, du fragst und zeichnest.** Dein gesamter Code liegt an vier Stellen:

| Du schreibst | Dient dazu | Pflicht? |
|---|---|---|
| die Spielschleife | Tasten lesen, einen Service aufrufen, zeichnen | ja ([12](12-game-loop.md)) |
| `BattleController` und `BattleObserver`, oder eine Sitzung | die Attacken wählen und den Kampf zeigen | ja ([6](06-battles.md)) |
| deine JSON-Daten | Karten, Städte, Läden, Trainer, Quests, Starter, Texte | ja für die Welt: `data/` enthält die 151 Arten, die Attacken und die Regeln, aber keine Spielinhalte ([9](09-your-content.md)) |
| deine Events | ändern, was in einem Moment des Spiels passiert | nein ([2](02-events.md)) |

Jede Aktion geht denselben Weg:

```python
if game.center.can_heal(player):
    game.center.heal(player)
```

Du **fragst**, ob es geht, du **tust** es, und die Bibliothek führt das [Event](02-events.md) aus, das die Regel enthält.

## Was du brauchst

Einen C++23-Compiler (getestet mit GCC 15, vorerst nur Linux), CMake 3.25+, Conan 2, Ninja und Python 3.10 oder neuer mit den Entwicklungs-Headern. Das C++ wird einmal kompiliert; danach schreibst du nur noch Python.

```bash
cd porting/Python
uv venv -p 3.13 .venv
conan install . -s build_type=Release -s compiler.cppstd=23 --build=missing
cmake --preset conan-release -DPython_EXECUTABLE=$PWD/.venv/bin/python
cmake --build --preset conan-release
```

## In dein Spiel einbinden

Das Paket wird in `porting/Python/build/Release/python/pokelib` erzeugt. Setze den Ordner, der es enthält, in den Suchpfad und importiere es:

```bash
export PYTHONPATH=$PWD/build/Release/python
python mein_spiel.py
```

Das Paket enthält auch `_native.pyi` und `py.typed`: Die Editoren vervollständigen die Namen und prüfen die Typen. Wie aus den C++-Namen Python-Namen werden: [Python](../01-python.md).

## Der Spielkontext

Alles beginnt mit einem einzigen Objekt:

```python
game = pokelib.create_game_context(language="de", random_seed=42)
```

`game` ist dein Zugangspunkt zu allem: Du fragst ihn nach einem **Service** und benutzt ihn. Beim Start lädt und prüft er die Daten; ist eine Datei falsch, löst er `pokelib.DataError` aus und sagt dir, welche Datei und welches Feld.

> **Regel zum Merken:** Halte `game` am Leben, solange du etwas benutzt, das aus ihm hervorgegangen ist (Pokémon, Spieler, Kämpfe).

## Das erste Programm

Ein Spieler, ein Starter und sein Name auf dem Bildschirm:

```python
import pokelib

game = pokelib.create_game_context()
state = game.new_game("player", "Rot")

state.player.receive_pokemon(game.pokemon_factory.create("charmander", 5))

starter = state.player.party[0]
name = game.localization.text("species." + starter.species.id)

print(f"{name} Lv. {starter.level}  KP {starter.hp}/{starter.max_hp}")
```

Hier sind schon die drei Schritte, die du immer wiederholen wirst: **einen Service anfordern**, **ihn aufrufen**, **das Ergebnis übersetzen**, bevor du es zeigst.

`state` ist dein Spielstand: Darin stecken der Spieler, die Spielzeit, die Weltuhr und die Einstellungen. Das ist es, was du speichern wirst.

## Die Services

| Service | Wofür | Kap. |
|---|---|---|
| `pokemon_factory` | Pokémon erzeugen | [3](03-pokemon.md) |
| `trainer_factory` | Spieler und Trainer erzeugen | [4](04-trainers.md) |
| `breeding`, `pokemon_trade` | Pension, Eier, Tausch | [4](04-trainers.md) |
| `evolutions`, `friendship`, `gifts` | Entwicklungen, Freundschaft, geschenkte Pokémon | [3](03-pokemon.md), [4](04-trainers.md) |
| `events` | [die Spielregeln ändern](02-events.md) | [2](02-events.md) |
| `item_service` | Items benutzen | [5](05-items.md) |
| `battle_engine`, `battle_sessions`, `battle_ais` | Kämpfe und KIs | [6](06-battles.md) |
| `localization`, `random` | Text und Zufallszahlen | [7](07-text-and-random.md) |
| `save_service`, `save_slots(ordner)` | Spielstände | [8](08-saving.md) |
| `data` | Arten, Attacken, Items... lesen | [9](09-your-content.md) |
| `world`, `encounters` | Karten und wilde Pokémon | [10](10-world.md) |
| `time_of_day`, `clock`, `defeat` | Tageszeit, Uhr, Niederlage | [10](10-world.md) |
| `shops`, `center` | Läden, Heilung, PC | [11](11-places-and-people.md) |
| `trainer_encounters`, `interactions` | Trainer, Personen, Gegenstände am Boden | [11](11-places-and-people.md) |
| `story`, `quests`, `events`, `descriptive_events` | die Geschichte | [11](11-places-and-people.md) |
| `exploration` | „ich habe oben gedrückt“: er erledigt alles | [12](12-game-loop.md) |

## Fehler

| Exception | Wann |
|---|---|
| `DataError` | fehlende oder falsche Daten, unbekannte Id |
| `SaveError` | Spielstand unlesbar oder nicht schreibbar |
| `WorldError` | du hast etwas Unmögliches verlangt (außerhalb eines Centers heilen) |

Fast jede Aktion, die scheitern kann, hat eine Frage, die du vorher stellen kannst (`can_enter`, `can_use`, `can_buy`...): Benutze sie, um Menüeinträge ein- und auszuschalten.

## Wenn du dich verirrst

In `examples/` liegt für jede Funktion ein kleines ausführbares Programm, und in `game_template/` ein vollständiges Spiel zum Abschreiben.

Weiter: [2. Events](02-events.md)
