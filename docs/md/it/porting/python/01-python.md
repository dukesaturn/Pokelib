# Python

[English](../../../en/porting/python/01-python.md) · [Indice](../../00-index.md)

`porting/Python/` incapsula **tutta l'API pubblica** di Pokélib (`include/pokelib/`) con pybind11, così un gioco si può scrivere in Python sopra le stesse regole, gli stessi dati e gli stessi file di salvataggio del C++. Tutto ciò che la guida dice della libreria vale anche in Python: questo capitolo spiega solo come cambiano i nomi e cosa è diverso.

| Pagina | Cosa contiene |
|---|---|
| **Python** (questa pagina) | build, primo programma, regole sui nomi, proprietà degli oggetti, thread, errori, tipi |
| [Guida e reference Python](00-index.md) | tutta la guida e la reference del C++ riscritte per Python: stessi capitoli, stesse spiegazioni, codice Python |
| [API: servizi](03-python-api-services.md) | ogni servizio e ogni membro, generato dal pacchetto |
| [API: modelli](04-python-api-model.md) | `Pokemon`, `Player`, `Bag`, `GameState`, la vista della lotta e i tipi valore |
| [API: dati, valori ed enum](05-python-api-data.md) | specie, mosse, oggetti, mappe, configurazione, risultati, enum, funzioni |
| [Esempi e test](06-python-examples.md) | gli script di `porting/Python/examples/` e come si collauda il pacchetto |

## Build

Serve ciò che serve alla libreria (GCC, CMake, Conan 2, Ninja) più un Python con gli header di sviluppo: un Python di `uv`, oppure quello di sistema con il suo pacchetto `-devel`. Provato con Python 3.13 su Linux.

```bash
cd porting/Python
uv venv -p 3.13 .venv
conan install . -s build_type=Release -s compiler.cppstd=23 --build=missing
cmake --preset conan-release -DPython_EXECUTABLE=$PWD/.venv/bin/python
cmake --build --preset conan-release
ctest --test-dir build/Release --output-on-failure
```

Il pacchetto viene creato in `build/Release/python/pokelib`. Aggiungi la sua cartella madre a `PYTHONPATH`:

```bash
export PYTHONPATH=$PWD/build/Release/python
.venv/bin/python examples/battle_engine_example.py
```

