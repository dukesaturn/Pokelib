# 12. O ciclo do jogo

[Italiano](../../it/guide/12-game-loop.md) · [English](../../en/guide/12-game-loop.md) · [Français](../../fr/guide/12-game-loop.md) · [Español](../../es/guide/12-game-loop.md) · [Deutsch](../../de/guide/12-game-loop.md) · [日本語](../../ja/guide/12-game-loop.md) · [简体中文](../../zh/guide/12-game-loop.md)

Você viu as peças. Agora vamos juntá-las. Um jogo Pokémon faz sempre a mesma coisa:

```mermaid
flowchart TD
    input["Comando do jogador"] --> tipo{"Seta ou ação?"}
    tipo -- seta --> step["exploration().step"]
    tipo -- ação --> confirm["exploration().confirm"]
    step --> lotta{"Treinador ou selvagens?"}
    lotta -- sim --> sessione["sessão de batalha"]
    lotta -- não --> disegna["exploration().view e desenhe"]
    confirm --> disegna
    sessione --> disegna
```

## Em resumo

| Quero... | Uso |
|---|---|
| uma seta | `exploration().step(state, direcao)` |
| o botão de ação | `exploration().confirm(state)` |
| o que desenhar | `exploration().view(player)` |
| começar | `newGame("player", "Red")` |

- **Eventos que disparam:** os de mundo, batalha e lugares; `new_game` no início
- **Você pode mudar:** qualquer regra com os [eventos](02-events.md)
- **Todos os detalhes:** [`exploration()`](../reference/04-world.md)

## Duas chamadas para a exploração

Com `exploration()` você não precisa combinar à mão movimento, portas, eventos, treinadores e selvagens.

**Seta apertada:**

```cpp
const pokelib::StepResult passo = game->exploration().step(state, pokelib::Direction::Up);
if (passo.outcome == pokelib::StepOutcome::NeedsMove) {
    /* "precisa de " + passo.requiredMove */
}
if (passo.event)
    game->localization().text(passo.event->textKey);   // evento já executado
if (passo.trainerId) {
    auto batalha = game->battleSessions().trainer(state.player(), *passo.trainerId);
} else if (passo.wildEncounter()) {
    auto batalha = game->battleSessions().wild(state.player(), passo.wild);
}
```

(A sessão precisa ser mantida enquanto a batalha durar: no exemplo, guarde-a em uma variável do seu jogo.)

`step` entra nas casas quando você chega à porta, sai quando você desce pela entrada, executa os eventos, verifica se viram você e sorteia os encontros. Para os treinadores ele não inicia a batalha: só avisa.

**Botão de ação:**

```cpp
const pokelib::ConfirmResult acao = game->exploration().confirm(state);

switch (acao.outcome) {
    case pokelib::ConfirmOutcome::Talk:
        game->localization().text(acao.textKey);
        break;
    case pokelib::ConfirmOutcome::Pickup:
        break;   // acao.itemId, acao.quantity
    case pokelib::ConfirmOutcome::PickupToPc:
        break;   // mochila cheia: foi para o PC
    // não cabe em lugar nenhum: fica no chão
    case pokelib::ConfirmOutcome::PickupBagFull:
        break;
    case pokelib::ConfirmOutcome::Event:
        game->localization().text(acao.textKey);
        break;
    default:
        break;   // porta, ou nada
}
```

## Uma chamada para desenhar

```cpp
const pokelib::WorldView vista = game->exploration().view(state.player());
vista.tiles;       // ids dos tiles, linha por linha: tiles[y * width + x]
vista.buildings;   // posição, tamanho, porta, fachada
vista.trainers;    // quem e para onde olha (também talkers e pickups)
vista.player;      // onde você está
vista.canEnter;    // e canLeave, canHeal: para as dicas na tela
```

Dentro de um interior, `vista.interior` é verdadeiro e `vista.roomKind` diz que sala é. A vista é uma fotografia: peça de novo depois de cada mudança.

## O novo jogo

`game->newGame("player", nome)` executa o evento `new_game`, que lê `config/newgame.json`:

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

```cpp
#include <iostream>
#include "pokelib/Services.hpp"
using namespace pokelib;

int main() {
    auto game = createGameContext();
    GameState state = game->newGame("player", "Red");
    state.player().receivePokemon(game->pokemonFactory().create("charmander", 8));
    auto piloto = createAiController(game->battleAis().create("greedy"));

    for (char tecla; std::cin >> tecla && tecla != 'q';) {
        const Direction dir = tecla == 'w'   ? Direction::Up
                              : tecla == 's' ? Direction::Down
                              : tecla == 'a' ? Direction::Left
                                             : Direction::Right;
        StepResult passo = game->exploration().step(state, dir);
        std::optional<BattleOutcome> resultado;
        if (passo.trainerId) {
            resultado =
                game->trainerEncounters().challenge(state.player(), *passo.trainerId, *piloto);
        } else if (passo.wildEncounter()) {
            resultado = game->battleEngine().run(
                game->exploration().wildBattle(state.player(), passo.wild), *piloto);
            game->exploration().finishWild(state.player(), *resultado, passo.wild);
        }
        if (resultado)
            game->defeat().resolve(state.player(), *resultado);

        game->clock().advance(state, 1);
        const WorldView vista = game->exploration().view(state.player());
        std::cout << vista.mapId << ' ' << vista.player.at.x << ',' << vista.player.at.y
                  << '\n';
    }
    game->saveService().save(state, "salvamento.json");
}
```

Troque o teclado pela sua entrada, `piloto` pelos seus menus e a impressão pelos seus gráficos: a estrutura continua essa.

## Mudar as regras padrão

Como começa uma partida, o que acontece quando você vence ou perde: são [eventos](02-events.md). Substitua-os **antes** de chamar `newGame`.

```cpp
#include "pokelib/events/StandardEvents.hpp"

class InicioComEevee final : public pokelib::IGameEvent {
public:
    std::string id() const override {
        return pokelib::NewGameEvent::kId;
    }

    void run(pokelib::EventContext& c) override {
        c.player.addMoney(1000);
        c.player.receivePokemon(c.game.pokemonFactory().create("eevee", 5));
    }
};

game->events().replace(std::make_unique<InicioComEevee>());
pokelib::GameState partida = game->newGame("player", "Red");
```

## O jogo de exemplo

`game_template/` é um jogo 3D completo sobre raylib: `game_template/logic/` usa o Pokélib e prepara o que deve ser mostrado, `game_template/engine/` apenas desenha. É um bom modelo para copiar.

Exemplos: `exploration_example`, `standard_rules_example`, `battle_session_example`.

A seguir: [13. O editor de dados](13-data-editor.md)
