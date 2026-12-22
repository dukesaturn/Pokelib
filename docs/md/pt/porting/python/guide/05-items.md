# 5. Itens e mochila

[Italiano](../../../../it/porting/python/guide/05-items.md) · [English](../../../../en/porting/python/guide/05-items.md) · [Français](../../../../fr/porting/python/guide/05-items.md) · [Español](../../../../es/porting/python/guide/05-items.md) · [Deutsch](../../../../de/porting/python/guide/05-items.md) · [日本語](../../../../ja/porting/python/guide/05-items.md) · [简体中文](../../../../zh/porting/python/guide/05-items.md)

## Em resumo

| Quero... | Uso |
|---|---|
| adicionar à mochila | `player.bag.add("potion", 3)` |
| saber se serve para algo | `item_service.can_use(item, pokemon)` |
| usar em um membro | `item_service.use_on_party(player, "potion", 0)` |
| fazer segurar | `pokemon.set_held_item("leftovers")` |

- **Eventos que disparam:** `item_used` e, se necessário, `level_up` e `evolution`
- **Você pode mudar:** itens novos em `items/*.json`
- **Todos os detalhes:** [`item_service`](../reference/02-pokemon-trainers.md)

## A mochila

```python
player.bag.add("potion", 3)  # diz quantas realmente entraram
player.bag.remove("potion")  # False se você não tiver o bastante
player.bag.count("potion")
player.bag.has("town_map")  # prático para os itens-chave
```

Para o menu da mochila, peça um **bolso** por vez:

```python
for entrada in player.bag.pocket(pokelib.ItemCategory.MEDICINE):
    name = game.localization.text("item." + entrada.item_id)

    print(f"{name} x{entrada.quantity}")
```

Os bolsos são: `Medicine`, `Ball`, `Machine` (TMs), `HiddenMachine` (HMs), `Evolution`, `Battle`, `Berry`, `Key`, `Misc`.

## Usar um item

```python
items = game.item_service
pocao = game.data.item("potion")

if items.can_use(pocao, pokemon):
    resultado = items.use_from_bag(player.bag, "potion", pokemon)
    for frase in resultado.messages:
        print(frase)
```

- `can_use` não muda nada: use-o para deixar em cinza as opções inúteis.
- `use_from_bag` consome o item **só se ele fez alguma coisa**.
- As mensagens já vêm traduzidas.
- `resultado.level_up` e `resultado.evolved_into` dizem se você precisa mostrar uma animação.

Para um Pokémon da equipe, durante o jogo, prefira `use_on_party`: faz as mesmas coisas e também executa os eventos (`item_used`, `level_up`, `evolution`).

```python
resultado = game.item_service.use_on_party(player, "rare_candy", 0)
```

**TM e HM só para quem pode:** uma TM ou HM só pode ser usada em um Pokémon se a espécie dele listar o golpe em `machines` (veja [O seu conteúdo](09-your-content.md#espécies)). Verifique antes com `pokemon.can_learn_by_machine("thunderbolt")` ou com `item_service.can_use`: ele responde `false` se a espécie não pode aprendê-lo, se já o conhece ou se não há espaço e você não escolheu um golpe a esquecer.

Alguns itens exigem que se escolha um golpe (Éter, PP Up, uma TM em um Pokémon com quatro golpes):

```python
escolha = pokelib.ItemUseContext()
escolha.move_slot = 1  # qual golpe recarregar
escolha.replace_move_slot = 3  # qual golpe esquecer
game.item_service.use_from_bag(player.bag, "ether", pokemon, escolha)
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

```python
pokemon.set_held_item("leftovers")  # Restos
pokemon.set_held_item("")  # tirar
```

Agem sozinhos em batalha: berries que são comidas na hora certa, Restos, Carvão, Choice Band, Life Orb, Focus Sash, Exp. Share e assim por diante. Mover um item entre a mochila e o Pokémon é tarefa do seu menu (`remove` e depois `set_held_item`).

Comprar e vender: [lojas](11-places-and-people.md#lojas).

Exemplo: `item_service_example`.

A seguir: [6. Batalhas](06-battles.md)