La cartella del pacchetto contiene `_native.*.so` (i binding), `__init__.py` (le classi da estendere), `_native.pyi` e `py.typed` (i tipi, vedi [Tipi](#tipi-e-autocompletamento)).

## Un piccolo programma

```python
import pokelib


class FirstMove(pokelib.BattleController):
    def choose_action(self, battle):
        return pokelib.BattleAction.fight(0)

    def choose_switch(self, battle):
        return battle.first_able_index(0)


class Printer(pokelib.BattleObserver):
    def __init__(self, text):
        self.text = text

    def on_event(self, event):
        print(pokelib.describe_battle_event(event, self.text))


game = pokelib.create_game_context()
state = game.new_game("player", "Red")
state.player.receive_pokemon(game.pokemon_factory.create("charmander", 8))

wild = game.pokemon_factory.create("pidgey", 5)
setup = pokelib.BattleSetup.against_wild(state.player, wild)
game.battle_engine.run(setup, FirstMove(), Printer(game.localization))

game.save_service.save(state, "save.json")
```

`create_game_context()` accetta solo argomenti con nome: `data_override_directory` (i tuoi contenuti, vedi il [capitolo 9](../../guide/09-your-content.md)), `language` e `random_seed`.

## Regole sui nomi

La corrispondenza è meccanica, quindi puoi leggere un capitolo C++ e scrivere la riga Python senza consultare una tabella.

| C++ | Python |
|---|---|
| `createGameContext(options)` | `create_game_context(data_override_directory=..., language=..., random_seed=...)` |
| `game->pokemonFactory()` | `game.pokemon_factory`: ogni servizio è una proprietà di sola lettura |
| `takeDamage`, `maxHp()`, `isFainted()` | `take_damage`, `max_hp`, `is_fainted`: i metodi sono in `snake_case`, i getter senza argomenti sono **proprietà** |
| `setNickname(nome)` | `set_nickname(nome)`; su alcuni oggetti anche una proprietà scrivibile (`player.location = location`) |
| `Status::BadPoison`, `Direction::Up` | `Status.BAD_POISON`, `Direction.UP`: i membri degli enum sono in `MAIUSCOLO_CON_TRATTINI_BASSI` |
| `OptionalRef<const T>`, `std::optional<T>` | il valore oppure `None` |
| `std::vector<T>`, `std::map<K, V>` | `list`, `dict` (copie) |
| `std::filesystem::path` | `str` o `pathlib.Path` |
| `raise(player, level)` (`raise` è una parola riservata di Python) | `raise_level(player, level)` |
| `TimePeriod::from`, `to` (`from` è una parola riservata) | `start_hour`, `end_hour` |
| `IBattleController`, `IBattleObserver`, `IBattleAI` | estendi `BattleController`, `BattleObserver`, `BattleAI` |
| `IGameEvent`, `IDescriptiveEvent`, `IStatusEffect` | estendi `GameEvent`, `DescriptiveEvent`, `StatusEffect` |
| `createAiController(game->battleAis().create(id))` | `game.battle_ais.create_controller(id)` |
| `BattleSetup::againstWild(p, w).withWeather(id)` | `BattleSetup.against_wild(p, w, weather=id)` |
| `EventPayload{subject, index, amount}` | argomenti `subject=`, `index=`, `amount=` di `events.run`; `index` è `None` se manca |
| `DataError`, `SaveError`, `WorldError` | eccezioni con gli stessi nomi, tutte derivate da `RuntimeError` |
| `std::out_of_range`, `std::invalid_argument` | `IndexError`, `ValueError` |

Ogni servizio ha la sua sezione nei capitoli dell'API, con i suoi membri e il nome del metodo C++ che ciascuno incapsula, così si può cercare nella [reference](../../reference/00-index.md).

## Cosa è esposto

Tutti i servizi di `IGameContext`: `data`, `localization`, `random`, `pokemon_factory`, `item_service`, `trainer_factory`, `battle_ais`, `battle_engine`, `battle_sessions`, `time_of_day`, `clock`, `defeat`, `pokemon_trade`, `breeding`, `evolutions`, `gifts`, `friendship`, `pokedex`, `obedience`, `status_effects`, `world`, `encounters`, `story`, `events`, `descriptive_events`, `interactions`, `exploration`, `quests`, `shops`, `center`, `trainer_encounters`, `save_service`, più `new_game` e `save_slots`.

Puoi **sostituire o aggiungere** comportamento da Python ovunque lo permetta il C++: eventi di gioco (`events.add`, `events.replace`), eventi descrittivi, controller e osservatori di lotta, IA avversarie (`battle_ais.add`) e comportamento degli stati (`status_effects.add`, `status_effects.replace`). Funzionano anche gli osservatori di eventi (`events.add_observer`). Vedi [capitolo Lotte in Python](guide/06-battles.md).

Non esposti: `core/`, la base privata della libreria, e le classi di implementazione C++ (`src/`). I servizi non si possono sostituire interamente con un oggetto Python; sostituisci gli eventi e gli stati che li usano.

## Cosa cambia rispetto al C++

- **Copie.** Dare un Pokémon a una squadra, al PC o alla pensione ne conserva una *copia*. Cambiare dopo la tua variabile non cambia quella conservata.
- **Gli slot della squadra sono viste vive.** `player.party[i]` è una vista dello **slot** `i`: modifica la squadra e, dopo uno scambio o una rimozione, mostra ciò che c'è in quello slot (`IndexError` se è vuoto). Usa `.copy()` per tenere un Pokémon.
- **I Pokémon che escono da un servizio sono copie**: quelli di lotta, PC, pensione, `encounters.roll`, `exploration.step`. Leggili; non aspettarti che le modifiche restino. Per tenerne uno, daglielo al giocatore.
- **La vista `battle` scade.** Il `battle` passato a un controller o a un'IA è valido solo durante quella chiamata. Usarlo dopo solleva `RuntimeError`.
- **Liste e strutture sono copie.** Ciò che restituisce una proprietà (`player.badges`, `map.trainers`, `player.location`) è una copia: cambia il giocatore con i suoi metodi o assegna la proprietà (`player.location = location`).
- **Le durate sono gestite per te.** Ogni oggetto tiene in vita il contesto da cui viene, quindi `species = create_game_context().data.species("pikachu")` è sicuro.
- **Overload.** Dove il C++ ha un overload più corto, Python ha un argomento opzionale: `onInteract(player)` e `onInteract(player, direction)` diventano `on_interact(player, direction=None)`. Dove i due overload prendono cose diverse restano entrambi: `encounters.on_step(player, hour)` e `encounters.on_step(state)`.

## Errori

Le eccezioni C++ diventano eccezioni Python con lo stesso nome: `pokelib.DataError`, `pokelib.SaveError`, `pokelib.WorldError`, tutte derivate da `RuntimeError`. `std::out_of_range` è `IndexError`, `std::invalid_argument` è `ValueError`.

Un'eccezione sollevata **dentro una tua callback** (un controller, un'IA, un evento, un osservatore, uno stato) attraversa il codice C++ e arriva alla riga che ha avviato il lavoro: `game.battle_engine.run(...)` solleva il tuo `KeyError`. Una sessione di lotta invece la riporta in `BattleFinished.error`, perché gira su un suo thread.

## Thread

`game.battle_sessions` fa girare ogni lotta su un **thread in secondo piano** (come in C++). Il pacchetto Python rilascia il GIL mentre il motore lavora e lo riprende ogni volta che chiama il tuo codice, quindi:

- le tue callback (eventi, IA, osservatori) possono girare su quel thread: non toccare altro stato Python da lì senza attenzione;
- non leggere né modificare il `Player` che è in una sessione finché non è finita: la lotta lo possiede;
- lasciar cadere l'oggetto sessione ferma la lotta senza aspettare una decisione.

`battle_engine.run` e `trainer_encounters.challenge` girano in modo sincrono sul tuo thread. Tutto il resto della libreria è single-thread: chiamalo da un thread alla volta.

## Tipi e autocompletamento

Il pacchetto include `_native.pyi` e un marcatore `py.typed`, così editor e `mypy` conoscono ogni classe, proprietà e firma. Lo stub si genera dal modulo compilato:

```bash
python3 scripts/build_python_stubs.py
```

Lo stesso stub alimenta le pagine API di questa documentazione (`python3 scripts/build_python_api.py`). Lanciali entrambi dopo aver cambiato i binding, poi ricostruisci l'HTML con `python3 scripts/build_docs.py`.

Lo stub si genera con `pybind11-stubgen`, da installare una volta nell'ambiente del pacchetto:

```bash
uv pip install --python porting/Python/.venv/bin/python pybind11-stubgen
```

Su Windows l'interprete è `porting\Python\.venv\Scripts\python.exe`: passalo sia a `uv pip install --python` sia alla variabile `PYTHON`, e usa `py` al posto di `python3`.

## Limiti

- Il pacchetto Python ha bisogno che i dati si carichino: senza `data_override_directory` hai i dati base della libreria (regole, Pokémon, mosse) e nessuna mappa né allenatore. Gli esempi usano `tests/data`, il mondo di prova più ricco.
- I servizi non sono sostituibili per intero, solo gli eventi, gli stati, le IA e i controller elencati sopra.
- L'oggetto `Battle` è un'istantanea in sola lettura; solo il motore modifica una lotta.
