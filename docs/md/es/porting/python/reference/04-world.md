# 4. Mundo

[← Referencia](00-index.md)

Capítulos de la guía: [El mundo](../guide/10-world.md), [El bucle de juego](../guide/12-game-loop.md).

**En esta página**

| Entrada | Para qué sirve |
|---|---|
| [ExplorationService: `exploration`](#explorationservice-exploration) | Una tecla pulsada, una llamada |
| [WorldService: `world`](#worldservice-world) | Posición, casillas, edificios y Vuelo |
| [EncounterService: `encounters`](#encounterservice-encounters) | Pokémon salvajes, pesca y repelentes |
| [InteractionService: `interactions`](#interactionservice-interactions) | Hablar y recoger |
| [ClockService: `clock`](#clockservice-clock) | La hora de juego |
| [TimeOfDayService: `time_of_day`](#timeofdayservice-time_of_day) | Las franjas horarias |

## ExplorationService: `exploration`

Es el servicio de alto nivel: una tecla pulsada, una llamada.

### Métodos

| Método | Hace |
|---|---|
| `step(state, dirección)` | puertas, movimiento, eventos, entrenadores, encuentros |
| `confirm(state)` | la tecla de acción: puertas, diálogos, objetos, eventos |
| `view(player)` | una `WorldView` para dibujar |
| `fly_to(player, mapa)` | Vuelo, con sus eventos |
| `wild_battle(player, salvajes)` | el `BattleSetup` listo |
| `finish_wild(player, resultado, enemigos)` | ejecuta `wild_victory`, `caught` o `fled` |

### Ejemplo

```python
result = game.exploration.step(state, pokelib.Direction.UP)
if result.outcome == pokelib.StepOutcome.NEEDS_MOVE:
    print(f"Hace falta {result.required_move}")
if result.wild_encounter:
    session = game.battle_sessions.wild(player, result.wild)
if result.trainer_id:
    session = game.battle_sessions.trainer(player, result.trainer_id)
view = game.exploration.view(player)
```

### Qué puedes hacer

Todo el bucle de una aventura, en 2D o 3D.

### Sustituir

Si el orden de las reglas no te gusta, escribe tu propio bucle usando `world`, `events`, `trainer_encounters` y `encounters`. Ten en cuenta que así `map_enter`, `talk`, `step_taken` y similares no se lanzan solos: los ejecutas tú con `events.run`.

### Usado por la biblioteca en

Ninguno. Basta un envoltorio.

## WorldService: `world`

Es el nivel bajo: posición y casillas, sin eventos.

### Métodos

| Método | Hace |
|---|---|
| `current_map`, `current_building`, `tile_at` | dónde estás |
| `check(player, dirección)` | qué ocurriría |
| `move(player, dirección)` | se mueve |
| `can_destroy`, `destroy` | Corte, Rompe Rocas |
| `fly_destinations`, `can_fly`, `fly_to` | Vuelo |
| `can_enter`, `enter`, `can_leave`, `leave` | edificios |
| `mark_visited(player, mapa)` | marca el mapa como visitado (útil para el Vuelo): lo hace el evento `map_enter` |
| `turn(player, dirección)` | gira al jugador: lo hacen `building_enter`, `building_exit` y `fly_to` |
| `location_exists(player)`, `move_to_start(player)` | ¿el mapa guardado sigue existiendo? y vuelve a ponerlo al inicio: los usa `game_loaded` |

`MoveCheck` dice `Moved`, `Warped`, `Blocked` o `NeedsMove`. Durante una escena todo está bloqueado.

### Ejemplo

```python
if game.world.can_destroy(player):
    game.world.destroy(player)
if game.world.check(player, pokelib.Direction.LEFT).allowed:
    game.world.move(player, pokelib.Direction.LEFT)
```

### Qué puedes hacer

Minimapa, rutas automáticas, cursor que muestra adónde se puede ir.

### Sustituir

No. Casillas, mapas y puntos de Vuelo están en los JSON.

### Usado por la biblioteca en

Eventos, interacciones, exploración, encuentros, tiendas, Centro, entrenadores.

## EncounterService: `encounters`

### Métodos

| Método | Hace |
|---|---|
| `table(mapa, tipo, hora)` | a quién se puede encontrar, con pesos |
| `roll(mapa, tipo, hora)` | extrae uno |
| `on_step(state)` | la tirada en cada paso: casilla, habilidad, repelente |
| `can_fish`, `fish` | pesca |
| `use_repel(player, objeto)` | repelente |

### Ejemplo

```python
for entry in game.encounters.table("route_1", "grass", 12):
    print(f"{entry.species_id} {entry.weight}")
if game.encounters.can_fish(player, "old_rod"):
    hooked = game.encounters.fish(state, "old_rod")
```

### Qué puedes hacer

Página de hábitat de la Pokédex, hierba que susurra, encuentros forzados.

### Sustituir

No. Quién aparece y dónde se decide en `encounters` en los JSON de las especies. La probabilidad, en las casillas de `config/world.json`.

### Usado por la biblioteca en

Exploración.

## InteractionService: `interactions`

`interact(player, dirección)` mira la casilla de delante: habla, recoge o encuentra un evento. Establece los flags y, para un objeto del suelo, lanza el evento `item_found`, que lo mete en la mochila o, si está llena, en el PC (`pokelib.InteractionKind.PICKUP_TO_PC`). Si no cabe en ningún sitio (`PickupBagFull`) se queda en el mapa. Devuelve el id del evento pero **no lo ejecuta**: lo hace `exploration.confirm`.

### Ejemplo

```python
found = game.interactions.interact(player)
if found.kind == pokelib.InteractionKind.TALK:
    print(game.localization.text(found.text_key))
```

### Sustituir

No. Personas y objetos están en los JSON de los mapas.

### Usado por la biblioteca en

Exploración.

## ClockService: `clock`

### Métodos

| Método | Hace |
|---|---|
| `day`, `hour`, `minute`, `period` | leen la hora de juego |
| `advance(state, segundosReales)` | pasa el tiempo, cuenta el tiempo de juego |
| `skip_minutes(state, minutos)` | salta hacia delante |
| `set_time(state, hora, minuto)` | establece la hora |

Ejecuta `time_of_day_changed`. El reloj avanza solo si lo llamas tú.

### Ejemplo

```python
game.clock.advance(state, 1)
game.clock.set_time(state, 22)
print(game.clock.period(state).id)
```

### Qué puedes hacer

Luz del día, dormir, eventos nocturnos.

### Sustituir

Velocidad y hora inicial en `config/world.json`. Puedes usar la hora del ordenador llamando a `set_time`.

### Usado por la biblioteca en

Encuentros, exploración.

## TimeOfDayService: `time_of_day`

`periods`, `period_at(hora)`, `matches(idPeriodos, hora)`.

### Ejemplo

```python
now = game.time_of_day.period_at(21)
print(now.id)
```

### Sustituir

Las franjas están en `config/world.json`.

### Usado por la biblioteca en

Reloj, encuentros.
