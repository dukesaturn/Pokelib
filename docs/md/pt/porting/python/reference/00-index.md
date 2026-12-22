# 0. Referência

[← Índice da documentação](../00-index.md)

O [guia](../00-index.md#o-guia) explica como se constrói um jogo. A referência diz, para cada peça: o que expõe, o que você pode fazer com ela e se pode substituí-la.

| # | Página | Contém |
|---|---|---|
| 1 | [Contexto, dados, textos e salvamentos](01-context-data.md) | `GameContext`, `data`, `localization`, `random`, `save_service`, `save_slots()` |
| 2 | [Pokémon e treinadores](02-pokemon-trainers.md) | fábricas, evoluções, amizade, presentes, itens, creche, trocas |
| 3 | [Batalha](03-battle.md) | motor, controller, observer, IA, sessões |
| 4 | [Mundo](04-world.md) | movimento, exploração, encontros, interações, relógio |
| 5 | [História e lugares](05-story-places.md) | flags, missões, eventos, cenas, lojas, Centro, derrota, treinadores no mapa |
| 6 | [Modelos](06-models.md) | `Pokemon`, `Player`, `Bag`, `GameState`, dados de jogo, batalha, mundo |
| 7 | [Eventos](07-events.md) | eventos padrão, eventos de batalha, cenas |

## Busque por nome

| Nome | Página |
|---|---|
| [`BattleAI`](03-battle.md#battleai) | 3. Batalha |
| [`BattleAIRegistry`](03-battle.md#battleairegistry-battle_ais) | 3. Batalha |
| [`BattleController`](03-battle.md#battlecontroller) | 3. Batalha |
| [`BattleEngine`](03-battle.md#battleengine-battle_engine) | 3. Batalha |
| [`BattleObserver`](03-battle.md#battleobserver) | 3. Batalha |
| [`BattleSessionService`](03-battle.md#battlesessionservice-battle_sessions) | 3. Batalha |
| [`BreedingService`](02-pokemon-trainers.md#breedingservice-breeding) | 2. Pokémon e treinadores |
| [`CenterService`](05-story-places.md#centerservice-center) | 5. História e lugares |
| [`ClockService`](04-world.md#clockservice-clock) | 4. Mundo |
| [`DataRepository`](01-context-data.md#datarepository-data) | 1. Contexto, dados, textos e salvamentos |
| [`DefeatService`](05-story-places.md#defeatservice-defeat) | 5. História e lugares |
| [`DescriptiveEventService`](05-story-places.md#descriptiveeventservice-descriptive_events) | 5. História e lugares |
| [`EncounterService`](04-world.md#encounterservice-encounters) | 4. Mundo |
| [`EventService`](05-story-places.md#eventservice-events) | 5. História e lugares |
| [`EvolutionService`](02-pokemon-trainers.md#evolutionservice-evolutions) | 2. Pokémon e treinadores |
| [`ExplorationService`](04-world.md#explorationservice-exploration) | 4. Mundo |
| [`FriendshipService`](02-pokemon-trainers.md#friendshipservice-friendship) | 2. Pokémon e treinadores |
| [`GameContext`](01-context-data.md#gamecontext) | 1. Contexto, dados, textos e salvamentos |
| [`GameEvent`](07-events.md#gameevent) | 7. Eventos |
| [`GameState`](06-models.md#gamestate) | 6. Modelos |
| [`GiftService`](02-pokemon-trainers.md#giftservice-gifts) | 2. Pokémon e treinadores |
| [`LocalizationService`](01-context-data.md#localizationservice-localization) | 1. Contexto, dados, textos e salvamentos |
| [`InteractionService`](04-world.md#interactionservice-interactions) | 4. Mundo |
| [`ObedienceService`](02-pokemon-trainers.md#obedienceservice-obedience) | 2. Pokémon e treinadores |
| [`PokedexService`](02-pokemon-trainers.md#pokedexservice-pokedex) | 2. Pokémon e treinadores |
| [`Pokemon`](06-models.md#pokemon) | 6. Modelos |
| [`PokemonFactory`](02-pokemon-trainers.md#pokemonfactory-pokemon_factory) | 2. Pokémon e treinadores |
| [`PokemonTradeService`](02-pokemon-trainers.md#pokemontradeservice-pokemon_trade) | 2. Pokémon e treinadores |
| [`QuestService`](05-story-places.md#questservice-quests) | 5. História e lugares |
| [`Random`](01-context-data.md#random-random) | 1. Contexto, dados, textos e salvamentos |
| [`SaveService`](01-context-data.md#saveservice-save_service) | 1. Contexto, dados, textos e salvamentos |
| [`SaveSlotService`](01-context-data.md#saveslotservice-save_slotspasta) | 1. Contexto, dados, textos e salvamentos |
| [`ShopService`](05-story-places.md#shopservice-shops) | 5. História e lugares |
| [`StatusEffect`](03-battle.md#statuseffect) | 3. Batalha |
| [`StatusRegistry`](03-battle.md#statusregistry-status_effects) | 3. Batalha |
| [`StoryService`](05-story-places.md#storyservice-story) | 5. História e lugares |
| [`ItemService`](02-pokemon-trainers.md#itemservice-item_service) | 2. Pokémon e treinadores |
| [`TimeOfDayService`](04-world.md#timeofdayservice-time_of_day) | 4. Mundo |
| [`TrainerEncounterService`](05-story-places.md#trainerencounterservice-trainer_encounters) | 5. História e lugares |
| [`TrainerFactory`](02-pokemon-trainers.md#trainerfactory-trainer_factory) | 2. Pokémon e treinadores |
| [`WorldService`](04-world.md#worldservice-world) | 4. Mundo |

## O que você pode substituir

O Pokélib **não tem um contêiner de DI**. `create_game_context()` cria os serviços e os conecta entre si, e de fora você não pode passar os seus. Mas pode mudar o comportamento destas formas:

| Forma | O que muda | A biblioteca usa o seu código? |
|---|---|---|
| **Injeção**: você passa o seu objeto a um método | `BattleController`, `BattleObserver`, `BattleFight` | sim |
| **Registro**: você registra o seu objeto com um nome | `BattleAI`, `GameEvent`, `DescriptiveEvent` | sim |
| **Eventos**: substitui a regra de uma ação (comprar, curar, premiar...) | [quase toda ação](07-events.md) | sim |
| **Dados**: muda os arquivos JSON | espécies, golpes, mapas, regras numéricas, textos | sim |
| **Envoltório**: envolve um serviço em uma classe sua | qualquer interface de serviço | não, só o seu jogo |

### Entidade por entidade

| Entidade | Substituível? | Como |
|---|---|---|
| `BattleController` | sim | você o passa a `battle_engine.run` ou `trainer_encounters.challenge` |
| `BattleObserver` | sim | como acima |
| `BattleAI` | sim, inclusive as padrão | `battle_ais.add(id, fabrica)` |
| `GameEvent` | sim, inclusive os padrão | `events.add` ou `events.replace` |
| `DescriptiveEvent` | só adicionar | `descriptive_events.add` |
| `DataRepository` | não | mude os JSONs |
| `LocalizationService` | não | mude os JSONs em `locales/` |
| `Random` | não | você só fixa a seed |
| todos os outros serviços | não | eventos, dados ou envoltório |
| modelos (`Pokemon`, `Player`, ...) | não | quem os cria é a biblioteca; acrescente os seus dados com flags e `settings` |

Muitos serviços apenas verificam se a ação é permitida e depois deixam a regra a um evento. Substituir esse evento é a forma mais forte de mudar um serviço. Cada ficha indica isso.

## As opções de inicialização

```python
game = pokelib.create_game_context(
    data_override_directory="meu_jogo/data",
    language="it",
    random_seed=42,
)
```

| Campo | Se faltar |
|---|---|
| `data_override_directory` | usam-se só os dados incluídos na biblioteca |
| `language` | `"en"` |
| `random_seed` | partida sempre diferente |

Os seus arquivos cobrem os incluídos **um por um**. Você pode manter só os que altera.

## O envoltório

Serve quando você quer acrescentar uma regra sua na frente de um serviço. Escreva uma classe com a mesma interface, que delega ao original:

```python
class GuardarMasterBall:
    def __init__(self, inner):
        self.inner = inner

    def __getattr__(self, name):
        return getattr(self.inner, name)

    def can_sell(self, player, item_id, quantity):
        if item_id == "master_ball":
            return pokelib.TradeResult.NOT_SELLABLE

        return self.inner.can_sell(player, item_id, quantity)

    def sell(self, player, item_id, quantity):
        if item_id == "master_ball":
            return pokelib.TradeResult.NOT_SELLABLE

        return self.inner.sell(player, item_id, quantity)
```

O seu jogo usa o envoltório no lugar do serviço:

```python
shops = GuardarMasterBall(game.shops)

shops.sell(player, "master_ball", 1)
```

Três coisas para saber:

- `game.shops` continua retornando o original. Passe o envoltório às suas classes, por exemplo no construtor.
- Os serviços da biblioteca que se usam entre si ignoram o envoltório. Cada ficha tem a linha **Usado pela biblioteca por**: se não estiver vazia, o seu código não chega lá.
- Dentro de um evento, `context.game` é o contexto original. Se precisar do envoltório, passe-o ao construtor do evento.

Se você precisa que a biblioteca use um serviço seu internamente, hoje é preciso modificar `src/impl/GameContext.cpp`.
