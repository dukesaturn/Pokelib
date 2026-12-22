# 1. Primeros pasos

[Italiano](../../../../it/porting/python/guide/01-first-steps.md) · [English](../../../../en/porting/python/guide/01-first-steps.md) · [Français](../../../../fr/porting/python/guide/01-first-steps.md) · [Índice](../00-index.md)

## Qué hace la biblioteca y qué haces tú

| De esto se ocupa Pokélib | De esto te ocupas tú |
|---|---|
| estadísticas, experiencia, evoluciones | gráficos, animaciones, sonidos |
| todo el combate, turno a turno | los menús en los que el jugador elige |
| colisiones, puertas, encuentros salvajes | la cámara y los controles |
| tiendas, misiones, guardados | cuándo y cómo mostrar todo |

No tienes que escribir reglas ni el bucle de los combates. Aportas dos cosas: las **decisiones** del jugador y la **presentación** de lo que ocurre.

## La idea en un minuto

**Pokélib decide, tú preguntas y dibujas.** Todo tu código está en cuatro sitios:

| Tú escribes | Sirve para | ¿Obligatorio? |
|---|---|---|
| el bucle de juego | leer las teclas, llamar a un servicio, dibujar | sí ([12](12-game-loop.md)) |
| `BattleController` y `BattleObserver`, o una sesión | elegir los movimientos y mostrar el combate | sí ([6](06-battles.md)) |
| tus datos JSON | mapas, ciudades, tiendas, entrenadores, misiones, iniciales, textos | sí para el mundo: `data/` tiene las 151 especies, los movimientos y las reglas, pero ningún contenido de juego ([9](09-your-content.md)) |
| tus eventos | cambiar lo que ocurre en un momento del juego | no ([2](02-events.md)) |

Cada acción sigue el mismo camino:

```python
if game.center.can_heal(player):
    game.center.heal(player)
```

**Preguntas** si se puede, **haces**, y la biblioteca ejecuta el [evento](02-events.md) que contiene la regla.

## Qué hace falta

Un compilador C++23 (probado con GCC 15, por ahora solo Linux), CMake 3.25+, Conan 2, Ninja y Python 3.10 o posterior con los headers de desarrollo. El C++ se compila una vez; después escribes solo Python.

```bash
cd porting/Python
uv venv -p 3.13 .venv
conan install . -s build_type=Release -s compiler.cppstd=23 --build=missing
cmake --preset conan-release -DPython_EXECUTABLE=$PWD/.venv/bin/python
cmake --build --preset conan-release
```

## Usarla en tu juego

El paquete se crea en `porting/Python/build/Release/python/pokelib`. Pon la carpeta que lo contiene en la ruta de búsqueda e impórtalo:

```bash
export PYTHONPATH=$PWD/build/Release/python
python mi_juego.py
```

El paquete incluye también `_native.pyi` y `py.typed`: los editores completan los nombres y comprueban los tipos. Cómo los nombres de C++ se convierten en nombres de Python: [Python](../01-python.md).

## El contexto de juego

Todo parte de un único objeto:

```python
game = pokelib.create_game_context(language="es", random_seed=42)
```

`game` es tu punto de acceso a todo: le pides un **servicio** y lo usas. Al arrancar carga y comprueba los datos; si un archivo está mal lanza `pokelib.DataError` diciéndote qué archivo y qué campo.

> **Regla que hay que recordar:** mantén vivo `game` mientras uses algo que haya salido de él (Pokémon, jugadores, combates).

## El primer programa

Un jugador, un inicial y su nombre en pantalla:

```python
import pokelib

game = pokelib.create_game_context()
state = game.new_game("player", "Rojo")

state.player.receive_pokemon(game.pokemon_factory.create("charmander", 5))

starter = state.player.party[0]
name = game.localization.text("species." + starter.species.id)

print(f"{name} Lv. {starter.level}  HP {starter.hp}/{starter.max_hp}")
```

Aquí están ya los tres movimientos que repetirás siempre: **pide un servicio**, **llámalo**, **traduce el resultado** antes de mostrarlo.

`state` es tu partida: dentro están el jugador, el tiempo de juego, el reloj del mundo y los ajustes. Es lo que guardarás.

## Los servicios

| Servicio | Para qué sirve | Cap. |
|---|---|---|
| `pokemon_factory` | crear Pokémon | [3](03-pokemon.md) |
| `trainer_factory` | crear jugador y entrenadores | [4](04-trainers.md) |
| `breeding`, `pokemon_trade` | guardería, huevos, intercambios | [4](04-trainers.md) |
| `evolutions`, `friendship`, `gifts` | evoluciones, amistad, Pokémon regalados | [3](03-pokemon.md), [4](04-trainers.md) |
| `events` | [cambiar las reglas del juego](02-events.md) | [2](02-events.md) |
| `item_service` | usar objetos | [5](05-items.md) |
| `battle_engine`, `battle_sessions`, `battle_ais` | combates e IA | [6](06-battles.md) |
| `localization`, `random` | texto y números aleatorios | [7](07-text-and-random.md) |
| `save_service`, `save_slots(carpeta)` | guardados | [8](08-saving.md) |
| `data` | leer especies, movimientos, objetos... | [9](09-your-content.md) |
| `world`, `encounters` | mapas y Pokémon salvajes | [10](10-world.md) |
| `time_of_day`, `clock`, `defeat` | hora del día, reloj, derrota | [10](10-world.md) |
| `shops`, `center` | tiendas, curas, PC | [11](11-places-and-people.md) |
| `trainer_encounters`, `interactions` | entrenadores, personas, objetos en el suelo | [11](11-places-and-people.md) |
| `story`, `quests`, `events`, `descriptive_events` | la historia | [11](11-places-and-people.md) |
| `exploration` | «he pulsado arriba»: lo hace todo él | [12](12-game-loop.md) |

## Errores

| Excepción | Cuándo |
|---|---|
| `DataError` | datos que faltan o son incorrectos, id desconocido |
| `SaveError` | guardado ilegible o que no se puede escribir |
| `WorldError` | has pedido algo imposible (curar fuera de un Centro) |

Casi toda acción que puede fallar tiene una pregunta que hacer antes (`can_enter`, `can_use`, `can_buy`...): úsala para activar y desactivar las opciones de los menús.

## Si te pierdes

En `examples/` hay un pequeño programa ejecutable para cada función, y en `game_template/` un juego completo del que copiar.

Siguiente: [2. Eventos](02-events.md)
