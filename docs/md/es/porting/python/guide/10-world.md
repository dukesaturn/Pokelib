# 10. El mundo

[Italiano](../../../../it/porting/python/guide/10-world.md) · [English](../../../../en/porting/python/guide/10-world.md) · [Français](../../../../fr/porting/python/guide/10-world.md) · [Índice](../00-index.md)

Un mapa es una **cuadrícula**: cada casilla es un paso. El jugador está en una casilla, mira en una dirección (`Up`, `Down`, `Left`, `Right`) y se mueve una. La biblioteca decide qué puede hacer; tú dibujas.

`x` crece hacia la derecha, `y` hacia abajo, desde `(0, 0)` arriba a la izquierda.

## En breve

| Quiero... | Uso |
|---|---|
| un paso completo | `exploration.step(state, pokelib.Direction.UP)` |
| solo mover | `world.move(player, pokelib.Direction.UP)` |
| un encuentro | `encounters.on_step(state)` |
| pescar | `encounters.fish(state, "old_rod")` |
| hacer pasar el tiempo | `clock.advance(state, 1)` |
| después de una derrota | `defeat.resolve(player, resultado)` |

- **Eventos que se lanzan:** `step_taken`, `map_enter`, `map_exit`, `building_enter`, `building_exit`, `fly_to`, `time_of_day_changed`, `defeat`
- **Puedes cambiar:** mapas y tiles en los datos; qué ocurre en cada paso con los [eventos](02-events.md)
- **Todos los detalles:** [mundo](../reference/04-world.md)

## Caminar

```python
world = game.world
paso = world.move(player, pokelib.Direction.RIGHT)

if paso.outcome == pokelib.MoveOutcome.MOVED:
    ...    # un paso adelante
elif paso.outcome == pokelib.MoveOutcome.WARPED:
    ...    # salida: ahora estás en otro mapa
elif paso.outcome == pokelib.MoveOutcome.BLOCKED:
    ...    # muro: sonido de golpe
elif paso.outcome == pokelib.MoveOutcome.NEEDS_MOVE:
    ...    # paso.requiredMove, por ejemplo "surf"
```

El jugador gira también si el paso está bloqueado. `check` responde sin mover.

> Si quieres que puertas, salvajes, eventos y entrenadores se activen solos, usa [`exploration.step`](12-game-loop.md).

## Dibujar el mapa

```python
mapa = game.world.current_map(player)

for y in range(mapa.height):
    for x in range(mapa.width):
        # tile.id elige el gráfico
        tile = game.world.tile_at(player, pokelib.Position(x=x, y=y))
```

`tileAt` ya tiene en cuenta los arbustos que el jugador ha cortado.

## Los tiles

Los tipos de tile están en `config/world.json`; añade tantos como quieras.

```json
{ "id": "ground", "symbol": ".", "kind": "walkable" },
{
  "id": "grass",
  "symbol": ",",
  "kind": "walkable",
  "encounter": "grass",
  "encounterChance": 15
},
{
  "id": "water",
  "symbol": "~",
  "kind": "water",
  "requiresMove": "surf"
},
{
  "id": "bush",
  "symbol": "b",
  "kind": "breakable",
  "breakWith": "cut",
  "becomes": "ground"
}
```

| `kind` | Comportamiento |
|---|---|
| `walkable` | caminas por él |
| `blocked` | no pasas |
| `water` | pasas si un Pokémon en condiciones conoce el movimiento requerido |
| `air` | igual que el anterior, para los precipicios |
| `breakable` | bloquea hasta que lo destruyes |

```python
if game.world.can_destroy(player):
    game.world.destroy(player)  # el tile de delante
```

El cambio vale para esa partida y se guarda.

## Escribir un mapa

```json
{
  "id": "dawnbrook",
  "nameKey": "map.name.dawnbrook",
  "width": 6,
  "height": 3,
  "rows": ["TTTTTT", "T..,,.", "TTTTTT"],
  "buildings": [
    { "building": "professor_lab", "x": 1, "y": 0 }
  ],
  "exits": [
    {
      "x": 5,
      "y": 1,
      "toMap": "route_1",
      "toX": 1,
      "toY": 8
    }
  ]
}
```

Cada carácter de `rows` es el `symbol` de un tile. El fragmento muestra la forma: en los mapas de verdad los edificios deben caber dentro. El mapa y la casilla de inicio son `startMap`, `startX`, `startY` en `world.json`.

Una **salida** lleva del borde de un mapa a una casilla de otro: pon una por dirección.

## Edificios e interiores

