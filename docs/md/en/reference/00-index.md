# 0. Reference

[Italiano](../../it/reference/00-index.md) · [← Documentation index](../00-index.md)

The [guide](../00-index.md#the-guide) explains how to build a game. The reference says, for every piece: what it exposes, what you can do with it and whether you can replace it.

| # | Page | Contains |
|---|---|---|
| 1 | [Context, data, text and saves](01-context-data.md) | `IGameContext`, `data()`, `localization()`, `random()`, `saveService()`, `saveSlots()` |
| 2 | [Pokémon and trainers](02-pokemon-trainers.md) | factories, evolutions, friendship, gifts, items, day care, trades |
| 3 | [Battle](03-battle.md) | engine, controller, observer, AI, sessions |
| 4 | [World](04-world.md) | movement, exploration, encounters, interactions, clock |
| 5 | [Story and places](05-story-places.md) | flags, quests, events, scenes, shops, Center, defeat, trainers on the map |
| 6 | [Models](06-models.md) | `Pokemon`, `Player`, `Bag`, `GameState`, game data, battle, world |
| 7 | [Events](07-events.md) | standard events, battle events, scenes |

## Find by name

| Name | Page |
|---|---|
| [`IBattleAI`](03-battle.md#ibattleai) | 3. Battle |
| [`IBattleAIRegistry`](03-battle.md#ibattleairegistry-battleais) | 3. Battle |
| [`IBattleController`](03-battle.md#ibattlecontroller) | 3. Battle |
| [`IBattleEngine`](03-battle.md#ibattleengine-battleengine) | 3. Battle |
| [`IBattleObserver`](03-battle.md#ibattleobserver) | 3. Battle |
| [`IBattleSessionService`](03-battle.md#ibattlesessionservice-battlesessions) | 3. Battle |
| [`IBreedingService`](02-pokemon-trainers.md#ibreedingservice-breeding) | 2. Pokémon and trainers |
| [`ICenterService`](05-story-places.md#icenterservice-center) | 5. Story and places |
| [`IClockService`](04-world.md#iclockservice-clock) | 4. World |
| [`IDataRepository`](01-context-data.md#idatarepository-data) | 1. Context, data, text and saves |
| [`IDefeatService`](05-story-places.md#idefeatservice-defeat) | 5. Story and places |
| [`IDescriptiveEventService`](05-story-places.md#idescriptiveeventservice-descriptiveevents) | 5. Story and places |
| [`IEncounterService`](04-world.md#iencounterservice-encounters) | 4. World |
| [`IEventService`](05-story-places.md#ieventservice-events) | 5. Story and places |
| [`IEvolutionService`](02-pokemon-trainers.md#ievolutionservice-evolutions) | 2. Pokémon and trainers |
| [`IExplorationService`](04-world.md#iexplorationservice-exploration) | 4. World |
| [`IFriendshipService`](02-pokemon-trainers.md#ifriendshipservice-friendship) | 2. Pokémon and trainers |
| [`IGameContext`](01-context-data.md#igamecontext) | 1. Context, data, text and saves |
| [`IGameEvent`](07-events.md#igameevent) | 7. Events |
| [`GameState`](06-models.md#gamestate) | 6. Models |
| [`IGiftService`](02-pokemon-trainers.md#igiftservice-gifts) | 2. Pokémon and trainers |
| [`ILocalizationService`](01-context-data.md#ilocalizationservice-localization) | 1. Context, data, text and saves |
| [`IInteractionService`](04-world.md#iinteractionservice-interactions) | 4. World |
| [`IObedienceService`](02-pokemon-trainers.md#iobedienceservice-obedience) | 2. Pokémon and trainers |
| [`IPokedexService`](02-pokemon-trainers.md#ipokedexservice-pokedex) | 2. Pokémon and trainers |
| [`Pokemon`](06-models.md#pokemon) | 6. Models |
| [`IPokemonFactory`](02-pokemon-trainers.md#ipokemonfactory-pokemonfactory) | 2. Pokémon and trainers |
| [`IPokemonTradeService`](02-pokemon-trainers.md#ipokemontradeservice-pokemontrade) | 2. Pokémon and trainers |
| [`IQuestService`](05-story-places.md#iquestservice-quests) | 5. Story and places |
| [`IRandom`](01-context-data.md#irandom-random) | 1. Context, data, text and saves |
| [`ISaveService`](01-context-data.md#isaveservice-saveservice) | 1. Context, data, text and saves |
| [`ISaveSlotService`](01-context-data.md#isaveslotservice-saveslotsdir) | 1. Context, data, text and saves |
| [`IShopService`](05-story-places.md#ishopservice-shops) | 5. Story and places |
| [`IStatusEffect`](03-battle.md#istatuseffect) | 3. Battle |
| [`IStatusRegistry`](03-battle.md#istatusregistry-statuseffects) | 3. Battle |
| [`IStoryService`](05-story-places.md#istoryservice-story) | 5. Story and places |
| [`IItemService`](02-pokemon-trainers.md#iitemservice-itemservice) | 2. Pokémon and trainers |
| [`ITimeOfDayService`](04-world.md#itimeofdayservice-timeofday) | 4. World |
| [`ITrainerEncounterService`](05-story-places.md#itrainerencounterservice-trainerencounters) | 5. Story and places |
| [`ITrainerFactory`](02-pokemon-trainers.md#itrainerfactory-trainerfactory) | 2. Pokémon and trainers |
| [`IWorldService`](04-world.md#iworldservice-world) | 4. World |

## What you can replace

Pokélib **has no DI container**. `createGameContext()` creates the services and wires them together, and from outside you cannot pass it any of your own. You can, however, change the behavior in these ways:

| Way | What it changes | Does the library use your code? |
|---|---|---|
| **Injection**: you pass your object to a method | `IBattleController`, `IBattleObserver`, `BattleFight` | yes |
| **Registry**: you register your object under a name | `IBattleAI`, `IGameEvent`, `IDescriptiveEvent` | yes |
| **Events**: you replace the rule of an action (buying, healing, rewarding...) | [almost every action](07-events.md) | yes |
| **Data**: you change the JSON files | species, moves, maps, numeric rules, texts | yes |
| **Wrapper**: you wrap a service in a class of yours | any service interface | no, only your game |

### Entity by entity

| Entity | Replaceable? | How |
|---|---|---|
| `IBattleController` | yes | you pass it to `battleEngine().run` or `trainerEncounters().challenge` |
| `IBattleObserver` | yes | same as above |
| `IBattleAI` | yes, even the standard ones | `battleAis().add(id, factory)` |
| `IGameEvent` | yes, even the standard ones | `events().add` or `events().replace` |
| `IDescriptiveEvent` | add only | `descriptiveEvents().add` |
| `IDataRepository` | no | you change the JSON |
| `ILocalizationService` | no | you change the JSON in `locales/` |
| `IRandom` | no | you only set the seed |
| all the other services | no | events, data or wrapper |
| models (`Pokemon`, `Player`, ...) | no | the library creates them; add your own data with flags and `settings` |

Many services only check that the action is allowed, then leave the rule to an event. Replacing that event is the strongest way to change a service. Every card says so.

## The startup options

```cpp
GameOptions options;
options.dataOverrideDirectory = "my_game/data";
options.language = "it";
options.randomSeed = 42;
auto game = createGameContext(options);
```

| Field | If missing |
|---|---|
| `dataOverrideDirectory` | only the data included in the library is used |
| `language` | `"en"` |
| `randomSeed` | a different game every time |

Your files cover the included ones **one by one**. You can keep only the ones you change.

## The wrapper

It is useful when you want to add a rule of your own in front of a service. You write a class with the same interface, which delegates to the original:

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

Your game uses the wrapper in place of the service:

```cpp
KeepMasterBall shops(game.shops());
shops.sell(player, "master_ball", 1);
```

Three things to know:

- `game.shops()` still returns the original. Pass the wrapper to your own classes, for example in the constructor.
- The library services that use each other ignore the wrapper. Every card has the line **Used by the library in**: if it is not empty, your code does not reach there.
- Inside an event, `context.game` is the original context. If you need the wrapper, pass it to the event's constructor.

If you need the library to use a service of yours from the inside, today you have to modify `src/impl/GameContext.cpp`.
