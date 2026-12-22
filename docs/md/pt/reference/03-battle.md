# 3. Batalha

[← Referência](00-index.md)

Capítulo do guia: [Batalhas](../guide/06-battles.md). Os objetos `Battle` e `BattleAction` estão nos [modelos](06-models.md#batalha).

**Nesta página**

| Item | Para que serve |
|---|---|
| [IBattleEngine: `battleEngine()`](#ibattleengine-battleengine) | Executa uma batalha inteira |
| [IStatusRegistry: `statusEffects()`](#istatusregistry-statuseffects) | Registra os status |
| [IStatusEffect](#istatuseffect) | O comportamento de um status |
| [IBattleController](#ibattlecontroller) | As escolhas do jogador em batalha (você escreve) |
| [IBattleObserver](#ibattleobserver) | Recebe o que acontece na batalha (você escreve) |
| [IBattleAI](#ibattleai) | As escolhas do adversário |
| [IBattleAIRegistry: `battleAis()`](#ibattleairegistry-battleais) | Registra as IAs |
| [IBattleSessionService: `battleSessions()`](#ibattlesessionservice-battlesessions) | Batalhas dentro de um ciclo por quadros |

## IBattleEngine: `battleEngine()`

`run(setup, controller, observer)` executa a batalha inteira e retorna o resultado: `Won`, `Lost`, `Caught`, `Escaped`. O observer pode ser omitido.

### Métodos

| `BattleSetup` | Faz |
|---|---|
| `againstWild(player, pokemon)` | batalha selvagem, inclusive com um vetor |
| `againstTrainer(player, npc)` | batalha com um treinador |
| `.withActivePerSide(n)` | duplas, triplas... |
| `.withWeather(id)`, `.withTerrain(id)` | clima ou terreno inicial |

### Declaração

```cpp
class IBattleEngine {
public:
    BattleOutcome run(BattleSetup setup, IBattleController& controller,
                      IBattleObserver& observer) const;

    BattleOutcome run(BattleSetup setup, IBattleController& controller) const;
};
```

### Exemplo

```cpp
auto automatic = createAiController(game.battleAis().create("smart"));
auto setup = BattleSetup::againstWild(player, game.pokemonFactory().create("zubat", 10))
                 .withActivePerSide(1)
                 .withWeather("rain");
BattleOutcome outcome = game.battleEngine().run(std::move(setup), *automatic);
```

`run` não executa os eventos de fim de batalha. Depois de uma batalha selvagem, chame `exploration().finishWild`. Depois de uma derrota, chame `defeat().resolve`. Para os treinadores no mapa, use `trainerEncounters().challenge`, que também cuida da vitória.

### O que você pode fazer com ele

Arenas, batalhas de treino, simulações IA contra IA, batalhas em dupla com chuva.

### Substituir

O motor, não. Você o muda com `config/battle.json` (números, clima, terrenos), com golpes, habilidades e itens em JSON, e com as IAs.

### Usado pela biblioteca por

Treinadores no mapa e sessões de batalha.

## IStatusRegistry: `statusEffects()`

Guarda o comportamento de cada status. As seis classes padrão já estão registradas. A explicação, as tabelas e os exemplos estão em [Batalhas: os status](../guide/06-battles.md#os-status).

### Métodos

| Método | Faz |
|---|---|
| `add(efeito)` | registra um comportamento; `std::invalid_argument` se o id já estiver registrado ou não estiver declarado |
| `replace(efeito)` | registra ou substitui |
| `has(id)` | há um comportamento para esse id? |
| `effect(status)` | o comportamento de um status (um que não faz nada, se faltar) |
| `missing()` | os status declarados sem comportamento |

### Declaração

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

### Substituir

`replace`. Os status novos são declarados em `customStatuses` de `battle.json`.

### Usado pela biblioteca por

O motor de batalha, o cálculo do dano, os itens que curam e o salvamento (para reconhecer os ids).

## IStatusEffect

O comportamento de **um** status. **Você o escreve** se quiser um status novo ou diferente, depois o registra em `statusEffects()`.

Só `id()` é obrigatório: todos os outros métodos têm um comportamento padrão que não muda nada.

### Métodos

| Método | Decide |
|---|---|
| `id()` | a qual status se refere |
| `initialCounter` | o contador inicial (por exemplo, os turnos de sono) |
| `phase()` | se age antes ou depois da hesitação |
| `beforeAction` | se o Pokémon age, e se se cura |
| `residualDamage` | o dano no fim do turno |
| `modifySpeed`, `physicalAttackMultiplier` | os modificadores das estatísticas |
| `catchBonus` | quanto ajuda na captura |
| `curedBy(cura)` | se uma certa cura o remove |

Os exemplos completos estão em [Batalhas: os status](../guide/06-battles.md#os-status).

### Declaração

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

Decide o que o jogador faz. **Você o escreve.**

### Métodos

| Método | Quando |
|---|---|
| `chooseAction(battle)` | a cada turno, uma vez por posição ativa (`battle.actingSlot()`) |
| `chooseSwitch(battle)` | quando você precisa mandar outro Pokémon |

Se a ação não for válida, é pedida de novo. Depois de 8 tentativas erradas seguidas, o motor lança um erro.

### Declaração

```cpp
class IBattleController {
public:
    BattleAction chooseAction(const Battle& battle);
    std::size_t chooseSwitch(const Battle& battle);
};

std::unique_ptr<IBattleController> createAiController(std::unique_ptr<IBattleAI> ai);
```

### O que você pode fazer com ele

Menus, comandos pela rede, replays, jogador automático nos testes.

### Substituir

Foi feito para isso. `createAiController(ia)` transforma uma IA em controller.

## IBattleObserver

`onEvent(event)` recebe tudo o que acontece. **Você o escreve.**

### Declaração

```cpp
class IBattleObserver {
public:
    void onEvent(const BattleEvent& event);
};
```

### Exemplo

```cpp
class Sons final : public IBattleObserver {
public:
    void onEvent(const BattleEvent& event) override {
        if (event.key() == "critical")
            std::cout << "BAM\n";
    }
};
```

### O que você pode fazer com ele

Texto, animações, sons, log, estatísticas. A lista das chaves está em [eventos de batalha](07-events.md#eventos-de-batalha).

## IBattleAI

Decide pelo adversário.

### Métodos

| Método | Faz |
|---|---|
| `chooseAction(battle, lado, posicao)` | o golpe |
| `chooseSwitch(battle, lado)` | o substituto |

Vêm incluídas `random`, `greedy` e `smart`.

### Declaração

```cpp
class IBattleAI {
public:
    BattleAction chooseAction(const Battle& battle, std::size_t side, std::size_t slot);
    std::size_t chooseSwitch(const Battle& battle, std::size_t side);
};
```

## IBattleAIRegistry: `battleAis()`

### Métodos

| Método | Faz |
|---|---|
| `add(id, fabrica)` | registra, e **substitui** se o id existir |
| `has(id)`, `ids()` | para saber o que há |
| `create(id)` | uma nova IA |

### Declaração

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

### Substituir

**Substituir uma IA:** escreva a classe e registre-a. Um treinador a usa com `"ai": "primeiro_golpe"` no JSON dele. Se você registrar `"smart"`, muda a IA de todos os que a usam.

```cpp
class PrimeiroGolpeIA final : public IBattleAI {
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
game.battleAis().add("primeiro_golpe", [](const IDataRepository&, IRandom&) {
    return std::make_unique<PrimeiroGolpeIA>();
});
```

Registre-a logo depois de `createGameContext()`.

## IBattleSessionService: `battleSessions()`

Serve quando o seu jogo tem um ciclo por quadros e não pode ficar parado dentro de `run`.

### Métodos

| Método | Faz |
|---|---|
| `wild(player, pokemon)` | batalha selvagem, com eventos de fim de batalha |
| `trainer(player, id)` | treinador no mapa, com `victory` |
| `start(player, adversarios, fight)` | uma batalha que você constrói |
| `menu(battle, posicao, forcado)` | as escolhas permitidas, útil também no seu controller |

A `IBattleSession` tem dois métodos: `poll()` e `answer(acao)`. `poll` retorna `BattleStep` (uma frase e uma mudança a animar), `BattlePrompt` (é a sua vez) ou `BattleFinished`.

### Declaração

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

### Exemplo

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

A batalha roda em outra thread. Os seus eventos executados durante a batalha também rodam lá. Enquanto a sessão estiver aberta, não modifique o jogador a partir da sua thread, a não ser para responder. Destruir a sessão interrompe a batalha.

### Substituir

Com `start` você passa a sua própria função de batalha, por exemplo para acrescentar o clima:

```cpp
std::vector<Pokemon> foes{game.pokemonFactory().create("geodude", 12)};
auto rainy = game.battleSessions().start(
    player, foes,
    [&game, &player, foes](IBattleController& controller, IBattleObserver& observer) {
        return game.battleEngine().run(
            BattleSetup::againstWild(player, foes).withWeather("rain"), controller, observer);
    });
```

### Usado pela biblioteca por

Ninguém. Um envoltório basta.
