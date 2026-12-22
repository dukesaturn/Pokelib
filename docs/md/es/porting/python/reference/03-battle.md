# 3. Combate

[← Referencia](00-index.md)

Capítulo de la guía: [Combates](../guide/06-battles.md). Los objetos `Battle` y `BattleAction` están en los [modelos](06-models.md#combate).

**En esta página**

| Entrada | Para qué sirve |
|---|---|
| [BattleEngine: `battle_engine`](#battleengine-battle_engine) | Ejecuta un combate entero |
| [StatusRegistry: `status_effects`](#statusregistry-status_effects) | Registra los estados alterados |
| [StatusEffect](#statuseffect) | El comportamiento de un estado |
| [BattleController](#battlecontroller) | Las elecciones del jugador en combate (lo escribes tú) |
| [BattleObserver](#battleobserver) | Recibe lo que ocurre en combate (lo escribes tú) |
| [BattleAI](#battleai) | Las elecciones del rival |
| [BattleAIRegistry: `battle_ais`](#battleairegistry-battle_ais) | Registra las IA |
| [BattleSessionService: `battle_sessions`](#battlesessionservice-battle_sessions) | Combates dentro de un bucle por fotogramas |

## BattleEngine: `battle_engine`

`run(setup, controller, observer)` ejecuta todo el combate y devuelve el resultado: `Won`, `Lost`, `Caught`, `Escaped`. El observer se puede omitir.

### Métodos

| `BattleSetup` | Hace |
|---|---|
| `against_wild(player, pokemon)` | combate salvaje, también con un vector |
| `against_trainer(player, npc)` | combate con un entrenador |
| `.with_active_per_side(n)` | dobles, triples... |
| `.with_weather(id)`, `.with_terrain(id)` | clima o campo inicial |

### Ejemplo

```python
automatic = game.battle_ais.create_controller("smart")
setup = pokelib.BattleSetup.against_wild(
    player,
    game.pokemon_factory.create("zubat", 10),
    active_per_side=1,
    weather="rain",
)

outcome = game.battle_engine.run(setup, automatic)
```

`run` no ejecuta los eventos de fin de combate. Después de un combate salvaje llama a `exploration.finish_wild`. Después de una derrota llama a `defeat.resolve`. Para los entrenadores en el mapa usa `trainer_encounters.challenge`, que se ocupa también de la victoria.

### Qué puedes hacer

Arenas, combates de prueba, simulaciones IA contra IA, combates dobles con lluvia.

### Sustituir

El motor no. Lo cambias con `config/battle.json` (números, clima, campos), con movimientos, habilidades y objetos en JSON, y con las IA.

### Usado por la biblioteca en

Entrenadores en el mapa y sesiones de combate.

## StatusRegistry: `status_effects`

Guarda el comportamiento de cada estado alterado. Las seis clases estándar ya están registradas. La explicación, las tablas y los ejemplos están en [Combates: los estados alterados](../guide/06-battles.md#los-estados-alterados).

### Métodos

| Método | Hace |
|---|---|
| `add(efecto)` | registra un comportamiento; `ValueError` si el id ya está registrado o no está declarado |
| `replace(efecto)` | registra o sustituye |
| `has(id)` | ¿hay un comportamiento para ese id? |
| `effect(estado)` | el comportamiento de un estado (uno que no hace nada si falta) |
| `missing()` | los estados declarados sin comportamiento |

### Sustituir

`replace`. Los estados nuevos se declaran en `custom_statuses` de `battle.json`.

### Usado por la biblioteca en

El motor de combate, el cálculo del daño, los objetos que curan y el guardado (para reconocer los ids).

## StatusEffect

El comportamiento de **un** estado alterado. **Lo escribes tú** si quieres un estado nuevo o distinto, y después lo registras en `status_effects`.

Solo `id` es obligatorio: cualquier otro método tiene un comportamiento predeterminado que no cambia nada.

### Métodos

| Método | Decide |
|---|---|
| `id` | a qué estado se refiere |
| `initial_counter` | el contador inicial (por ejemplo los turnos de sueño) |
| `phase` | si actúa antes o después del retroceso |
| `before_action` | si el Pokémon actúa, y si se cura |
| `residual_damage` | el daño al final del turno |
| `modify_speed`, `physical_attack_multiplier` | los modificadores de las estadísticas |
| `catch_bonus` | cuánto ayuda a la captura |
| `cured_by(cura)` | si una cierta cura lo quita |

Los ejemplos completos están en [Combates: los estados alterados](../guide/06-battles.md#los-estados-alterados).

## BattleController

Decide qué hace el jugador. **Lo escribes tú.**

### Métodos

| Método | Cuándo |
|---|---|
| `choose_action(battle)` | en cada turno, una vez por puesto activo (`battle.acting_slot`) |
| `choose_switch(battle)` | cuando tienes que mandar otro Pokémon |

Si la acción no es válida se vuelve a pedir. Tras 8 intentos erróneos seguidos el motor lanza un error.

### Qué puedes hacer

Menús, comandos desde la red, replays, jugador automático en los tests.

### Sustituir

Está hecho para eso. `create_ai_controller(ia)` transforma una IA en controller.

## BattleObserver

`on_event(event)` recibe todo lo que ocurre. **Lo escribes tú.**

### Ejemplo

```python
class Sounds(pokelib.BattleObserver):
    def on_event(self, event):
        if event.key == "critical":
            print("BAM")
```

### Qué puedes hacer

Texto, animaciones, sonidos, log, estadísticas. La lista de las claves está en [eventos de combate](07-events.md#eventos-de-combate).

## BattleAI

Decide por el rival.

### Métodos

| Método | Hace |
|---|---|
| `choose_action(battle, lado, puesto)` | el movimiento |
| `choose_switch(battle, lado)` | el sustituto |

Se incluyen `random`, `greedy` y `smart`.

## BattleAIRegistry: `battle_ais`

### Métodos

| Método | Hace |
|---|---|
| `add(id, fábrica)` | registra, y **sustituye** si el id existe |
| `has(id)`, `ids` | para saber qué hay |
| `create(id)` | una nueva IA |

### Sustituir

**Sustituir una IA:** escribe la clase y regístrala. Un entrenador la usa con `"ai": "first_move"` en su JSON. Si registras `"smart"`, cambias la IA de todos los que la usan.

```python
class FirstMoveAi(pokelib.BattleAI):
    def choose_action(self, battle, side, slot):
        moves = battle.active(side, slot).moves

        for index, move in enumerate(moves):
            if move.pp > 0:
                return pokelib.BattleAction.fight(index)

        return pokelib.BattleAction.fight(0)

    def choose_switch(self, battle, side):
        return battle.first_able_index(side)
```

```python
game.battle_ais.add("first_move", FirstMoveAi)
```

Regístrala justo después de `create_game_context()`.

## BattleSessionService: `battle_sessions`

Sirve cuando tu juego tiene un bucle por fotogramas y no puede quedarse parado dentro de `run`.

### Métodos

| Método | Hace |
|---|---|
| `wild(player, pokemon)` | combate salvaje, con eventos de fin de combate |
| `trainer(player, id)` | entrenador en el mapa, con `victory` |
| `start(player, rivales, fight)` | un combate que construyes tú |
| `menu(battle, puesto, forzado)` | las elecciones lícitas, útil también en tu controller |

La `BattleSession` tiene dos métodos: `poll()` y `answer(acción)`. `poll` devuelve `BattleStep` (una frase y un cambio que animar), `BattlePrompt` (te toca a ti) o `BattleFinished`.

### Ejemplo

```python
session = game.battle_sessions.wild(player, [game.pokemon_factory.create("pidgey", 4)])
over = False

while not over:
    update = session.poll()

    if update is None:
        continue

    if isinstance(update, pokelib.BattleStep):
        print(update.message)

    if isinstance(update, pokelib.BattlePrompt):
        session.answer(pokelib.BattleAction.run())

    over = isinstance(update, pokelib.BattleFinished)
```

El combate corre en otro hilo. También tus eventos ejecutados durante el combate corren allí. Mientras la sesión está abierta no modifiques al jugador desde tu hilo, salvo para responder. Destruir la sesión interrumpe el combate.

### Sustituir

Con `start` pasas tu función de combate, por ejemplo para añadir el clima:

```python
foes = [game.pokemon_factory.create("geodude", 12)]


def fight(controller, observer):
    setup = pokelib.BattleSetup.against_wild(player, foes, weather="rain")

    return game.battle_engine.run(setup, controller, observer)


rainy = game.battle_sessions.start(player, foes, fight)
```

### Usado por la biblioteca en

Ninguno. Basta un envoltorio.
