# 0. Référence

[← Index de la documentation](../00-index.md)

Le [guide](../00-index.md#le-guide) explique comment on construit un jeu. La référence dit, pour chaque pièce : ce qu'elle expose, ce que tu peux en faire et si tu peux la remplacer.

| # | Page | Contient |
|---|---|---|
| 1 | [Contexte, données, textes et sauvegardes](01-context-data.md) | `IGameContext`, `data()`, `localization()`, `random()`, `saveService()`, `saveSlots()` |
| 2 | [Pokémon et dresseurs](02-pokemon-trainers.md) | fabriques, évolutions, amitié, cadeaux, objets, pension, échanges |
| 3 | [Combat](03-battle.md) | moteur, controller, observer, IA, sessions |
| 4 | [Monde](04-world.md) | mouvement, exploration, rencontres, interactions, horloge |
| 5 | [Histoire et lieux](05-story-places.md) | drapeaux, quêtes, événements, scènes, boutiques, Centre, défaite, dresseurs sur la carte |
| 6 | [Modèles](06-models.md) | `Pokemon`, `Player`, `Bag`, `GameState`, données de jeu, combat, monde |
| 7 | [Événements](07-events.md) | événements standard, événements de combat, scènes |

## Chercher par nom

| Nom | Page |
|---|---|
| [`IBattleAI`](03-battle.md#ibattleai) | 3. Combat |
| [`IBattleAIRegistry`](03-battle.md#ibattleairegistry--battleais) | 3. Combat |
| [`IBattleController`](03-battle.md#ibattlecontroller) | 3. Combat |
| [`IBattleEngine`](03-battle.md#ibattleengine--battleengine) | 3. Combat |
| [`IBattleObserver`](03-battle.md#ibattleobserver) | 3. Combat |
| [`IBattleSessionService`](03-battle.md#ibattlesessionservice--battlesessions) | 3. Combat |
| [`IBreedingService`](02-pokemon-trainers.md#ibreedingservice--breeding) | 2. Pokémon et dresseurs |
| [`ICenterService`](05-story-places.md#icenterservice--center) | 5. Histoire et lieux |
| [`IClockService`](04-world.md#iclockservice--clock) | 4. Monde |
| [`IDataRepository`](01-context-data.md#idatarepository--data) | 1. Contexte, données, textes et sauvegardes |
| [`IDefeatService`](05-story-places.md#idefeatservice--defeat) | 5. Histoire et lieux |
| [`IDescriptiveEventService`](05-story-places.md#idescriptiveeventservice--descriptiveevents) | 5. Histoire et lieux |
| [`IEncounterService`](04-world.md#iencounterservice--encounters) | 4. Monde |
| [`IEventService`](05-story-places.md#ieventservice--events) | 5. Histoire et lieux |
| [`IEvolutionService`](02-pokemon-trainers.md#ievolutionservice--evolutions) | 2. Pokémon et dresseurs |
| [`IExplorationService`](04-world.md#iexplorationservice--exploration) | 4. Monde |
| [`IFriendshipService`](02-pokemon-trainers.md#ifriendshipservice--friendship) | 2. Pokémon et dresseurs |
| [`IGameContext`](01-context-data.md#igamecontext) | 1. Contexte, données, textes et sauvegardes |
| [`IGameEvent`](07-events.md#igameevent) | 7. Événements |
| [`GameState`](06-models.md#gamestate) | 6. Modèles |
| [`IGiftService`](02-pokemon-trainers.md#igiftservice--gifts) | 2. Pokémon et dresseurs |
| [`ILocalizationService`](01-context-data.md#ilocalizationservice--localization) | 1. Contexte, données, textes et sauvegardes |
| [`IInteractionService`](04-world.md#iinteractionservice--interactions) | 4. Monde |
| [`IObedienceService`](02-pokemon-trainers.md#iobedienceservice--obedience) | 2. Pokémon et dresseurs |
| [`IPokedexService`](02-pokemon-trainers.md#ipokedexservice--pokedex) | 2. Pokémon et dresseurs |
| [`Pokemon`](06-models.md#pokemon) | 6. Modèles |
| [`IPokemonFactory`](02-pokemon-trainers.md#ipokemonfactory--pokemonfactory) | 2. Pokémon et dresseurs |
| [`IPokemonTradeService`](02-pokemon-trainers.md#ipokemontradeservice--pokemontrade) | 2. Pokémon et dresseurs |
| [`IQuestService`](05-story-places.md#iquestservice--quests) | 5. Histoire et lieux |
| [`IRandom`](01-context-data.md#irandom--random) | 1. Contexte, données, textes et sauvegardes |
| [`ISaveService`](01-context-data.md#isaveservice--saveservice) | 1. Contexte, données, textes et sauvegardes |
| [`ISaveSlotService`](01-context-data.md#isaveslotservice--saveslotsdossier) | 1. Contexte, données, textes et sauvegardes |
| [`IShopService`](05-story-places.md#ishopservice--shops) | 5. Histoire et lieux |
| [`IStatusEffect`](03-battle.md#istatuseffect) | 3. Combat |
| [`IStatusRegistry`](03-battle.md#istatusregistry--statuseffects) | 3. Combat |
| [`IStoryService`](05-story-places.md#istoryservice--story) | 5. Histoire et lieux |
| [`IItemService`](02-pokemon-trainers.md#iitemservice--itemservice) | 2. Pokémon et dresseurs |
| [`ITimeOfDayService`](04-world.md#itimeofdayservice--timeofday) | 4. Monde |
| [`ITrainerEncounterService`](05-story-places.md#itrainerencounterservice--trainerencounters) | 5. Histoire et lieux |
| [`ITrainerFactory`](02-pokemon-trainers.md#itrainerfactory--trainerfactory) | 2. Pokémon et dresseurs |
| [`IWorldService`](04-world.md#iworldservice--world) | 4. Monde |

## Ce que tu peux remplacer

Pokélib **n'a pas de conteneur DI**. `createGameContext()` crée les services et les relie entre eux, et de l'extérieur tu ne peux pas lui en passer de tiens. Tu peux cependant changer le comportement de ces façons :

| Façon | Ce qui change | La bibliothèque utilise ton code ? |
|---|---|---|
| **Injection** : tu passes ton objet à une méthode | `IBattleController`, `IBattleObserver`, `BattleFight` | oui |
| **Registre** : tu enregistres ton objet sous un nom | `IBattleAI`, `IGameEvent`, `IDescriptiveEvent` | oui |
| **Événements** : tu remplaces la règle d'une action (acheter, soigner, récompenser...) | [presque chaque action](07-events.md) | oui |
| **Données** : tu changes les fichiers JSON | espèces, capacités, cartes, règles numériques, textes | oui |
| **Enveloppe** : tu enveloppes un service dans une classe à toi | n'importe quelle interface de service | non, seulement ton jeu |

### Entité par entité

| Entité | Remplaçable ? | Comment |
|---|---|---|
| `IBattleController` | oui | tu le passes à `battleEngine().run` ou `trainerEncounters().challenge` |
| `IBattleObserver` | oui | comme ci-dessus |
| `IBattleAI` | oui, même les standard | `battleAis().add(id, fabrique)` |
| `IGameEvent` | oui, même les standard | `events().add` ou `events().replace` |
| `IDescriptiveEvent` | seulement ajouter | `descriptiveEvents().add` |
| `IDataRepository` | non | tu changes les JSON |
| `ILocalizationService` | non | tu changes les JSON dans `locales/` |
| `IRandom` | non | tu fixes seulement le seed |
| tous les autres services | non | événements, données ou enveloppe |
| modèles (`Pokemon`, `Player`, ...) | non | la bibliothèque les crée ; tu ajoutes tes données avec drapeaux et `settings` |

Beaucoup de services vérifient seulement que l'action est licite, puis laissent la règle à un événement. Remplacer cet événement est la façon la plus forte de changer un service. Chaque fiche l'indique.

## Les options de démarrage

```cpp
GameOptions options;
options.dataOverrideDirectory = "my_game/data";
options.language = "it";
options.randomSeed = 42;
auto game = createGameContext(options);
```

| Champ | S'il manque |
|---|---|
| `dataOverrideDirectory` | on n'utilise que les données incluses dans la bibliothèque |
| `language` | `"en"` |
| `randomSeed` | partie toujours différente |

Tes fichiers couvrent ceux inclus **un par un**. Tu peux ne garder que ceux que tu changes.

## L'enveloppe

Elle sert quand tu veux ajouter une règle à toi devant un service. Tu écris une classe avec la même interface, qui délègue à l'original :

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

Ton jeu utilise l'enveloppe à la place du service :

```cpp
KeepMasterBall shops(game.shops());
shops.sell(player, "master_ball", 1);
```

Trois choses à savoir :

- `game.shops()` renvoie toujours l'original. Passe l'enveloppe à tes classes, par exemple dans le constructeur.
- Les services de la bibliothèque qui s'utilisent entre eux ignorent l'enveloppe. Chaque fiche a la ligne **Utilisé par la bibliothèque dans** : si elle n'est pas vide, ton code n'y arrive pas.
- Dans un événement, `context.game` est le contexte original. Si tu as besoin de l'enveloppe, passe-la au constructeur de l'événement.

Si tu as besoin que la bibliothèque utilise un service à toi de l'intérieur, aujourd'hui tu dois modifier `src/impl/GameContext.cpp`.
