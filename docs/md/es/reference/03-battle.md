# 3. Combate

[← Referencia](00-index.md)

Capítulo de la guía: [Combates](../guide/06-battles.md). Los objetos `Battle` y `BattleAction` están en los [modelos](06-models.md#combate).

**En esta página**

| Entrada | Para qué sirve |
|---|---|
| [IBattleEngine: `battleEngine()`](#ibattleengine-battleengine) | Ejecuta un combate entero |
| [IStatusRegistry: `statusEffects()`](#istatusregistry-statuseffects) | Registra los estados alterados |
| [IStatusEffect](#istatuseffect) | El comportamiento de un estado |
| [IBattleController](#ibattlecontroller) | Las elecciones del jugador en combate (lo escribes tú) |
| [IBattleObserver](#ibattleobserver) | Recibe lo que ocurre en combate (lo escribes tú) |
| [IBattleAI](#ibattleai) | Las elecciones del rival |
| [IBattleAIRegistry: `battleAis()`](#ibattleairegistry-battleais) | Registra las IA |
| [IBattleSessionService: `battleSessions()`](#ibattlesessionservice-battlesessions) | Combates dentro de un bucle por fotogramas |

## IBattleEngine: `battleEngine()`

`run(setup, controller, observer)` ejecuta todo el combate y devuelve el resultado: `Won`, `Lost`, `Caught`, `Escaped`. El observer se puede omitir.

### Métodos

| `BattleSetup` | Hace |
|---|---|
| `againstWild(player, pokemon)` | combate salvaje, también con un vector |
| `againstTrainer(player, npc)` | combate con un entrenador |
| `.withActivePerSide(n)` | dobles, triples... |
| `.withWeather(id)`, `.withTerrain(id)` | clima o campo inicial |

### Declaración

```cpp
class IBattleEngine {
public:
    BattleOutcome run(BattleSetup setup, IBattleController& controller,
                      IBattleObserver& observer) const;

    BattleOutcome run(BattleSetup setup, IBattleController& controller) const;
};
```

### Ejemplo

```cpp
auto automatic = createAiController(game.battleAis().create("smart"));
auto setup = BattleSetup::againstWild(player, game.pokemonFactory().create("zubat", 10))
                 .withActivePerSide(1)
                 .withWeather("rain");
BattleOutcome outcome = game.battleEngine().run(std::move(setup), *automatic);
```

`run` no ejecuta los eventos de fin de combate. Después de un combate salvaje llama a `exploration().finishWild`. Después de una derrota llama a `defeat().resolve`. Para los entrenadores en el mapa usa `trainerEncounters().challenge`, que se ocupa también de la victoria.

### Qué puedes hacer

Arenas, combates de prueba, simulaciones IA contra IA, combates dobles con lluvia.

### Sustituir

El motor no. Lo cambias con `config/battle.json` (números, clima, campos), con movimientos, habilidades y objetos en JSON, y con las IA.

### Usado por la biblioteca en

Entrenadores en el mapa y sesiones de combate.

## IStatusRegistry: `statusEffects()`

Guarda el comportamiento de cada estado alterado. Las seis clases estándar ya están registradas. La explicación, las tablas y los ejemplos están en [Combates: los estados alterados](../guide/06-battles.md#los-estados-alterados).

### Métodos

| Método | Hace |
|---|---|
| `add(efecto)` | registra un comportamiento; `std::invalid_argument` si el id ya está registrado o no está declarado |
| `replace(efecto)` | registra o sustituye |
| `has(id)` | ¿hay un comportamiento para ese id? |
| `effect(estado)` | el comportamiento de un estado (uno que no hace nada si falta) |
| `missing()` | los estados declarados sin comportamiento |

### Declaración

```cpp
class IStatusRegistry {
public:
    void add(std::unique_ptr<IStatusEffect> effect);
    void replace(std::unique_ptr<IStatusEffect> effect);
    bool has(std::string_view id) const;
    const IStatusEffect& effect(const Status& status) const;
    std::vector<std::string> missing() const;
};
```

### Sustituir

`replace`. Los estados nuevos se declaran en `customStatuses` de `battle.json`.

### Usado por la biblioteca en

El motor de combate, el cálculo del daño, los objetos que curan y el guardado (para reconocer los ids).

## IStatusEffect

El comportamiento de **un** estado alterado. **Lo escribes tú** si quieres un estado nuevo o distinto, y después lo registras en `statusEffects()`.

Solo `id()` es obligatorio: cualquier otro método tiene un comportamiento predeterminado que no cambia nada.

### Métodos

| Método | Decide |
|---|---|
| `id()` | a qué estado se refiere |
| `initialCounter` | el contador inicial (por ejemplo los turnos de sueño) |
| `phase()` | si actúa antes o después del retroceso |
| `beforeAction` | si el Pokémon actúa, y si se cura |
| `residualDamage` | el daño al final del turno |
| `modifySpeed`, `physicalAttackMultiplier` | los modificadores de las estadísticas |
| `catchBonus` | cuánto ayuda a la captura |
| `curedBy(cura)` | si una cierta cura lo quita |

Los ejemplos completos están en [Combates: los estados alterados](../guide/06-battles.md#los-estados-alterados).

### Declaración

```cpp
enum class StatusPhase { BeforeFlinch, AfterFlinch };

struct StatusTurn {
    bool acts = true;
    bool cure = false;
    std::string event;
};

class IStatusEffect {
public:
    std::string id() const;

    int initialCounter(IRandom&, const BattleConfig&) const;
    StatusPhase phase() const;
    StatusTurn beforeAction(int&, IRandom&, const BattleConfig&) const;
    int residualDamage(int&, int, const BattleConfig&) const;
    int modifySpeed(int speed) const;
    double physicalAttackMultiplier(const BattleConfig&) const;
    double catchBonus(const BattleConfig& config) const;
    bool curedBy(const Status& cure) const;
};
```

## IBattleController

Decide qué hace el jugador. **Lo escribes tú.**

### Métodos

| Método | Cuándo |
|---|---|
| `chooseAction(battle)` | en cada turno, una vez por puesto activo (`battle.actingSlot()`) |
| `chooseSwitch(battle)` | cuando tienes que enviar otro Pokémon |

Si la acción no es válida se vuelve a pedir. Tras 8 intentos erróneos seguidos el motor lanza un error.

### Declaración

```cpp
class IBattleController {
public:
    BattleAction chooseAction(const Battle& battle);
    std::size_t chooseSwitch(const Battle& battle);
};

std::unique_ptr<IBattleController> createAiController(std::unique_ptr<IBattleAI> ai);
```

### Qué puedes hacer

Menús, comandos por red, replays, jugador automático en los tests.

### Sustituir

Está hecho para eso. `createAiController(ia)` convierte una IA en controller.

## IBattleObserver

`onEvent(event)` recibe todo lo que ocurre. **Lo escribes tú.**

### Declaración

```cpp
class IBattleObserver {
public:
    void onEvent(const BattleEvent& event);
};
```

### Ejemplo

```cpp
class Sounds final : public IBattleObserver {
public:
    void onEvent(const BattleEvent& event) override {
        if (event.key() == "critical")
            std::cout << "BAM\n";
    }
};
```

### Qué puedes hacer

Texto, animaciones, sonidos, log, estadísticas. La lista de las claves está en [eventos de combate](07-events.md#eventos-de-combate).

## IBattleAI

Decide por el rival.

### Métodos

| Método | Hace |
|---|---|
| `chooseAction(battle, lado, puesto)` | el movimiento |
| `chooseSwitch(battle, lado)` | el sustituto |

Se incluyen `random`, `greedy` y `smart`.

### Declaración

```cpp
class IBattleAI {
public:
    BattleAction chooseAction(const Battle& battle, std::size_t side, std::size_t slot);
    std::size_t chooseSwitch(const Battle& battle, std::size_t side);
};
```

## IBattleAIRegistry: `battleAis()`

### Métodos

| Método | Hace |
|---|---|
| `add(id, fábrica)` | registra, y **sustituye** si el id existe |
| `has(id)`, `ids()` | para saber qué hay |
| `create(id)` | una nueva IA |

### Declaración

```cpp
using BattleAiFactory =
    std::function<std::unique_ptr<IBattleAI>(const IDataRepository&, IRandom&)>;

class IBattleAIRegistry {
public:
    void add(std::string id, BattleAiFactory factory);
    bool has(std::string_view id) const;
    std::vector<std::string> ids() const;
    std::unique_ptr<IBattleAI> create(std::string_view id) const;
};
```

### Sustituir

**Sustituir una IA:** escribe la clase y regístrala. Un entrenador la usa con `"ai": "first_move"` en su JSON. Si registras `"smart"`, cambias la IA de todos los que la usan.

```cpp
class FirstMoveAi final : public IBattleAI {
public:
    BattleAction chooseAction(const Battle& battle, std::size_t side,
                              std::size_t slot) override {
        const auto& moves = battle.active(side, slot).moves();
        for (std::size_t i = 0; i < moves.size(); ++i)
            if (moves[i].pp > 0)
                return BattleAction::fight(i);
        return BattleAction::fight(0);
    }

    std::size_t chooseSwitch(const Battle& battle, std::size_t side) override {
        return *battle.trainer(side).firstAbleIndex();
    }
};
```

```cpp
game.battleAis().add("first_move", [](const IDataRepository&, IRandom&) {
    return std::make_unique<FirstMoveAi>();
});
```

Regístrala justo después de `createGameContext()`.

## IBattleSessionService: `battleSessions()`

Sirve cuando tu juego tiene un bucle por fotogramas y no puede quedarse parado dentro de `run`.

### Métodos

| Método | Hace |
|---|---|
| `wild(player, pokemon)` | combate salvaje, con eventos de fin de combate |
| `trainer(player, id)` | entrenador en el mapa, con `victory` |
| `start(player, rivales, fight)` | un combate que construyes tú |
| `menu(battle, puesto, forzado)` | las elecciones lícitas, útil también en tu controller |

La `IBattleSession` tiene dos métodos: `poll()` y `answer(acción)`. `poll` devuelve `BattleStep` (una frase y un cambio que animar), `BattlePrompt` (te toca a ti) o `BattleFinished`.

### Declaración

```cpp
class IBattleSessionService {
public:
    std::unique_ptr<IBattleSession>
    start(const Player& player, const std::vector<Pokemon>& foes, BattleFight fight) const;
    std::unique_ptr<IBattleSession> wild(Player& player, std::vector<Pokemon> wild) const;
    std::unique_ptr<IBattleSession> trainer(Player& player, std::string trainerId) const;

    BattleMenu menu(const Battle& battle, std::size_t slot, bool forcedSwitch) const;
};
```

### Ejemplo

```cpp
auto session = game.battleSessions().wild(player, {game.pokemonFactory().create("pidgey", 4)});
bool over = false;
while (!over) {
    auto update = session->poll();
    if (!update)
        continue;
    if (const auto* step = std::get_if<BattleStep>(&*update))
        std::cout << step->message << "\n";
    if (std::holds_alternative<BattlePrompt>(*update))
        session->answer(BattleAction::run());
    over = std::holds_alternative<BattleFinished>(*update);
}
```

El combate corre en otro hilo. También tus eventos ejecutados durante el combate corren allí. Mientras la sesión está abierta no modifiques al jugador desde tu hilo, salvo para responder. Destruir la sesión interrumpe el combate.

### Sustituir

Con `start` pasas tu propia función de combate, por ejemplo para añadir el clima:

```cpp
std::vector<Pokemon> foes{game.pokemonFactory().create("geodude", 12)};
auto rainy = game.battleSessions().start(
    player, foes,
    [&game, &player, foes](IBattleController& controller, IBattleObserver& observer) {
        return game.battleEngine().run(
            BattleSetup::againstWild(player, foes).withWeather("rain"), controller, observer);
    });
```

### Usado por la biblioteca en

Nadie. Un envoltorio basta.
