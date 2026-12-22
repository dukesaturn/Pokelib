# 0. Referencia

[← Índice de la documentación](../00-index.md) · [Italiano](../../it/reference/00-index.md) · [English](../../en/reference/00-index.md) · [Français](../../fr/reference/00-index.md)

La [guía](../00-index.md#la-guía) explica cómo se construye un juego. La referencia dice, para cada pieza: qué expone, qué puedes hacer con ella y si puedes sustituirla.

| # | Página | Contiene |
|---|---|---|
| 1 | [Contexto, datos, textos y guardados](01-context-data.md) | `IGameContext`, `data()`, `localization()`, `random()`, `saveService()`, `saveSlots()` |
| 2 | [Pokémon y entrenadores](02-pokemon-trainers.md) | fábricas, evoluciones, amistad, regalos, objetos, guardería, intercambios |
| 3 | [Combate](03-battle.md) | motor, controller, observer, IA, sesiones |
| 4 | [Mundo](04-world.md) | movimiento, exploración, encuentros, interacciones, reloj |
| 5 | [Historia y lugares](05-story-places.md) | flags, misiones, eventos, escenas, tiendas, Centro, derrota, entrenadores en el mapa |
| 6 | [Modelos](06-models.md) | `Pokemon`, `Player`, `Bag`, `GameState`, datos de juego, combate, mundo |
| 7 | [Eventos](07-events.md) | eventos estándar, eventos de combate, escenas |

## Busca por nombre

| Nombre | Página |
|---|---|
| [`IBattleAI`](03-battle.md#ibattleai) | 3. Combate |
| [`IBattleAIRegistry`](03-battle.md#ibattleairegistry-battleais) | 3. Combate |
| [`IBattleController`](03-battle.md#ibattlecontroller) | 3. Combate |
| [`IBattleEngine`](03-battle.md#ibattleengine-battleengine) | 3. Combate |
| [`IBattleObserver`](03-battle.md#ibattleobserver) | 3. Combate |
| [`IBattleSessionService`](03-battle.md#ibattlesessionservice-battlesessions) | 3. Combate |
| [`IBreedingService`](02-pokemon-trainers.md#ibreedingservice-breeding) | 2. Pokémon y entrenadores |
| [`ICenterService`](05-story-places.md#icenterservice-center) | 5. Historia y lugares |
| [`IClockService`](04-world.md#iclockservice-clock) | 4. Mundo |
| [`IDataRepository`](01-context-data.md#idatarepository-data) | 1. Contexto, datos, textos y guardados |
| [`IDefeatService`](05-story-places.md#idefeatservice-defeat) | 5. Historia y lugares |
| [`IDescriptiveEventService`](05-story-places.md#idescriptiveeventservice-descriptiveevents) | 5. Historia y lugares |
| [`IEncounterService`](04-world.md#iencounterservice-encounters) | 4. Mundo |
| [`IEventService`](05-story-places.md#ieventservice-events) | 5. Historia y lugares |
| [`IEvolutionService`](02-pokemon-trainers.md#ievolutionservice-evolutions) | 2. Pokémon y entrenadores |
| [`IExplorationService`](04-world.md#iexplorationservice-exploration) | 4. Mundo |
| [`IFriendshipService`](02-pokemon-trainers.md#ifriendshipservice-friendship) | 2. Pokémon y entrenadores |
| [`IGameContext`](01-context-data.md#igamecontext) | 1. Contexto, datos, textos y guardados |
| [`IGameEvent`](07-events.md#igameevent) | 7. Eventos |
| [`GameState`](06-models.md#gamestate) | 6. Modelos |
| [`IGiftService`](02-pokemon-trainers.md#igiftservice-gifts) | 2. Pokémon y entrenadores |
| [`ILocalizationService`](01-context-data.md#ilocalizationservice-localization) | 1. Contexto, datos, textos y guardados |
| [`IInteractionService`](04-world.md#iinteractionservice-interactions) | 4. Mundo |
| [`IObedienceService`](02-pokemon-trainers.md#iobedienceservice-obedience) | 2. Pokémon y entrenadores |
| [`IPokedexService`](02-pokemon-trainers.md#ipokedexservice-pokedex) | 2. Pokémon y entrenadores |
| [`Pokemon`](06-models.md#pokemon) | 6. Modelos |
| [`IPokemonFactory`](02-pokemon-trainers.md#ipokemonfactory-pokemonfactory) | 2. Pokémon y entrenadores |
| [`IPokemonTradeService`](02-pokemon-trainers.md#ipokemontradeservice-pokemontrade) | 2. Pokémon y entrenadores |
| [`IQuestService`](05-story-places.md#iquestservice-quests) | 5. Historia y lugares |
| [`IRandom`](01-context-data.md#irandom-random) | 1. Contexto, datos, textos y guardados |
| [`ISaveService`](01-context-data.md#isaveservice-saveservice) | 1. Contexto, datos, textos y guardados |
| [`ISaveSlotService`](01-context-data.md#isaveslotservice-saveslotscarpeta) | 1. Contexto, datos, textos y guardados |
| [`IShopService`](05-story-places.md#ishopservice-shops) | 5. Historia y lugares |
| [`IStatusEffect`](03-battle.md#istatuseffect) | 3. Combate |
| [`IStatusRegistry`](03-battle.md#istatusregistry-statuseffects) | 3. Combate |
| [`IStoryService`](05-story-places.md#istoryservice-story) | 5. Historia y lugares |
| [`IItemService`](02-pokemon-trainers.md#iitemservice-itemservice) | 2. Pokémon y entrenadores |
| [`ITimeOfDayService`](04-world.md#itimeofdayservice-timeofday) | 4. Mundo |
| [`ITrainerEncounterService`](05-story-places.md#itrainerencounterservice-trainerencounters) | 5. Historia y lugares |
| [`ITrainerFactory`](02-pokemon-trainers.md#itrainerfactory-trainerfactory) | 2. Pokémon y entrenadores |
| [`IWorldService`](04-world.md#iworldservice-world) | 4. Mundo |

## Qué puedes sustituir

Pokélib **no tiene un contenedor DI**. `createGameContext()` crea los servicios y los conecta entre sí, y desde fuera no puedes pasarle los tuyos. Sin embargo, puedes cambiar el comportamiento de estas maneras:

| Modo | Qué cambia | ¿La biblioteca usa tu código? |
|---|---|---|
| **Inyección**: pasas tu objeto a un método | `IBattleController`, `IBattleObserver`, `BattleFight` | sí |
| **Registro**: registras tu objeto con un nombre | `IBattleAI`, `IGameEvent`, `IDescriptiveEvent` | sí |
| **Eventos**: sustituyes la regla de una acción (comprar, curar, premiar...) | [casi toda acción](07-events.md) | sí |
| **Datos**: cambias los archivos JSON | especies, movimientos, mapas, reglas numéricas, textos | sí |
| **Envoltorio**: envuelves un servicio en una clase tuya | cualquier interfaz de servicio | no, solo tu juego |

### Entidad por entidad

| Entidad | ¿Sustituible? | Cómo |
|---|---|---|
| `IBattleController` | sí | lo pasas a `battleEngine().run` o `trainerEncounters().challenge` |
| `IBattleObserver` | sí | igual que arriba |
| `IBattleAI` | sí, también las estándar | `battleAis().add(id, fábrica)` |
| `IGameEvent` | sí, también los estándar | `events().add` o `events().replace` |
| `IDescriptiveEvent` | solo añadir | `descriptiveEvents().add` |
| `IDataRepository` | no | cambias los JSON |
| `ILocalizationService` | no | cambias los JSON de `locales/` |
| `IRandom` | no | solo fijas el seed |
| todos los demás servicios | no | eventos, datos o envoltorio |
| modelos (`Pokemon`, `Player`, ...) | no | los crea la biblioteca; añades tus datos con flags y `settings` |

Muchos servicios solo comprueban que la acción sea lícita, y después dejan la regla a un evento. Sustituir ese evento es la forma más fuerte de cambiar un servicio. Cada ficha lo indica.

## Las opciones de arranque

```cpp
GameOptions options;
options.dataOverrideDirectory = "my_game/data";
options.language = "es";
options.randomSeed = 42;
auto game = createGameContext(options);
```

| Campo | Si falta |
|---|---|
| `dataOverrideDirectory` | se usan solo los datos incluidos en la biblioteca |
| `language` | `"en"` |
| `randomSeed` | partida siempre distinta |

Tus archivos cubren a los incluidos **uno por uno**. Puedes conservar solo los que cambias.

## El envoltorio

Sirve cuando quieres añadir una regla tuya delante de un servicio. Escribes una clase con la misma interfaz, que delega en el original:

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

Tu juego usa el envoltorio en lugar del servicio:

```cpp
KeepMasterBall shops(game.shops());
shops.sell(player, "master_ball", 1);
```

Tres cosas que debes saber:

- `game.shops()` sigue devolviendo el original. Pasa el envoltorio a tus clases, por ejemplo en el constructor.
- Los servicios de la biblioteca que se usan entre sí ignoran el envoltorio. Cada ficha tiene la línea **Usado por la biblioteca en**: si no está vacía, ahí tu código no llega.
- Dentro de un evento, `context.game` es el contexto original. Si necesitas el envoltorio, pásalo al constructor del evento.

Si necesitas que la biblioteca use un servicio tuyo desde dentro, hoy tienes que modificar `src/impl/GameContext.cpp`.
