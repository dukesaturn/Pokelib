# 4. Mundo

[← Referência](00-index.md)

Capítulos do guia: [O mundo](../guide/10-world.md), [O ciclo do jogo](../guide/12-game-loop.md).

**Nesta página**

| Item | Para que serve |
|---|---|
| [IExplorationService: `exploration()`](#iexplorationservice-exploration) | Uma tecla apertada, uma chamada |
| [IWorldService: `world()`](#iworldservice-world) | Posição, casas, prédios e Voo |
| [IEncounterService: `encounters()`](#iencounterservice-encounters) | Pokémon selvagens, pesca e repelentes |
| [IInteractionService: `interactions()`](#iinteractionservice-interactions) | Conversar e recolher |
| [IClockService: `clock()`](#iclockservice-clock) | A hora do jogo |
| [ITimeOfDayService: `timeOfDay()`](#itimeofdayservice-timeofday) | Os períodos do dia |

## IExplorationService: `exploration()`

É o serviço de alto nível: uma tecla apertada, uma chamada.

### Métodos

| Método | Faz |
|---|---|
| `step(state, direcao)` | portas, movimento, eventos, treinadores, encontros |
| `confirm(state)` | o botão de ação: portas, diálogos, itens, eventos |
| `view(player)` | uma `WorldView` para desenhar |
| `flyTo(player, mapa)` | Voo, com os seus eventos |
| `wildBattle(player, selvagens)` | o `BattleSetup` pronto |
| `finishWild(player, resultado, inimigos)` | executa `wild_victory`, `caught` ou `fled` |

### Declaração

```cpp
enum class StepOutcome { Blocked, NeedsMove, Moved, EnteredBuilding, LeftBuilding };

struct TriggeredEvent {
    std::string id;
    std::string textKey;
};

struct StepResult {
    StepOutcome outcome = StepOutcome::Blocked;
    std::string requiredMove;
    std::optional<TriggeredEvent> event;
    std::optional<std::string> trainerId;
    std::vector<Pokemon> wild;

    bool moved() const noexcept {
        return outcome != StepOutcome::Blocked && outcome != StepOutcome::NeedsMove;
    }

    bool wildEncounter() const noexcept {
        return !wild.empty();
    }
};

enum class ConfirmOutcome {
    Nothing,
    EnteredBuilding,
    LeftBuilding,
    Talk,
    Pickup,
    PickupToPc,
    PickupBagFull,
    Event
};

struct ConfirmResult {
    ConfirmOutcome outcome = ConfirmOutcome::Nothing;
    std::string textKey;
    std::string itemId;
    int quantity = 0;
    std::optional<TriggeredEvent> event;
};

class IExplorationService {
public:
    StepResult step(GameState& state, Direction direction) const;
    ConfirmResult confirm(GameState& state) const;

    WorldView view(const Player& player) const;
    BattleSetup wildBattle(Player& player, std::vector<Pokemon> wild) const;
    void flyTo(Player& player, std::string_view mapId) const;
    void finishWild(Player& player, BattleOutcome outcome,
                    const std::vector<Pokemon>& foes) const;
};
```

### Exemplo

```cpp
StepResult result = game.exploration().step(state, Direction::Up);
if (result.outcome == StepOutcome::NeedsMove)
    std::cout << "Precisa de " << result.requiredMove << "\n";
if (result.wildEncounter()) {
    auto session = game.battleSessions().wild(player, result.wild);
}
if (result.trainerId) {
    auto session = game.battleSessions().trainer(player, *result.trainerId);
}
WorldView view = game.exploration().view(player);
```

### O que você pode fazer com ele

Todo o ciclo de uma aventura, em 2D ou 3D.

### Substituir

Se a ordem das regras não agradar, escreva o seu ciclo usando `world()`, `events()`, `trainerEncounters()` e `encounters()`. Saiba que assim `map_enter`, `talk`, `step_taken` e semelhantes não disparam sozinhos: você os executa com `events().run`.

### Usado pela biblioteca por

Ninguém. Um envoltório basta.

## IWorldService: `world()`

É o nível baixo: posição e casas, sem eventos.

### Métodos

| Método | Faz |
|---|---|
| `currentMap`, `currentBuilding`, `tileAt` | onde você está |
| `check(player, direcao)` | o que aconteceria |
| `move(player, direcao)` | move |
| `canDestroy`, `destroy` | Cut, Rock Smash |
| `flyDestinations`, `canFly`, `flyTo` | Voo |
| `canEnter`, `enter`, `canLeave`, `leave` | prédios |
| `markVisited(player, mapa)` | marca o mapa como visitado (útil para o Voo): quem faz é o evento `map_enter` |
| `turn(player, direcao)` | vira o jogador: quem faz é `building_enter`, `building_exit` e `fly_to` |
| `locationExists(player)`, `moveToStart(player)` | o mapa salvo ainda existe? e o leve de volta ao início: usados por `game_loaded` |

`MoveCheck` diz `Moved`, `Warped`, `Blocked` ou `NeedsMove`. Durante uma cena tudo fica bloqueado.

### Declaração

```cpp
enum class MoveOutcome { Moved, Warped, Blocked, NeedsMove };

struct MoveCheck {
    MoveOutcome outcome = MoveOutcome::Blocked;
    std::string requiredMove;
    std::string usedMove;

    bool allowed() const noexcept {
        return outcome == MoveOutcome::Moved || outcome == MoveOutcome::Warped;
    }
};

class IWorldService {
public:
    const MapData& currentMap(const Player& player) const;
    OptionalRef<const BuildingData> currentBuilding(const Player& player) const;
    const TileData& tileAt(const Player& player, Position position) const;

    MoveCheck check(const Player& player, Direction direction) const;
    MoveCheck move(Player& player, Direction direction) const;

    bool canDestroy(const Player& player, Direction direction) const;
    void destroy(Player& player, Direction direction) const;

    MoveCheck check(const Player& player) const;
    bool canDestroy(const Player& player) const;
    void destroy(Player& player) const;

    std::vector<std::string> flyDestinations(const Player& player) const;
    bool canFly(const Player& player) const;
    void flyTo(Player& player, std::string_view mapId) const;
    void markVisited(Player& player, std::string_view mapId) const;
    void turn(Player& player, Direction direction) const;
    bool locationExists(const Player& player) const;
    void moveToStart(Player& player) const;

    bool canEnter(const Player& player) const;
    void enter(Player& player) const;

    bool canLeave(const Player& player) const;
    void leave(Player& player) const;
};
```

### Exemplo

```cpp
if (game.world().canDestroy(player))
    game.world().destroy(player);
if (game.world().check(player, Direction::Left).allowed())
    game.world().move(player, Direction::Left);
```

### O que você pode fazer com ele

Minimapa, percursos automáticos, cursor que mostra aonde se pode ir.

### Substituir

Não. Casas, mapas e pontos de Voo ficam nos JSONs.

### Usado pela biblioteca por

Eventos, interações, exploração, encontros, lojas, Centro, treinadores.

## IEncounterService: `encounters()`

### Métodos

| Método | Faz |
|---|---|
| `table(mapa, tipo, hora)` | quem pode ser encontrado, com pesos |
| `roll(mapa, tipo, hora)` | sorteia um |
| `onStep(state)` | o sorteio a cada passo: casa, habilidade, repelente |
| `canFish`, `fish` | pesca |
| `useRepel(player, item)` | repelente |

### Declaração

```cpp
struct EncounterEntry {
    std::string speciesId;
    int minLevel = 1;
    int maxLevel = 1;
    int weight = 1;
};

class IEncounterService {
public:
    std::vector<EncounterEntry> table(std::string_view mapId, std::string_view kind,
                                      int hour) const;

    std::optional<Pokemon> roll(std::string_view mapId, std::string_view kind, int hour) const;

    std::optional<Pokemon> onStep(Player& player, int hour) const;
    std::optional<Pokemon> onStep(GameState& state) const;

    bool canFish(const Player& player, std::string_view rodItemId) const;
    std::optional<Pokemon> fish(Player& player, std::string_view rodItemId, int hour) const;
    std::optional<Pokemon> fish(GameState& state, std::string_view rodItemId) const;

    bool useRepel(Player& player, std::string_view itemId) const;
};
```

### Exemplo

```cpp
for (const EncounterEntry& entry : game.encounters().table("route_1", "grass", 12))
    std::cout << entry.speciesId << " " << entry.weight << "\n";
if (game.encounters().canFish(player, "old_rod")) {
    auto hooked = game.encounters().fish(state, "old_rod");
}
```

### O que você pode fazer com ele

Página de habitat da Pokédex, grama que farfalha, encontros forçados.

### Substituir

Não. Quem aparece e onde se decide em `encounters` nos JSONs das espécies. A probabilidade, nas casas de `config/world.json`.

### Usado pela biblioteca por

Exploração.

## IInteractionService: `interactions()`

`interact(player, direcao)` olha a casa à frente: conversa, recolhe ou encontra um evento. Define as flags e, para um item no chão, dispara o evento `item_found`, que o coloca na mochila ou, se estiver cheia, no PC (`InteractionKind::PickupToPc`). Se não couber em lugar nenhum (`PickupBagFull`), fica no mapa. Retorna o id do evento, mas **não o executa**: quem faz isso é `exploration().confirm`.

### Declaração

```cpp
class IInteractionService {
public:
    InteractionResult interact(Player& player, Direction direction) const;
    InteractionResult interact(Player& player) const;
};
```

### Exemplo

```cpp
InteractionResult found = game.interactions().interact(player);
if (found.kind == InteractionKind::Talk)
    std::cout << game.localization().text(found.textKey) << "\n";
```

### Substituir

Não. Pessoas e itens ficam nos JSONs dos mapas.

### Usado pela biblioteca por

Exploração.

## IClockService: `clock()`

### Métodos

| Método | Faz |
|---|---|
| `day`, `hour`, `minute`, `period` | leem a hora do jogo |
| `advance(state, segundosReais)` | passa o tempo, conta o tempo de jogo |
| `skipMinutes(state, minutos)` | salta adiante |
| `setTime(state, hora, minuto)` | define a hora |

Executa `time_of_day_changed`. O relógio só avança se você o chamar.

### Declaração

```cpp
class IClockService {
public:
    int day(const GameState& state) const;
    int hour(const GameState& state) const;
    int minute(const GameState& state) const;
    const TimePeriod& period(const GameState& state) const;

    void advance(GameState& state, int realSeconds) const;
    void skipMinutes(GameState& state, int gameMinutes) const;
    void setTime(GameState& state, int hour, int minute = 0) const;
};
```

### Exemplo

```cpp
game.clock().advance(state, 1);
game.clock().setTime(state, 22);
std::cout << game.clock().period(state).id << "\n";
```

### O que você pode fazer com ele

Luz do dia, dormir, eventos noturnos.

### Substituir

Velocidade e hora inicial em `config/world.json`. Você pode usar a hora do computador chamando `setTime`.

### Usado pela biblioteca por

Encontros, exploração.

## ITimeOfDayService: `timeOfDay()`

`periods()`, `periodAt(hora)`, `matches(idsPeriodos, hora)`.

### Declaração

```cpp
class ITimeOfDayService {
public:
    const std::vector<TimePeriod>& periods() const;
    const TimePeriod& periodAt(int hour) const;
    bool matches(const std::vector<std::string>& periodIds, int hour) const;
};
```

### Exemplo

```cpp
const TimePeriod& now = game.timeOfDay().periodAt(21);
std::cout << now.id << "\n";
```

### Substituir

Os períodos ficam em `config/world.json`.

### Usado pela biblioteca por

Relógio, encontros.
