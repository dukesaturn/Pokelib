# 2. Eventos: as regras do jogo

[Italiano](../../../../it/porting/python/guide/02-events.md) · [English](../../../../en/porting/python/guide/02-events.md) · [Français](../../../../fr/porting/python/guide/02-events.md) · [Español](../../../../es/porting/python/guide/02-events.md) · [Deutsch](../../../../de/porting/python/guide/02-events.md) · [日本語](../../../../ja/porting/python/guide/02-events.md) · [简体中文](../../../../zh/porting/python/guide/02-events.md) · [Referência dos eventos](../reference/07-events.md)

Um evento é uma pequena classe que diz **o que acontece em um certo momento**: quando você vence, quando compra, quando entra em um mapa. A biblioteca registra 46 já prontos. Você pode substituí-los, estendê-los ou somar os seus.

É o principal modo de deixar o jogo com a sua cara sem mexer na biblioteca.

## Como funciona

```mermaid
flowchart LR
    tu["O seu jogo: shops.buy"] --> servizio["O serviço verifica se pode"]
    servizio --> evento["Evento shop_bought"]
    evento --> effetto["Dinheiro e itens se movem"]
```

O serviço verifica. O evento age. Se você muda o evento, muda a regra.

## O seu primeiro evento

Três passos: escreva a classe, registre-a na inicialização, deixe que dispare.

```python
import pokelib


class DerrotaSuave(pokelib.GameEvent):
    def id(self):
        return "defeat"

    def run(self, context):
        context.player.heal_all()
```

```python
game.events.replace(DerrotaSuave())
```

A partir de agora, perder não custa dinheiro e não muda você de lugar.

| Método | Quando usar |
|---|---|
| `replace` | para um id que já existe (todos os padrão) |
| `add` | para um id novo, seu. Erro se já existir |
| `run(player, id, assunto)` | para disparar à mão. Erro se o id não existir |

Registre os seus eventos **logo depois de `create_game_context`**, antes de `new_game` e de carregar uma partida.

## O que chega em `run`

| Campo | O que é |
|---|---|
| `c.game` | todos os serviços |
| `c.player` | o jogador |
| `c.subject` | do que se trata: espécie, item, mapa, treinador |
| `c.index` | a posição na equipe, quando necessário |
| `c.amount` | uma quantidade, por exemplo quantos você comprou |

## Acrescentar sem perder a regra básica

`replace` joga fora a regra padrão. Para mantê-la, chame-a a partir do seu evento:

```python
class MusicaDeMapa(pokelib.GameEvent):
    def __init__(self):
        self.base = pokelib.StandardEvent("map_enter")

    def id(self):
        return "map_enter"

    def run(self, context):
        self.base.run(context)
        print("música de", context.subject)
```

```python
game.events.replace(MusicaDeMapa())
```

Cada id tem **um único evento**. Se você quer duas reações, coloque-as na mesma classe.

## Dar ao seu evento o que ele precisa

O seu evento é um objeto seu: passe no `__init__` dele o seu sistema de áudio, os menus, o que quiser.

```python
class Sons:
    def tocar(self, name):
        print("som", name)


class FanfarraInsignia(pokelib.GameEvent):
    def __init__(self, sons):
        self.suoni = sons
        self.base = pokelib.StandardEvent("badge_earned")

    def id(self):
        return "badge_earned"

    def run(self, context):
        self.base.run(context)
        self.suoni.suona("insignia_" + context.subject)
```

```python
sons = Sons()
game.events.replace(FanfarraInsignia(sons))
```

`sons` precisa viver tanto quanto `game`.

## Quais momentos existem

Cada id também está disponível como regra padrão: `pokelib.StandardEvent("shop_bought")` a constrói e o `run(context)` dela faz o que a biblioteca faz. Vale para todos.

### Os que contêm uma regra

Se você os substituir, **é você quem precisa fazer aquela coisa**.

