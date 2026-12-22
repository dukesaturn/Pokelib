# Python

[Italiano](../../../it/porting/python/01-python.md) · [English](../../../en/porting/python/01-python.md) · [Français](../../../fr/porting/python/01-python.md) · [Índice](../../00-index.md)

`porting/Python/` encapsula **toda la API pública** de Pokélib (`include/pokelib/`) con pybind11, de modo que un juego se puede escribir en Python sobre las mismas reglas, los mismos datos y los mismos archivos de guardado de C++. Todo lo que la guía dice de la biblioteca vale también en Python: este capítulo explica solo cómo cambian los nombres y qué es distinto.

| Página | Qué contiene |
|---|---|
| **Python** (esta página) | build, primer programa, reglas sobre los nombres, propiedad de los objetos, hilos, errores, tipos |
| [Guía y referencia de Python](00-index.md) | toda la guía y la referencia de C++ reescritas para Python: mismos capítulos, mismas explicaciones, código Python |
| [API: servicios](03-python-api-services.md) | cada servicio y cada miembro, generado a partir del paquete |
| [API: modelos](04-python-api-model.md) | `Pokemon`, `Player`, `Bag`, `GameState`, la vista del combate y los tipos valor |
| [API: datos, valores y enums](05-python-api-data.md) | especies, movimientos, objetos, mapas, configuración, resultados, enums, funciones |
| [Ejemplos y pruebas](06-python-examples.md) | los scripts de `porting/Python/examples/` y cómo se prueba el paquete |

## Build

Hace falta lo que necesita la biblioteca (GCC, CMake, Conan 2, Ninja) más un Python con los headers de desarrollo: un Python de `uv`, o el del sistema con su paquete `-devel`. Probado con Python 3.13 en Linux.

```bash
cd porting/Python
uv venv -p 3.13 .venv
conan install . -s build_type=Release -s compiler.cppstd=23 --build=missing
cmake --preset conan-release -DPython_EXECUTABLE=$PWD/.venv/bin/python
cmake --build --preset conan-release
ctest --test-dir build/Release --output-on-failure
```

El paquete se crea en `build/Release/python/pokelib`. Añade su carpeta madre a `PYTHONPATH`:

```bash
export PYTHONPATH=$PWD/build/Release/python
.venv/bin/python examples/battle_engine_example.py
```

