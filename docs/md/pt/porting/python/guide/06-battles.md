# 6. Batalhas

[Italiano](../../../../it/porting/python/guide/06-battles.md) · [English](../../../../en/porting/python/guide/06-battles.md) · [Français](../../../../fr/porting/python/guide/06-battles.md) · [Español](../../../../es/porting/python/guide/06-battles.md) · [Deutsch](../../../../de/porting/python/guide/06-battles.md) · [日本語](../../../../ja/porting/python/guide/06-battles.md) · [简体中文](../../../../zh/porting/python/guide/06-battles.md)

O ciclo da batalha já está escrito. Você responde a duas perguntas: **o que o jogador faz?** e **como mostro o que acontece?**

```mermaid
sequenceDiagram
    participant G as O seu jogo
    participant M as Motor de batalha
    G->>M: run(setup, controller, observer)
    loop cada turno
        M->>G: choose_action (controller)
        M->>G: on_event, on_event... (observer)
    end
    M-->>G: resultado: venceu, perdeu, capturou, fugiu
```

## Em resumo

| Quero... | Uso |
|---|---|
| batalha no terminal ou em teste | `battle_engine.run(setup, controller, observer)` |
| batalha em um jogo por quadros | `battle_sessions.wild(player, selvagens)` |
| treinador no mapa | `trainer_encounters.challenge(player, id, controller, observer)` |
| um jogador automático | `battle_ais.create_controller("smart")` |

- **Eventos que disparam:** `level_up`, `pokemon_fainted`, `move_learn_requested`; no fim `victory`, `wild_victory`, `caught` ou `fled`
- **Você pode mudar:** controller, observer e IA com classes suas; números e clima em `battle.json`
- **Todos os detalhes:** [batalha](../reference/03-battle.md)

## A batalha mais simples

As decisões ficam no **controller**, a apresentação no **observer**:

```python
import pokelib


class PrimeiroGolpe(pokelib.BattleController):
    def choose_action(self, battle):
        return pokelib.BattleAction.fight(0)

    def choose_switch(self, battle):
        return battle.first_able_index(0)


class Imprimir(pokelib.BattleObserver):
    def __init__(self, text):
        self.text = text

    def on_event(self, event):
        print(pokelib.describe_battle_event(event, self.text))


game = pokelib.create_game_context()
state = game.new_game("player", "Red")
state.player.receive_pokemon(game.pokemon_factory.create("charmander", 8))

wild = game.pokemon_factory.create("pidgey", 4)
setup = pokelib.BattleSetup.against_wild(state.player, wild)
outcome = game.battle_engine.run(setup, PrimeiroGolpe(), Imprimir(game.localization))

# se você perdeu, aplica as consequências
game.defeat.resolve(state.player, outcome)
```

Este é o controle mais baixo: `run` executa a batalha e só. Depois de uma batalha selvagem, chame `finish_wild`, que dispara `wild_victory`, `caught` ou `fled` (e portanto as evoluções):

```python
inimigos = [game.pokemon_factory.create("pidgey", 4)]

risultato = game.battle_engine.run(
    pokelib.BattleSetup.against_wild(player, inimigos),
    controller,
    observer,
)

game.exploration.finish_wild(player, risultato, inimigos)
game.defeat.resolve(player, risultato)
```

`battle_sessions.wild` já faz isso sozinho.

Contra um treinador, muda só a preparação:

```python
rival = game.trainer_factory.create_npc("rival_blue")
game.battle_engine.run(pokelib.BattleSetup.against_trainer(player, rival), controller, observer)
```

