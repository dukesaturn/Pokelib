# 1. Primeros pasos

[Italiano](../../it/guide/01-first-steps.md) · [English](../../en/guide/01-first-steps.md) · [Français](../../fr/guide/01-first-steps.md) · [Índice](../00-index.md)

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
| `IBattleController` e `IBattleObserver`, o una sesión | elegir los movimientos y mostrar el combate | sí ([6](06-battles.md)) |
| tus datos JSON | mapas, ciudades, tiendas, entrenadores, misiones, iniciales, textos | sí para el mundo: `data/` tiene las 151 especies, los movimientos y las reglas, pero ningún contenido de juego ([9](09-your-content.md)) |
| tus eventos | cambiar lo que ocurre en un momento del juego | no ([2](02-events.md)) |

Cada acción sigue el mismo camino:

```cpp
if (game->center().canHeal(player))
    game->center().heal(player);
```

**Preguntas** si se puede, **haces**, y la biblioteca ejecuta el [evento](02-events.md) que contiene la regla.

## Qué hace falta

Un compilador C++23 (probado con GCC 15, por ahora solo Linux), CMake 3.25+, Conan 2 (trae `nlohmann_json`) y Ninja.

```bash
conan install . -s build_type=Debug -s compiler.cppstd=23 --build=missing
cmake --preset debug
cmake --build --preset debug
```

## Conectarla a tu juego

```cmake
set(POKELIB_BUILD_TESTS OFF)
set(POKELIB_BUILD_EXAMPLES OFF)
set(POKELIB_BUILD_TOOLS OFF)
add_subdirectory(pokelib)

add_executable(mi_juego main.cpp)
target_link_libraries(mi_juego PRIVATE pokelib::pokelib)
```

Como alternativa, `cmake --install` y después `find_package(pokelib 0.1 REQUIRED)`.

## El contexto de juego

Todo parte de un único objeto:

```cpp
pokelib::GameOptions options;
options.language = "es";   // si no lo escribes es "en"
options.randomSeed = 42;   // quítalo para tener partidas siempre distintas
auto game = pokelib::createGameContext(options);
```

`game` es tu punto de acceso a todo: le pides un **servicio** y lo usas. Al arrancar carga y comprueba los datos; si un archivo está mal lanza `pokelib::DataError` diciéndote qué archivo y qué campo.

> **Regla que hay que recordar:** mantén vivo `game` mientras uses algo que haya salido de él (Pokémon, jugadores, combates).

## El primer programa

Un jugador, un inicial y su nombre en pantalla:

```cpp
#include <iostream>
#include "pokelib/Services.hpp"

int main() {
    auto game = pokelib::createGameContext();
    pokelib::GameState state = game->newGame("player", "Rojo");

    state.player().receivePokemon(game->pokemonFactory().create("charmander", 5));

    const pokelib::Pokemon& starter = state.player().party()[0];
    std::cout << game->localization().text("species." + starter.species().id) << " Lv. "
              << starter.level() << "  PS " << starter.hp() << "/" << starter.maxHp() << '\n';
}
```

Aquí están ya los tres movimientos que repetirás siempre: **pide un servicio**, **llámalo**, **traduce el resultado** antes de mostrarlo.

`state` es tu partida: dentro están el jugador, el tiempo de juego, el reloj del mundo y los ajustes. Es lo que guardarás.

## Los servicios

| Servicio | Para qué sirve | Cap. |
|---|---|---|
| `pokemonFactory()` | crear Pokémon | [3](03-pokemon.md) |
| `trainerFactory()` | crear jugador y entrenadores | [4](04-trainers.md) |
| `breeding()`, `pokemonTrade()` | guardería, huevos, intercambios | [4](04-trainers.md) |
| `evolutions()`, `friendship()`, `gifts()` | evoluciones, amistad, Pokémon regalados | [3](03-pokemon.md), [4](04-trainers.md) |
| `events()` | [cambiar las reglas del juego](02-events.md) | [2](02-events.md) |
| `itemService()` | usar objetos | [5](05-items.md) |
| `battleEngine()`, `battleSessions()`, `battleAis()` | combates e IA | [6](06-battles.md) |
| `localization()`, `random()` | texto y números aleatorios | [7](07-text-and-random.md) |
| `saveService()`, `saveSlots(carpeta)` | guardados | [8](08-saving.md) |
| `data()` | leer especies, movimientos, objetos... | [9](09-your-content.md) |
| `world()`, `encounters()` | mapas y Pokémon salvajes | [10](10-world.md) |
| `timeOfDay()`, `clock()`, `defeat()` | hora del día, reloj, derrota | [10](10-world.md) |
| `shops()`, `center()` | tiendas, curas, PC | [11](11-places-and-people.md) |
| `trainerEncounters()`, `interactions()` | entrenadores, personas, objetos en el suelo | [11](11-places-and-people.md) |
| `story()`, `quests()`, `events()`, `descriptiveEvents()` | la historia | [11](11-places-and-people.md) |
| `exploration()` | «he pulsado arriba»: lo hace todo él | [12](12-game-loop.md) |

## Errores

| Excepción | Cuándo |
|---|---|
| `DataError` | datos que faltan o son incorrectos, id desconocido |
| `SaveError` | guardado ilegible o que no se puede escribir |
| `WorldError` | has pedido algo imposible (curar fuera de un Centro) |

Casi toda acción que puede fallar tiene una pregunta que hacer antes (`canEnter`, `canUse`, `canBuy`...): úsala para activar y desactivar las opciones de los menús.

## Si te pierdes

En `examples/` hay un pequeño programa ejecutable para cada función, y en `game_template/` un juego completo del que copiar.

Siguiente: [2. Eventos](02-events.md)
