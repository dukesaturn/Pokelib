# 0. Referência

[← Índice da documentação](../00-index.md)

O [guia](../00-index.md#o-guia) explica como se constrói um jogo. A referência diz, para cada peça: o que expõe, o que você pode fazer com ela e se pode substituí-la.

| # | Página | Contém |
|---|---|---|
| 1 | [Contexto, dados, textos e salvamentos](01-context-data.md) | `IGameContext`, `data()`, `localization()`, `random()`, `saveService()`, `saveSlots()` |
| 2 | [Pokémon e treinadores](02-pokemon-trainers.md) | fábricas, evoluções, amizade, presentes, itens, creche, trocas |
| 3 | [Batalha](03-battle.md) | motor, controller, observer, IA, sessões |
| 4 | [Mundo](04-world.md) | movimento, exploração, encontros, interações, relógio |
| 5 | [História e lugares](05-story-places.md) | flags, missões, eventos, cenas, lojas, Centro, derrota, treinadores no mapa |
| 6 | [Modelos](06-models.md) | `Pokemon`, `Player`, `Bag`, `GameState`, dados de jogo, batalha, mundo |
| 7 | [Eventos](07-events.md) | eventos padrão, eventos de batalha, cenas |

## Busque por nome

| Nome | Página |
|---|---|
| [`IBattleAI`](03-battle.md#ibattleai) | 3. Batalha |
| [`IBattleAIRegistry`](03-battle.md#ibattleairegistry-battleais) | 3. Batalha |
| [`IBattleController`](03-battle.md#ibattlecontroller) | 3. Batalha |
| [`IBattleEngine`](03-battle.md#ibattleengine-battleengine) | 3. Batalha |
| [`IBattleObserver`](03-battle.md#ibattleobserver) | 3. Batalha |
| [`IBattleSessionService`](03-battle.md#ibattlesessionservice-battlesessions) | 3. Batalha |
| [`IBreedingService`](02-pokemon-trainers.md#ibreedingservice-breeding) | 2. Pokémon e treinadores |
| [`ICenterService`](05-story-places.md#icenterservice-center) | 5. História e lugares |
| [`IClockService`](04-world.md#iclockservice-clock) | 4. Mundo |
| [`IDataRepository`](01-context-data.md#idatarepository-data) | 1. Contexto, dados, textos e salvamentos |
| [`IDefeatService`](05-story-places.md#idefeatservice-defeat) | 5. História e lugares |
| [`IDescriptiveEventService`](05-story-places.md#idescriptiveeventservice-descriptiveevents) | 5. História e lugares |
| [`IEncounterService`](04-world.md#iencounterservice-encounters) | 4. Mundo |
| [`IEventService`](05-story-places.md#ieventservice-events) | 5. História e lugares |
| [`IEvolutionService`](02-pokemon-trainers.md#ievolutionservice-evolutions) | 2. Pokémon e treinadores |
| [`IExplorationService`](04-world.md#iexplorationservice-exploration) | 4. Mundo |
| [`IFriendshipService`](02-pokemon-trainers.md#ifriendshipservice-friendship) | 2. Pokémon e treinadores |
| [`IGameContext`](01-context-data.md#igamecontext) | 1. Contexto, dados, textos e salvamentos |
| [`IGameEvent`](07-events.md#igameevent) | 7. Eventos |
| [`GameState`](06-models.md#gamestate) | 6. Modelos |
| [`IGiftService`](02-pokemon-trainers.md#igiftservice-gifts) | 2. Pokémon e treinadores |
| [`ILocalizationService`](01-context-data.md#ilocalizationservice-localization) | 1. Contexto, dados, textos e salvamentos |
| [`IInteractionService`](04-world.md#iinteractionservice-interactions) | 4. Mundo |
| [`IObedienceService`](02-pokemon-trainers.md#iobedienceservice-obedience) | 2. Pokémon e treinadores |
| [`IPokedexService`](02-pokemon-trainers.md#ipokedexservice-pokedex) | 2. Pokémon e treinadores |
| [`Pokemon`](06-models.md#pokemon) | 6. Modelos |
| [`IPokemonFactory`](02-pokemon-trainers.md#ipokemonfactory-pokemonfactory) | 2. Pokémon e treinadores |
| [`IPokemonTradeService`](02-pokemon-trainers.md#ipokemontradeservice-pokemontrade) | 2. Pokémon e treinadores |
| [`IQuestService`](05-story-places.md#iquestservice-quests) | 5. História e lugares |
| [`IRandom`](01-context-data.md#irandom-random) | 1. Contexto, dados, textos e salvamentos |
| [`ISaveService`](01-context-data.md#isaveservice-saveservice) | 1. Contexto, dados, textos e salvamentos |
| [`ISaveSlotService`](01-context-data.md#isaveslotservice-saveslotspasta) | 1. Contexto, dados, textos e salvamentos |
| [`IShopService`](05-story-places.md#ishopservice-shops) | 5. História e lugares |
| [`IStatusEffect`](03-battle.md#istatuseffect) | 3. Batalha |
| [`IStatusRegistry`](03-battle.md#istatusregistry-statuseffects) | 3. Batalha |
| [`IStoryService`](05-story-places.md#istoryservice-story) | 5. História e lugares |
| [`IItemService`](02-pokemon-trainers.md#iitemservice-itemservice) | 2. Pokémon e treinadores |
| [`ITimeOfDayService`](04-world.md#itimeofdayservice-timeofday) | 4. Mundo |
| [`ITrainerEncounterService`](05-story-places.md#itrainerencounterservice-trainerencounters) | 5. História e lugares |
| [`ITrainerFactory`](02-pokemon-trainers.md#itrainerfactory-trainerfactory) | 2. Pokémon e treinadores |
| [`IWorldService`](04-world.md#iworldservice-world) | 4. Mundo |

## O que você pode substituir

O Pokélib **não tem um contêiner de DI**. `createGameContext()` cria os serviços e os conecta entre si, e de fora você não pode passar os seus. Mas pode mudar o comportamento destas formas:

| Forma | O que muda | A biblioteca usa o seu código? |
|---|---|---|
| **Injeção**: você passa o seu objeto a um método | `IBattleController`, `IBattleObserver`, `BattleFight` | sim |
| **Registro**: você registra o seu objeto com um nome | `IBattleAI`, `IGameEvent`, `IDescriptiveEvent` | sim |
| **Eventos**: substitui a regra de uma ação (comprar, curar, premiar...) | [quase toda ação](07-events.md) | sim |
| **Dados**: muda os arquivos JSON | espécies, golpes, mapas, regras numéricas, textos | sim |
| **Envoltório**: envolve um serviço em uma classe sua | qualquer interface de serviço | não, só o seu jogo |

### Entidade por entidade

| Entidade | Substituível? | Como |
|---|---|---|
| `IBattleController` | sim | você o passa a `battleEngine().run` ou `trainerEncounters().challenge` |
| `IBattleObserver` | sim | como acima |
| `IBattleAI` | sim, inclusive as padrão | `battleAis().add(id, fabrica)` |
| `IGameEvent` | sim, inclusive os padrão | `events().add` ou `events().replace` |
| `IDescriptiveEvent` | só adicionar | `descriptiveEvents().add` |
| `IDataRepository` | não | mude os JSONs |
| `ILocalizationService` | não | mude os JSONs em `locales/` |
| `IRandom` | não | você só fixa a seed |
| todos os outros serviços | não | eventos, dados ou envoltório |
| modelos (`Pokemon`, `Player`, ...) | não | quem os cria é a biblioteca; acrescente os seus dados com flags e `settings` |

Muitos serviços apenas verificam se a ação é permitida e depois deixam a regra a um evento. Substituir esse evento é a forma mais forte de mudar um serviço. Cada ficha indica isso.

## As opções de inicialização

```cpp
GameOptions options;
options.dataOverrideDirectory = "meu_jogo/data";
options.language = "it";
options.randomSeed = 42;
auto game = createGameContext(options);
```

| Campo | Se faltar |
|---|---|
| `dataOverrideDirectory` | usam-se só os dados incluídos na biblioteca |
| `language` | `"en"` |
| `randomSeed` | partida sempre diferente |

Os seus arquivos cobrem os incluídos **um por um**. Você pode manter só os que altera.

## O envoltório

Serve quando você quer acrescentar uma regra sua na frente de um serviço. Escreva uma classe com a mesma interface, que delega ao original:

```cpp
class GuardarMasterBall final : public IShopService {
public:
    explicit GuardarMasterBall(IShopService& inner) : inner_(inner) {}

    OptionalRef<const ShopData> shopHere(const Player& player) const override {
        return inner_.shopHere(player);
    }

    int sellPrice(std::string_view itemId) const override {
        return inner_.sellPrice(itemId);
    }

    TradeResult canBuy(const Player& player, std::string_view itemId,
                       int quantity) const override {
        return inner_.canBuy(player, itemId, quantity);
    }

    TradeResult buy(Player& player, std::string_view itemId, int quantity) const override {
        return inner_.buy(player, itemId, quantity);
    }

    TradeResult canSell(const Player& player, std::string_view itemId,
                        int quantity) const override {
        return itemId == "master_ball" ? TradeResult::NotSellable
                                       : inner_.canSell(player, itemId, quantity);
    }

    TradeResult sell(Player& player, std::string_view itemId, int quantity) const override {
        return itemId == "master_ball" ? TradeResult::NotSellable
                                       : inner_.sell(player, itemId, quantity);
    }

private:
    IShopService& inner_;
};
```

O seu jogo usa o envoltório no lugar do serviço:

```cpp
GuardarMasterBall shops(game.shops());
shops.sell(player, "master_ball", 1);
```

Três coisas para saber:

- `game.shops()` continua retornando o original. Passe o envoltório às suas classes, por exemplo no construtor.
- Os serviços da biblioteca que se usam entre si ignoram o envoltório. Cada ficha tem a linha **Usado pela biblioteca por**: se não estiver vazia, o seu código não chega lá.
- Dentro de um evento, `context.game` é o contexto original. Se precisar do envoltório, passe-o ao construtor do evento.

Se você precisa que a biblioteca use um serviço seu internamente, hoje é preciso modificar `src/impl/GameContext.cpp`.
