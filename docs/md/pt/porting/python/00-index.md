# Documentação do Pokélib para Python

[Italiano](../../../it/porting/python/00-index.md) · [English](../../../en/porting/python/00-index.md) · [Français](../../../fr/porting/python/00-index.md) · [Español](../../../es/porting/python/00-index.md) · [Deutsch](../../../de/porting/python/00-index.md) · [日本語](../../../ja/porting/python/00-index.md) · [简体中文](../../../zh/porting/python/00-index.md)

Pokélib é o motor de regras de um jogo Pokémon. Ele sabe como o dano é calculado, quando um Pokémon evolui, o que acontece se você andar pela grama alta ou perder uma batalha. **Ele não desenha nada e não lê o teclado**: isso é o seu jogo.

O acordo é sempre o mesmo:

```mermaid
flowchart LR
    giocatore["O jogador aperta uma tecla"] --> gioco["O seu jogo"]
    gioco -- "pergunta" --> lib["Pokélib"]
    lib -- "responde com dados" --> gioco
    gioco --> schermo["Desenhos, sons, menus"]
```

## O guia

Os capítulos seguem a ordem em que um jogo toma forma. Você pode lê-los em sequência ou pular para o que precisa.

| # | Capítulo | Leia quando você quiser... |
|---|---|---|
| 0 | [Como a biblioteca pensa](guide/00-concepts.md) | entender contexto, dados, modelos, serviços, eventos e `GameState` |
| 1 | [Primeiros passos](guide/01-first-steps.md) | conectar a biblioteca e entender como se usa |
| 2 | [Eventos: as regras do jogo](guide/02-events.md) | mudar o que acontece, sem mexer na biblioteca |
| 3 | [Pokémon](guide/03-pokemon.md) | criar Pokémon, fazê-los crescer e evoluir |
| 4 | [Treinadores, PC, Pokédex, trocas e ovos](guide/04-trainers.md) | dar Pokémon a alguém |
| 5 | [Itens e mochila](guide/05-items.md) | poções, bolas, TMs, itens segurados |
| 6 | [Batalhas](guide/06-battles.md) | colocar para lutar |
| 7 | [Texto, idiomas e aleatoriedade](guide/07-text-and-random.md) | escrever na tela no idioma certo |
| 8 | [Salvar e carregar](guide/08-saving.md) | não perder o progresso |
| 9 | [O seu conteúdo](guide/09-your-content.md) | inventar espécies, golpes, mapas e todo o resto |
| 10 | [O mundo](guide/10-world.md) | andar, entrar nas casas, encontrar selvagens |
| 11 | [Pessoas, lugares e história](guide/11-places-and-people.md) | lojas, Centros, treinadores, missões, cenas |
| 12 | [O ciclo do jogo](guide/12-game-loop.md) | juntar tudo |
| 13 | [O editor de dados](guide/13-data-editor.md) | criar conteúdo sem escrever JSON |

Cada capítulo começa com **Em resumo**: as chamadas de que você precisa, os eventos que disparam e o que dá para mudar. Se estiver com pressa, leia o 0, o 2 e o 12.

## Referência

A [referência](reference/00-index.md) lista serviços, modelos e eventos: o que fazem, o que você pode fazer com eles e o que pode substituir.

## “Quero...”

| Quero... | Vá para |
|---|---|
| reagir quando algo acontece | [eventos](guide/02-events.md) |
| entender por que um evento não dispara | [lista](guide/02-events.md#por-que-o-meu-evento-não-dispara) |
| fazer o jogador escolher o inicial | [eventos](guide/11-places-and-people.md#eventos) |
| um líder de ginásio que dá uma insígnia | [treinadores no mapa](guide/11-places-and-people.md#treinadores-no-mapa) |
| um caminho bloqueado até algo acontecer | [flags de história](guide/11-places-and-people.md#flags-de-história) |
| batalhas em dupla | [mais Pokémon por lado](guide/06-battles.md#batalhas-em-dupla-e-além) |
| batalhas dentro de um jogo por quadros | [sessões de batalha](guide/06-battles.md#batalhas-em-um-jogo-por-quadros) |
| uma equipe inicial diferente | [novo jogo](guide/12-game-loop.md#o-novo-jogo) |
| mudar o que acontece quando se perde | [eventos](guide/02-events.md#o-seu-primeiro-evento) |
| uma IA só minha | [IA](guide/06-battles.md#o-adversário-a-ia) |

## Outros

- [Python: build, nomes e diferenças em relação ao C++](01-python.md)
- Tabelas completas da API, geradas a partir dos stubs de tipos: [serviços](03-python-api-services.md), [modelos](04-python-api-model.md), [dados e enums](05-python-api-data.md)
- [Exemplos e testes](06-python-examples.md)
- A mesma documentação para C++: [índice](../../00-index.md)