| Id | Dispara quando | Regra padrão |
|---|---|---|
| `new_game` | `new_game` | equipamento inicial de `newgame.json` |
| `defeat` | `defeat.resolve` | tira dinheiro, cura, leva você de volta |
| `victory` | você vence um treinador | evoluções, flag, insígnia |
| `wild_victory`, `caught`, `fled` | termina uma batalha selvagem | evoluções |
| `level_up` | sobe um nível | amizade a mais |
| `pokemon_fainted` | um dos seus é nocauteado | amizade -1 |
| `evolution` | uma evolução | Pokédex |
| `step_taken` | um passo | creche e ovos |
| `egg_hatched` | um ovo choca | Pokédex, amizade 120 |
| `shop_bought`, `shop_sold` | `shops.buy`, `sell` | dinheiro e itens se movem |
| `center_healed` | `center.heal` | cura e lembra o Centro |
| `pc_deposit`, `pc_withdraw` | `center.deposit`, `withdraw` | move o Pokémon |
| `quest_started`, `quest_completed` | `quests` | inicia, premia e encerra |
| `pokemon_received`, `trade_completed` | presentes e trocas | Pokédex |
| `starter_chosen` | `gifts.choose_starter` | flag `has_starter` |
| `map_enter` | você chega a um mapa | mapa visitado, útil para o Voo |
| `building_enter`, `building_exit`, `fly_to` | prédios e Voo | vira o jogador; `fly_to` também o leva até o destino |
| `game_loaded` | você carrega uma partida | se o mapa não existir mais, você volta ao início |
| `item_found` | você pega um item do chão | guarda na mochila ou, se estiver cheia, no PC |
| `badge_earned` | insígnia nova | aumenta a obediência (o nível vem do líder de ginásio) |
| `pc_opened` | `center.open_pc` | abre o PC no box que tem espaço |
| `heal_party`, `hall_of_fame` | você os coloca em um mapa | cura; prêmios da Liga |

### Os prontos para preencher

Por padrão não fazem nada. São os lugares para textos, sons, cenas e objetivos, e podem ser [observados](#observar-os-eventos-a-partir-do-jogo).

| Id | Dispara quando |
|---|---|
| `map_exit` | você sai de um mapa |
| `talk` | você fala com alguém |
| `status_applied`, `status_cured` | um Pokémon seu ganha ou perde um status em batalha (`subject` é o id do status) |
| `shiny_found` | aparece um shiny |
| `trainer_challenged` | começa um desafio |
| `game_won` | Liga vencida |
| `level_cap_reached`, `move_learn_requested` | nível máximo, golpe em espera |
| `friendship_changed`, `item_used` | amizade, item usado |
| `field_move_used` | Surf e semelhantes |
| `time_of_day_changed` | muda o período do dia |
| `story_flag_set`, `game_saved` | flag nova, salvamento |

## Observar os eventos a partir do jogo

Os eventos vazios também podem ser observados: o jogo se inscreve e recebe uma notificação **depois** de cada evento, qualquer que seja, com id, `subject`, `index` e `amount`.

```python
def on_notice(notice, player):
    if notice.id == "badge_earned":
        show_badge(notice.subject)

    if notice.id == "map_enter":
        change_music(notice.subject)


handle = game.events.add_observer(on_notice)
```

`remove_observer(handle)` a remove. A função roda na thread que disparou o evento: com `battle_sessions`, os eventos da batalha partem da thread da batalha, então enfileire as mensagens em vez de desenhar ali.

## Por que o meu evento não dispara?

Os eventos partem dos **serviços**. Chamando os modelos ou os níveis baixos, você os pula.

| Se você chama | Não dispara | Chame em vez disso |
|---|---|---|
| `pokemon.evolve_to` | `evolution` | `evolutions.evolve` |
| `pokemon.change_friendship` | `friendship_changed` | `friendship.change` |
| `player.receive_pokemon` | `pokemon_received` | `gifts.give` |
| `player.deposit_to_pc` | `pc_deposit` | `center.deposit` |
| `player.set_flag` | `story_flag_set` | `story.set` |
| `world.move` | `step_taken`, `map_enter` | `exploration.step` |
| `item_service.use_from_bag` | `item_used` | `item_service.use_on_party` |
| `battle_engine.run` contra selvagens | `wild_victory`, `caught`, `fled` | acrescente `exploration.finish_wild` |
| `save_service.save` | `game_saved` | `save_service.save_game` |

Com `battle_sessions` a batalha roda em outra thread, e o mesmo vale para os eventos disparados durante a batalha.

## Eventos no mapa

São eventos com um id seu, escrito no arquivo do mapa: uma placa, um encontro de história, o inicial. Veja [Pessoas, lugares e história](11-places-and-people.md#eventos).

## Os outros dois “eventos”

| Nome | O que é | Onde |
|---|---|---|
| `BattleEvent` | uma mensagem da batalha (“usou Brasa”) a mostrar | [Batalhas](06-battles.md#mostrar-os-eventos) |
| `DescriptiveEvent` | uma cena com o mundo parado (introdução, cerimônia) | [Cenas](11-places-and-people.md#cenas-que-param-o-mundo) |

## Mudar o resto

Os eventos cobrem as regras. Para todo o resto:

| Quero mudar | Como |
|---|---|
| números, espécies, mapas, textos | os [dados JSON](09-your-content.md) |
| as escolhas em batalha | o seu `BattleController` |
| a IA adversária | `battle_ais.add`, [aqui](06-battles.md#o-adversário-a-ia) |
| quando uma ação é permitida | uma classe sua que guarda o serviço, verifica antes e depois o chama |

Os serviços não podem ser substituídos dentro da biblioteca: `create_game_context` os cria por conta própria.

A seguir: [3. Pokémon](03-pokemon.md)
