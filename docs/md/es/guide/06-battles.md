# 6. Combates

[Italiano](../../it/guide/06-battles.md) · [English](../../en/guide/06-battles.md) · [Français](../../fr/guide/06-battles.md) · [Índice](../00-index.md)

El bucle del combate ya está escrito. Tú respondes a dos preguntas: **¿qué hace el jugador?** y **¿cómo muestro lo que ocurre?**

```mermaid
sequenceDiagram
    participant G as Tu juego
    participant M as Motor de combate
    G->>M: run(setup, controller, observer)
    loop cada turno
        M->>G: chooseAction (controller)
        M->>G: onEvent, onEvent... (observer)
    end
    M-->>G: resultado: ganado, perdido, capturado, huido
```

## En breve

| Quiero... | Uso |
|---|---|
| combate desde la terminal o test | `battleEngine().run(setup, controller, observer)` |
| combate en un juego por fotogramas | `battleSessions().wild(player, salvajes)` |
| entrenador en el mapa | `trainerEncounters().challenge(player, id, controller, observer)` |
| un jugador automático | `createAiController(battleAis().create("smart"))` |

- **Eventos que se lanzan:** `level_up`, `pokemon_fainted`, `move_learn_requested`; al final `victory`, `wild_victory`, `caught` o `fled`
- **Puedes cambiar:** controller, observer e IA con clases tuyas; números y clima en `battle.json`
- **Todos los detalles:** [combate](../reference/03-battle.md)

## El combate más sencillo

Las decisiones están en el **controller**, la presentación en el **observer**:

```cpp
#include <iostream>
#include "pokelib/Services.hpp"
using namespace pokelib;

struct PrimerMovimiento : IBattleController {
    BattleAction chooseAction(const Battle&) override {
        return BattleAction::fight(0);
    }

    std::size_t chooseSwitch(const Battle& b) override {
        return *b.trainer(0).firstAbleIndex();
    }
};

struct Imprime : IBattleObserver {
    const ILocalizationService& texto;

    explicit Imprime(const ILocalizationService& t) : texto(t) {}

    void onEvent(const BattleEvent& e) override {
        std::cout << describeBattleEvent(e, texto) << '\n';
    }
};

int main() {
    auto game = createGameContext();
    GameState state = game->newGame("player", "Rojo");
    state.player().receivePokemon(game->pokemonFactory().create("charmander", 8));

    PrimerMovimiento controller;
    Imprime observer(game->localization());
    const BattleOutcome resultado = game->battleEngine().run(
        BattleSetup::againstWild(state.player(), game->pokemonFactory().create("pidgey", 4)),
        controller, observer);

    game->defeat().resolve(state.player(), resultado);   // si has perdido, aplica las consecuencias
}
```

Este es el control más bajo: `run` ejecuta el combate y nada más. Después de un combate salvaje llama a `finishWild`, que lanza `wild_victory`, `caught` o `fled` (y por tanto las evoluciones):

```cpp
const std::vector<pokelib::Pokemon> enemigos{game->pokemonFactory().create("pidgey", 4)};
const auto resultado = game->battleEngine().run(
    pokelib::BattleSetup::againstWild(player, enemigos), controller, observer);
game->exploration().finishWild(player, resultado, enemigos);
game->defeat().resolve(player, resultado);
```

`battleSessions().wild` ya lo hace por sí solo.

Contra un entrenador solo cambia la preparación:

```cpp
pokelib::Npc rival = game->trainerFactory().createNpc("rival_blue");
game->battleEngine().run(pokelib::BattleSetup::againstTrainer(player, rival), controller,
                         observer);
```

