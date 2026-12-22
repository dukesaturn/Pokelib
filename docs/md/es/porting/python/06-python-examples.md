# Python: ejemplos y pruebas

[Italiano](../../../it/porting/python/06-python-examples.md) · [English](../../../en/porting/python/06-python-examples.md) · [Français](../../../fr/porting/python/06-python-examples.md) · [Python](01-python.md) · [Índice](../../00-index.md)

## Ejemplos

`porting/Python/examples/` tiene **un script por cada servicio**, en paralelo con `examples/` de la biblioteca C++. Cada uno corre por sí solo e imprime lo que hace:

```bash
export PYTHONPATH=$PWD/porting/Python/build/Release/python
porting/Python/.venv/bin/python porting/Python/examples/exploration_example.py
```

Todos cargan el mundo de ejemplo (`tests/data`: mapas, entrenadores, una tienda, una liga) con `example_world.create_game()`, así que la salida es la misma en cada ejecución: los seeds son fijos.

| Script | Servicio | Qué muestra |
|---|---|---|
| `data_repository_example.py` | `data` | tipos, naturalezas, curvas de crecimiento, especies y movimientos; datos no válidos (pasa una carpeta como argumento) |
| `random_example.py` | `random` | generadores con seed y secuencias repetibles |
| `localization_example.py` | `localization` | idiomas, textos con marcadores |
| `pokemon_factory_example.py` | `pokemon_factory` | especie y nivel, `PokemonSpec`, restauración de un estado guardado |
| `item_service_example.py` | `item_service`, `Bag` | poción, antídoto, una piedra evolutiva y un caramelo raro usados desde la mochila |
| `trainer_factory_example.py` | `trainer_factory` | el jugador y un NPC de los datos |
| `battle_engine_example.py` | `battle_engine` | un combate entero con un controller y un observador |
| `battle_mechanics_example.py` | `battle_engine` | Transformación e historial del combate leído desde el controller |
| `battle_session_example.py` | `battle_sessions` | consultar un combate fotograma a fotograma |
| `status_effects_example.py` | `status_effects`, `events` | sustituir el comportamiento de la quemadura; un observador de eventos |
| `save_service_example.py` | `save_service` | guardar y cargar un jugador, el resumen de un guardado, un archivo corrupto |
| `save_slots_example.py` | `save_slots` | slots con nombre, lista, eliminación |
| `world_service_example.py` | `world` | caminar, edificios, movimientos de campo, vuelo |
| `time_of_day_example.py` | `time_of_day` | las franjas del día |
| `clock_example.py` | `clock` | hacer avanzar el reloj de juego |
| `encounter_service_example.py` | `encounters` | tablas de encuentros y tiradas |
| `encounter_modifiers_example.py` | `encounters` | encuentros por paso, con y sin repelente; pesca |
| `shop_service_example.py` | `shops` | comprar, vender y los resultados de error |
| `center_service_example.py` | `center` | cura y PC |
| `story_service_example.py` | `story` | flags y condiciones |
| `quest_example.py` | `quests` | iniciar, hacer avanzar y completar las misiones |
| `interaction_example.py` | `interactions` | hablar y recoger objetos |
| `trainer_encounter_example.py` | `trainer_encounters` | ser visto y desafiar a un entrenador |
| `event_service_example.py` | `events` | añadir y sustituir eventos, lanzarlos |
| `descriptive_event_example.py` | `descriptive_events` | una escena que encadena otra |
| `defeat_example.py` | `defeat` | qué ocurre cuando el jugador pierde |
| `game_state_example.py` | `GameState` | tiempo de juego, ajustes, reloj de juego y un estado guardado |
| `trade_example.py` | `pokemon_trade` | un intercambio con evolución, y evoluciones por amistad |
| `breeding_example.py` | `breeding` | la guardería, los huevos, la eclosión |
| `collection_example.py` | `Bag`, `item_service` | objetos por estadísticas y PP, movimientos repetibles, un Pokémon variocolor |
| `exploration_example.py` | `exploration` | las llamadas del bucle de juego: step, view, confirm |
| `standard_rules_example.py` | `events`, `evolutions`, `obedience`, `center`, `pokedex` | sustituir los eventos estándar y observarlos |

`console.py` contiene los controllers y el observador que comparten los ejemplos de combate; `example_world.py` es la ayuda que apunta el contexto a `tests/data`.

## Pruebas

```bash
ctest --test-dir porting/Python/build/Release --output-on-failure
```

lanza `python -m unittest discover` sobre `porting/Python/tests/`:

| Archivo | Qué verifica |
|---|---|
| `test_bindings.py` | cada ejemplo corre, duración de los objetos, vistas del equipo, vistas de combate caducadas, callbacks que lanzan excepciones, una IA Python, formas de combate, estado de transformación |
| `test_flow.py` | `Status` como valor, un `StatusEffect` personalizado, contenido de los eventos y observadores, exploración, sesiones de combate (con los combates integrados, con un combate Python, un combate que falla, una sesión abandonada), regalos, evoluciones, amistad, Pokédex, obediencia, PC, misiones, tiendas, guardados, configuración |
| `test_docs.py` | cada bloque de código de la [guía y referencia de Python](00-index.md) es Python válido, en inglés, italiano, francés y español |

Cuando añadas un binding, añade el ejemplo (un servicio nuevo siempre tiene uno), una prueba y la línea en las páginas de la API (lanza `python3 scripts/build_python_stubs.py`, luego `python3 scripts/build_python_api.py`).
