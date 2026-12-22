# Python

[Italiano](../../../it/porting/python/01-python.md) · [English](../../../en/porting/python/01-python.md) · [Français](../../../fr/porting/python/01-python.md) · [Español](../../../es/porting/python/01-python.md) · [Index](../../00-index.md)

`porting/Python/` kapselt **die gesamte öffentliche API** von Pokélib (`include/pokelib/`) mit pybind11, sodass ein Spiel in Python auf denselben Regeln, denselben Daten und denselben Spielstanddateien wie in C++ geschrieben werden kann. Alles, was der Leitfaden über die Bibliothek sagt, gilt auch in Python: Dieses Kapitel erklärt nur, wie sich die Namen ändern und was anders ist.

| Seite | Was sie enthält |
|---|---|
| **Python** (diese Seite) | Build, erstes Programm, Namensregeln, Eigentum an Objekten, Threads, Fehler, Typen |
| [Python-Leitfaden und -Referenz](00-index.md) | der ganze Leitfaden und die Referenz von C++, für Python neu geschrieben: dieselben Kapitel, dieselben Erklärungen, Python-Code |
| [API: Services](03-python-api-services.md) | jeder Service und jedes Mitglied, aus dem Paket erzeugt |
| [API: Modelle](04-python-api-model.md) | `Pokemon`, `Player`, `Bag`, `GameState`, die Kampfansicht und die Werttypen |
| [API: Daten, Werte und Enums](05-python-api-data.md) | Arten, Attacken, Items, Karten, Konfiguration, Ergebnisse, Enums, Funktionen |
| [Beispiele und Tests](06-python-examples.md) | die Skripte in `porting/Python/examples/` und wie das Paket getestet wird |

## Build

Du brauchst, was die Bibliothek braucht (GCC, CMake, Conan 2, Ninja), plus ein Python mit den Entwicklungs-Headern: ein Python von `uv` oder das des Systems mit seinem `-devel`-Paket. Getestet mit Python 3.13 unter Linux.

```bash
cd porting/Python
uv venv -p 3.13 .venv
conan install . -s build_type=Release -s compiler.cppstd=23 --build=missing
cmake --preset conan-release -DPython_EXECUTABLE=$PWD/.venv/bin/python
cmake --build --preset conan-release
ctest --test-dir build/Release --output-on-failure
```

Das Paket wird in `build/Release/python/pokelib` erzeugt. Füge seinen übergeordneten Ordner zu `PYTHONPATH` hinzu:

```bash
export PYTHONPATH=$PWD/build/Release/python
.venv/bin/python examples/battle_engine_example.py
```