```json
{
  "id": "marlow_museum",
  "nameKey": "building.name.marlow_museum",
  "kind": "museum",
  "width": 14,
  "height": 9,
  "door": { "x": 7, "y": 8 },
  "interior": {
    "map": "marlow_museum_inside",
    "x": 12,
    "y": 14
  }
}
```

El edificio ocupa un rectángulo; se entra solo por la puerta. El interior es un mapa normal. `facade` (opcional) es un dibujo de tiles del exterior, solo para tu renderer.

```python
world = game.world

if world.can_enter(player):
    world.enter(player)

casa = world.current_building(player)

if casa:
    game.localization.text(casa.name_key)

if world.can_leave(player):
    world.leave(player)
```

Sin `interior` el jugador se queda en la puerta y tu juego decide qué mostrar.

## Salvajes

Cada especie dice [dónde vive](09-your-content.md#especies). El resto es automático:

```python
game.world.move(player, pokelib.Direction.RIGHT)

salvaje = game.encounters.on_step(state)

if salvaje:
    setup = pokelib.BattleSetup.against_wild(player, salvaje)

    game.battle_engine.run(setup, controller, observer)
```

- `on_step` tira la probabilidad del tile: fuera de la hierba y del agua no ocurre nada.
- `roll("route_1", "grass", hora)` siempre encuentra algo: para arbustos que se mueven o encuentros de historia.
- `table("route_1", "grass", hora)` enumera quién hay: para la página «dónde se encuentra» de la Pokédex.

### Grupos

Para que a veces aparezcan dos o tres salvajes juntos, en `world.json`:

```json
"encounterGroups": {
  "grass": [
    { "size": 1, "weight": 9 },
    { "size": 2, "weight": 1 }
  ]
}
```

Los grupos los compone [`exploration.step`](12-game-loop.md).

## Pesca y repelentes

```python
encuentros = game.encounters

encuentros.use_repel(player, "repel")    # ningún Pokémon más débil que tu primero

if encuentros.can_fish(player, "old_rod"):    # tienes la caña y miras el agua
    pez = encuentros.fish(state, "old_rod")

    if pez:
        ...    # ha picado
```

Para la caña, las especies usan como `kind` el nombre indicado por la caña (`fishing_old`).

## Vuelo

El jugador recuerda los mapas visitados. Los destinos son los `flyPoints` de `world.json`:

```json
"flyPoints": [
  { "map": "marlow", "x": 20, "y": 12 }
]
```

```python
if game.world.can_fly(player):
    for destino in game.world.fly_destinations(player):
        ...    # el mapa del vuelo
```

Después `fly_to(player, meta)`. Hace falta un Pokémon que conozca `fly`, y hay que estar al aire libre.

## El tiempo

La biblioteca no lee el reloj del ordenador: el tiempo lo haces avanzar tú.

```python
game.clock.advance(state, 1)  # ha pasado un segundo real
game.clock.hour(state)
game.clock.period(state).id  # "dawn", "day", "evening", "night"
game.clock.skip_minutes(state, 8 * 60)  # el jugador duerme
game.clock.set_time(state, 22, 30)
```

En `world.json`:

```json
"clock": { "startHour": 8, "gameSecondsPerSecond": 60 },
"timeOfDay": [
  { "id": "day", "from": 6, "to": 20 },
  { "id": "night", "from": 20, "to": 6 }
]
```

Con 60, un segundo real es un minuto de juego. Las franjas deben cubrir las 24 horas sin huecos. Si prefieres la hora real, pásala tú a las funciones que piden `hora` y usa `time_of_day.period_at(hora)`.

## Derrota

```python
resultado = game.battle_engine.run(
    pokelib.BattleSetup.against_wild(player, salvaje),
    controller,
)

derrota = game.defeat.resolve(player, resultado)

if derrota:
    # derrota.moneyLost, derrota.atLastCenter: muestra tu mensaje
    ...
```

Quita dinero, cura al equipo y devuelve al jugador atrás. La regla está en `world.json`:

```json
"defeat": {
  "moneyLossPercent": 50,
  "moneyLossMax": 5000,
  "returnTo": "lastCenter"
}
```

`returnTo`: `lastCenter`, `start`, o `building` (con `"building": "<id>"`). Para reglas totalmente distintas, [sustituye el evento `defeat`](12-game-loop.md#cambiar-las-reglas-estándar).

Ejemplos: `world_service_example`, `encounter_service_example`, `encounter_modifiers_example`, `clock_example`, `time_of_day_example`, `defeat_example`.

Siguiente: [11. Personas, lugares e historia](11-places-and-people.md)