La carpeta del paquete contiene `_native.*.so` (los bindings), `__init__.py` (las clases que hay que extender), `_native.pyi` y `py.typed` (los tipos, mira [Tipos](#tipos-y-autocompletado)).

## Un pequeño programa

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

`create_game_context()` acepta solo argumentos con nombre: `data_override_directory` (tus contenidos, mira el [capítulo 9](../../guide/09-your-content.md)), `language` y `random_seed`.

## Reglas sobre los nombres

La correspondencia es mecánica, así que puedes leer un capítulo de C++ y escribir la línea de Python sin consultar una tabla.

| C++ | Python |
|---|---|
| `createGameContext(options)` | `create_game_context(data_override_directory=..., language=..., random_seed=...)` |
| `game->pokemonFactory()` | `game.pokemon_factory`: cada servicio es una propiedad de solo lectura |
| `takeDamage`, `maxHp()`, `isFainted()` | `take_damage`, `max_hp`, `is_fainted`: los métodos están en `snake_case`, los getters sin argumentos son **propiedades** |
| `setNickname(nombre)` | `set_nickname(nombre)`; en algunos objetos también una propiedad escribible (`player.location = location`) |
| `Status::BadPoison`, `Direction::Up` | `Status.BAD_POISON`, `Direction.UP`: los miembros de los enums van en `MAYÚSCULAS_CON_GUIONES_BAJOS` |
| `OptionalRef<const T>`, `std::optional<T>` | el valor o `None` |
| `std::vector<T>`, `std::map<K, V>` | `list`, `dict` (copias) |
| `std::filesystem::path` | `str` o `pathlib.Path` |
| `raise(player, level)` (`raise` es una palabra reservada de Python) | `raise_level(player, level)` |
| `TimePeriod::from`, `to` (`from` es una palabra reservada) | `start_hour`, `end_hour` |
| `IBattleController`, `IBattleObserver`, `IBattleAI` | extiende `BattleController`, `BattleObserver`, `BattleAI` |
| `IGameEvent`, `IDescriptiveEvent`, `IStatusEffect` | extiende `GameEvent`, `DescriptiveEvent`, `StatusEffect` |
| `createAiController(game->battleAis().create(id))` | `game.battle_ais.create_controller(id)` |
| `BattleSetup::againstWild(p, w).withWeather(id)` | `BattleSetup.against_wild(p, w, weather=id)` |
| `EventPayload{subject, index, amount}` | argumentos `subject=`, `index=`, `amount=` de `events.run`; `index` es `None` si falta |
| `DataError`, `SaveError`, `WorldError` | excepciones con los mismos nombres, todas derivadas de `RuntimeError` |
| `std::out_of_range`, `std::invalid_argument` | `IndexError`, `ValueError` |

Cada servicio tiene su sección en los capítulos de la API, con sus miembros y el nombre del método de C++ que cada uno encapsula, así se puede buscar en la [referencia](../../reference/00-index.md).

## Qué está expuesto

Todos los servicios de `IGameContext`: `data`, `localization`, `random`, `pokemon_factory`, `item_service`, `trainer_factory`, `battle_ais`, `battle_engine`, `battle_sessions`, `time_of_day`, `clock`, `defeat`, `pokemon_trade`, `breeding`, `evolutions`, `gifts`, `friendship`, `pokedex`, `obedience`, `status_effects`, `world`, `encounters`, `story`, `events`, `descriptive_events`, `interactions`, `exploration`, `quests`, `shops`, `center`, `trainer_encounters`, `save_service`, más `new_game` y `save_slots`.

Puedes **sustituir o añadir** comportamiento desde Python en cualquier sitio donde lo permita C++: eventos de juego (`events.add`, `events.replace`), eventos descriptivos, controllers y observadores de combate, IA rivales (`battle_ais.add`) y comportamiento de los estados (`status_effects.add`, `status_effects.replace`). Funcionan también los observadores de eventos (`events.add_observer`). Mira el [capítulo Combates en Python](guide/06-battles.md).

No expuestos: `core/`, la base privada de la biblioteca, y las clases de implementación de C++ (`src/`). Los servicios no se pueden sustituir por entero con un objeto Python; sustituye los eventos y los estados que los usan.

## Qué cambia respecto a C++

- **Copias.** Dar un Pokémon a un equipo, al PC o a la guardería conserva una *copia*. Cambiar después tu variable no cambia la conservada.
- **Los slots del equipo son vistas vivas.** `player.party[i]` es una vista del **slot** `i`: modifica el equipo y, después de un intercambio o una eliminación, muestra lo que hay en ese slot (`IndexError` si está vacío). Usa `.copy()` para quedarte con un Pokémon.
- **Los Pokémon que salen de un servicio son copias**: los de combate, PC, guardería, `encounters.roll`, `exploration.step`. Léelos; no esperes que los cambios se conserven. Para quedarte con uno, dáselo al jugador.
- **La vista `battle` caduca.** El `battle` pasado a un controller o a una IA es válido solo durante esa llamada. Usarlo después lanza `RuntimeError`.
- **Listas y estructuras son copias.** Lo que devuelve una propiedad (`player.badges`, `map.trainers`, `player.location`) es una copia: cambia al jugador con sus métodos o asigna la propiedad (`player.location = location`).
- **Las duraciones se gestionan por ti.** Cada objeto mantiene vivo el contexto del que viene, así que `species = create_game_context().data.species("pikachu")` es seguro.
- **Overloads.** Donde C++ tiene un overload más corto, Python tiene un argumento opcional: `onInteract(player)` y `onInteract(player, direction)` se convierten en `on_interact(player, direction=None)`. Donde los dos overloads toman cosas distintas se mantienen ambos: `encounters.on_step(player, hour)` y `encounters.on_step(state)`.

## Errores

Las excepciones de C++ se convierten en excepciones de Python con el mismo nombre: `pokelib.DataError`, `pokelib.SaveError`, `pokelib.WorldError`, todas derivadas de `RuntimeError`. `std::out_of_range` es `IndexError`, `std::invalid_argument` es `ValueError`.

Una excepción lanzada **dentro de un callback tuyo** (un controller, una IA, un evento, un observador, un estado) atraviesa el código de C++ y llega a la línea que inició el trabajo: `game.battle_engine.run(...)` lanza tu `KeyError`. Una sesión de combate, en cambio, la devuelve en `BattleFinished.error`, porque corre en su propio hilo.

## Hilos

`game.battle_sessions` hace correr cada combate en un **hilo en segundo plano** (como en C++). El paquete de Python libera el GIL mientras el motor trabaja y lo recupera cada vez que llama a tu código, así que:

- tus callbacks (eventos, IA, observadores) pueden correr en ese hilo: no toques otro estado de Python desde allí sin cuidado;
- no leas ni modifiques el `Player` que está en una sesión hasta que haya terminado: el combate lo posee;
- dejar caer el objeto sesión detiene el combate sin esperar una decisión.

`battle_engine.run` y `trainer_encounters.challenge` corren de forma síncrona en tu hilo. Todo el resto de la biblioteca es single-thread: llámalo desde un hilo cada vez.

## Tipos y autocompletado

El paquete incluye `_native.pyi` y un marcador `py.typed`, así que los editores y `mypy` conocen cada clase, propiedad y firma. El stub se genera a partir del módulo compilado:

```bash
python3 scripts/build_python_stubs.py
```

El mismo stub alimenta las páginas de API de esta documentación (`python3 scripts/build_python_api.py`). Lánzalos ambos después de cambiar los bindings, y luego reconstruye el HTML con `python3 scripts/build_docs.py`.

El stub se genera con `pybind11-stubgen`, que se instala una vez en el entorno del paquete:

```bash
uv pip install --python porting/Python/.venv/bin/python pybind11-stubgen
```

En Windows el intérprete es `porting\Python\.venv\Scripts\python.exe`: pásalo a `uv pip install --python` y a la variable `PYTHON`, y usa `py` en lugar de `python3`.

## Límites

- El paquete de Python necesita que los datos se carguen: sin `data_override_directory` tienes los datos base de la biblioteca (reglas, Pokémon, movimientos) y ningún mapa ni entrenador. Los ejemplos usan `tests/data`, el mundo de prueba más rico.
- Los servicios no son sustituibles por entero, solo los eventos, los estados, las IA y los controllers enumerados arriba.
- El objeto `Battle` es una instantánea de solo lectura; solo el motor modifica un combate.
