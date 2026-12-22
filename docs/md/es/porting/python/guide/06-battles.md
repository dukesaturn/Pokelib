# 6. Combates

[Italiano](../../../../it/porting/python/guide/06-battles.md) · [English](../../../../en/porting/python/guide/06-battles.md) · [Français](../../../../fr/porting/python/guide/06-battles.md) · [Índice](../00-index.md)

El bucle del combate ya está escrito. Tú respondes a dos preguntas: **¿qué hace el jugador?** y **¿cómo muestro lo que ocurre?**

```mermaid
sequenceDiagram
    participant G as Tu juego
    participant M as Motor de combate
    G->>M: run(setup, controller, observer)
    loop cada turno
        M->>G: choose_action (controller)
        M->>G: on_event, on_event... (observer)
    end
    M-->>G: resultado: ganado, perdido, capturado, huido
```

## En breve

| Quiero... | Uso |
|---|---|
| combate desde la terminal o test | `battle_engine.run(setup, controller, observer)` |
| combate en un juego por fotogramas | `battle_sessions.wild(player, salvajes)` |
| entrenador en el mapa | `trainer_encounters.challenge(player, id, controller, observer)` |
| un jugador automático | `battle_ais.create_controller("smart")` |

- **Eventos que se lanzan:** `level_up`, `pokemon_fainted`, `move_learn_requested`; al final `victory`, `wild_victory`, `caught` o `fled`
- **Puedes cambiar:** controller, observer e IA con clases tuyas; números y clima en `battle.json`
- **Todos los detalles:** [combate](../reference/03-battle.md)

## El combate más sencillo

Las decisiones están en el **controller**, la presentación en el **observer**:

```python
import pokelib


class PrimerMovimiento(pokelib.BattleController):
    def choose_action(self, battle):
        return pokelib.BattleAction.fight(0)

    def choose_switch(self, battle):
        return battle.first_able_index(0)


class Imprime(pokelib.BattleObserver):
    def __init__(self, text):
        self.text = text

    def on_event(self, event):
        print(pokelib.describe_battle_event(event, self.text))


game = pokelib.create_game_context()
state = game.new_game("player", "Rojo")
state.player.receive_pokemon(game.pokemon_factory.create("charmander", 8))

wild = game.pokemon_factory.create("pidgey", 4)
setup = pokelib.BattleSetup.against_wild(state.player, wild)
outcome = game.battle_engine.run(setup, PrimerMovimiento(), Imprime(game.localization))

# si has perdido, aplica las consecuencias
game.defeat.resolve(state.player, outcome)
```

Este es el control más bajo: `run` ejecuta el combate y nada más. Después de un combate salvaje llama a `finish_wild`, que lanza `wild_victory`, `caught` o `fled` (y por tanto las evoluciones):

```python
enemigos = [game.pokemon_factory.create("pidgey", 4)]

resultado = game.battle_engine.run(
    pokelib.BattleSetup.against_wild(player, enemigos),
    controller,
    observer,
)

game.exploration.finish_wild(player, resultado, enemigos)
game.defeat.resolve(player, resultado)
```

`battle_sessions.wild` ya lo hace por sí solo.

Contra un entrenador solo cambia la preparación:

```python
rival = game.trainer_factory.create_npc("rival_blue")
game.battle_engine.run(pokelib.BattleSetup.against_trainer(player, rival), controller, observer)
```

