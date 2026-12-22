# 5. Itens e mochila

[Italiano](../../it/guide/05-items.md) · [English](../../en/guide/05-items.md) · [Français](../../fr/guide/05-items.md) · [Español](../../es/guide/05-items.md) · [Deutsch](../../de/guide/05-items.md) · [日本語](../../ja/guide/05-items.md) · [简体中文](../../zh/guide/05-items.md)

## Em resumo

| Quero... | Uso |
|---|---|
| adicionar à mochila | `player.bag().add("potion", 3)` |
| saber se serve para algo | `itemService().canUse(item, pokemon)` |
| usar em um membro | `itemService().useOnParty(player, "potion", 0)` |
| fazer segurar | `pokemon.setHeldItem("leftovers")` |

- **Eventos que disparam:** `item_used` e, se necessário, `level_up` e `evolution`
- **Você pode mudar:** itens novos em `items/*.json`
- **Todos os detalhes:** [`itemService()`](../reference/02-pokemon-trainers.md)

## A mochila

```cpp
player.bag().add("potion", 3);   // diz quantas realmente entraram
player.bag().remove("potion");   // false se você não tiver o bastante
player.bag().count("potion");
player.bag().has("town_map");   // prático para os itens-chave
```

Para o menu da mochila, peça um **bolso** por vez:

```cpp
for (const auto& entrada : player.bag().pocket(pokelib::ItemCategory::Medicine))
    std::cout << game->localization().text("item." + entrada.itemId) << " x" << entrada.quantity
              << '\n';
```

Os bolsos são: `Medicine`, `Ball`, `Machine` (TMs), `HiddenMachine` (HMs), `Evolution`, `Battle`, `Berry`, `Key`, `Misc`.

## Usar um item

```cpp
auto& items = game->itemService();
const pokelib::ItemData& pocao = game->data().item("potion");

if (items.canUse(pocao, pokemon)) {
    const auto resultado = items.useFromBag(player.bag(), "potion", pokemon);
    for (const std::string& frase : resultado.messages)
        std::cout << frase << '\n';
}
```

- `canUse` não muda nada: use-o para deixar em cinza as opções inúteis.
- `useFromBag` consome o item **só se ele fez alguma coisa**.
- As mensagens já vêm traduzidas.
- `resultado.levelUp` e `resultado.evolvedInto` dizem se você precisa mostrar uma animação.

Para um Pokémon da equipe, durante o jogo, prefira `useOnParty`: faz as mesmas coisas e também executa os eventos (`item_used`, `level_up`, `evolution`).

```cpp
const auto resultado = game->itemService().useOnParty(player, "rare_candy", 0);
```

**TM e HM só para quem pode:** uma TM ou HM só pode ser usada em um Pokémon se a espécie dele listar o golpe em `machines` (veja [O seu conteúdo](09-your-content.md#espécies)). Verifique antes com `pokemon.canLearnByMachine("thunderbolt")` ou com `itemService().canUse`: ele responde `false` se a espécie não pode aprendê-lo, se já o conhece ou se não há espaço e você não escolheu um golpe a esquecer.

Alguns itens exigem que se escolha um golpe (Éter, PP Up, uma TM em um Pokémon com quatro golpes):

```cpp
pokelib::ItemUseContext escolha;
escolha.moveSlot = 1;          // qual golpe recarregar
escolha.replaceMoveSlot = 3;   // qual golpe esquecer
game->itemService().useFromBag(player.bag(), "ether", pokemon, escolha);
```

## O que um item pode fazer

Você decide isso no arquivo JSON dele, sem código:

| Efeito | Exemplo |
|---|---|
| devolver HP | Poção |
| curar um status | Antídoto, Cura Total |
| reanimar | Revive |
| devolver PP | Éter, Elixir |
| subir de nível | Doce Raro |
| dar pontos base | Proteína |
| aumentar o PP máximo | PP Up |
| fazer evoluir | pedras |
| ensinar um golpe | TM (é consumida), HM (permanece) |
| capturar | as Bolas (só em batalha) |

Outros itens servem para outras coisas: as [varas de pesca e os repelentes](10-world.md#pesca-e-repelentes), e os **segurados**.

## Itens segurados

```cpp
pokemon.setHeldItem("leftovers");   // Restos
pokemon.setHeldItem("");            // tirar
```

Agem sozinhos em batalha: berries que são comidas na hora certa, Restos, Carvão, Choice Band, Life Orb, Focus Sash, Exp. Share e assim por diante. Mover um item entre a mochila e o Pokémon é tarefa do seu menu (`remove` e depois `setHeldItem`).

Comprar e vender: [lojas](11-places-and-people.md#lojas).

Exemplo: `item_service_example`.

A seguir: [6. Batalhas](06-battles.md)
