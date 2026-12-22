# 3. Batalha

[← Referência](00-index.md)

Capítulo do guia: [Batalhas](../guide/06-battles.md). Os objetos `Battle` e `BattleAction` estão nos [modelos](06-models.md#batalha).

**Nesta página**

| Item | Para que serve |
|---|---|
| [BattleEngine: `battle_engine`](#battleengine-battle_engine) | Executa uma batalha inteira |
| [StatusRegistry: `status_effects`](#statusregistry-status_effects) | Registra os status |
| [StatusEffect](#statuseffect) | O comportamento de um status |
| [BattleController](#battlecontroller) | As escolhas do jogador em batalha (você escreve) |
| [BattleObserver](#battleobserver) | Recebe o que acontece na batalha (você escreve) |
| [BattleAI](#battleai) | As escolhas do adversário |
| [BattleAIRegistry: `battle_ais`](#battleairegistry-battle_ais) | Registra as IAs |
| [BattleSessionService: `battle_sessions`](#battlesessionservice-battle_sessions) | Batalhas dentro de um ciclo por quadros |

## BattleEngine: `battle_engine`

`run(setup, controller, observer)` executa a batalha inteira e retorna o resultado: `Won`, `Lost`, `Caught`, `Escaped`. O observer pode ser omitido.

### Métodos

| `BattleSetup` | Faz |
|---|---|
| `against_wild(player, pokemon)` | batalha selvagem, inclusive com um vetor |
| `against_trainer(player, npc)` | batalha com um treinador |
| `.with_active_per_side(n)` | duplas, triplas... |
| `.with_weather(id)`, `.with_terrain(id)` | clima ou terreno inicial |

### Exemplo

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

`run` não executa os eventos de fim de batalha. Depois de uma batalha selvagem, chame `exploration.finish_wild`. Depois de uma derrota, chame `defeat.resolve`. Para os treinadores no mapa, use `trainer_encounters.challenge`, que também cuida da vitória.

### O que você pode fazer com ele

Arenas, batalhas de treino, simulações IA contra IA, batalhas em dupla com chuva.

### Substituir

O motor, não. Você o muda com `config/battle.json` (números, clima, terrenos), com golpes, habilidades e itens em JSON, e com as IAs.

### Usado pela biblioteca por

Treinadores no mapa e sessões de batalha.

## StatusRegistry: `status_effects`

Guarda o comportamento de cada status. As seis classes padrão já estão registradas. A explicação, as tabelas e os exemplos estão em [Batalhas: os status](../guide/06-battles.md#os-status).

### Métodos

| Método | Faz |
|---|---|
| `add(efeito)` | registra um comportamento; `ValueError` se o id já estiver registrado ou não estiver declarado |
| `replace(efeito)` | registra ou substitui |
| `has(id)` | há um comportamento para esse id? |
| `effect(status)` | o comportamento de um status (um que não faz nada, se faltar) |
| `missing()` | os status declarados sem comportamento |

### Substituir

`replace`. Os status novos são declarados em `custom_statuses` de `battle.json`.

### Usado pela biblioteca por

O motor de batalha, o cálculo do dano, os itens que curam e o salvamento (para reconhecer os ids).

## StatusEffect

O comportamento de **um** status. **Você o escreve** se quiser um status novo ou diferente, depois o registra em `status_effects`.

Só `id` é obrigatório: todos os outros métodos têm um comportamento padrão que não muda nada.

### Métodos

| Método | Decide |
|---|---|
| `id` | a qual status se refere |
| `initial_counter` | o contador inicial (por exemplo, os turnos de sono) |
| `phase` | se age antes ou depois da hesitação |
| `before_action` | se o Pokémon age, e se se cura |
| `residual_damage` | o dano no fim do turno |
| `modify_speed`, `physical_attack_multiplier` | os modificadores das estatísticas |
| `catch_bonus` | quanto ajuda na captura |
| `cured_by(cura)` | se uma certa cura o remove |

Os exemplos completos estão em [Batalhas: os status](../guide/06-battles.md#os-status).

## BattleController

Decide o que o jogador faz. **Você o escreve.**

### Métodos

| Método | Quando |
|---|---|
| `choose_action(battle)` | a cada turno, uma vez por posição ativa (`battle.acting_slot`) |
| `choose_switch(battle)` | quando você precisa mandar outro Pokémon |

Se a ação não for válida, é pedida de novo. Depois de 8 tentativas erradas seguidas, o motor lança um erro.

### O que você pode fazer com ele

Menus, comandos pela rede, replays, jogador automático nos testes.

### Substituir

Foi feito para isso. `create_ai_controller(ia)` transforma uma IA em controller.

## BattleObserver

`on_event(event)` recebe tudo o que acontece. **Você o escreve.**

### Exemplo

```python
class Sons(pokelib.BattleObserver):
    def on_event(self, event):
        if event.key == "critical":
            print("BAM")
```

### O que você pode fazer com ele

Texto, animações, sons, log, estatísticas. A lista das chaves está em [eventos de batalha](07-events.md#eventos-de-batalha).

## BattleAI

Decide pelo adversário.

### Métodos

| Método | Faz |
|---|---|
| `choose_action(battle, lado, posicao)` | o golpe |
| `choose_switch(battle, lado)` | o substituto |

Vêm incluídas `random`, `greedy` e `smart`.

## BattleAIRegistry: `battle_ais`

### Métodos

| Método | Faz |
|---|---|
| `add(id, fabrica)` | registra, e **substitui** se o id existir |
| `has(id)`, `ids` | para saber o que há |
| `create(id)` | uma nova IA |

### Substituir

**Substituir uma IA:** escreva a classe e registre-a. Um treinador a usa com `"ai": "primeiro_golpe"` no JSON dele. Se você registrar `"smart"`, muda a IA de todos os que a usam.

```python
class PrimeiroGolpeIA(pokelib.BattleAI):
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
game.battle_ais.add("primeiro_golpe", PrimeiroGolpeIA)
```

Registre-a logo depois de `create_game_context()`.

## BattleSessionService: `battle_sessions`

Serve quando o seu jogo tem um ciclo por quadros e não pode ficar parado dentro de `run`.

### Métodos

| Método | Faz |
|---|---|
| `wild(player, pokemon)` | batalha selvagem, com eventos de fim de batalha |
| `trainer(player, id)` | treinador no mapa, com `victory` |
| `start(player, adversarios, fight)` | uma batalha que você constrói |
| `menu(battle, posicao, forcado)` | as escolhas permitidas, útil também no seu controller |

A `BattleSession` tem dois métodos: `poll()` e `answer(acao)`. `poll` retorna `BattleStep` (uma frase e uma mudança a animar), `BattlePrompt` (é a sua vez) ou `BattleFinished`.

### Exemplo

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

A batalha roda em outra thread. Os seus eventos executados durante a batalha também rodam lá. Enquanto a sessão estiver aberta, não modifique o jogador a partir da sua thread, a não ser para responder. Destruir a sessão interrompe a batalha.

### Substituir

Com `start` você passa a sua própria função de batalha, por exemplo para acrescentar o clima:

```python
foes = [game.pokemon_factory.create("geodude", 12)]


def fight(controller, observer):
    setup = pokelib.BattleSetup.against_wild(player, foes, weather="rain")

    return game.battle_engine.run(setup, controller, observer)


rainy = game.battle_sessions.start(player, foes, fight)
```

### Usado pela biblioteca por

Ninguém. Um envoltório basta.
