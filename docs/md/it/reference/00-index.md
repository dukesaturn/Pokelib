# 0. Reference

[← Indice della documentazione](../00-index.md)

La [guida](../00-index.md#la-guida) spiega come si costruisce un gioco. La reference dice, per ogni pezzo: cosa espone, cosa ci puoi fare e se puoi sostituirlo.

| # | Pagina | Contiene |
|---|---|---|
| 1 | [Contesto, dati, testi e salvataggi](01-context-data.md) | `IGameContext`, `data()`, `localization()`, `random()`, `saveService()`, `saveSlots()` |
| 2 | [Pokémon e allenatori](02-pokemon-trainers.md) | fabbriche, evoluzioni, amicizia, regali, strumenti, pensione, scambi |
| 3 | [Lotta](03-battle.md) | motore, controller, observer, IA, sessioni |
| 4 | [Mondo](04-world.md) | movimento, esplorazione, incontri, interazioni, orologio |
| 5 | [Storia e posti](05-story-places.md) | flag, quest, eventi, scene, negozi, Centro, sconfitta, allenatori sulla mappa |
| 6 | [Modelli](06-models.md) | `Pokemon`, `Player`, `Bag`, `GameState`, dati di gioco, lotta, mondo |
| 7 | [Eventi](07-events.md) | eventi standard, eventi di lotta, scene |

## Cerca per nome

| Nome | Pagina |
|---|---|
| [`IBattleAI`](03-battle.md#ibattleai) | 3. Lotta |
| [`IBattleAIRegistry`](03-battle.md#ibattleairegistry-battleais) | 3. Lotta |
| [`IBattleController`](03-battle.md#ibattlecontroller) | 3. Lotta |
| [`IBattleEngine`](03-battle.md#ibattleengine-battleengine) | 3. Lotta |
| [`IBattleObserver`](03-battle.md#ibattleobserver) | 3. Lotta |
| [`IBattleSessionService`](03-battle.md#ibattlesessionservice-battlesessions) | 3. Lotta |
| [`IBreedingService`](02-pokemon-trainers.md#ibreedingservice-breeding) | 2. Pokémon e allenatori |
| [`ICenterService`](05-story-places.md#icenterservice-center) | 5. Storia e posti |
| [`IClockService`](04-world.md#iclockservice-clock) | 4. Mondo |
| [`IDataRepository`](01-context-data.md#idatarepository-data) | 1. Contesto, dati, testi e salvataggi |
| [`IDefeatService`](05-story-places.md#idefeatservice-defeat) | 5. Storia e posti |
| [`IDescriptiveEventService`](05-story-places.md#idescriptiveeventservice-descriptiveevents) | 5. Storia e posti |
| [`IEncounterService`](04-world.md#iencounterservice-encounters) | 4. Mondo |
| [`IEventService`](05-story-places.md#ieventservice-events) | 5. Storia e posti |
| [`IEvolutionService`](02-pokemon-trainers.md#ievolutionservice-evolutions) | 2. Pokémon e allenatori |
| [`IExplorationService`](04-world.md#iexplorationservice-exploration) | 4. Mondo |
| [`IFriendshipService`](02-pokemon-trainers.md#ifriendshipservice-friendship) | 2. Pokémon e allenatori |
| [`IGameContext`](01-context-data.md#igamecontext) | 1. Contesto, dati, testi e salvataggi |
| [`IGameEvent`](07-events.md#igameevent) | 7. Eventi |
| [`GameState`](06-models.md#gamestate) | 6. Modelli |
| [`IGiftService`](02-pokemon-trainers.md#igiftservice-gifts) | 2. Pokémon e allenatori |
| [`ILocalizationService`](01-context-data.md#ilocalizationservice-localization) | 1. Contesto, dati, testi e salvataggi |
| [`IInteractionService`](04-world.md#iinteractionservice-interactions) | 4. Mondo |
| [`IObedienceService`](02-pokemon-trainers.md#iobedienceservice-obedience) | 2. Pokémon e allenatori |
| [`IPokedexService`](02-pokemon-trainers.md#ipokedexservice-pokedex) | 2. Pokémon e allenatori |
| [`Pokemon`](06-models.md#pokemon) | 6. Modelli |
| [`IPokemonFactory`](02-pokemon-trainers.md#ipokemonfactory-pokemonfactory) | 2. Pokémon e allenatori |
| [`IPokemonTradeService`](02-pokemon-trainers.md#ipokemontradeservice-pokemontrade) | 2. Pokémon e allenatori |
| [`IQuestService`](05-story-places.md#iquestservice-quests) | 5. Storia e posti |
| [`IRandom`](01-context-data.md#irandom-random) | 1. Contesto, dati, testi e salvataggi |
| [`ISaveService`](01-context-data.md#isaveservice-saveservice) | 1. Contesto, dati, testi e salvataggi |
| [`ISaveSlotService`](01-context-data.md#isaveslotservice-saveslotscartella) | 1. Contesto, dati, testi e salvataggi |
| [`IShopService`](05-story-places.md#ishopservice-shops) | 5. Storia e posti |
| [`IStatusEffect`](03-battle.md#istatuseffect) | 3. Lotta |
| [`IStatusRegistry`](03-battle.md#istatusregistry-statuseffects) | 3. Lotta |
| [`IStoryService`](05-story-places.md#istoryservice-story) | 5. Storia e posti |
| [`IItemService`](02-pokemon-trainers.md#iitemservice-itemservice) | 2. Pokémon e allenatori |
| [`ITimeOfDayService`](04-world.md#itimeofdayservice-timeofday) | 4. Mondo |
| [`ITrainerEncounterService`](05-story-places.md#itrainerencounterservice-trainerencounters) | 5. Storia e posti |
| [`ITrainerFactory`](02-pokemon-trainers.md#itrainerfactory-trainerfactory) | 2. Pokémon e allenatori |
| [`IWorldService`](04-world.md#iworldservice-world) | 4. Mondo |

## Cosa puoi sostituire

Pokélib **non ha un contenitore DI**. `createGameContext()` crea i servizi e li collega tra loro, e da fuori non puoi passargliene di tuoi. Puoi però cambiare il comportamento in questi modi:

| Modo | Cosa cambia | La libreria usa il tuo codice? |
|---|---|---|
| **Iniezione**: passi il tuo oggetto a un metodo | `IBattleController`, `IBattleObserver`, `BattleFight` | sì |
| **Registro**: registri il tuo oggetto con un nome | `IBattleAI`, `IGameEvent`, `IDescriptiveEvent` | sì |
| **Eventi**: sostituisci la regola di un'azione (comprare, curare, premiare...) | [quasi ogni azione](07-events.md) | sì |
| **Dati**: cambi i file JSON | specie, mosse, mappe, regole numeriche, testi | sì |
| **Involucro**: avvolgi un servizio in una tua classe | qualsiasi interfaccia di servizio | no, solo il tuo gioco |

### Entità per entità

| Entità | Sostituibile? | Come |
|---|---|---|
| `IBattleController` | sì | lo passi a `battleEngine().run` o `trainerEncounters().challenge` |
| `IBattleObserver` | sì | come sopra |
| `IBattleAI` | sì, anche quelle standard | `battleAis().add(id, fabbrica)` |
| `IGameEvent` | sì, anche quelli standard | `events().add` o `events().replace` |
| `IDescriptiveEvent` | solo aggiungere | `descriptiveEvents().add` |
| `IDataRepository` | no | cambi i JSON |
| `ILocalizationService` | no | cambi i JSON in `locales/` |
| `IRandom` | no | fissi solo il seme |
| tutti gli altri servizi | no | eventi, dati o involucro |
| modelli (`Pokemon`, `Player`, ...) | no | li crea la libreria; aggiungi i tuoi dati con flag e `settings` |

Molti servizi controllano soltanto che l'azione sia lecita, poi lasciano la regola a un evento. Sostituire quell'evento è il modo più forte per cambiare un servizio. Ogni scheda lo indica.

## Le opzioni di avvio

```cpp
GameOptions options;
options.dataOverrideDirectory = "my_game/data";
options.language = "it";
options.randomSeed = 42;
auto game = createGameContext(options);
```

| Campo | Se manca |
|---|---|
| `dataOverrideDirectory` | si usano solo i dati inclusi nella libreria |
| `language` | `"en"` |
| `randomSeed` | partita sempre diversa |

I tuoi file coprono quelli inclusi **uno per uno**. Puoi tenere solo quelli che cambi.

## L'involucro

Serve quando vuoi aggiungere una regola tua davanti a un servizio. Scrivi una classe con la stessa interfaccia, che delega all'originale:

```cpp
class KeepMasterBall final : public IShopService {
public:
    explicit KeepMasterBall(IShopService& inner) : inner_(inner) {}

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

Il tuo gioco usa l'involucro al posto del servizio:

```cpp
KeepMasterBall shops(game.shops());
shops.sell(player, "master_ball", 1);
```

Tre cose da sapere:

- `game.shops()` restituisce ancora l'originale. Passa l'involucro alle tue classi, per esempio nel costruttore.
- I servizi della libreria che si usano tra loro ignorano l'involucro. Ogni scheda ha la riga **Usato dalla libreria da**: se non è vuota, lì il tuo codice non arriva.
- Dentro un evento, `context.game` è il contesto originale. Se ti serve l'involucro, passalo al costruttore dell'evento.

Se ti serve che la libreria usi un tuo servizio dall'interno, oggi devi modificare `src/impl/GameContext.cpp`.
