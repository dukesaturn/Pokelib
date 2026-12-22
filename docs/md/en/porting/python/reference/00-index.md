# 0. Reference

[Italiano](../../../../it/porting/python/reference/00-index.md) · [← Documentation index](../00-index.md)

The [guide](../00-index.md#the-guide) explains how to build a game. The reference says, for every piece: what it exposes, what you can do with it and whether you can replace it.

| # | Page | Contains |
|---|---|---|
| 1 | [Context, data, text and saves](01-context-data.md) | `GameContext`, `data`, `localization`, `random`, `save_service`, `save_slots()` |
| 2 | [Pokémon and trainers](02-pokemon-trainers.md) | factories, evolutions, friendship, gifts, items, day care, trades |
| 3 | [Battle](03-battle.md) | engine, controller, observer, AI, sessions |
| 4 | [World](04-world.md) | movement, exploration, encounters, interactions, clock |
| 5 | [Story and places](05-story-places.md) | flags, quests, events, scenes, shops, Center, defeat, trainers on the map |
| 6 | [Models](06-models.md) | `Pokemon`, `Player`, `Bag`, `GameState`, game data, battle, world |
| 7 | [Events](07-events.md) | standard events, battle events, scenes |

## Find by name

| Name | Page |
|---|---|
| [`BattleAI`](03-battle.md#battleai) | 3. Battle |
| [`BattleAIRegistry`](03-battle.md#battleairegistry-battle_ais) | 3. Battle |
| [`BattleController`](03-battle.md#battlecontroller) | 3. Battle |
| [`BattleEngine`](03-battle.md#battleengine-battle_engine) | 3. Battle |
| [`BattleObserver`](03-battle.md#battleobserver) | 3. Battle |
| [`BattleSessionService`](03-battle.md#battlesessionservice-battle_sessions) | 3. Battle |
| [`BreedingService`](02-pokemon-trainers.md#breedingservice-breeding) | 2. Pokémon and trainers |
| [`CenterService`](05-story-places.md#centerservice-center) | 5. Story and places |
| [`ClockService`](04-world.md#clockservice-clock) | 4. World |
| [`DataRepository`](01-context-data.md#datarepository-data) | 1. Context, data, text and saves |
| [`DefeatService`](05-story-places.md#defeatservice-defeat) | 5. Story and places |
| [`DescriptiveEventService`](05-story-places.md#descriptiveeventservice-descriptive_events) | 5. Story and places |
| [`EncounterService`](04-world.md#encounterservice-encounters) | 4. World |
| [`EventService`](05-story-places.md#eventservice-events) | 5. Story and places |
| [`EvolutionService`](02-pokemon-trainers.md#evolutionservice-evolutions) | 2. Pokémon and trainers |
| [`ExplorationService`](04-world.md#explorationservice-exploration) | 4. World |
| [`FriendshipService`](02-pokemon-trainers.md#friendshipservice-friendship) | 2. Pokémon and trainers |
| [`GameContext`](01-context-data.md#gamecontext) | 1. Context, data, text and saves |
| [`GameEvent`](07-events.md#gameevent) | 7. Events |
| [`GameState`](06-models.md#gamestate) | 6. Models |
| [`GiftService`](02-pokemon-trainers.md#giftservice-gifts) | 2. Pokémon and trainers |
| [`LocalizationService`](01-context-data.md#localizationservice-localization) | 1. Context, data, text and saves |
| [`InteractionService`](04-world.md#interactionservice-interactions) | 4. World |
| [`ObedienceService`](02-pokemon-trainers.md#obedienceservice-obedience) | 2. Pokémon and trainers |
| [`PokedexService`](02-pokemon-trainers.md#pokedexservice-pokedex) | 2. Pokémon and trainers |
| [`Pokemon`](06-models.md#pokemon) | 6. Models |
| [`PokemonFactory`](02-pokemon-trainers.md#pokemonfactory-pokemon_factory) | 2. Pokémon and trainers |
| [`PokemonTradeService`](02-pokemon-trainers.md#pokemontradeservice-pokemon_trade) | 2. Pokémon and trainers |
| [`QuestService`](05-story-places.md#questservice-quests) | 5. Story and places |
| [`Random`](01-context-data.md#random-random) | 1. Context, data, text and saves |
| [`SaveService`](01-context-data.md#saveservice-save_service) | 1. Context, data, text and saves |
| [`SaveSlotService`](01-context-data.md#saveslotservice-save_slotsdir) | 1. Context, data, text and saves |
| [`ShopService`](05-story-places.md#shopservice-shops) | 5. Story and places |
| [`StatusEffect`](03-battle.md#statuseffect) | 3. Battle |
| [`StatusRegistry`](03-battle.md#statusregistry-status_effects) | 3. Battle |
| [`StoryService`](05-story-places.md#storyservice-story) | 5. Story and places |
| [`ItemService`](02-pokemon-trainers.md#itemservice-item_service) | 2. Pokémon and trainers |
| [`TimeOfDayService`](04-world.md#timeofdayservice-time_of_day) | 4. World |
| [`TrainerEncounterService`](05-story-places.md#trainerencounterservice-trainer_encounters) | 5. Story and places |
| [`TrainerFactory`](02-pokemon-trainers.md#trainerfactory-trainer_factory) | 2. Pokémon and trainers |
| [`WorldService`](04-world.md#worldservice-world) | 4. World |

## What you can replace

Pokélib **has no DI container**. `create_game_context()` creates the services and wires them together, and from outside you cannot pass it any of your own. You can, however, change the behavior in these ways:

| Way | What it changes | Does the library use your code? |
|---|---|---|
| **Injection**: you pass your object to a method | `BattleController`, `BattleObserver`, `BattleFight` | yes |
| **Registry**: you register your object under a name | `BattleAI`, `GameEvent`, `DescriptiveEvent` | yes |
| **Events**: you replace the rule of an action (buying, healing, rewarding...) | [almost every action](07-events.md) | yes |
| **Data**: you change the JSON files | species, moves, maps, numeric rules, texts | yes |
| **Wrapper**: you wrap a service in a class of yours | any service interface | no, only your game |

### Entity by entity

| Entity | Replaceable? | How |
|---|---|---|
| `BattleController` | yes | you pass it to `battle_engine.run` or `trainer_encounters.challenge` |
| `BattleObserver` | yes | same as above |
| `BattleAI` | yes, even the standard ones | `battle_ais.add(id, factory)` |
| `GameEvent` | yes, even the standard ones | `events.add` or `events.replace` |
| `DescriptiveEvent` | add only | `descriptive_events.add` |
| `DataRepository` | no | you change the JSON |
| `LocalizationService` | no | you change the JSON in `locales/` |
| `Random` | no | you only set the seed |
| all the other services | no | events, data or wrapper |
| models (`Pokemon`, `Player`, ...) | no | the library creates them; add your own data with flags and `settings` |

Many services only check that the action is allowed, then leave the rule to an event. Replacing that event is the strongest way to change a service. Every card says so.

## The startup options

```python
game = pokelib.create_game_context(
    data_override_directory="my_game/data",
    language="it",
    random_seed=42,
)
```

| Field | If missing |
|---|---|
| `data_override_directory` | only the data included in the library is used |
| `language` | `"en"` |
| `random_seed` | a different game every time |

Your files cover the included ones **one by one**. You can keep only the ones you change.

## The wrapper

It is useful when you want to add a rule of your own in front of a service. You write a class with the same interface, which delegates to the original:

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

Your game uses the wrapper in place of the service:

```python
shops = KeepMasterBall(game.shops)

shops.sell(player, "master_ball", 1)
```

Three things to know:

- `game.shops` still returns the original. Pass the wrapper to your own classes, for example in the constructor.
- The library services that use each other ignore the wrapper. Every card has the line **Used by the library in**: if it is not empty, your code does not reach there.
- Inside an event, `context.game` is the original context. If you need the wrapper, pass it to the event's constructor.

If you need the library to use a service of yours from the inside, today you have to modify `src/impl/GameContext.cpp`.
