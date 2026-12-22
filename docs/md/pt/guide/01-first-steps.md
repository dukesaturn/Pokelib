# 1. Primeiros passos

[Italiano](../../it/guide/01-first-steps.md) · [English](../../en/guide/01-first-steps.md) · [Français](../../fr/guide/01-first-steps.md) · [Español](../../es/guide/01-first-steps.md) · [Deutsch](../../de/guide/01-first-steps.md) · [日本語](../../ja/guide/01-first-steps.md) · [简体中文](../../zh/guide/01-first-steps.md)

## O que a biblioteca faz e o que você faz

| O Pokélib cuida disso | Você cuida disso |
|---|---|
| estatísticas, experiência, evoluções | gráficos, animações, sons |
| a batalha inteira, turno a turno | os menus em que o jogador escolhe |
| colisões, portas, encontros selvagens | a câmera e os controles |
| lojas, missões, salvamentos | quando e como mostrar tudo |

Você não precisa escrever regras nem o ciclo das batalhas. Você fornece duas coisas: as **decisões** do jogador e a **apresentação** do que acontece.

## A ideia em um minuto

**O Pokélib decide, você pergunta e desenha.** Todo o seu código fica em quatro lugares:

| Você escreve | Serve para | Obrigatório? |
|---|---|---|
| o ciclo do jogo | ler as teclas, chamar um serviço, desenhar | sim ([12](12-game-loop.md)) |
| `IBattleController` e `IBattleObserver`, ou então uma sessão | escolher os golpes e mostrar a batalha | sim ([6](06-battles.md)) |
| os seus dados JSON | mapas, cidades, lojas, treinadores, missões, iniciais, textos | sim para o mundo: `data/` tem as 151 espécies, os golpes e as regras, mas nenhum conteúdo de jogo ([9](09-your-content.md)) |
| os seus eventos | mudar o que acontece em um momento do jogo | não ([2](02-events.md)) |

Toda ação segue o mesmo caminho:

```cpp
if (game->center().canHeal(player))
    game->center().heal(player);
```

**Pergunte** se pode, **faça**, e a biblioteca executa o [evento](02-events.md) que contém a regra.

## O que é preciso

Um compilador C++23 (testado com GCC 15, por enquanto só Linux), CMake 3.25+, Conan 2 (traz o `nlohmann_json`) e Ninja.

```bash
conan install . -s build_type=Debug -s compiler.cppstd=23 --build=missing
cmake --preset debug
cmake --build --preset debug
```

## Conectando ao seu jogo

```cmake
set(POKELIB_BUILD_TESTS OFF)
set(POKELIB_BUILD_EXAMPLES OFF)
set(POKELIB_BUILD_TOOLS OFF)
add_subdirectory(pokelib)

add_executable(meu_jogo main.cpp)
target_link_libraries(meu_jogo PRIVATE pokelib::pokelib)
```

Como alternativa, `cmake --install` e depois `find_package(pokelib 0.1 REQUIRED)`.

## O contexto de jogo

Tudo começa em um único objeto:

```cpp
pokelib::GameOptions options;
options.language = "it";   // se você não escrever, é "en"
options.randomSeed = 42;   // tire para ter partidas sempre diferentes
auto game = pokelib::createGameContext(options);
```

`game` é o seu ponto de acesso a tudo: você pede a ele um **serviço** e o usa. Na inicialização ele carrega e verifica os dados; se um arquivo estiver errado, lança `pokelib::DataError` dizendo qual arquivo e qual campo.

> **Regra para lembrar:** mantenha `game` vivo enquanto estiver usando algo que saiu dele (Pokémon, jogadores, batalhas).

## O primeiro programa

Um jogador, um inicial e o nome dele na tela:

```cpp
#include <iostream>
#include "pokelib/Services.hpp"

int main() {
    auto game = pokelib::createGameContext();
    pokelib::GameState state = game->newGame("player", "Red");

    state.player().receivePokemon(game->pokemonFactory().create("charmander", 5));

    const pokelib::Pokemon& starter = state.player().party()[0];
    std::cout << game->localization().text("species." + starter.species().id) << " Lv. "
              << starter.level() << "  HP " << starter.hp() << "/" << starter.maxHp() << '\n';
}
```

Aqui já estão os três movimentos que você vai repetir sempre: **peça um serviço**, **chame-o**, **traduza o resultado** antes de mostrá-lo.

`state` é a sua partida: dentro dele estão o jogador, o tempo de jogo, o relógio do mundo e as configurações. É isso que você vai salvar.

## Os serviços

| Serviço | Para que serve | Cap. |
|---|---|---|
| `pokemonFactory()` | criar Pokémon | [3](03-pokemon.md) |
| `trainerFactory()` | criar jogador e treinadores | [4](04-trainers.md) |
| `breeding()`, `pokemonTrade()` | creche, ovos, trocas | [4](04-trainers.md) |
| `evolutions()`, `friendship()`, `gifts()` | evoluções, amizade, Pokémon de presente | [3](03-pokemon.md), [4](04-trainers.md) |
| `events()` | [mudar as regras do jogo](02-events.md) | [2](02-events.md) |
| `itemService()` | usar itens | [5](05-items.md) |
| `battleEngine()`, `battleSessions()`, `battleAis()` | batalhas e IA | [6](06-battles.md) |
| `localization()`, `random()` | texto e números aleatórios | [7](07-text-and-random.md) |
| `saveService()`, `saveSlots(pasta)` | salvamentos | [8](08-saving.md) |
| `data()` | ler espécies, golpes, itens... | [9](09-your-content.md) |
| `world()`, `encounters()` | mapas e selvagens | [10](10-world.md) |
| `timeOfDay()`, `clock()`, `defeat()` | hora do dia, relógio, derrota | [10](10-world.md) |
| `shops()`, `center()` | lojas, cura, PC | [11](11-places-and-people.md) |
| `trainerEncounters()`, `interactions()` | treinadores, pessoas, itens no chão | [11](11-places-and-people.md) |
| `story()`, `quests()`, `events()`, `descriptiveEvents()` | a história | [11](11-places-and-people.md) |
| `exploration()` | “apertei para cima”: ele faz tudo | [12](12-game-loop.md) |

## Erros

| Exceção | Quando |
|---|---|
| `DataError` | dados faltando ou errados, id desconhecido |
| `SaveError` | salvamento ilegível ou não gravável |
| `WorldError` | você pediu algo impossível (curar fora de um Centro) |

Quase toda ação que pode falhar tem uma pergunta para fazer antes (`canEnter`, `canUse`, `canBuy`...): use-a para ligar e desligar as opções dos menus.

## Se você se perder

Em `examples/` há um pequeno programa executável para cada função, e em `game_template/` um jogo completo de onde copiar.

A seguir: [2. Eventos](02-events.md)
