# 0. Referenz

[← Dokumentationsindex](../00-index.md) · [Italiano](../../it/reference/00-index.md) · [English](../../en/reference/00-index.md) · [Français](../../fr/reference/00-index.md) · [Español](../../es/reference/00-index.md)

Der [Leitfaden](../00-index.md#der-leitfaden) erklärt, wie man ein Spiel baut. Die Referenz sagt für jedes Teil: was es bereitstellt, was du damit tun kannst und ob du es ersetzen kannst.

| # | Seite | Enthält |
|---|---|---|
| 1 | [Kontext, Daten, Texte und Spielstände](01-context-data.md) | `IGameContext`, `data()`, `localization()`, `random()`, `saveService()`, `saveSlots()` |
| 2 | [Pokémon und Trainer](02-pokemon-trainers.md) | Factories, Entwicklungen, Freundschaft, Geschenke, Items, Pension, Tausch |
| 3 | [Kampf](03-battle.md) | Engine, Controller, Observer, KI, Sitzungen |
| 4 | [Welt](04-world.md) | Bewegung, Erkundung, Begegnungen, Interaktionen, Uhr |
| 5 | [Geschichte und Orte](05-story-places.md) | Flags, Quests, Events, Szenen, Läden, Center, Niederlage, Trainer auf der Karte |
| 6 | [Modelle](06-models.md) | `Pokemon`, `Player`, `Bag`, `GameState`, Spieldaten, Kampf, Welt |
| 7 | [Events](07-events.md) | Standard-Events, Kampf-Events, Szenen |

## Nach Namen suchen

| Name | Seite |
|---|---|
| [`IBattleAI`](03-battle.md#ibattleai) | 3. Kampf |
| [`IBattleAIRegistry`](03-battle.md#ibattleairegistry-battleais) | 3. Kampf |
| [`IBattleController`](03-battle.md#ibattlecontroller) | 3. Kampf |
| [`IBattleEngine`](03-battle.md#ibattleengine-battleengine) | 3. Kampf |
| [`IBattleObserver`](03-battle.md#ibattleobserver) | 3. Kampf |
| [`IBattleSessionService`](03-battle.md#ibattlesessionservice-battlesessions) | 3. Kampf |
| [`IBreedingService`](02-pokemon-trainers.md#ibreedingservice-breeding) | 2. Pokémon und Trainer |
| [`ICenterService`](05-story-places.md#icenterservice-center) | 5. Geschichte und Orte |
| [`IClockService`](04-world.md#iclockservice-clock) | 4. Welt |
| [`IDataRepository`](01-context-data.md#idatarepository-data) | 1. Kontext, Daten, Texte und Spielstände |
| [`IDefeatService`](05-story-places.md#idefeatservice-defeat) | 5. Geschichte und Orte |
| [`IDescriptiveEventService`](05-story-places.md#idescriptiveeventservice-descriptiveevents) | 5. Geschichte und Orte |
| [`IEncounterService`](04-world.md#iencounterservice-encounters) | 4. Welt |
| [`IEventService`](05-story-places.md#ieventservice-events) | 5. Geschichte und Orte |
| [`IEvolutionService`](02-pokemon-trainers.md#ievolutionservice-evolutions) | 2. Pokémon und Trainer |
| [`IExplorationService`](04-world.md#iexplorationservice-exploration) | 4. Welt |
| [`IFriendshipService`](02-pokemon-trainers.md#ifriendshipservice-friendship) | 2. Pokémon und Trainer |
| [`IGameContext`](01-context-data.md#igamecontext) | 1. Kontext, Daten, Texte und Spielstände |
| [`IGameEvent`](07-events.md#igameevent) | 7. Events |
| [`GameState`](06-models.md#gamestate) | 6. Modelle |
| [`IGiftService`](02-pokemon-trainers.md#igiftservice-gifts) | 2. Pokémon und Trainer |
| [`ILocalizationService`](01-context-data.md#ilocalizationservice-localization) | 1. Kontext, Daten, Texte und Spielstände |
| [`IInteractionService`](04-world.md#iinteractionservice-interactions) | 4. Welt |
| [`IObedienceService`](02-pokemon-trainers.md#iobedienceservice-obedience) | 2. Pokémon und Trainer |
| [`IPokedexService`](02-pokemon-trainers.md#ipokedexservice-pokedex) | 2. Pokémon und Trainer |
| [`Pokemon`](06-models.md#pokemon) | 6. Modelle |
| [`IPokemonFactory`](02-pokemon-trainers.md#ipokemonfactory-pokemonfactory) | 2. Pokémon und Trainer |
| [`IPokemonTradeService`](02-pokemon-trainers.md#ipokemontradeservice-pokemontrade) | 2. Pokémon und Trainer |
| [`IQuestService`](05-story-places.md#iquestservice-quests) | 5. Geschichte und Orte |
| [`IRandom`](01-context-data.md#irandom-random) | 1. Kontext, Daten, Texte und Spielstände |
| [`ISaveService`](01-context-data.md#isaveservice-saveservice) | 1. Kontext, Daten, Texte und Spielstände |
| [`ISaveSlotService`](01-context-data.md#isaveslotservice-saveslotsordner) | 1. Kontext, Daten, Texte und Spielstände |
| [`IShopService`](05-story-places.md#ishopservice-shops) | 5. Geschichte und Orte |
| [`IStatusEffect`](03-battle.md#istatuseffect) | 3. Kampf |
| [`IStatusRegistry`](03-battle.md#istatusregistry-statuseffects) | 3. Kampf |
| [`IStoryService`](05-story-places.md#istoryservice-story) | 5. Geschichte und Orte |
| [`IItemService`](02-pokemon-trainers.md#iitemservice-itemservice) | 2. Pokémon und Trainer |
| [`ITimeOfDayService`](04-world.md#itimeofdayservice-timeofday) | 4. Welt |
| [`ITrainerEncounterService`](05-story-places.md#itrainerencounterservice-trainerencounters) | 5. Geschichte und Orte |
| [`ITrainerFactory`](02-pokemon-trainers.md#itrainerfactory-trainerfactory) | 2. Pokémon und Trainer |
| [`IWorldService`](04-world.md#iworldservice-world) | 4. Welt |

## Was du ersetzen kannst

Pokélib **hat keinen DI-Container**. `createGameContext()` erzeugt die Services und verbindet sie miteinander, und von außen kannst du ihm keine eigenen übergeben. Du kannst das Verhalten aber auf diese Arten ändern:

| Weg | Was sich ändert | Benutzt die Bibliothek deinen Code? |
|---|---|---|
| **Injektion**: du übergibst dein Objekt an eine Methode | `IBattleController`, `IBattleObserver`, `BattleFight` | ja |
| **Register**: du registrierst dein Objekt unter einem Namen | `IBattleAI`, `IGameEvent`, `IDescriptiveEvent` | ja |
| **Events**: du ersetzt die Regel einer Aktion (kaufen, heilen, belohnen...) | [fast jede Aktion](07-events.md) | ja |
| **Daten**: du änderst die JSON-Dateien | Arten, Attacken, Karten, numerische Regeln, Texte | ja |
| **Hülle**: du umhüllst einen Service mit einer eigenen Klasse | jede Service-Schnittstelle | nein, nur dein Spiel |

### Entität für Entität

| Entität | Ersetzbar? | Wie |
|---|---|---|
| `IBattleController` | ja | du übergibst ihn an `battleEngine().run` oder `trainerEncounters().challenge` |
| `IBattleObserver` | ja | wie oben |
| `IBattleAI` | ja, auch die Standard-KIs | `battleAis().add(id, factory)` |
| `IGameEvent` | ja, auch die Standard-Events | `events().add` oder `events().replace` |
| `IDescriptiveEvent` | nur hinzufügen | `descriptiveEvents().add` |
| `IDataRepository` | nein | du änderst die JSONs |
| `ILocalizationService` | nein | du änderst die JSONs in `locales/` |
| `IRandom` | nein | du legst nur den Seed fest |
| alle anderen Services | nein | Events, Daten oder Hülle |
| Modelle (`Pokemon`, `Player`, ...) | nein | die Bibliothek erzeugt sie; deine eigenen Daten fügst du mit Flags und `settings` hinzu |

Viele Services prüfen nur, ob die Aktion zulässig ist, und überlassen die Regel dann einem Event. Dieses Event zu ersetzen ist der stärkste Weg, einen Service zu ändern. Jede Karte weist darauf hin.

## Die Startoptionen

```cpp
GameOptions options;
options.dataOverrideDirectory = "my_game/data";
options.language = "de";
options.randomSeed = 42;
auto game = createGameContext(options);
```

| Feld | Wenn es fehlt |
|---|---|
| `dataOverrideDirectory` | es werden nur die in der Bibliothek enthaltenen Daten benutzt |
| `language` | `"en"` |
| `randomSeed` | jedes Spiel anders |

Deine Dateien überdecken die enthaltenen **eine nach der anderen**. Du kannst nur die behalten, die du änderst.

## Die Hülle

Sie dient dazu, vor einen Service eine eigene Regel zu setzen. Du schreibst eine Klasse mit derselben Schnittstelle, die an das Original delegiert:

```cpp
class MasterBallBehalten final : public IShopService {
public:
    explicit MasterBallBehalten(IShopService& inner) : inner_(inner) {}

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

Dein Spiel benutzt die Hülle anstelle des Services:

```cpp
MasterBallBehalten shops(game.shops());
shops.sell(player, "master_ball", 1);
```

Drei Dinge, die du wissen solltest:

- `game.shops()` gibt weiterhin das Original zurück. Gib die Hülle an deine Klassen weiter, zum Beispiel im Konstruktor.
- Die Services der Bibliothek, die einander benutzen, ignorieren die Hülle. Jede Karte hat die Zeile **Von der Bibliothek benutzt in**: Wenn sie nicht leer ist, kommt dein Code dort nicht an.
- In einem Event ist `context.game` der ursprüngliche Kontext. Wenn du die Hülle brauchst, übergib sie dem Konstruktor des Events.

Wenn die Bibliothek von innen einen eigenen Service von dir benutzen soll, musst du heute `src/impl/GameContext.cpp` ändern.