(Para los entrenadores en el mapa es más cómodo [`challenge`](11-places-and-people.md#entrenadores-en-el-mapa), que registra también la victoria.)

## Las acciones del jugador

| Acción | Qué hace | Notas |
|---|---|---|
| `BattleAction::fight(hueco)` | usa un movimiento | hace falta al menos 1 PP |
| `BattleAction::switchTo(puesto)` | cambia de Pokémon | no si está atrapado |
| `BattleAction::useItem(id, puesto)` | usa un objeto | con un miembro del equipo |
| `BattleAction::throwBall(id)` | lanza una Ball | solo salvajes |
| `BattleAction::run()` | huye | solo salvajes |

Cuando se acaban todos los PP, el Pokémon usa por sí solo Forcejeo.

Una acción imposible no hace perder el turno: el motor la vuelve a pedir. Tras 8 respuestas incorrectas seguidas lanza `std::runtime_error`, así que cuida bien el menú.

## Qué puede leer el controller

```cpp
battle.active(0);                              // tu Pokémon en el campo
battle.active(1);                              // el rival
battle.stage(0, pokelib::StageStat::Attack);   // mejoras
battle.weather();
battle.terrain();
battle.turn();
battle.kind();                 // salvaje o entrenador
battle.history().lastMove();   // qué ocurrió antes
```

El lado 0 es el jugador, el lado 1 el rival.

## Mostrar los eventos

Todo lo que ocurre llega como `BattleEvent`: una clave más unos parámetros. Para un texto listo está `describeBattleEvent`. Para las animaciones miras la clave:

```cpp
void animate(const pokelib::BattleEvent& e) {
    if (e.key() == "damage") {
        const int lado = e.number("side");
        const int ps = e.number("hp");
        const int maximo = e.number("maxHp");
        // haz bajar la barra
    }
}
```

Las claves más útiles: `send_out`, `switch_out`, `move_used`, `missed`, `damage`, `critical`, `super_effective`, `fainted`, `status_inflicted`, `stat_rose`, `stat_fell`, `ball_thrown`, `ball_shakes`, `caught`, `exp_gained`, `level_up`, `wants_to_learn`, `money_gained`, `battle_won`, `battle_lost`. La lista completa son las entradas `battle.*` de `data/locales/it.json`.

## Combates en un juego por fotogramas

`run` no vuelve hasta que el combate ha terminado: perfecto desde la terminal, incómodo si tienes que dibujar 60 veces por segundo. Usa una **sesión**: el combate corre por su cuenta y tú lo consultas en cada fotograma.

```cpp
// o wild(player, salvajes)
auto sesion = game->battleSessions().trainer(player, "youngster_joey");

// dentro de tu bucle de dibujo:
if (auto novedad = sesion->poll()) {
    if (auto* paso = std::get_if<pokelib::BattleStep>(&*novedad)) {
        // paso->message: la frase
        // paso->change: qué animar (entra, sale, pierde PS, KO, ataca)
    } else if (auto* eleccion = std::get_if<pokelib::BattlePrompt>(&*novedad)) {
        // eleccion->menu: movimientos, reservas, objetos, si se puede huir
        // eleccion->fighters: quién está en el campo
        sesion->answer(pokelib::BattleAction::fight(0));   // cuando el jugador ha elegido
    } else if (auto* fin = std::get_if<pokelib::BattleFinished>(&*novedad)) {
        // fin->outcome; fin->error si algo ha ido mal
    }
}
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

¿Quieres la tuya? Implementa `IBattleAI` y regístrala al arrancar:

```cpp
struct Terca : pokelib::IBattleAI {
    pokelib::BattleAction chooseAction(const pokelib::Battle&, std::size_t,
                                       std::size_t) override {
        return pokelib::BattleAction::fight(0);
    }

    std::size_t chooseSwitch(const pokelib::Battle& b, std::size_t lado) override {
        return *b.trainer(lado).firstAbleIndex();
    }
};

game->battleAis().add("terca", [](const pokelib::IDataRepository&, pokelib::IRandom&) {
    return std::make_unique<Terca>();
});
```

Una IA puede incluso jugar **en lugar del jugador** (demos, tests, combates automáticos):

```cpp
auto piloto = pokelib::createAiController(game->battleAis().create("greedy"));
game->battleEngine().run(pokelib::BattleSetup::againstWild(player, salvaje), *piloto);
```

## Combates dobles y más

Cuántos Pokémon por lado es un dato: en `config/battle.json`, en el archivo del entrenador, o para un combate concreto.

```cpp
game->battleEngine().run(
    pokelib::BattleSetup::againstTrainer(player, rival).withActivePerSide(2), controller,
    observer);
```

- `chooseAction` se llama una vez por cada Pokémon tuyo en el campo; `battle.actingSlot()` dice cuál.
- El objetivo se elige así: `BattleAction::fight(0).at(1, 1)` (lado 1, puesto 1).
- Algunos movimientos golpean a todos, y a cada uno le hacen menos daño.
- Para un combate doble entre salvajes pasa un `std::vector<Pokemon>` a `againstWild`.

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

Las seis clases estándar están en `include/pokelib/status/` (`BurnStatusEffect`, `FreezeStatusEffect`, `ParalysisStatusEffect`, `PoisonStatusEffect`, `BadPoisonStatusEffect`, `SleepStatusEffect`) y se registran solas. **Los números** (porcentajes, duraciones, fracciones de daño) se quedan en el JSON: son los de `battle.json`, y la clase los lee de allí.

Un comportamiento (`IStatusEffect`) puede definir, todos opcionales:

| Método | Cuándo lo llama el motor | Base |
|---|---|---|
| `initialCounter(random, config)` | cuando se aplica el estado: duración o contador inicial | 0 |
| `phase()` | si la comprobación de inicio de turno va antes o después del retroceso | `AfterFlinch` |
| `beforeAction(counter, random, config)` | al inicio del turno: devuelve `StatusTurn{acts, cure, event}`: puede actuar, hay que curarlo, qué mensaje mostrar | actúa |
| `residualDamage(counter, maxHp, config)` | al final del turno: los PS que hay que quitar (0 = nada) | 0 |
| `modifySpeed(speed)` | cuando se calcula el orden de turno | sin cambios |
| `physicalAttackMultiplier(config)` | cuando ataca un físico | 1 |
| `catchBonus(config)` | cuando lanzas una Poké Ball | `catchOtherStatusBonus` |
| `curedBy(estado)` | cuando un objeto cura: el Antídoto cura también el envenenamiento grave | cura solo el propio |

### Sustituir un estado estándar

```cpp
#include "pokelib/status/StandardStatuses.hpp"

class QuemaduraPesada final : public pokelib::IStatusEffect {
public:
    std::string id() const override {
        return pokelib::BurnStatusEffect::kId;
    }

    double physicalAttackMultiplier(const pokelib::BattleConfig&) const override {
        return 0.25;
    }

    int residualDamage(int&, int maxHp, const pokelib::BattleConfig&) const override {
        return std::max(1, maxHp / 4);
    }
};

game->statusEffects().replace(std::make_unique<QuemaduraPesada>());
```

A partir de ahora la quemadura quita un cuarto de los PS y lleva el ataque físico al 25 %. Si quieres mantener la regla base y añadir algo, guarda un `BurnStatusEffect` dentro de tu clase y llámalo, como con los eventos.

### Añadir un estado nuevo

Hacen falta tres cosas: **declarar el id** en los datos, **escribir el comportamiento** y **usarlo**.

1. En `config/battle.json`, la lista `"customStatuses": ["drowsy"]`. Los ids no pueden estar vacíos, repetidos ni ser iguales a uno estándar. Añade también el texto `status.drowsy` en los idiomas, para verlo en las pantallas.
2. Escribe la clase y regístrala. El id debe haberse declarado, de lo contrario `add` lanza `std::invalid_argument`:

```cpp
class Somnolencia final : public pokelib::IStatusEffect {
public:
    std::string id() const override {
        return "drowsy";
    }

    pokelib::StatusPhase phase() const override {
        return pokelib::StatusPhase::BeforeFlinch;
    }

    pokelib::StatusTurn beforeAction(int&, pokelib::IRandom& random,
                                     const pokelib::BattleConfig&) const override {
        if (random.chance(50))
            return {false, false, "dozing"};
        return {};
    }

    int modifySpeed(int speed) const override {
        return speed * 3 / 4;
    }
};

game->statusEffects().add(std::make_unique<Somnolencia>());
```

3. En un movimiento, un objeto o una habilidad usa `"status": "drowsy"` como con los estándar.

`dozing` es la clave del evento de combate que aparece cuando el Pokémon salta el turno: tu interfaz puede mostrarla (la lista de las de serie está en [Mostrar los eventos](#mostrar-los-eventos)).

Si declaras un estado y te olvidas de registrar su comportamiento, **no ocurre nada grave**: el estado se aplica, se guarda y se carga, pero no hace nada. `game->statusEffects().missing()` te enumera los que no tienen comportamiento: compruébalo al arrancar.

El guardado recuerda el estado como texto, así que los estados nuevos se guardan y se cargan solos. Recuerda, sin embargo, que un guardado con `drowsy` se **rechaza** si después quitas `drowsy` de `customStatuses`.

Desde el juego puedes escuchar `status_applied` y `status_cured` (eventos vacíos, mira [Eventos](02-events.md#observar-los-eventos-desde-el-juego)): el `subject` es el id del estado e `index` el Pokémon del equipo. Se lanzan solo para **tus** Pokémon, en el hilo del combate.

Ejemplo completo: `status_effects_example`.

## Clima y campos

Un combate puede empezar con una atmósfera, por ejemplo en un desierto:

```cpp
auto setup = pokelib::BattleSetup::againstWild(player, salvaje)
                 .withWeather("sandstorm")   // rain, sun, sandstorm, hail
                 .withTerrain("grassy");     // grassy, electric, misty
```

Durante el combate son los movimientos los que los cambian. Puedes inventar otros nuevos en los datos.

## Qué gestiona el motor

Prioridad y velocidad, golpes críticos, tipos, estados, mejoras, clima, campos, habilidades, objetos equipados, movimientos de varios golpes, de dos turnos, que atrapan, confusión, atracción, protección, pantallas, Transformación, Mimético, Copión, formas en combate, captura, huida, experiencia, puntos base y premio en dinero.

Qué **no** hace `run` por sí solo: los eventos de fin de combate (`finishWild` para los salvajes, `challenge` para los entrenadores) y las consecuencias de la derrota ([`defeat()`](10-world.md#derrota)).

Ejemplos: `battle_engine_example`, `battle_session_example`, `battle_mechanics_example`.

Siguiente: [7. Texto y azar](07-text-and-random.md)
