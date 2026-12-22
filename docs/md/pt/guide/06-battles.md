# 6. Batalhas

[Italiano](../../it/guide/06-battles.md) · [English](../../en/guide/06-battles.md) · [Français](../../fr/guide/06-battles.md) · [Español](../../es/guide/06-battles.md) · [Deutsch](../../de/guide/06-battles.md) · [日本語](../../ja/guide/06-battles.md) · [简体中文](../../zh/guide/06-battles.md)

O ciclo da batalha já está escrito. Você responde a duas perguntas: **o que o jogador faz?** e **como mostro o que acontece?**

```mermaid
sequenceDiagram
    participant G as O seu jogo
    participant M as Motor de batalha
    G->>M: run(setup, controller, observer)
    loop cada turno
        M->>G: chooseAction (controller)
        M->>G: onEvent, onEvent... (observer)
    end
    M-->>G: resultado: venceu, perdeu, capturou, fugiu
```

## Em resumo

| Quero... | Uso |
|---|---|
| batalha no terminal ou em teste | `battleEngine().run(setup, controller, observer)` |
| batalha em um jogo por quadros | `battleSessions().wild(player, selvagens)` |
| treinador no mapa | `trainerEncounters().challenge(player, id, controller, observer)` |
| um jogador automático | `createAiController(battleAis().create("smart"))` |

- **Eventos que disparam:** `level_up`, `pokemon_fainted`, `move_learn_requested`; no fim `victory`, `wild_victory`, `caught` ou `fled`
- **Você pode mudar:** controller, observer e IA com classes suas; números e clima em `battle.json`
- **Todos os detalhes:** [batalha](../reference/03-battle.md)

## A batalha mais simples

As decisões ficam no **controller**, a apresentação no **observer**:

```cpp
#include <iostream>
#include "pokelib/Services.hpp"
using namespace pokelib;

struct PrimeiroGolpe : IBattleController {
    BattleAction chooseAction(const Battle&) override {
        return BattleAction::fight(0);
    }

    std::size_t chooseSwitch(const Battle& b) override {
        return *b.trainer(0).firstAbleIndex();
    }
};

struct Imprimir : IBattleObserver {
    const ILocalizationService& texto;

    explicit Imprimir(const ILocalizationService& t) : texto(t) {}

    void onEvent(const BattleEvent& e) override {
        std::cout << describeBattleEvent(e, texto) << '\n';
    }
};

int main() {
    auto game = createGameContext();
    GameState state = game->newGame("player", "Red");
    state.player().receivePokemon(game->pokemonFactory().create("charmander", 8));

    PrimeiroGolpe controller;
    Imprimir observer(game->localization());
    const BattleOutcome resultado = game->battleEngine().run(
        BattleSetup::againstWild(state.player(), game->pokemonFactory().create("pidgey", 4)),
        controller, observer);

    game->defeat().resolve(state.player(), resultado);   // se você perdeu, aplica as consequências
}
```

Este é o controle mais baixo: `run` executa a batalha e só. Depois de uma batalha selvagem, chame `finishWild`, que dispara `wild_victory`, `caught` ou `fled` (e portanto as evoluções):

```cpp
const std::vector<pokelib::Pokemon> inimigos{game->pokemonFactory().create("pidgey", 4)};
const auto resultado = game->battleEngine().run(
    pokelib::BattleSetup::againstWild(player, inimigos), controller, observer);
game->exploration().finishWild(player, resultado, inimigos);
game->defeat().resolve(player, resultado);
```

`battleSessions().wild` já faz isso sozinho.

Contra um treinador, muda só a preparação:

```cpp
pokelib::Npc rival = game->trainerFactory().createNpc("rival_blue");
game->battleEngine().run(pokelib::BattleSetup::againstTrainer(player, rival), controller,
                         observer);
```

