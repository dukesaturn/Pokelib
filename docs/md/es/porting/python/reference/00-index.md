# 0. Referencia

[← Índice de la documentación](../00-index.md) · [Italiano](../../../../it/porting/python/reference/00-index.md) · [English](../../../../en/porting/python/reference/00-index.md) · [Français](../../../../fr/porting/python/reference/00-index.md)

La [guía](../00-index.md#la-guía) explica cómo se construye un juego. La referencia dice, para cada pieza: qué expone, qué puedes hacer con ella y si puedes sustituirla.

| # | Página | Contiene |
|---|---|---|
| 1 | [Contexto, datos, textos y guardados](01-context-data.md) | `GameContext`, `data`, `localization`, `random`, `save_service`, `save_slots()` |
| 2 | [Pokémon y entrenadores](02-pokemon-trainers.md) | fábricas, evoluciones, amistad, regalos, objetos, guardería, intercambios |
| 3 | [Combate](03-battle.md) | motor, controller, observer, IA, sesiones |
| 4 | [Mundo](04-world.md) | movimiento, exploración, encuentros, interacciones, reloj |
| 5 | [Historia y lugares](05-story-places.md) | flags, misiones, eventos, escenas, tiendas, Centro, derrota, entrenadores en el mapa |
| 6 | [Modelos](06-models.md) | `Pokemon`, `Player`, `Bag`, `GameState`, datos de juego, combate, mundo |
| 7 | [Eventos](07-events.md) | eventos estándar, eventos de combate, escenas |

## Busca por nombre

| Nombre | Página |
|---|---|
| [`BattleAI`](03-battle.md#battleai) | 3. Combate |
| [`BattleAIRegistry`](03-battle.md#battleairegistry-battle_ais) | 3. Combate |
| [`BattleController`](03-battle.md#battlecontroller) | 3. Combate |
| [`BattleEngine`](03-battle.md#battleengine-battle_engine) | 3. Combate |
| [`BattleObserver`](03-battle.md#battleobserver) | 3. Combate |
| [`BattleSessionService`](03-battle.md#battlesessionservice-battle_sessions) | 3. Combate |
| [`BreedingService`](02-pokemon-trainers.md#breedingservice-breeding) | 2. Pokémon y entrenadores |
| [`CenterService`](05-story-places.md#centerservice-center) | 5. Historia y lugares |
| [`ClockService`](04-world.md#clockservice-clock) | 4. Mundo |
| [`DataRepository`](01-context-data.md#datarepository-data) | 1. Contexto, datos, textos y guardados |
| [`DefeatService`](05-story-places.md#defeatservice-defeat) | 5. Historia y lugares |
| [`DescriptiveEventService`](05-story-places.md#descriptiveeventservice-descriptive_events) | 5. Historia y lugares |
| [`EncounterService`](04-world.md#encounterservice-encounters) | 4. Mundo |
| [`EventService`](05-story-places.md#eventservice-events) | 5. Historia y lugares |
| [`EvolutionService`](02-pokemon-trainers.md#evolutionservice-evolutions) | 2. Pokémon y entrenadores |
| [`ExplorationService`](04-world.md#explorationservice-exploration) | 4. Mundo |
| [`FriendshipService`](02-pokemon-trainers.md#friendshipservice-friendship) | 2. Pokémon y entrenadores |
| [`GameContext`](01-context-data.md#gamecontext) | 1. Contexto, datos, textos y guardados |
| [`GameEvent`](07-events.md#gameevent) | 7. Eventos |
| [`GameState`](06-models.md#gamestate) | 6. Modelos |
| [`GiftService`](02-pokemon-trainers.md#giftservice-gifts) | 2. Pokémon y entrenadores |
| [`LocalizationService`](01-context-data.md#localizationservice-localization) | 1. Contexto, datos, textos y guardados |
| [`InteractionService`](04-world.md#interactionservice-interactions) | 4. Mundo |
| [`ObedienceService`](02-pokemon-trainers.md#obedienceservice-obedience) | 2. Pokémon y entrenadores |
| [`PokedexService`](02-pokemon-trainers.md#pokedexservice-pokedex) | 2. Pokémon y entrenadores |
| [`Pokemon`](06-models.md#pokemon) | 6. Modelos |
| [`PokemonFactory`](02-pokemon-trainers.md#pokemonfactory-pokemon_factory) | 2. Pokémon y entrenadores |
| [`PokemonTradeService`](02-pokemon-trainers.md#pokemontradeservice-pokemon_trade) | 2. Pokémon y entrenadores |
| [`QuestService`](05-story-places.md#questservice-quests) | 5. Historia y lugares |
| [`Random`](01-context-data.md#random-random) | 1. Contexto, datos, textos y guardados |
| [`SaveService`](01-context-data.md#saveservice-save_service) | 1. Contexto, datos, textos y guardados |
| [`SaveSlotService`](01-context-data.md#saveslotservice-save_slotscarpeta) | 1. Contexto, datos, textos y guardados |
| [`ShopService`](05-story-places.md#shopservice-shops) | 5. Historia y lugares |
| [`StatusEffect`](03-battle.md#statuseffect) | 3. Combate |
| [`StatusRegistry`](03-battle.md#statusregistry-status_effects) | 3. Combate |
| [`StoryService`](05-story-places.md#storyservice-story) | 5. Historia y lugares |
| [`ItemService`](02-pokemon-trainers.md#itemservice-item_service) | 2. Pokémon y entrenadores |
| [`TimeOfDayService`](04-world.md#timeofdayservice-time_of_day) | 4. Mundo |
| [`TrainerEncounterService`](05-story-places.md#trainerencounterservice-trainer_encounters) | 5. Historia y lugares |
| [`TrainerFactory`](02-pokemon-trainers.md#trainerfactory-trainer_factory) | 2. Pokémon y entrenadores |
| [`WorldService`](04-world.md#worldservice-world) | 4. Mundo |

## Qué puedes sustituir

Pokélib **no tiene un contenedor DI**. `create_game_context()` crea los servicios y los conecta entre sí, y desde fuera no puedes pasarle los tuyos. Sin embargo, puedes cambiar el comportamiento de estas maneras:

| Modo | Qué cambia | ¿La biblioteca usa tu código? |
|---|---|---|
| **Inyección**: pasas tu objeto a un método | `BattleController`, `BattleObserver`, `BattleFight` | sí |
| **Registro**: registras tu objeto con un nombre | `BattleAI`, `GameEvent`, `DescriptiveEvent` | sí |
| **Eventos**: sustituyes la regla de una acción (comprar, curar, premiar...) | [casi toda acción](07-events.md) | sí |
| **Datos**: cambias los archivos JSON | especies, movimientos, mapas, reglas numéricas, textos | sí |
| **Envoltorio**: envuelves un servicio en una clase tuya | cualquier interfaz de servicio | no, solo tu juego |

### Entidad por entidad

| Entidad | ¿Sustituible? | Cómo |
|---|---|---|
| `BattleController` | sí | lo pasas a `battle_engine.run` o `trainer_encounters.challenge` |
| `BattleObserver` | sí | igual que arriba |
| `BattleAI` | sí, también las estándar | `battle_ais.add(id, fábrica)` |
| `GameEvent` | sí, también los estándar | `events.add` o `events.replace` |
| `DescriptiveEvent` | solo añadir | `descriptive_events.add` |
| `DataRepository` | no | cambias los JSON |
| `LocalizationService` | no | cambias los JSON de `locales/` |
| `Random` | no | solo fijas el seed |
| todos los demás servicios | no | eventos, datos o envoltorio |
| modelos (`Pokemon`, `Player`, ...) | no | los crea la biblioteca; añades tus datos con flags y `settings` |

Muchos servicios solo comprueban que la acción sea lícita, y después dejan la regla a un evento. Sustituir ese evento es la forma más fuerte de cambiar un servicio. Cada ficha lo indica.

## Las opciones de arranque

```python
game = pokelib.create_game_context(
    data_override_directory="my_game/data",
    language="es",
    random_seed=42,
)
```

| Campo | Si falta |
|---|---|
| `data_override_directory` | se usan solo los datos incluidos en la biblioteca |
| `language` | `"en"` |
| `random_seed` | partida siempre distinta |

Tus archivos cubren a los incluidos **uno por uno**. Puedes conservar solo los que cambias.

## El envoltorio

Sirve cuando quieres añadir una regla tuya delante de un servicio. Escribes una clase con la misma interfaz, que delega en el original:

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

Tu juego usa el envoltorio en lugar del servicio:

```python
shops = KeepMasterBall(game.shops)

shops.sell(player, "master_ball", 1)
```

Tres cosas que debes saber:

- `game.shops` sigue devolviendo el original. Pasa el envoltorio a tus clases, por ejemplo en el constructor.
- Los servicios de la biblioteca que se usan entre sí ignoran el envoltorio. Cada ficha tiene la línea **Usado por la biblioteca en**: si no está vacía, ahí tu código no llega.
- Dentro de un evento, `context.game` es el contexto original. Si necesitas el envoltorio, pásalo al constructor del evento.

Si necesitas que la biblioteca use un servicio tuyo desde dentro, hoy tienes que modificar `src/impl/GameContext.cpp`.