(Para los entrenadores en el mapa es más cómodo [`challenge`](11-places-and-people.md#entrenadores-en-el-mapa), que registra también la victoria.)

## Las acciones del jugador

| Acción | Qué hace | Notas |
|---|---|---|
| `BattleAction.fight(hueco)` | usa un movimiento | hace falta al menos 1 PP |
| `BattleAction.switch_to(puesto)` | cambia de Pokémon | no si está atrapado |
| `BattleAction.use_item(id, puesto)` | usa un objeto | con un miembro del equipo |
| `BattleAction.throw_ball(id)` | lanza una Ball | solo salvajes |
| `BattleAction.run()` | huye | solo salvajes |

Cuando se acaban todos los PP, el Pokémon usa por sí solo Forcejeo.

Una acción imposible no hace perder el turno: el motor la vuelve a pedir. Tras 8 respuestas incorrectas seguidas lanza `RuntimeError`, así que cuida bien el menú.

## Qué puede leer el controller

```python
battle.active(0)  # tu Pokémon en el campo
battle.active(1)  # el rival
battle.stage(0, pokelib.StageStat.ATTACK)  # mejoras
battle.weather
battle.terrain
battle.turn
battle.kind  # salvaje o entrenador
battle.history.last_move()  # qué ocurrió antes
```

El lado 0 es el jugador, el lado 1 el rival.

## Mostrar los eventos

Todo lo que ocurre llega como `BattleEvent`: una clave más unos parámetros. Para un texto listo está `describe_battle_event`. Para las animaciones miras la clave:

```python
def animate(e):
    if e.key == "damage":
        lado = e.number("side")
        ps = e.number("hp")
        maximo = e.number("maxHp")
        # haz bajar la barra
```

Las claves más útiles: `send_out`, `switch_out`, `move_used`, `missed`, `damage`, `critical`, `super_effective`, `fainted`, `status_inflicted`, `stat_rose`, `stat_fell`, `ball_thrown`, `ball_shakes`, `caught`, `exp_gained`, `level_up`, `wants_to_learn`, `money_gained`, `battle_won`, `battle_lost`. La lista completa son las entradas `battle.*` de `data/locales/it.json`.

## Combates en un juego por fotogramas

`run` no vuelve hasta que el combate ha terminado: perfecto desde la terminal, incómodo si tienes que dibujar 60 veces por segundo. Usa una **sesión**: el combate corre por su cuenta y tú lo consultas en cada fotograma.

```python
# o wild(player, salvajes)
sesion = game.battle_sessions.trainer(player, "youngster_joey")

# dentro de tu bucle de dibujo:
novedad = sesion.poll()

if isinstance(novedad, pokelib.BattleStep):
    # paso.message: la frase
    # paso.change: qué animar (entra, sale, pierde PS, KO, ataca)
    ...
elif isinstance(novedad, pokelib.BattlePrompt):
    # eleccion.menu: movimientos, reservas, objetos, si se puede huir
    # eleccion.fighters: quién está en el campo
    # cuando el jugador ha elegido
    sesion.answer(pokelib.BattleAction.fight(0))
elif isinstance(novedad, pokelib.BattleFinished):
    # fin.outcome; fin.error si algo ha ido mal
    ...
```

- `poll()` no espera nunca: devuelve la próxima novedad, o nada.
- El menú ya está listo: nombres traducidos, solo los objetos que tienen sentido, solo los cambios posibles.
- Mientras el combate está en curso **no modifiques al jugador**: el motor está trabajando con él. Espera `BattleFinished`.
- Destruir la sesión interrumpe el combate.

## El rival: la IA

Cada entrenador elige la suya en el archivo (`"ai": "smart"`).

| Id | Cómo juega |
|---|---|
| `random` | al azar (los salvajes) |
| `greedy` | el movimiento que hace más daño |
| `smart` | como `greedy`, pero cambia de Pokémon y usa las curas |

¿Quieres la tuya? Implementa `BattleAI` y regístrala al arrancar:

```python
class Terca(pokelib.BattleAI):
    def choose_action(self, battle, side, slot):
        return pokelib.BattleAction.fight(0)

    def choose_switch(self, battle, side):
        return battle.first_able_index(side)


game.battle_ais.add("terca", Terca)
```

Una IA puede incluso jugar **en lugar del jugador** (demos, tests, combates automáticos):

```python
piloto = game.battle_ais.create_controller("greedy")

game.battle_engine.run(pokelib.BattleSetup.against_wild(player, wild_pokemon), piloto)
```

## Combates dobles y más

Cuántos Pokémon por lado es un dato: en `config/battle.json`, en el archivo del entrenador, o para un combate concreto.

```python
setup = pokelib.BattleSetup.against_trainer(player, rival, active_per_side=2)

game.battle_engine.run(setup, controller, observer)
```

- `choose_action` se llama una vez por cada Pokémon tuyo en el campo; `battle.acting_slot` dice cuál.
- El objetivo se elige así: `BattleAction.fight(0).at(1, 1)` (lado 1, puesto 1).
- Algunos movimientos golpean a todos, y a cada uno le hacen menos daño.
- Para un combate doble entre salvajes pasa una lista de `Pokemon` a `against_wild`.

## Los estados alterados

Quemadura, congelación, parálisis, envenenamiento, envenenamiento grave y sueño son **comportamientos en código**, uno por clase, registrados por id. El motor, en cada turno, pregunta al estado que lleva el Pokémon qué hacer.

```mermaid
flowchart TD
    turno["Inicio del turno de un Pokémon"] --> early{"¿Estado de la fase<br/>BeforeFlinch?"}
    early -- "sí (sueño, congelación)" --> a1["beforeAction: ¿puede actuar?"]
    early -- no --> flinch
    a1 -- sí --> flinch["Retroceso"]
    a1 -- no --> fine["Salta el turno"]
    flinch --> late{"¿Estado de la fase<br/>AfterFlinch?"}
    late -- "sí (parálisis)" --> a2["beforeAction: ¿puede actuar?"]
    a2 -- sí --> mossa["Usa el movimiento"]
    a2 -- no --> fine
    late -- no --> mossa
    mossa --> res["Al final del turno: residualDamage"]
```

Los seis estándar (quemadura, congelación, parálisis, envenenamiento, envenenamiento grave, sueño) ya están registrados. **Los números** (porcentajes, duraciones, fracciones de daño) se quedan en el JSON: son los de `battle.json`, y la clase los lee de allí.

Un comportamiento (`StatusEffect`) puede definir, todos opcionales:

| Método | Cuándo lo llama el motor | Base |
|---|---|---|
| `initial_counter(random, config)` | cuando se aplica el estado: duración o contador inicial | 0 |
| `phase` | si la comprobación de inicio de turno va antes o después del retroceso | `AfterFlinch` |
| `before_action(counter, random, config)` | al inicio del turno: devuelve `StatusTurn{acts, cure, event}`: puede actuar, hay que curarlo, qué mensaje mostrar | actúa |
| `residual_damage(counter, maxHp, config)` | al final del turno: los PS que hay que quitar (0 = nada) | 0 |
| `modify_speed(speed)` | cuando se calcula el orden de turno | sin cambios |
| `physical_attack_multiplier(config)` | cuando ataca un físico | 1 |
| `catch_bonus(config)` | cuando lanzas una Poké Ball | `catchOtherStatusBonus` |
| `cured_by(estado)` | cuando un objeto cura: el Antídoto cura también el envenenamiento grave | cura solo el propio |

### Sustituir un estado estándar

```python
class QuemaduraPesada(pokelib.StatusEffect):
    def id(self):
        return "burn"

    def physical_attack_multiplier(self, config):
        return 0.25

    def residual_damage(self, counter, max_hp, config):
        return max(1, max_hp // 4)


game.status_effects.replace(QuemaduraPesada())
```

A partir de ahora la quemadura quita un cuarto de los PS y lleva el ataque físico al 25 %. Si quieres mantener la regla base y añadir algo, guarda un `BurnStatusEffect` dentro de tu clase y llámalo, como con los eventos.

### Añadir un estado nuevo

Hacen falta tres cosas: **declarar el id** en los datos, **escribir el comportamiento** y **usarlo**.

1. En `config/battle.json`, la lista `"customStatuses": ["drowsy"]`. Los ids no pueden estar vacíos, repetidos ni ser iguales a uno estándar. Añade también el texto `status.drowsy` en los idiomas, para verlo en las pantallas.
2. Escribe la clase y regístrala. El id debe haberse declarado, de lo contrario `add` lanza `ValueError`:

```python
class Somnolencia(pokelib.StatusEffect):
    def id(self):
        return "drowsy"

    def phase(self):
        return pokelib.StatusPhase.BEFORE_FLINCH

    def before_action(self, counter, random, config):
        if random.chance(50):
            return pokelib.StatusTurn(False, False, "dozing")
        return pokelib.StatusTurn()

    def modify_speed(self, speed):
        return speed * 3 // 4


game.status_effects.add(Somnolencia())
```

3. En un movimiento, un objeto o una habilidad usa `"status": "drowsy"` como con los estándar.

`dozing` es la clave del evento de combate que aparece cuando el Pokémon salta el turno: tu interfaz puede mostrarla (la lista de las de serie está en [Mostrar los eventos](#mostrar-los-eventos)).

Si declaras un estado y te olvidas de registrar su comportamiento, **no ocurre nada grave**: el estado se aplica, se guarda y se carga, pero no hace nada. `game.status_effects.missing()` te enumera los que no tienen comportamiento: compruébalo al arrancar.

El guardado recuerda el estado como texto, así que los estados nuevos se guardan y se cargan solos. Recuerda, sin embargo, que un guardado con `drowsy` se **rechaza** si después quitas `drowsy` de `customStatuses`.

Desde el juego puedes escuchar `status_applied` y `status_cured` (eventos vacíos, mira [Eventos](02-events.md#observar-los-eventos-desde-el-juego)): el `subject` es el id del estado e `index` el Pokémon del equipo. Se lanzan solo para **tus** Pokémon, en el hilo del combate.

Ejemplo completo: `status_effects_example`.

## Clima y campos

Un combate puede empezar con una atmósfera, por ejemplo en un desierto:

```python
setup = pokelib.BattleSetup.against_wild(
    player,
    wild_pokemon,
    weather="sandstorm",    # rain, sun, sandstorm, hail
    terrain="grassy",       # grassy, electric, misty
)
```

Durante el combate son los movimientos los que los cambian. Puedes inventar otros nuevos en los datos.

## Qué gestiona el motor

Prioridad y velocidad, golpes críticos, tipos, estados, mejoras, clima, campos, habilidades, objetos equipados, movimientos de varios golpes, de dos turnos, que atrapan, confusión, atracción, protección, pantallas, Transformación, Mimético, Copión, formas en combate, captura, huida, experiencia, puntos base y premio en dinero.

Qué **no** hace `run` por sí solo: los eventos de fin de combate (`finish_wild` para los salvajes, `challenge` para los entrenadores) y las consecuencias de la derrota ([`defeat`](10-world.md#derrota)).

Ejemplos: `battle_engine_example`, `battle_session_example`, `battle_mechanics_example`.

Siguiente: [7. Texto y azar](07-text-and-random.md)