(Para os treinadores no mapa é mais cômodo o [`challenge`](11-places-and-people.md#treinadores-no-mapa), que também registra a vitória.)

## As ações do jogador

| Ação | O que faz | Notas |
|---|---|---|
| `BattleAction::fight(espaco)` | usa um golpe | precisa de pelo menos 1 PP |
| `BattleAction::switchTo(posicao)` | troca de Pokémon | não se estiver preso |
| `BattleAction::useItem(id, posicao)` | usa um item | em um membro da equipe |
| `BattleAction::throwBall(id)` | joga uma Bola | só selvagens |
| `BattleAction::run()` | foge | só selvagens |

Quando todos os PP acabam, o Pokémon usa Struggle sozinho.

Uma ação impossível não faz perder o turno: o motor a pede de novo. Depois de 8 respostas erradas seguidas, ele lança `std::runtime_error`, então confira bem o menu.

## O que o controller pode ler

```cpp
battle.active(0);                              // o seu Pokémon em campo
battle.active(1);                              // o adversário
battle.stage(0, pokelib::StageStat::Attack);   // aumentos
battle.weather();
battle.terrain();
battle.turn();
battle.kind();                 // selvagem ou treinador
battle.history().lastMove();   // o que aconteceu antes
```

O lado 0 é o jogador, o lado 1 é o adversário.

## Mostrar os eventos

Tudo o que acontece chega como `BattleEvent`: uma chave mais parâmetros. Para um texto pronto há `describeBattleEvent`. Para as animações, olhe a chave:

```cpp
void animate(const pokelib::BattleEvent& e) {
    if (e.key() == "damage") {
        const int lado = e.number("side");
        const int hp = e.number("hp");
        const int maximo = e.number("maxHp");
        // faça a barra descer
    }
}
```

As chaves mais úteis: `send_out`, `switch_out`, `move_used`, `missed`, `damage`, `critical`, `super_effective`, `fainted`, `status_inflicted`, `stat_rose`, `stat_fell`, `ball_thrown`, `ball_shakes`, `caught`, `exp_gained`, `level_up`, `wants_to_learn`, `money_gained`, `battle_won`, `battle_lost`. A lista completa são as entradas `battle.*` de `data/locales/it.json`.

## Batalhas em um jogo por quadros

`run` não retorna enquanto a batalha não termina: perfeito no terminal, incômodo se você precisa desenhar 60 vezes por segundo. Use uma **sessão**: a batalha roda por conta própria e você a consulta a cada quadro.

```cpp
// ou wild(player, selvagens)
auto sessao = game->battleSessions().trainer(player, "youngster_joey");

// dentro do seu ciclo de desenho:
if (auto novidade = sessao->poll()) {
    if (auto* passo = std::get_if<pokelib::BattleStep>(&*novidade)) {
        // passo->message: a frase
        // passo->change: o que animar (entra, sai, perde HP, desmaia, ataca)
    } else if (auto* escolha = std::get_if<pokelib::BattlePrompt>(&*novidade)) {
        // escolha->menu: golpes, reservas, itens, se dá para fugir
        // escolha->fighters: quem está em campo
        sessao->answer(pokelib::BattleAction::fight(0));   // quando o jogador escolheu
    } else if (auto* fim = std::get_if<pokelib::BattleFinished>(&*novidade)) {
        // fim->outcome; fim->error se algo deu errado
    }
}
```

- `poll()` nunca espera: retorna a próxima novidade, ou nada.
- O menu já vem pronto: nomes traduzidos, só os itens que fazem sentido, só as trocas possíveis.
- Enquanto a batalha está em andamento, **não modifique o jogador**: o motor está trabalhando nele. Espere o `BattleFinished`.
- Destruir a sessão interrompe a batalha.

## O adversário: a IA

Cada treinador escolhe a sua no arquivo (`"ai": "smart"`).

| Id | Como joga |
|---|---|
| `random` | ao acaso (os selvagens) |
| `greedy` | o golpe que causa mais dano |
| `smart` | como `greedy`, mas troca de Pokémon e usa as curas |

Quer a sua? Implemente `IBattleAI` e registre-a na inicialização:

```cpp
struct Teimosa : pokelib::IBattleAI {
    pokelib::BattleAction chooseAction(const pokelib::Battle&, std::size_t,
                                       std::size_t) override {
        return pokelib::BattleAction::fight(0);
    }

    std::size_t chooseSwitch(const pokelib::Battle& b, std::size_t lado) override {
        return *b.trainer(lado).firstAbleIndex();
    }
};

game->battleAis().add("teimosa", [](const pokelib::IDataRepository&, pokelib::IRandom&) {
    return std::make_unique<Teimosa>();
});
```

Uma IA também pode jogar **no lugar do jogador** (demo, testes, batalhas automáticas):

```cpp
auto piloto = pokelib::createAiController(game->battleAis().create("greedy"));
game->battleEngine().run(pokelib::BattleSetup::againstWild(player, selvagem), *piloto);
```

## Batalhas em dupla e além

Quantos Pokémon por lado é um dado: em `config/battle.json`, no arquivo do treinador, ou então para uma batalha específica.

```cpp
game->battleEngine().run(
    pokelib::BattleSetup::againstTrainer(player, rival).withActivePerSide(2), controller,
    observer);
```

- `chooseAction` é chamada uma vez para cada Pokémon seu em campo; `battle.actingSlot()` diz qual.
- O alvo é escolhido assim: `BattleAction::fight(0).at(1, 1)` (lado 1, posição 1).
- Alguns golpes atingem todos, e causam menos dano em cada um.
- Para uma batalha em dupla entre selvagens, passe um `std::vector<Pokemon>` para `againstWild`.

## Os status

Queimadura, congelamento, paralisia, veneno, envenenamento grave e sono são **comportamentos em código**, um por classe, registrados por id. O motor, a cada turno, pergunta ao status que o Pokémon carrega o que fazer.

```mermaid
flowchart TD
    turno["Início do turno de um Pokémon"] --> early{"Status da fase<br/>BeforeFlinch?"}
    early -- "sim (sono, gelo)" --> a1["beforeAction: pode agir?"]
    early -- não --> flinch
    a1 -- sim --> flinch["Hesitação (flinch)"]
    a1 -- não --> fine["Perde o turno"]
    flinch --> late{"Status da fase<br/>AfterFlinch?"}
    late -- "sim (paralisia)" --> a2["beforeAction: pode agir?"]
    a2 -- sim --> mossa["Usa o golpe"]
    a2 -- não --> fine
    late -- não --> mossa
    mossa --> res["No fim do turno: residualDamage"]
```

As seis classes padrão ficam em `include/pokelib/status/` (`BurnStatusEffect`, `FreezeStatusEffect`, `ParalysisStatusEffect`, `PoisonStatusEffect`, `BadPoisonStatusEffect`, `SleepStatusEffect`) e são registradas automaticamente. **Os números** (porcentagens, durações, frações de dano) continuam no JSON: são os de `battle.json`, e a classe os lê de lá.

Um comportamento (`IStatusEffect`) pode definir, todos opcionais:

| Método | Quando o motor o chama | Base |
|---|---|---|
| `initialCounter(random, config)` | quando o status é aplicado: duração ou contador inicial | 0 |
| `phase()` | se a verificação de início de turno vem antes ou depois da hesitação | `AfterFlinch` |
| `beforeAction(counter, random, config)` | no início do turno: retorna `StatusTurn{acts, cure, event}`: pode agir, deve ser curado, que mensagem mostrar | age |
| `residualDamage(counter, maxHp, config)` | no fim do turno: os HP a tirar (0 = nada) | 0 |
| `modifySpeed(speed)` | quando se calcula a ordem dos turnos | inalterada |
| `physicalAttackMultiplier(config)` | quando um golpe físico ataca | 1 |
| `catchBonus(config)` | quando você joga uma Poké Bola nele | `catchOtherStatusBonus` |
| `curedBy(status)` | quando um item cura: o Antídoto também cura o envenenamento grave | cura só o próprio |

### Substituir um status padrão

```cpp
#include "pokelib/status/StandardStatuses.hpp"

class QueimaduraGrave final : public pokelib::IStatusEffect {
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

game->statusEffects().replace(std::make_unique<QueimaduraGrave>());
```

A partir de agora a queimadura tira um quarto dos HP e reduz o ataque físico a 25%. Se você quiser manter a regra básica e acrescentar algo, guarde um `BurnStatusEffect` dentro da sua classe e chame-o, como nos eventos.

### Adicionar um status novo

São precisas três coisas: **declarar o id** nos dados, **escrever o comportamento** e **usá-lo**.

1. Em `config/battle.json`, a lista `"customStatuses": ["drowsy"]`. Os ids não podem ser vazios, repetidos ou iguais a um padrão. Acrescente também o texto `status.drowsy` nos idiomas, assim você o vê nas telas.
2. Escreva a classe e registre-a. O id precisa ter sido declarado, senão `add` lança `std::invalid_argument`:

```cpp
class Sonolencia final : public pokelib::IStatusEffect {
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

game->statusEffects().add(std::make_unique<Sonolencia>());
```

3. Em um golpe, um item ou uma habilidade, use `"status": "drowsy"` como nos padrão.

`dozing` é a chave do evento de batalha que aparece quando o Pokémon perde o turno: a sua interface pode mostrá-la (a lista das chaves padrão está em [Mostrar os eventos](#mostrar-os-eventos)).

Se você declarar um status e esquecer de registrar o comportamento dele, **nada de grave acontece**: o status é aplicado, salvo e carregado, mas não faz nada. `game->statusEffects().missing()` lista os que estão sem comportamento: confira na inicialização.

O salvamento guarda o status como texto, então os status novos se salvam e carregam sozinhos. Lembre, porém, que um salvamento com `drowsy` é **recusado** se depois você tirar `drowsy` de `customStatuses`.

A partir do jogo você pode escutar `status_applied` e `status_cured` (eventos vazios, veja [Eventos](02-events.md#observar-os-eventos-a-partir-do-jogo)): o `subject` é o id do status e `index` o Pokémon na equipe. Disparam apenas para os **seus** Pokémon, na thread da batalha.

Exemplo completo: `status_effects_example`.

## Clima e terrenos

Uma batalha pode começar com uma atmosfera, por exemplo em um deserto:

```cpp
auto setup = pokelib::BattleSetup::againstWild(player, selvagem)
                 .withWeather("sandstorm")   // rain, sun, sandstorm, hail
                 .withTerrain("grassy");     // grassy, electric, misty
```

Durante a batalha são os golpes que os mudam. Você pode inventar novos nos dados.

## O que o motor controla

Prioridade e velocidade, acertos críticos, tipos, status, aumentos, clima, terrenos, habilidades, itens segurados, golpes de vários acertos, de dois turnos, que prendem, confusão, atração, proteção, telas, Transform, Mimic, Mirror Move, formas em batalha, captura, fuga, experiência, pontos base e prêmio em dinheiro.

O que `run` **não** faz sozinho: os eventos de fim de batalha (`finishWild` para os selvagens, `challenge` para os treinadores) e as consequências da derrota ([`defeat()`](10-world.md#derrota)).

Exemplos: `battle_engine_example`, `battle_session_example`, `battle_mechanics_example`.

A seguir: [7. Texto e aleatoriedade](07-text-and-random.md)
