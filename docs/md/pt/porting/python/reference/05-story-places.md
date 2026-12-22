# 5. História e lugares

[← Referência](00-index.md)

Capítulo do guia: [Pessoas, lugares e história](../guide/11-places-and-people.md).

**Nesta página**

| Item | Para que serve |
|---|---|
| [StoryService: `story`](#storyservice-story) | As flags da história |
| [QuestService: `quests`](#questservice-quests) | Missões e prêmios |
| [EventService: `events`](#eventservice-events) | Registra, substitui e executa eventos |
| [DescriptiveEventService: `descriptive_events`](#descriptiveeventservice-descriptive_events) | Cenas que param o mundo |
| [ShopService: `shops`](#shopservice-shops) | Comprar e vender |
| [CenterService: `center`](#centerservice-center) | Centro Pokémon e PC |
| [DefeatService: `defeat`](#defeatservice-defeat) | O que acontece se você perde |
| [TrainerEncounterService: `trainer_encounters`](#trainerencounterservice-trainer_encounters) | Os treinadores no mapa |

## StoryService: `story`

### Métodos

| Método | Faz |
|---|---|
| `has`, `set`, `clear` | uma flag |
| `satisfied(player, requisitos)` | todos verdadeiros; `!flag` significa “ainda não” |
| `defeated_flag(idTreinador)` | o nome da flag de vitória |

`set` e `clear` aceitam apenas flags declaradas em `config/world.json`. Uma flag nova executa `story_flag_set`.

### Exemplo

```python
if not game.story.satisfied(player, {"!hall_of_fame"}):
    "Você é o campeão\n"
```

### O que você pode fazer com ele

Caminhos bloqueados, portas fechadas, diálogos que mudam.

### Substituir

Não.

### Usado pela biblioteca por

Mundo, interações, eventos, missões, treinadores.

## QuestService: `quests`

### Métodos

| Método | Faz |
|---|---|
| `status(player, id)` | `Unavailable`, `Available`, `Active`, `Completable`, `Completed` |
| `objectives(player, id)` | os objetivos e se foram cumpridos |
| `start`, `complete` | à mão: verificam, depois disparam o evento |
| `mark_started`, `grant_rewards` | ações puras, usadas pelos eventos `quest_started` e `quest_completed`: marcam a missão e entregam os prêmios (dinheiro, itens, flags) |
| `available`, `active`, `completed` | listas |
| `advance(player)` | inicia e completa tudo o que for possível |

Executa `quest_started` e `quest_completed`. Um prêmio que não cabe na mochila vai para `not_given`.

### Exemplo

```python
progress = game.quests.advance(player)

for quest_id in game.quests.active(player):
    for objective in game.quests.objectives(player, quest_id):
        mark = "[x] " if objective.done else "[ ] "

        print(mark + game.localization.text(objective.text_key))
```

### O que você pode fazer com ele

Diário de missões, notificações. Sem `advance`, você pode fazer um NPC entregá-las para aceitar à mão.

### Substituir

As missões ficam em `quests/*.json`. `complete` verifica se pode; os prêmios quem entrega é o evento `quest_completed`: substitua-o para prêmios diferentes. Se você o substituir e quiser manter os prêmios padrão, chame `quests.grant_rewards(player, id)`: entrega os prêmios e define a flag `quest:<id>:completed`.

### Usado pela biblioteca por

Ninguém. Um envoltório basta.

## EventService: `events`

### Métodos

| Método | Faz |
|---|---|
| `add(evento)` | registra; erro se o id já existir |
| `replace(evento)` | registra ou substitui |
| `has`, `missing()` | `missing` lista os eventos usados pelos mapas e não registrados |
| `run(player, id, assunto, indice)` ou `run(player, id, EventPayload)` | executa; erro se o id não existir |
| `on_step`, `on_interact` | qual evento de mapa dispara |
| `has_run`, `text_key` | se já aconteceu, e a chave do texto |
| `add_observer(funcao)`, `remove_observer(inscricao)` | escuta **todo** evento, inclusive os vazios. A função recebe um `EventNotice` (`id`, `subject`, `index`, `amount`) e o jogador, **depois** que o evento fez a sua parte. Roda na thread que disparou o evento |

### Substituir

**Substituir um evento:** `replace`. Veja [eventos](07-events.md).

```python
for id in game.events.missing():
    print(f"Falta o evento {id}")
```

### Usado pela biblioteca por

Quase todos os serviços. O serviço não se substitui, os eventos individuais sim.

## DescriptiveEventService: `descriptive_events`

Cenas que param o mundo, em dois tempos.

### Métodos

| Método | Faz |
|---|---|
| `add(cena)` | registra; não pode ser substituída |
| `start(player, id)` | chama `prepare` |
| `execute(player)` | chama `run` e depois `finish` |
| `then(id)`, `has_next`, `start_next` | cadeia de cenas |
| `cancel()` | cancela tudo |
| `active`, `phase`, `frozen`, `has_run` | estado |

### Exemplo

```python
class Introducao(pokelib.DescriptiveEvent):
    def id(self):
        return "intro"

    def run(self, context):
        context.player.add_money(100)
```

```python
game.descriptive_events.add(Introducao())
game.descriptive_events.start(player, "intro")
game.descriptive_events.execute(player)
```

Entre `start` e `execute` o mundo está parado: mostre a cena com calma.

### Usado pela biblioteca por

`world`, para bloquear o movimento.

## ShopService: `shops`

### Métodos

| Método | Faz |
|---|---|
| `shop_here(player)` | a loja do prédio em que você está |
| `sell_price(item)` | preço de venda |
| `can_buy`, `buy`, `can_sell`, `sell` | retornam um `TradeResult` |
| `settle_purchase`, `settle_sale` | ações puras: movem dinheiro e itens, sem verificações nem eventos |

`buy` e `sell` verificam, e a troca de dinheiro e itens quem faz são os eventos `shop_bought` e `shop_sold`, que chamam `settle_purchase` e `settle_sale`. Assim, um evento seu pode fazer “o trabalho padrão e depois mais” chamando exatamente essas funções.

### Exemplo

```python
shop = game.shops.shop_here(player)

if shop:
    for entry in shop.stock:
        print(entry.item_id, entry.price)

if game.shops.buy(player, "potion", 3) == pokelib.TradeResult.NOT_ENOUGH_MONEY:
    print("Not enough money")
```

### Substituir

Mercadoria e preços em `shops/*.json`, porcentagem de venda em `config/world.json`. A troca se muda substituindo `shop_bought` e `shop_sold`. Para proibir uma ação, use o [envoltório](00-index.md#o-envoltório).

Por exemplo, metade do preço com uma flag salva:

```python
class Desconto(pokelib.GameEvent):
    def id(self):
        return "shop_bought"

    def run(self, context):
        shop = context.game.shops.shop_here(context.player)

        if not shop:
            return

        for entry in shop.stock:
            if entry.item_id == context.subject:
                price = entry.price * context.amount

                if context.player.has_flag("sale"):
                    price //= 2

                context.player.spend_money(price)
                context.player.bag.add(context.subject, context.amount)
```

```python
game.events.replace(Desconto())
player.set_flag("sale")
```

### Usado pela biblioteca por

Ninguém. Um envoltório basta.

## CenterService: `center`

Tem **três níveis** de métodos, como todo serviço ([explicação](../guide/00-concepts.md#3-os-serviços-dois-níveis)).

### Métodos

| Nível | Métodos | Fazem |
|---|---|---|
| verificações | `can_heal`, `can_use_pc` | dizem se você está em um prédio com esse serviço |
| pontos de entrada | `heal`, `open_pc`, `deposit`, `withdraw` | verificam e **disparam o evento** |
| ações puras | `restore`, `store`, `fetch`, `open_storage`, `select_box` | agem, sem verificações nem eventos |
| leituras | `current_box`, `box_contents` | nenhuma alteração |
| itens | `receive_item` | coloca um item na mochila ou no PC |

| Ponto de entrada | Evento | Ação que executa |
|---|---|---|
| `heal` | `center_healed` | `restore`: cura a equipe e lembra o Centro |
| `open_pc` | `pc_opened` | `open_storage`: escolhe o box com lugar (o atual, depois o seguinte) |
| `deposit(player, indiceEquipe)` | `pc_deposit` | `store`: move o Pokémon para um box |
| `withdraw(player, box, espaco)` | `pc_withdraw` | `fetch`: move o Pokémon do box para a equipe |

`receive_item(player, item, quantidade)` retorna um `ItemDestination`: `Bag` (na mochila), `Pc` (no depósito `player.pc_items`, porque a mochila estava cheia) ou `None` (não coube em lugar nenhum). É o que o evento `item_found` faz.

Para desenhar o PC: `box_contents(player, box)` dá um `list[PcSlotView]` com `slot`, `species_id`, `nickname` e `level` de cada espaço ocupado; `current_box` diz qual box está aberto e `select_box` o troca (`IndexError` se não existir).

### Exemplo

```python
if game.center.can_heal(player):
    game.center.heal(player)
if game.center.can_use_pc(player):
    game.center.open_pc(player)
    box = game.center.current_box(player)
    for slot in game.center.box_contents(player, box):
        print(f"{slot.slot}: {slot.nickname} Lv.{slot.level}")
    game.center.withdraw(player, box, 0)
```

### Substituir

`heal`, `deposit` e `withdraw` verificam o lugar, depois o evento age. Substitua `center_healed` para uma cura paga, `pc_deposit` ou `pc_withdraw` para regras sobre o PC, `pc_opened` para escolher outro box na abertura, `item_found` para outro destino dos itens. Em `pc_withdraw`, `index` é o box e `amount` o espaço. Quais prédios curam se decide em `buildings/*.json`.

### Usado pela biblioteca por

Exploração (`view().can_heal`) e pelo evento `item_found`.

## DefeatService: `defeat`

`resolve(player, resultado)` só age se você perdeu. `handle_defeat(player)` age sempre. Ambos executam o evento `defeat` e dizem quanto você perdeu e onde está.

### Exemplo

```python
defeat = game.defeat.resolve(player, pokelib.BattleOutcome.LOST)
if defeat:
    print(defeat.money_lost)
```

### Substituir

Porcentagem, máximo e destino em `config/world.json`. Para outras regras, substitua o evento `defeat`.

### Usado pela biblioteca por

Ninguém. Um envoltório basta.

## TrainerEncounterService: `trainer_encounters`

### Métodos

| Método | Faz |
|---|---|
| `spotter(player)` | quem vê você |
| `is_active`, `defeated`, `can_challenge` | estado |
| `challenge(player, id, controller, observer)` | batalha, com `trainer_challenged` e `victory` |

### Exemplo

```python
automatic = game.battle_ais.create_controller("greedy")
id = game.trainer_encounters.spotter(player)
if id:
    game.trainer_encounters.challenge(player, id, automatic)
```

### Substituir

Posição, visão, insígnia e flags ficam no mapa. Para mudar o que acontece depois da vitória, substitua `victory`.

### Usado pela biblioteca por

Exploração e sessões de batalha.
