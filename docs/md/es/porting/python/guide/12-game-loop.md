# 12. El bucle de juego

[Italiano](../../../../it/porting/python/guide/12-game-loop.md) · [English](../../../../en/porting/python/guide/12-game-loop.md) · [Français](../../../../fr/porting/python/guide/12-game-loop.md) · [Índice](../00-index.md)

Has visto las piezas. Ahora las juntamos. Un juego Pokémon hace siempre lo mismo:

```mermaid
flowchart TD
    input["Comando del jugador"] --> tipo{"¿Flecha o acción?"}
    tipo -- flecha --> step["exploration.step"]
    tipo -- acción --> confirm["exploration.confirm"]
    step --> lotta{"¿Entrenador o salvajes?"}
    lotta -- sí --> sessione["sesión de combate"]
    lotta -- no --> disegna["exploration.view y dibuja"]
    confirm --> disegna
    sessione --> disegna
```

## En breve

| Quiero... | Uso |
|---|---|
| una flecha | `exploration.step(state, direccion)` |
| la tecla de acción | `exploration.confirm(state)` |
| qué dibujar | `exploration.view(player)` |
| empezar | `new_game("player", "Rojo")` |

- **Eventos que se lanzan:** los de mundo, combate y lugares; `new_game` al principio
- **Puedes cambiar:** cada regla con los [eventos](02-events.md)
- **Todos los detalles:** [`exploration`](../reference/04-world.md)

## Dos llamadas para la exploración

Con `exploration` no tienes que combinar a mano movimiento, puertas, eventos, entrenadores y salvajes.

**Flecha pulsada:**

```python
paso = game.exploration.step(state, pokelib.Direction.UP)

if paso.outcome == pokelib.StepOutcome.NEEDS_MOVE:
    ...    # "hace falta " + paso.requiredMove

if paso.event:
    game.localization.text(paso.event.text_key)    # evento ya ejecutado

if paso.trainer_id:
    combate = game.battle_sessions.trainer(state.player, paso.trainer_id)
elif paso.wild_encounter:
    combate = game.battle_sessions.wild(state.player, paso.wild)
```

(La sesión hay que conservarla mientras dure el combate: en el ejemplo, guárdala en una variable de tu juego.)

`step` entra en las casas cuando llegas a la puerta, sale cuando bajas desde la entrada, ejecuta los eventos, comprueba si te han visto y tira los encuentros. Para los entrenadores no inicia el combate: te lo dice y nada más.

**Tecla de acción:**

```python
accion = game.exploration.confirm(state)

if accion.outcome == pokelib.ConfirmOutcome.TALK:
    game.localization.text(accion.text_key)
elif accion.outcome == pokelib.ConfirmOutcome.PICKUP:
    ...    # accion.itemId, accion.quantity
elif accion.outcome == pokelib.ConfirmOutcome.PICKUP_TO_PC:
    ...    # mochila llena: ha ido al PC
elif accion.outcome == pokelib.ConfirmOutcome.PICKUP_BAG_FULL:
    ...    # no cabe en ningún sitio: se queda en el suelo
elif accion.outcome == pokelib.ConfirmOutcome.EVENT:
    game.localization.text(accion.text_key)
else:
    ...    # puerta, o nada
```

## Una llamada para dibujar

```python
vista = game.exploration.view(state.player)
vista.tiles  # ids de los tiles, fila a fila: tiles[y * width + x]
vista.buildings  # posición, tamaño, puerta, fachada
vista.trainers  # quién y hacia dónde mira (también talkers y pickups)
vista.player  # dónde estás
vista.can_enter  # y canLeave, canHeal: para las sugerencias en pantalla
```

Dentro de un interior `vista.interior` es verdadero y `vista.roomKind` dice qué sala es. La vista es una fotografía: pídela de nuevo después de cada cambio.

## La partida nueva

`game.new_game("player", nombre)` ejecuta el evento `new_game`, que lee `config/newgame.json`:

```json
{
  "party": [
    { "species": "charmander", "level": 5 }
  ],
  "bag": { "potion": 5, "poke_ball": 10 },
  "money": 3000,
  "flags": ["has_starter"],
  "map": "dawnbrook",
  "x": 16,
  "y": 12,
  "facing": "down"
}
```

Todo es opcional. Sin `map` se parte de la posición inicial del mundo.

## Un juego entero, en pequeño

```python
import pokelib

KEYS = {
    "w": pokelib.Direction.UP,
    "s": pokelib.Direction.DOWN,
    "a": pokelib.Direction.LEFT,
    "d": pokelib.Direction.RIGHT,
}

game = pokelib.create_game_context()
state = game.new_game("player", "Rojo")
state.player.receive_pokemon(game.pokemon_factory.create("charmander", 8))
piloto = game.battle_ais.create_controller("greedy")

while (key := input("> ")) != "q":
    paso = game.exploration.step(state, KEYS.get(key, pokelib.Direction.RIGHT))
    outcome = None

    if paso.trainer_id:
        outcome = game.trainer_encounters.challenge(state.player, paso.trainer_id, piloto)
    elif paso.wild_encounter:
        setup = game.exploration.wild_battle(state.player, paso.wild)
        outcome = game.battle_engine.run(setup, piloto)
        game.exploration.finish_wild(state.player, outcome, paso.wild)

    if outcome is not None:
        game.defeat.resolve(state.player, outcome)

    game.clock.advance(state, 1)
    vista = game.exploration.view(state.player)

    print(vista.map_id, vista.player.at.x, vista.player.at.y)

game.save_service.save(state, "save.json")
```

Sustituye el teclado por tu entrada, `piloto` por tus menús y la impresión por tus gráficos: la estructura sigue siendo esta.

## Cambiar las reglas estándar

Cómo empieza una partida, qué ocurre cuando ganas o pierdes: son [eventos](02-events.md). Sustitúyelos **antes** de llamar a `new_game`.

```python
class InicioConEevee(pokelib.GameEvent):
    def id(self):
        return "new_game"

    def run(self, context):
        context.player.add_money(1000)
        context.player.receive_pokemon(context.game.pokemon_factory.create("eevee", 5))


game.events.replace(InicioConEevee())
partida = game.new_game("player", "Rojo")
```

## El juego de ejemplo

`game_template/` es un juego 3D completo sobre raylib: `game_template/logic/` usa Pokélib y prepara lo que hay que mostrar, `game_template/engine/` solo dibuja. Es un buen modelo que copiar.

Ejemplos: `exploration_example`, `standard_rules_example`, `battle_session_example`.

Siguiente: [13. El editor de datos](13-data-editor.md)
