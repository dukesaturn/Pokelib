# 0. Referenz

[← Dokumentationsindex](../00-index.md) · [Italiano](../../../../it/porting/python/reference/00-index.md) · [English](../../../../en/porting/python/reference/00-index.md) · [Français](../../../../fr/porting/python/reference/00-index.md) · [Español](../../../../es/porting/python/reference/00-index.md)

Der [Leitfaden](../00-index.md#der-leitfaden) erklärt, wie man ein Spiel baut. Die Referenz sagt für jedes Teil: was es bereitstellt, was du damit tun kannst und ob du es ersetzen kannst.

| # | Seite | Enthält |
|---|---|---|
| 1 | [Kontext, Daten, Texte und Spielstände](01-context-data.md) | `GameContext`, `data`, `localization`, `random`, `save_service`, `save_slots()` |
| 2 | [Pokémon und Trainer](02-pokemon-trainers.md) | Factories, Entwicklungen, Freundschaft, Geschenke, Items, Pension, Tausch |
| 3 | [Kampf](03-battle.md) | Engine, Controller, Observer, KI, Sitzungen |
| 4 | [Welt](04-world.md) | Bewegung, Erkundung, Begegnungen, Interaktionen, Uhr |
| 5 | [Geschichte und Orte](05-story-places.md) | Flags, Quests, Events, Szenen, Läden, Center, Niederlage, Trainer auf der Karte |
| 6 | [Modelle](06-models.md) | `Pokemon`, `Player`, `Bag`, `GameState`, Spieldaten, Kampf, Welt |
| 7 | [Events](07-events.md) | Standard-Events, Kampf-Events, Szenen |

## Nach Namen suchen

| Name | Seite |
|---|---|
| [`BattleAI`](03-battle.md#battleai) | 3. Kampf |
| [`BattleAIRegistry`](03-battle.md#battleairegistry-battle_ais) | 3. Kampf |
| [`BattleController`](03-battle.md#battlecontroller) | 3. Kampf |
| [`BattleEngine`](03-battle.md#battleengine-battle_engine) | 3. Kampf |
| [`BattleObserver`](03-battle.md#battleobserver) | 3. Kampf |
| [`BattleSessionService`](03-battle.md#battlesessionservice-battle_sessions) | 3. Kampf |
| [`BreedingService`](02-pokemon-trainers.md#breedingservice-breeding) | 2. Pokémon und Trainer |
| [`CenterService`](05-story-places.md#centerservice-center) | 5. Geschichte und Orte |
| [`ClockService`](04-world.md#clockservice-clock) | 4. Welt |
| [`DataRepository`](01-context-data.md#datarepository-data) | 1. Kontext, Daten, Texte und Spielstände |
| [`DefeatService`](05-story-places.md#defeatservice-defeat) | 5. Geschichte und Orte |
| [`DescriptiveEventService`](05-story-places.md#descriptiveeventservice-descriptive_events) | 5. Geschichte und Orte |
| [`EncounterService`](04-world.md#encounterservice-encounters) | 4. Welt |
| [`EventService`](05-story-places.md#eventservice-events) | 5. Geschichte und Orte |
| [`EvolutionService`](02-pokemon-trainers.md#evolutionservice-evolutions) | 2. Pokémon und Trainer |
| [`ExplorationService`](04-world.md#explorationservice-exploration) | 4. Welt |
| [`FriendshipService`](02-pokemon-trainers.md#friendshipservice-friendship) | 2. Pokémon und Trainer |
| [`GameContext`](01-context-data.md#gamecontext) | 1. Kontext, Daten, Texte und Spielstände |
| [`GameEvent`](07-events.md#gameevent) | 7. Events |
| [`GameState`](06-models.md#gamestate) | 6. Modelle |
| [`GiftService`](02-pokemon-trainers.md#giftservice-gifts) | 2. Pokémon und Trainer |
| [`LocalizationService`](01-context-data.md#localizationservice-localization) | 1. Kontext, Daten, Texte und Spielstände |
| [`InteractionService`](04-world.md#interactionservice-interactions) | 4. Welt |
| [`ObedienceService`](02-pokemon-trainers.md#obedienceservice-obedience) | 2. Pokémon und Trainer |
| [`PokedexService`](02-pokemon-trainers.md#pokedexservice-pokedex) | 2. Pokémon und Trainer |
| [`Pokemon`](06-models.md#pokemon) | 6. Modelle |
| [`PokemonFactory`](02-pokemon-trainers.md#pokemonfactory-pokemon_factory) | 2. Pokémon und Trainer |
| [`PokemonTradeService`](02-pokemon-trainers.md#pokemontradeservice-pokemon_trade) | 2. Pokémon und Trainer |
| [`QuestService`](05-story-places.md#questservice-quests) | 5. Geschichte und Orte |
| [`Random`](01-context-data.md#random-random) | 1. Kontext, Daten, Texte und Spielstände |
| [`SaveService`](01-context-data.md#saveservice-save_service) | 1. Kontext, Daten, Texte und Spielstände |
| [`SaveSlotService`](01-context-data.md#saveslotservice-save_slotsordner) | 1. Kontext, Daten, Texte und Spielstände |
| [`ShopService`](05-story-places.md#shopservice-shops) | 5. Geschichte und Orte |
| [`StatusEffect`](03-battle.md#statuseffect) | 3. Kampf |
| [`StatusRegistry`](03-battle.md#statusregistry-status_effects) | 3. Kampf |
| [`StoryService`](05-story-places.md#storyservice-story) | 5. Geschichte und Orte |
| [`ItemService`](02-pokemon-trainers.md#itemservice-item_service) | 2. Pokémon und Trainer |
| [`TimeOfDayService`](04-world.md#timeofdayservice-time_of_day) | 4. Welt |
| [`TrainerEncounterService`](05-story-places.md#trainerencounterservice-trainer_encounters) | 5. Geschichte und Orte |
| [`TrainerFactory`](02-pokemon-trainers.md#trainerfactory-trainer_factory) | 2. Pokémon und Trainer |
| [`WorldService`](04-world.md#worldservice-world) | 4. Welt |

## Was du ersetzen kannst

Pokélib **hat keinen DI-Container**. `create_game_context()` erzeugt die Services und verbindet sie miteinander, und von außen kannst du ihm keine eigenen übergeben. Du kannst das Verhalten aber auf diese Arten ändern:

| Weg | Was sich ändert | Benutzt die Bibliothek deinen Code? |
|---|---|---|
| **Injektion**: du übergibst dein Objekt an eine Methode | `BattleController`, `BattleObserver`, `BattleFight` | ja |
| **Register**: du registrierst dein Objekt unter einem Namen | `BattleAI`, `GameEvent`, `DescriptiveEvent` | ja |
| **Events**: du ersetzt die Regel einer Aktion (kaufen, heilen, belohnen...) | [fast jede Aktion](07-events.md) | ja |
| **Daten**: du änderst die JSON-Dateien | Arten, Attacken, Karten, numerische Regeln, Texte | ja |
| **Hülle**: du umhüllst einen Service mit einer eigenen Klasse | jede Service-Schnittstelle | nein, nur dein Spiel |

### Entität für Entität

| Entität | Ersetzbar? | Wie |
|---|---|---|
| `BattleController` | ja | du übergibst ihn an `battle_engine.run` oder `trainer_encounters.challenge` |
| `BattleObserver` | ja | wie oben |
| `BattleAI` | ja, auch die Standard-KIs | `battle_ais.add(id, factory)` |
| `GameEvent` | ja, auch die Standard-Events | `events.add` oder `events.replace` |
| `DescriptiveEvent` | nur hinzufügen | `descriptive_events.add` |
| `DataRepository` | nein | du änderst die JSONs |
| `LocalizationService` | nein | du änderst die JSONs in `locales/` |
| `Random` | nein | du legst nur den Seed fest |
| alle anderen Services | nein | Events, Daten oder Hülle |
| Modelle (`Pokemon`, `Player`, ...) | nein | die Bibliothek erzeugt sie; deine eigenen Daten fügst du mit Flags und `settings` hinzu |

Viele Services prüfen nur, ob die Aktion zulässig ist, und überlassen die Regel dann einem Event. Dieses Event zu ersetzen ist der stärkste Weg, einen Service zu ändern. Jede Karte weist darauf hin.

## Die Startoptionen

```python
game = pokelib.create_game_context(
    data_override_directory="my_game/data",
    language="de",
    random_seed=42,
)
```

| Feld | Wenn es fehlt |
|---|---|
| `data_override_directory` | es werden nur die in der Bibliothek enthaltenen Daten benutzt |
| `language` | `"en"` |
| `random_seed` | jedes Spiel anders |

Deine Dateien überdecken die enthaltenen **eine nach der anderen**. Du kannst nur die behalten, die du änderst.

## Die Hülle

Sie dient dazu, vor einen Service eine eigene Regel zu setzen. Du schreibst eine Klasse mit derselben Schnittstelle, die an das Original delegiert:

```python
class MasterBallBehalten:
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

Dein Spiel benutzt die Hülle anstelle des Services:

```python
shops = MasterBallBehalten(game.shops)

shops.sell(player, "master_ball", 1)
```

Drei Dinge, die du wissen solltest:

- `game.shops` gibt weiterhin das Original zurück. Gib die Hülle an deine Klassen weiter, zum Beispiel im Konstruktor.
- Die Services der Bibliothek, die einander benutzen, ignorieren die Hülle. Jede Karte hat die Zeile **Von der Bibliothek benutzt in**: Wenn sie nicht leer ist, kommt dein Code dort nicht an.
- In einem Event ist `context.game` der ursprüngliche Kontext. Wenn du die Hülle brauchst, übergib sie dem Konstruktor des Events.

Wenn die Bibliothek von innen einen eigenen Service von dir benutzen soll, musst du heute `src/impl/GameContext.cpp` ändern.