Der Ordner des Pakets enthält `_native.*.so` (die Bindings), `__init__.py` (die Klassen zum Erweitern), `_native.pyi` und `py.typed` (die Typen, siehe [Typen](#typen-und-autovervollständigung)).

## Ein kleines Programm

```python
import pokelib


class ErsteAttacke(pokelib.BattleController):
    def choose_action(self, battle):
        return pokelib.BattleAction.fight(0)

    def choose_switch(self, battle):
        return battle.first_able_index(0)


class Ausgabe(pokelib.BattleObserver):
    def __init__(self, text):
        self.text = text

    def on_event(self, event):
        print(pokelib.describe_battle_event(event, self.text))


game = pokelib.create_game_context()
state = game.new_game("player", "Rot")
state.player.receive_pokemon(game.pokemon_factory.create("charmander", 8))

wild = game.pokemon_factory.create("pidgey", 5)
setup = pokelib.BattleSetup.against_wild(state.player, wild)
game.battle_engine.run(setup, ErsteAttacke(), Ausgabe(game.localization))

game.save_service.save(state, "save.json")
```

`create_game_context()` akzeptiert nur benannte Argumente: `data_override_directory` (deine Inhalte, siehe [Kapitel 9](../../guide/09-your-content.md)), `language` und `random_seed`.

## Namensregeln

Die Zuordnung ist mechanisch, du kannst also ein C++-Kapitel lesen und die Python-Zeile schreiben, ohne eine Tabelle zu konsultieren.

| C++ | Python |
|---|---|
| `createGameContext(options)` | `create_game_context(data_override_directory=..., language=..., random_seed=...)` |
| `game->pokemonFactory()` | `game.pokemon_factory`: Jeder Service ist eine schreibgeschützte Property |
| `takeDamage`, `maxHp()`, `isFainted()` | `take_damage`, `max_hp`, `is_fainted`: Die Methoden sind in `snake_case`, die Getter ohne Argumente sind **Properties** |
| `setNickname(name)` | `set_nickname(name)`; bei manchen Objekten auch eine beschreibbare Property (`player.location = location`) |
| `Status::BadPoison`, `Direction::Up` | `Status.BAD_POISON`, `Direction.UP`: Die Mitglieder der Enums sind in `GROSSBUCHSTABEN_MIT_UNTERSTRICHEN` |
| `OptionalRef<const T>`, `std::optional<T>` | der Wert oder `None` |
| `std::vector<T>`, `std::map<K, V>` | `list`, `dict` (Kopien) |
| `std::filesystem::path` | `str` oder `pathlib.Path` |
| `raise(player, level)` (`raise` ist ein reserviertes Wort in Python) | `raise_level(player, level)` |
| `TimePeriod::from`, `to` (`from` ist ein reserviertes Wort) | `start_hour`, `end_hour` |
| `IBattleController`, `IBattleObserver`, `IBattleAI` | erweitere `BattleController`, `BattleObserver`, `BattleAI` |
| `IGameEvent`, `IDescriptiveEvent`, `IStatusEffect` | erweitere `GameEvent`, `DescriptiveEvent`, `StatusEffect` |
| `createAiController(game->battleAis().create(id))` | `game.battle_ais.create_controller(id)` |
| `BattleSetup::againstWild(p, w).withWeather(id)` | `BattleSetup.against_wild(p, w, weather=id)` |
| `EventPayload{subject, index, amount}` | Argumente `subject=`, `index=`, `amount=` von `events.run`; `index` ist `None`, wenn es fehlt |
| `DataError`, `SaveError`, `WorldError` | Exceptions mit denselben Namen, alle von `RuntimeError` abgeleitet |
| `std::out_of_range`, `std::invalid_argument` | `IndexError`, `ValueError` |

Jeder Service hat in den API-Kapiteln seinen eigenen Abschnitt, mit seinen Mitgliedern und dem Namen der C++-Methode, die jedes kapselt, sodass man in der [Referenz](../../reference/00-index.md) nachschlagen kann.

## Was bereitgestellt wird

Alle Services von `IGameContext`: `data`, `localization`, `random`, `pokemon_factory`, `item_service`, `trainer_factory`, `battle_ais`, `battle_engine`, `battle_sessions`, `time_of_day`, `clock`, `defeat`, `pokemon_trade`, `breeding`, `evolutions`, `gifts`, `friendship`, `pokedex`, `obedience`, `status_effects`, `world`, `encounters`, `story`, `events`, `descriptive_events`, `interactions`, `exploration`, `quests`, `shops`, `center`, `trainer_encounters`, `save_service`, dazu `new_game` und `save_slots`.

Du kannst Verhalten aus Python **ersetzen oder hinzufügen**, überall dort, wo C++ es erlaubt: Spiel-Events (`events.add`, `events.replace`), beschreibende Events, Kampf-Controller und -Observer, gegnerische KIs (`battle_ais.add`) und das Verhalten der Status (`status_effects.add`, `status_effects.replace`). Auch die Event-Observer funktionieren (`events.add_observer`). Siehe das [Kapitel Kämpfe in Python](guide/06-battles.md).

Nicht bereitgestellt: `core/`, die private Basis der Bibliothek, und die C++-Implementierungsklassen (`src/`). Die Services lassen sich nicht ganz durch ein Python-Objekt ersetzen; ersetze die Events und Status, die sie benutzen.

## Was sich gegenüber C++ ändert

- **Kopien.** Ein Pokémon an ein Team, den PC oder die Pension zu geben, bewahrt eine *Kopie* davon auf. Wenn du danach deine Variable änderst, ändert sich die aufbewahrte nicht.
- **Die Team-Plätze sind lebendige Ansichten.** `player.party[i]` ist eine Ansicht des **Platzes** `i`: Sie ändert das Team und zeigt nach einem Tausch oder einer Entfernung, was in diesem Platz ist (`IndexError`, wenn er leer ist). Benutze `.copy()`, um ein Pokémon zu behalten.
- **Pokémon, die aus einem Service kommen, sind Kopien**: die aus Kampf, PC, Pension, `encounters.roll`, `exploration.step`. Lies sie; erwarte nicht, dass Änderungen bleiben. Um eines zu behalten, gib es dem Spieler.
- **Die Ansicht `battle` verfällt.** Das `battle`, das an einen Controller oder eine KI übergeben wird, ist nur während dieses Aufrufs gültig. Es danach zu benutzen löst `RuntimeError` aus.
- **Listen und Strukturen sind Kopien.** Was eine Property zurückgibt (`player.badges`, `map.trainers`, `player.location`), ist eine Kopie: Ändere den Spieler mit seinen Methoden oder weise die Property zu (`player.location = location`).
- **Die Lebensdauern werden für dich verwaltet.** Jedes Objekt hält den Kontext am Leben, aus dem es stammt, daher ist `species = create_game_context().data.species("pikachu")` sicher.
- **Overloads.** Wo C++ einen kürzeren Overload hat, hat Python ein optionales Argument: `onInteract(player)` und `onInteract(player, direction)` werden zu `on_interact(player, direction=None)`. Wo die beiden Overloads verschiedene Dinge nehmen, bleiben beide: `encounters.on_step(player, hour)` und `encounters.on_step(state)`.

## Fehler

Die C++-Exceptions werden zu Python-Exceptions mit demselben Namen: `pokelib.DataError`, `pokelib.SaveError`, `pokelib.WorldError`, alle von `RuntimeError` abgeleitet. `std::out_of_range` ist `IndexError`, `std::invalid_argument` ist `ValueError`.

Eine Exception, die **innerhalb eines eigenen Callbacks** (ein Controller, eine KI, ein Event, ein Observer, ein Status) ausgelöst wird, durchquert den C++-Code und kommt bei der Zeile an, die die Arbeit gestartet hat: `game.battle_engine.run(...)` löst dein `KeyError` aus. Eine Kampfsitzung dagegen meldet sie in `BattleFinished.error`, weil sie auf einem eigenen Thread läuft.

## Threads

`game.battle_sessions` lässt jeden Kampf auf einem **Hintergrund-Thread** laufen (wie in C++). Das Python-Paket gibt die GIL frei, solange die Engine arbeitet, und nimmt sie jedes Mal wieder, wenn sie deinen Code aufruft, daher gilt:

- deine Callbacks (Events, KIs, Observer) können auf diesem Thread laufen: Fasse von dort aus nicht ohne Vorsicht anderen Python-Zustand an;
- lies oder ändere nicht den `Player`, der in einer Sitzung steckt, bevor sie beendet ist: Der Kampf besitzt ihn;
- das Sitzungsobjekt fallen zu lassen, stoppt den Kampf, ohne auf eine Entscheidung zu warten.

`battle_engine.run` und `trainer_encounters.challenge` laufen synchron auf deinem Thread. Der ganze Rest der Bibliothek ist single-threaded: Rufe ihn immer nur von einem Thread gleichzeitig auf.

## Typen und Autovervollständigung

Das Paket enthält `_native.pyi` und eine Markierung `py.typed`, sodass Editoren und `mypy` jede Klasse, Property und Signatur kennen. Der Stub wird aus dem kompilierten Modul erzeugt:

```bash
python3 scripts/build_python_stubs.py
```

Derselbe Stub speist die API-Seiten dieser Dokumentation (`python3 scripts/build_python_api.py`). Führe beide aus, nachdem du die Bindings geändert hast, und baue dann das HTML mit `python3 scripts/build_docs.py` neu.

Der Stub wird mit `pybind11-stubgen` erzeugt, das einmal in der Umgebung des Pakets installiert wird:

```bash
uv pip install --python porting/Python/.venv/bin/python pybind11-stubgen
```

Unter Windows ist der Interpreter `porting\Python\.venv\Scripts\python.exe`: Übergib ihn an `uv pip install --python` und an die Variable `PYTHON`, und verwende `py` statt `python3`.

## Grenzen

- Das Python-Paket braucht geladene Daten: Ohne `data_override_directory` hast du die Basisdaten der Bibliothek (Regeln, Pokémon, Attacken) und keine Karte und keinen Trainer. Die Beispiele benutzen `tests/data`, die reichhaltigste Testwelt.
- Die Services sind nicht ganz ersetzbar, nur die oben aufgeführten Events, Status, KIs und Controller.
- Das Objekt `Battle` ist ein schreibgeschützter Schnappschuss; nur die Engine ändert einen Kampf.
