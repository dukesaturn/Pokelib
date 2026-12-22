# 12. O ciclo do jogo

[Italiano](../../../../it/porting/python/guide/12-game-loop.md) · [English](../../../../en/porting/python/guide/12-game-loop.md) · [Français](../../../../fr/porting/python/guide/12-game-loop.md) · [Español](../../../../es/porting/python/guide/12-game-loop.md) · [Deutsch](../../../../de/porting/python/guide/12-game-loop.md) · [日本語](../../../../ja/porting/python/guide/12-game-loop.md) · [简体中文](../../../../zh/porting/python/guide/12-game-loop.md)

Você viu as peças. Agora vamos juntá-las. Um jogo Pokémon faz sempre a mesma coisa:

```mermaid
flowchart TD
    input["Comando do jogador"] --> tipo{"Seta ou ação?"}
    tipo -- freccia --> step["exploration.step"]
    tipo -- acao --> confirm["exploration.confirm"]
    step --> lotta{"Treinador ou selvagens?"}
    lotta -- sim --> sessione["sessão de batalha"]
    lotta -- no --> disegna["exploration.view e disegna"]
    confirm --> disegna
    sessione --> disegna
```

## Em resumo

| Quero... | Uso |
|---|---|
| uma seta | `exploration.step(state, direcao)` |
| o botão de ação | `exploration.confirm(state)` |
| o que desenhar | `exploration.view(player)` |
| começar | `new_game("player", "Red")` |

- **Eventos que disparam:** os de mundo, batalha e lugares; `new_game` no início
- **Você pode mudar:** qualquer regra com os [eventos](02-events.md)
- **Todos os detalhes:** [`exploration`](../reference/04-world.md)

## Duas chamadas para a exploração

Com `exploration` você não precisa combinar à mão movimento, portas, eventos, treinadores e selvagens.

**Seta apertada:**

```python
step = game.exploration.step(state, pokelib.Direction.UP)

if step.outcome == pokelib.StepOutcome.NEEDS_MOVE:
    ...    # "precisa de " + passo.requiredMove

if step.event:
    game.localization.text(step.event.text_key)    # evento já executado

if step.trainer_id:
    lotta = game.battle_sessions.trainer(state.player, step.trainer_id)
elif step.wild_encounter:
    lotta = game.battle_sessions.wild(state.player, step.wild)
```

(A sessão precisa ser mantida enquanto a batalha durar: no exemplo, guarde-a em uma variável do seu jogo.)

`step` entra nas casas quando você chega à porta, sai quando você desce pela entrada, executa os eventos, verifica se viram você e sorteia os encontros. Para os treinadores ele não inicia a batalha: só avisa.

**Botão de ação:**

```python
acao = game.exploration.confirm(state)

if acao.outcome == pokelib.ConfirmOutcome.TALK:
    game.localization.text(acao.text_key)
elif acao.outcome == pokelib.ConfirmOutcome.PICKUP:
    ...    # acao.itemId, acao.quantity
elif acao.outcome == pokelib.ConfirmOutcome.PICKUP_TO_PC:
    ...    # mochila cheia: foi para o PC
elif acao.outcome == pokelib.ConfirmOutcome.PICKUP_BAG_FULL:
    ...    # não cabe em lugar nenhum: fica no chão
elif acao.outcome == pokelib.ConfirmOutcome.EVENT:
    game.localization.text(acao.text_key)
else:
    ...    # porta, ou nada
```

## Uma chamada para desenhar

```python
vista = game.exploration.view(state.player)
vista.tiles  # ids dos tiles, linha por linha: tiles[y * width + x]
vista.buildings  # posição, tamanho, porta, fachada
vista.trainers  # quem e para onde olha (também talkers e pickups)
vista.player  # onde você está
vista.can_enter  # e canLeave, canHeal: para as dicas na tela
```

Dentro de um interior, `vista.interior` é verdadeiro e `vista.room_kind` diz que sala é. A vista é uma fotografia: peça de novo depois de cada mudança.

## O novo jogo

`game.new_game("player", nome)` executa o evento `new_game`, que lê `config/newgame.json`:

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

Tudo é opcional. Sem `map`, parte-se da posição inicial do mundo.

## Um jogo inteiro, em miniatura

```python
import pokelib

KEYS = {
    "w": pokelib.Direction.UP,
    "s": pokelib.Direction.DOWN,
    "a": pokelib.Direction.LEFT,
    "d": pokelib.Direction.RIGHT,
}

game = pokelib.create_game_context()
state = game.new_game("player", "Red")
state.player.receive_pokemon(game.pokemon_factory.create("charmander", 8))
piloto = game.battle_ais.create_controller("greedy")

while (key := input("> ")) != "q":
    step = game.exploration.step(state, KEYS.get(key, pokelib.Direction.RIGHT))
    outcome = None

    if step.trainer_id:
        outcome = game.trainer_encounters.challenge(state.player, step.trainer_id, piloto)
    elif step.wild_encounter:
        setup = game.exploration.wild_battle(state.player, step.wild)
        outcome = game.battle_engine.run(setup, piloto)
        game.exploration.finish_wild(state.player, outcome, step.wild)

    if outcome is not None:
        game.defeat.resolve(state.player, outcome)

    game.clock.advance(state, 1)
    view = game.exploration.view(state.player)

    print(view.map_id, view.player.at.x, view.player.at.y)

game.save_service.save(state, "save.json")
```

Troque o teclado pela sua entrada, `piloto` pelos seus menus e a impressão pelos seus gráficos: a estrutura continua essa.

## Mudar as regras padrão

Como começa uma partida, o que acontece quando você vence ou perde: são [eventos](02-events.md). Substitua-os **antes** de chamar `new_game`.

```python
class InicioComEevee(pokelib.GameEvent):
    def id(self):
        return "new_game"

    def run(self, context):
        context.player.add_money(1000)
        context.player.receive_pokemon(context.game.pokemon_factory.create("eevee", 5))


game.events.replace(InicioComEevee())
partida = game.new_game("player", "Red")
```

## O jogo de exemplo

`game_template/` é um jogo 3D completo sobre raylib: `game_template/logic/` usa o Pokélib e prepara o que deve ser mostrado, `game_template/engine/` apenas desenha. É um bom modelo para copiar.

Exemplos: `exploration_example`, `standard_rules_example`, `battle_session_example`.

A seguir: [13. O editor de dados](13-data-editor.md)
