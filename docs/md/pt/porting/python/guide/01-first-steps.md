# 1. Primeiros passos

[Italiano](../../../../it/porting/python/guide/01-first-steps.md) · [English](../../../../en/porting/python/guide/01-first-steps.md) · [Français](../../../../fr/porting/python/guide/01-first-steps.md) · [Español](../../../../es/porting/python/guide/01-first-steps.md) · [Deutsch](../../../../de/porting/python/guide/01-first-steps.md) · [日本語](../../../../ja/porting/python/guide/01-first-steps.md) · [简体中文](../../../../zh/porting/python/guide/01-first-steps.md)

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
| `BattleController` e `BattleObserver`, ou então uma sessão | escolher os golpes e mostrar a batalha | sim ([6](06-battles.md)) |
| os seus dados JSON | mapas, cidades, lojas, treinadores, missões, iniciais, textos | sim para o mundo: `data/` tem as 151 espécies, os golpes e as regras, mas nenhum conteúdo de jogo ([9](09-your-content.md)) |
| os seus eventos | mudar o que acontece em um momento do jogo | não ([2](02-events.md)) |

Toda ação segue o mesmo caminho:

```python
if game.center.can_heal(player):
    game.center.heal(player)
```

**Pergunte** se pode, **faça**, e a biblioteca executa o [evento](02-events.md) que contém a regra.

## O que é preciso

Um compilador C++23 (testado com GCC 15, por enquanto só Linux), CMake 3.25+, Conan 2, Ninja e Python 3.10 ou posterior com os headers de desenvolvimento. O C++ é compilado uma vez; depois você escreve só Python.

```bash
cd porting/Python
uv venv -p 3.13 .venv
conan install . -s build_type=Release -s compiler.cppstd=23 --build=missing
cmake --preset conan-release -DPython_EXECUTABLE=$PWD/.venv/bin/python
cmake --build --preset conan-release
```

## Usando no seu jogo

O pacote é criado em `porting/Python/build/Release/python/pokelib`. Coloque a pasta que o contém no caminho de busca e importe-o:

```bash
export PYTHONPATH=$PWD/build/Release/python
python meu_jogo.py
```

O pacote também inclui `_native.pyi` e `py.typed`: os editores completam os nomes e conferem os tipos. Como os nomes C++ viram nomes Python: [Python](../01-python.md).

## O contexto de jogo

Tudo começa em um único objeto:

```python
game = pokelib.create_game_context(language="it", random_seed=42)
```

`game` é o seu ponto de acesso a tudo: você pede a ele um **serviço** e o usa. Na inicialização ele carrega e verifica os dados; se um arquivo estiver errado, lança `pokelib.DataError` dizendo qual arquivo e qual campo.

> **Regra para lembrar:** mantenha `game` vivo enquanto estiver usando algo que saiu dele (Pokémon, jogadores, batalhas).

## O primeiro programa

Um jogador, um inicial e o nome dele na tela:

```python
import pokelib

game = pokelib.create_game_context()
state = game.new_game("player", "Red")

state.player.receive_pokemon(game.pokemon_factory.create("charmander", 5))

starter = state.player.party[0]
name = game.localization.text("species." + starter.species.id)

print(f"{name} Lv. {starter.level}  HP {starter.hp}/{starter.max_hp}")
```

Aqui já estão os três movimentos que você vai repetir sempre: **peça um serviço**, **chame-o**, **traduza o resultado** antes de mostrá-lo.

`state` é a sua partida: dentro dele estão o jogador, o tempo de jogo, o relógio do mundo e as configurações. É isso que você vai salvar.

## Os serviços

| Serviço | Para que serve | Cap. |
|---|---|---|
| `pokemon_factory` | criar Pokémon | [3](03-pokemon.md) |
| `trainer_factory` | criar jogador e treinadores | [4](04-trainers.md) |
| `breeding`, `pokemon_trade` | creche, ovos, trocas | [4](04-trainers.md) |
| `evolutions`, `friendship`, `gifts` | evoluções, amizade, Pokémon de presente | [3](03-pokemon.md), [4](04-trainers.md) |
| `events` | [mudar as regras do jogo](02-events.md) | [2](02-events.md) |
| `item_service` | usar itens | [5](05-items.md) |
| `battle_engine`, `battle_sessions`, `battle_ais` | batalhas e IA | [6](06-battles.md) |
| `localization`, `random` | texto e números aleatórios | [7](07-text-and-random.md) |
| `save_service`, `save_slots(pasta)` | salvamentos | [8](08-saving.md) |
| `data` | ler espécies, golpes, itens... | [9](09-your-content.md) |
| `world`, `encounters` | mapas e selvagens | [10](10-world.md) |
| `time_of_day`, `clock`, `defeat` | hora do dia, relógio, derrota | [10](10-world.md) |
| `shops`, `center` | lojas, cura, PC | [11](11-places-and-people.md) |
| `trainer_encounters`, `interactions` | treinadores, pessoas, itens no chão | [11](11-places-and-people.md) |
| `story`, `quests`, `events`, `descriptive_events` | a história | [11](11-places-and-people.md) |
| `exploration` | “apertei para cima”: ele faz tudo | [12](12-game-loop.md) |

## Erros

| Exceção | Quando |
|---|---|
| `DataError` | dados faltando ou errados, id desconhecido |
| `SaveError` | salvamento ilegível ou não gravável |
| `WorldError` | você pediu algo impossível (curar fora de um Centro) |

Quase toda ação que pode falhar tem uma pergunta para fazer antes (`can_enter`, `can_use`, `can_buy`...): use-a para ligar e desligar as opções dos menus.

## Se você se perder

Em `examples/` há um pequeno programa executável para cada função, e em `game_template/` um jogo completo de onde copiar.

A seguir: [2. Eventos](02-events.md)
