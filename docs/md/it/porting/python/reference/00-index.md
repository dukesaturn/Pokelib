# 0. Reference

[← Indice della documentazione](../00-index.md)

La [guida](../00-index.md#la-guida) spiega come si costruisce un gioco. La reference dice, per ogni pezzo: cosa espone, cosa ci puoi fare e se puoi sostituirlo.

| # | Pagina | Contiene |
|---|---|---|
| 1 | [Contesto, dati, testi e salvataggi](01-context-data.md) | `GameContext`, `data`, `localization`, `random`, `save_service`, `save_slots()` |
| 2 | [Pokémon e allenatori](02-pokemon-trainers.md) | fabbriche, evoluzioni, amicizia, regali, strumenti, pensione, scambi |
| 3 | [Lotta](03-battle.md) | motore, controller, observer, IA, sessioni |
| 4 | [Mondo](04-world.md) | movimento, esplorazione, incontri, interazioni, orologio |
| 5 | [Storia e posti](05-story-places.md) | flag, quest, eventi, scene, negozi, Centro, sconfitta, allenatori sulla mappa |
| 6 | [Modelli](06-models.md) | `Pokemon`, `Player`, `Bag`, `GameState`, dati di gioco, lotta, mondo |
| 7 | [Eventi](07-events.md) | eventi standard, eventi di lotta, scene |

## Cerca per nome

| Nome | Pagina |
|---|---|
| [`BattleAI`](03-battle.md#battleai) | 3. Lotta |
| [`BattleAIRegistry`](03-battle.md#battleairegistry-battle_ais) | 3. Lotta |
| [`BattleController`](03-battle.md#battlecontroller) | 3. Lotta |
| [`BattleEngine`](03-battle.md#battleengine-battle_engine) | 3. Lotta |
| [`BattleObserver`](03-battle.md#battleobserver) | 3. Lotta |
| [`BattleSessionService`](03-battle.md#battlesessionservice-battle_sessions) | 3. Lotta |
| [`BreedingService`](02-pokemon-trainers.md#breedingservice-breeding) | 2. Pokémon e allenatori |
| [`CenterService`](05-story-places.md#centerservice-center) | 5. Storia e posti |
| [`ClockService`](04-world.md#clockservice-clock) | 4. Mondo |
| [`DataRepository`](01-context-data.md#datarepository-data) | 1. Contesto, dati, testi e salvataggi |
| [`DefeatService`](05-story-places.md#defeatservice-defeat) | 5. Storia e posti |
| [`DescriptiveEventService`](05-story-places.md#descriptiveeventservice-descriptive_events) | 5. Storia e posti |
| [`EncounterService`](04-world.md#encounterservice-encounters) | 4. Mondo |
| [`EventService`](05-story-places.md#eventservice-events) | 5. Storia e posti |
| [`EvolutionService`](02-pokemon-trainers.md#evolutionservice-evolutions) | 2. Pokémon e allenatori |
| [`ExplorationService`](04-world.md#explorationservice-exploration) | 4. Mondo |
| [`FriendshipService`](02-pokemon-trainers.md#friendshipservice-friendship) | 2. Pokémon e allenatori |
| [`GameContext`](01-context-data.md#gamecontext) | 1. Contesto, dati, testi e salvataggi |
| [`GameEvent`](07-events.md#gameevent) | 7. Eventi |
| [`GameState`](06-models.md#gamestate) | 6. Modelli |
| [`GiftService`](02-pokemon-trainers.md#giftservice-gifts) | 2. Pokémon e allenatori |
| [`LocalizationService`](01-context-data.md#localizationservice-localization) | 1. Contesto, dati, testi e salvataggi |
| [`InteractionService`](04-world.md#interactionservice-interactions) | 4. Mondo |
| [`ObedienceService`](02-pokemon-trainers.md#obedienceservice-obedience) | 2. Pokémon e allenatori |
| [`PokedexService`](02-pokemon-trainers.md#pokedexservice-pokedex) | 2. Pokémon e allenatori |
| [`Pokemon`](06-models.md#pokemon) | 6. Modelli |
| [`PokemonFactory`](02-pokemon-trainers.md#pokemonfactory-pokemon_factory) | 2. Pokémon e allenatori |
| [`PokemonTradeService`](02-pokemon-trainers.md#pokemontradeservice-pokemon_trade) | 2. Pokémon e allenatori |
| [`QuestService`](05-story-places.md#questservice-quests) | 5. Storia e posti |
| [`Random`](01-context-data.md#random-random) | 1. Contesto, dati, testi e salvataggi |
| [`SaveService`](01-context-data.md#saveservice-save_service) | 1. Contesto, dati, testi e salvataggi |
| [`SaveSlotService`](01-context-data.md#saveslotservice-save_slotscartella) | 1. Contesto, dati, testi e salvataggi |
| [`ShopService`](05-story-places.md#shopservice-shops) | 5. Storia e posti |
| [`StatusEffect`](03-battle.md#statuseffect) | 3. Lotta |
| [`StatusRegistry`](03-battle.md#statusregistry-status_effects) | 3. Lotta |
| [`StoryService`](05-story-places.md#storyservice-story) | 5. Storia e posti |
| [`ItemService`](02-pokemon-trainers.md#itemservice-item_service) | 2. Pokémon e allenatori |
| [`TimeOfDayService`](04-world.md#timeofdayservice-time_of_day) | 4. Mondo |
| [`TrainerEncounterService`](05-story-places.md#trainerencounterservice-trainer_encounters) | 5. Storia e posti |
| [`TrainerFactory`](02-pokemon-trainers.md#trainerfactory-trainer_factory) | 2. Pokémon e allenatori |
| [`WorldService`](04-world.md#worldservice-world) | 4. Mondo |

## Cosa puoi sostituire

Pokélib **non ha un contenitore DI**. `create_game_context()` crea i servizi e li collega tra loro, e da fuori non puoi passargliene di tuoi. Puoi però cambiare il comportamento in questi modi:

| Modo | Cosa cambia | La libreria usa il tuo codice? |
|---|---|---|
| **Iniezione**: passi il tuo oggetto a un metodo | `BattleController`, `BattleObserver`, `BattleFight` | sì |
| **Registro**: registri il tuo oggetto con un nome | `BattleAI`, `GameEvent`, `DescriptiveEvent` | sì |
| **Eventi**: sostituisci la regola di un'azione (comprare, curare, premiare...) | [quasi ogni azione](07-events.md) | sì |
| **Dati**: cambi i file JSON | specie, mosse, mappe, regole numeriche, testi | sì |
| **Involucro**: avvolgi un servizio in una tua classe | qualsiasi interfaccia di servizio | no, solo il tuo gioco |

### Entità per entità

| Entità | Sostituibile? | Come |
|---|---|---|
| `BattleController` | sì | lo passi a `battle_engine.run` o `trainer_encounters.challenge` |
| `BattleObserver` | sì | come sopra |
| `BattleAI` | sì, anche quelle standard | `battle_ais.add(id, fabbrica)` |
| `GameEvent` | sì, anche quelli standard | `events.add` o `events.replace` |
| `DescriptiveEvent` | solo aggiungere | `descriptive_events.add` |
| `DataRepository` | no | cambi i JSON |
| `LocalizationService` | no | cambi i JSON in `locales/` |
| `Random` | no | fissi solo il seme |
| tutti gli altri servizi | no | eventi, dati o involucro |
| modelli (`Pokemon`, `Player`, ...) | no | li crea la libreria; aggiungi i tuoi dati con flag e `settings` |

Molti servizi controllano soltanto che l'azione sia lecita, poi lasciano la regola a un evento. Sostituire quell'evento è il modo più forte per cambiare un servizio. Ogni scheda lo indica.

## Le opzioni di avvio

```python
game = pokelib.create_game_context(
    data_override_directory="my_game/data",
    language="it",
    random_seed=42,
)
```

| Campo | Se manca |
|---|---|
| `data_override_directory` | si usano solo i dati inclusi nella libreria |
| `language` | `"en"` |
| `random_seed` | partita sempre diversa |

I tuoi file coprono quelli inclusi **uno per uno**. Puoi tenere solo quelli che cambi.

## L'involucro

Serve quando vuoi aggiungere una regola tua davanti a un servizio. Scrivi una classe con la stessa interfaccia, che delega all'originale:

```python
class KeepMasterBall:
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

Il tuo gioco usa l'involucro al posto del servizio:

```python
shops = KeepMasterBall(game.shops)

shops.sell(player, "master_ball", 1)
```

Tre cose da sapere:

- `game.shops` restituisce ancora l'originale. Passa l'involucro alle tue classi, per esempio nel costruttore.
- I servizi della libreria che si usano tra loro ignorano l'involucro. Ogni scheda ha la riga **Usato dalla libreria da**: se non è vuota, lì il tuo codice non arriva.
- Dentro un evento, `context.game` è il contesto originale. Se ti serve l'involucro, passalo al costruttore dell'evento.

Se ti serve che la libreria usi un tuo servizio dall'interno, oggi devi modificare `src/impl/GameContext.cpp`.
