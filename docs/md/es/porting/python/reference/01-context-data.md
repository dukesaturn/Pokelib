# 1. Contexto, datos, textos y guardados

[← Referencia](00-index.md)

**En esta página**

| Entrada | Para qué sirve |
|---|---|
| [GameContext](#gamecontext) | La puerta de entrada a todos los servicios |
| [DataRepository: `data`](#datarepository-data) | Lee lo que hay en los JSON |
| [LocalizationService: `localization`](#localizationservice-localization) | Textos traducidos e idiomas |
| [Random: `random`](#random-random) | Los números aleatorios de la partida |
| [SaveService: `save_service`](#saveservice-save_service) | Guarda y vuelve a cargar la partida |
| [SaveSlotService: `save_slots(carpeta)`](#saveslotservice-save_slotscarpeta) | Varios guardados en una carpeta |

## GameContext

Es la puerta de entrada. Lo creas con `create_game_context()` y le pides los servicios. Debe vivir más que todo lo que hayas obtenido de él.

### Métodos

| Método | Devuelve |
|---|---|
| `new_game(id, nombre)` | un `GameState` nuevo, después del evento `new_game` |
| `save_slots(carpeta)` | un nuevo `SaveSlotService`, tuyo |
| todos los demás | una referencia al servicio |

### Sustituir

No. La interfaz es pública, pero la biblioteca usa siempre su contexto.

## DataRepository: `data`

Lee todo lo que hay en los JSON.

### Métodos

| Contenido | Lista | Busca (puede no encontrar) | Toma (error si falta) |
|---|---|---|---|
| naturalezas | `natures()` | `find_nature` | `nature` |
| curvas de crecimiento | `growth_rates()` | `find_growth_rate` | `growth_rate` |
| movimientos | `all_moves` | `find_move` | `move` |
| habilidades | `all_abilities()` | `find_ability` | `ability` |
| objetos | `all_items()` | `find_item` | `item` |
| especies | `all_species()` | `find_species`, `find_species_by_dex` | `species` |
| entrenadores | `all_trainers()` | `find_trainer` | `trainer` |
| edificios | `all_buildings()` | `find_building` | `building` |
| mapas | `all_maps()` | `find_map` | `map` |
| misiones | `all_quests()` | `find_quest` | `quest` |
| tiendas | `all_shops()` | `find_shop` | `shop` |

Además están `types`, `new_game_config()`, `world_config()`, `game_config()`, `battle_config()` e `is_known_flag(flag)`.

### Ejemplo

```python
for species in game.data.all_species():
    print(f"{species.dex_number} {species.id}")

chart = game.data.types
multiplier = chart.effectiveness("water", "fire")

move = game.data.find_move("tackle")
if move:
    print(move.power)
```

### Qué puedes hacer

- Una Pokédex completa con estadísticas y movimientos.
- Una pantalla que explique un objeto o un movimiento.
- Saber en qué mapas vive una especie, con `species.encounters`.
- Una tabla de tipos.

### Sustituir

No. Cambias los datos con `data_override_directory`. Los formatos están en el capítulo [Tus contenidos](../guide/09-your-content.md). Un JSON incorrecto lanza `DataError` al arrancar.

### Usado por la biblioteca en

Casi todos los servicios.

## LocalizationService: `localization`

### Métodos

| Método | Hace |
|---|---|
| `text(clave, parámetros)` | el texto traducido, con los `{nombre}` sustituidos |
| `has(clave)` | dice si la clave existe |
| `language()`, `default_language` | idioma actual y de reserva |
| `languages()`, `language_name(id)` | para el menú de idiomas |
| `set_language(id)` | cambia de idioma al vuelo |

Si falta una clave en el idioma actual usa el inglés. Si falta también allí devuelve la propia clave.

### Ejemplo

```python
for id in game.localization.languages():
    print(game.localization.language_name(id))

game.localization.set_language("es")
name = game.localization.text("species.pikachu")
```

### Qué puedes hacer

Menú de idioma, textos tuyos en el mismo archivo que los de la biblioteca, nombres de especies y movimientos.

### Sustituir

No dentro de la biblioteca. Cambias los textos en `locales/`, aunque sea solo algunos, o añades un idioma. `describe_battle_event` acepta sin embargo cualquier `LocalizationService`: ahí puedes pasar el tuyo.

### Usado por la biblioteca en

`item_service` (mensajes), `battle_sessions` (frases y menús).

## Random: `random`

### Métodos

| Método | Hace |
|---|---|
| `next_int(min, max)` | un entero, extremos incluidos |
| `chance(porcentaje)` | verdadero con esa probabilidad |
| `next_double()` | entre 0 y 1 |

### Ejemplo

```python
if game.random.chance(10):
    "¡Evento raro!\n"
```

### Qué puedes hacer

Eventos aleatorios tuyos que respetan el seed de la partida.

### Sustituir

No. Puedes fijar `random_seed` para tener partidas repetibles, útil en los tests.

### Usado por la biblioteca en

Fábrica de Pokémon, motor de combate, IA, encuentros, guardería, exploración.

## SaveService: `save_service`

### Métodos

| Método | Hace | Ejecuta el evento |
|---|---|---|
| `save(state, file)` | escribe la partida | no |
| `save_game(state, file)` | igual que el anterior | `game_saved` |
| `load_state(file)` | vuelve a leer la partida | `game_loaded` |
| `serialize`, `deserialize_state` | lo mismo sobre una cadena | `game_loaded` al leer |
| `describe(file)` | un resumen `SaveSummary` sin cargar | no |
| `save(player, file)`, `load`, `serialize(player)`, `deserialize` | solo el jugador, sin reloj ni ajustes | no |

Los errores son `SaveError`.

### Ejemplo

```python
game.save_service.save_game(state, "save.json")
loaded = game.save_service.load_state("save.json")

text = game.save_service.serialize(state)
summary = game.save_service.describe("save.json")
print(f"{summary.player_name} {summary.badges}")
```

### Qué puedes hacer

Guardado automático, guardado en la nube (con la cadena), vista previa en el menú principal.

### Sustituir

El formato no. Para escribir en otro sitio (nube, base de datos, cifrado) usa `serialize` y `deserialize_state` y gestiona tú el transporte. Para datos tuyos usa `state.set_setting`.

### Usado por la biblioteca en

`save_slots()`.

## SaveSlotService: `save_slots(carpeta)`

### Métodos

| Método | Hace |
|---|---|
| `list()` | los slots, del más reciente, también los estropeados (`valid == false`) |
| `save(slot, state)`, `load(slot)` | escribe y lee |
| `exists(slot)`, `remove(slot)`, `path(slot)`, `directory` | gestión |

El nombre de un slot tiene como máximo 32 caracteres: letras, cifras, `_` y `-`. El `save` de los slots **no** ejecuta `game_saved`. `load` ejecuta `game_loaded`.

### Ejemplo

```python
slots = game.save_slots("saves")
slots.save("slot-1", state)

for info in slots.list():
    print(info.slot, "" if info.valid else " (estropeado)")
```

### Sustituir

Sí, fácilmente: es un objeto tuyo, puedes escribir otra implementación de `SaveSlotService` sobre `serialize`.
