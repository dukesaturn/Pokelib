# core

[Italiano](../../it/core/00-index.md) · [English](../../en/core/00-index.md) · [Français](../../fr/core/00-index.md) · [Español](../../es/core/00-index.md) · [Deutsch](../../de/core/00-index.md) · [日本語](../../ja/core/00-index.md) · [简体中文](../../zh/core/00-index.md)

`core` é a fundação de baixo nível sob o Pokélib: target `pokelib_core`, namespace `pokelib::core`, headers em `core/include/pokelib/core/`. Ele não sabe nada sobre Pokémon e nunca depende do `pokelib`.

**Um jogo não o usa.** Os headers do `core` não estão no caminho de include de um jogo, e nenhum header público do Pokélib os menciona. Se você acha que precisa de algo do `core` no código do jogo, falta ao Pokélib uma função de nível de aplicação: adicione-a ao `pokelib`. Esta seção é para quem trabalha na própria biblioteca.

| Parte | O que faz | Página |
|---|---|---|
| `IJsonService`, `IJsonNode`, `JsonValue` | lê JSON para uma árvore tipada, escreve JSON a partir de uma árvore de valores; esconde o `nlohmann_json` | [JSON](01-json.md) |
| `IResourceProvider` | lê os arquivos de dados por caminho relativo, da memória, do disco ou em camadas | [Resource provider](03-resources.md) |
| `Registry`, `TurnOrder`, `applyBounded` | blocos genéricos header-only usados pelo motor de batalha | [Primitivas](02-primitives.md) |

## Regras

- Tudo é criado com as funções de fábrica de `pokelib/core/CoreServices.hpp`.
- O único lugar que inclui `nlohmann/json.hpp` é `core/src/NlohmannJsonService.cpp`.
- Os dados embutidos (`data/**/*.json`) viram bytes em tempo de build com `cmake/embed_data.cmake` e são compilados em `pokelib_core`.
- Cada parte tem um teste em `tests/core/` e um exemplo em `examples/core/`.
- Para cada nova classe, decida se ela é `core` (técnica, sem conhecimento do jogo) ou de aplicação (conceito de jogo). Na dúvida, ela pertence ao nível de aplicação.

Veja a [arquitetura](../01-architecture.md) para saber como o `pokelib` usa o `core`.