(Para os treinadores no mapa é mais cômodo o [`challenge`](11-places-and-people.md#treinadores-no-mapa), que também registra a vitória.)

## As ações do jogador

| Ação | O que faz | Notas |
|---|---|---|
| `BattleAction.fight(espaco)` | usa um golpe | precisa de pelo menos 1 PP |
| `BattleAction.switch_to(posicao)` | troca de Pokémon | não se estiver preso |
| `BattleAction.use_item(id, posicao)` | usa um item | em um membro da equipe |
| `BattleAction.throw_ball(id)` | joga uma Bola | só selvagens |
| `BattleAction.run()` | foge | só selvagens |

Quando todos os PP acabam, o Pokémon usa Struggle sozinho.

Uma ação impossível não faz perder o turno: o motor a pede de novo. Depois de 8 respostas erradas seguidas, ele lança `RuntimeError`, então confira bem o menu.

## O que o controller pode ler

```python
battle.active(0)  # o seu Pokémon em campo
battle.active(1)  # o adversário
battle.stage(0, pokelib.StageStat.ATTACK)  # aumentos
battle.weather
battle.terrain
battle.turn
battle.kind  # selvagem ou treinador
battle.history.last_move()  # o que aconteceu antes
```

O lado 0 é o jogador, o lado 1 é o adversário.

## Mostrar os eventos

Tudo o que acontece chega como `BattleEvent`: uma chave mais parâmetros. Para um texto pronto há `describe_battle_event`. Para as animações, olhe a chave:

```python
def animate(e):
    if e.key == "damage":
        lado = e.number("side")
        hp = e.number("hp")
        maximo = e.number("maxHp")
        # faça a barra descer
```

As chaves mais úteis: `send_out`, `switch_out`, `move_used`, `missed`, `damage`, `critical`, `super_effective`, `fainted`, `status_inflicted`, `stat_rose`, `stat_fell`, `ball_thrown`, `ball_shakes`, `caught`, `exp_gained`, `level_up`, `wants_to_learn`, `money_gained`, `battle_won`, `battle_lost`. A lista completa são as entradas `battle.*` de `data/locales/it.json`.

## Batalhas em um jogo por quadros

`run` não retorna enquanto a batalha não termina: perfeito no terminal, incômodo se você precisa desenhar 60 vezes por segundo. Use uma **sessão**: a batalha roda por conta própria e você a consulta a cada quadro.

```python
# ou wild(player, selvagens)
sessao = game.battle_sessions.trainer(player, "youngster_joey")

# dentro do seu ciclo de desenho:
novidade = sessao.poll()

if isinstance(novidade, pokelib.BattleStep):
    # passo.message: a frase
    # passo.change: o que animar (entra, sai, perde HP, desmaia, ataca)
    ...
elif isinstance(novidade, pokelib.BattlePrompt):
    # escolha.menu: golpes, reservas, itens, se dá para fugir
    # escolha.fighters: quem está em campo
    # quando o jogador escolheu
    sessao.answer(pokelib.BattleAction.fight(0))
elif isinstance(novidade, pokelib.BattleFinished):
    # fim.outcome; fim.error se algo deu errado
    ...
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

Quer a sua? Implemente `BattleAI` e registre-a na inicialização:

```python
class Teimosa(pokelib.BattleAI):
    def choose_action(self, battle, side, slot):
        return pokelib.BattleAction.fight(0)

    def choose_switch(self, battle, side):
        return battle.first_able_index(side)


game.battle_ais.add("teimosa", Teimosa)
```

Uma IA também pode jogar **no lugar do jogador** (demo, testes, batalhas automáticas):

```python
piloto = game.battle_ais.create_controller("greedy")

game.battle_engine.run(pokelib.BattleSetup.against_wild(player, wild_pokemon), piloto)
```

## Batalhas em dupla e além

Quantos Pokémon por lado é um dado: em `config/battle.json`, no arquivo do treinador, ou então para uma batalha específica.

```python
setup = pokelib.BattleSetup.against_trainer(player, rival, active_per_side=2)

game.battle_engine.run(setup, controller, observer)
```

- `chooseAction` é chamada uma vez para cada Pokémon seu em campo; `battle.acting_slot` diz qual.
- O alvo é escolhido assim: `BattleAction.fight(0).at(1, 1)` (lado 1, posição 1).
- Alguns golpes atingem todos, e causam menos dano em cada um.
- Para uma batalha em dupla entre selvagens, passe uma list de `Pokemon` para `againstWild`.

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

Os seis padrão (queimadura, congelamento, paralisia, veneno, envenenamento grave, sono) já estão registrados. **Os números** (porcentagens, durações, frações de dano) continuam no JSON: são os de `battle.json`, e a classe os lê de lá.

Um comportamento (`StatusEffect`) pode definir, todos opcionais:

| Método | Quando o motor o chama | Base |
|---|---|---|
| `initial_counter(random, config)` | quando o status é aplicado: duração ou contador inicial | 0 |
| `phase` | se a verificação de início de turno vem antes ou depois da hesitação | `AfterFlinch` |
| `before_action(counter, random, config)` | no início do turno: retorna `StatusTurn{acts, cure, event}`: pode agir, deve ser curado, que mensagem mostrar | age |
| `residual_damage(counter, maxHp, config)` | no fim do turno: os HP a tirar (0 = nada) | 0 |
| `modify_speed(speed)` | quando se calcula a ordem dos turnos | inalterada |
| `physical_attack_multiplier(config)` | quando um golpe físico ataca | 1 |
| `catch_bonus(config)` | quando você joga uma Poké Bola nele | `catchOtherStatusBonus` |
| `cured_by(status)` | quando um item cura: o Antídoto também cura o envenenamento grave | cura só o próprio |

### Substituir um status padrão

```python
class QueimaduraGrave(pokelib.StatusEffect):
    def id(self):
        return "burn"

    def physical_attack_multiplier(self, config):
        return 0.25

    def residual_damage(self, counter, max_hp, config):
        return max(1, max_hp // 4)


game.status_effects.replace(QueimaduraGrave())
```

A partir de agora a queimadura tira um quarto dos HP e reduz o ataque físico a 25%. Se você quiser manter a regra básica e acrescentar algo, guarde um `BurnStatusEffect` dentro da sua classe e chame-o, como nos eventos.

### Adicionar um status novo

São precisas três coisas: **declarar o id** nos dados, **escrever o comportamento** e **usá-lo**.

1. Em `config/battle.json`, a lista `"customStatuses": ["drowsy"]`. Os ids não podem ser vazios, repetidos ou iguais a um padrão. Acrescente também o texto `status.drowsy` nos idiomas, assim você o vê nas telas.
2. Escreva a classe e registre-a. O id precisa ter sido declarado, senão `add` lança `ValueError`:

```python
class Sonolencia(pokelib.StatusEffect):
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


game.status_effects.add(Sonolencia())
```

3. Em um golpe, um item ou uma habilidade, use `"status": "drowsy"` como nos padrão.

`dozing` é a chave do evento de batalha que aparece quando o Pokémon perde o turno: a sua interface pode mostrá-la (a lista das chaves padrão está em [Mostrar os eventos](#mostrar-os-eventos)).

Se você declarar um status e esquecer de registrar o comportamento dele, **nada de grave acontece**: o status é aplicado, salvo e carregado, mas não faz nada. `game.status_effects.missing()` lista os que estão sem comportamento: confira na inicialização.

O salvamento guarda o status como texto, então os status novos se salvam e carregam sozinhos. Lembre, porém, que um salvamento com `drowsy` é **recusado** se depois você tirar `drowsy` de `customStatuses`.

A partir do jogo você pode escutar `status_applied` e `status_cured` (eventos vazios, veja [Eventos](02-events.md#observar-os-eventos-a-partir-do-jogo)): o `subject` é o id do status e `index` o Pokémon na equipe. Disparam apenas para os **seus** Pokémon, na thread da batalha.

Exemplo completo: `status_effects_example`.

## Clima e terrenos

Uma batalha pode começar com uma atmosfera, por exemplo em um deserto:

```python
setup = pokelib.BattleSetup.against_wild(
    player,
    wild_pokemon,
    weather="sandstorm",    # rain, sun, sandstorm, hail
    terrain="grassy",       # grassy, electric, misty
)
```

Durante a batalha são os golpes que os mudam. Você pode inventar novos nos dados.

## O que o motor controla

Prioridade e velocidade, acertos críticos, tipos, status, aumentos, clima, terrenos, habilidades, itens segurados, golpes de vários acertos, de dois turnos, que prendem, confusão, atração, proteção, telas, Transform, Mimic, Mirror Move, formas em batalha, captura, fuga, experiência, pontos base e prêmio em dinheiro.

O que `run` **não** faz sozinho: os eventos de fim de batalha (`finish_wild` para os selvagens, `challenge` para os treinadores) e as consequências da derrota ([`defeat`](10-world.md#derrota)).

Exemplos: `battle_engine_example`, `battle_session_example`, `battle_mechanics_example`.

A seguir: [7. Texto e aleatoriedade](07-text-and-random.md)
