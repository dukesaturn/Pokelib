# 0. Référence

[← Index de la documentation](../00-index.md)

Le [guide](../00-index.md#le-guide) explique comment on construit un jeu. La référence dit, pour chaque pièce : ce qu'elle expose, ce que tu peux en faire et si tu peux la remplacer.

| # | Page | Contient |
|---|---|---|
| 1 | [Contexte, données, textes et sauvegardes](01-context-data.md) | `GameContext`, `data`, `localization`, `random`, `save_service`, `save_slots()` |
| 2 | [Pokémon et dresseurs](02-pokemon-trainers.md) | fabriques, évolutions, amitié, cadeaux, objets, pension, échanges |
| 3 | [Combat](03-battle.md) | moteur, controller, observer, IA, sessions |
| 4 | [Monde](04-world.md) | déplacement, exploration, rencontres, interactions, horloge |
| 5 | [Histoire et lieux](05-story-places.md) | drapeaux, quêtes, événements, scènes, boutiques, Centre, défaite, dresseurs sur la carte |
| 6 | [Modèles](06-models.md) | `Pokemon`, `Player`, `Bag`, `GameState`, données de jeu, combat, monde |
| 7 | [Événements](07-events.md) | événements standard, événements de combat, scènes |

## Cherche par nom

| Nom | Page |
|---|---|
| [`BattleAI`](03-battle.md#battleai) | 3. Combat |
| [`BattleAIRegistry`](03-battle.md#battleairegistry--battle_ais) | 3. Combat |
| [`BattleController`](03-battle.md#battlecontroller) | 3. Combat |
| [`BattleEngine`](03-battle.md#battleengine--battle_engine) | 3. Combat |
| [`BattleObserver`](03-battle.md#battleobserver) | 3. Combat |
| [`BattleSessionService`](03-battle.md#battlesessionservice--battle_sessions) | 3. Combat |
| [`BreedingService`](02-pokemon-trainers.md#breedingservice--breeding) | 2. Pokémon et dresseurs |
| [`CenterService`](05-story-places.md#centerservice--center) | 5. Histoire et lieux |
| [`ClockService`](04-world.md#clockservice--clock) | 4. Monde |
| [`DataRepository`](01-context-data.md#datarepository--data) | 1. Contexte, données, textes et sauvegardes |
| [`DefeatService`](05-story-places.md#defeatservice--defeat) | 5. Histoire et lieux |
| [`DescriptiveEventService`](05-story-places.md#descriptiveeventservice--descriptive_events) | 5. Histoire et lieux |
| [`EncounterService`](04-world.md#encounterservice--encounters) | 4. Monde |
| [`EventService`](05-story-places.md#eventservice--events) | 5. Histoire et lieux |
| [`EvolutionService`](02-pokemon-trainers.md#evolutionservice--evolutions) | 2. Pokémon et dresseurs |
| [`ExplorationService`](04-world.md#explorationservice--exploration) | 4. Monde |
| [`FriendshipService`](02-pokemon-trainers.md#friendshipservice--friendship) | 2. Pokémon et dresseurs |
| [`GameContext`](01-context-data.md#gamecontext) | 1. Contexte, données, textes et sauvegardes |
| [`GameEvent`](07-events.md#gameevent) | 7. Événements |
| [`GameState`](06-models.md#gamestate) | 6. Modèles |
| [`GiftService`](02-pokemon-trainers.md#giftservice--gifts) | 2. Pokémon et dresseurs |
| [`LocalizationService`](01-context-data.md#localizationservice--localization) | 1. Contexte, données, textes et sauvegardes |
| [`InteractionService`](04-world.md#interactionservice--interactions) | 4. Monde |
| [`ObedienceService`](02-pokemon-trainers.md#obedienceservice--obedience) | 2. Pokémon et dresseurs |
| [`PokedexService`](02-pokemon-trainers.md#pokedexservice--pokedex) | 2. Pokémon et dresseurs |
| [`Pokemon`](06-models.md#pokemon) | 6. Modèles |
| [`PokemonFactory`](02-pokemon-trainers.md#pokemonfactory--pokemon_factory) | 2. Pokémon et dresseurs |
| [`PokemonTradeService`](02-pokemon-trainers.md#pokemontradeservice--pokemon_trade) | 2. Pokémon et dresseurs |
| [`QuestService`](05-story-places.md#questservice--quests) | 5. Histoire et lieux |
| [`Random`](01-context-data.md#random--random) | 1. Contexte, données, textes et sauvegardes |
| [`SaveService`](01-context-data.md#saveservice--save_service) | 1. Contexte, données, textes et sauvegardes |
| [`SaveSlotService`](01-context-data.md#saveslotservice--save_slotsdossier) | 1. Contexte, données, textes et sauvegardes |
| [`ShopService`](05-story-places.md#shopservice--shops) | 5. Histoire et lieux |
| [`StatusEffect`](03-battle.md#statuseffect) | 3. Combat |
| [`StatusRegistry`](03-battle.md#statusregistry--status_effects) | 3. Combat |
| [`StoryService`](05-story-places.md#storyservice--story) | 5. Histoire et lieux |
| [`ItemService`](02-pokemon-trainers.md#itemservice--item_service) | 2. Pokémon et dresseurs |
| [`TimeOfDayService`](04-world.md#timeofdayservice--time_of_day) | 4. Monde |
| [`TrainerEncounterService`](05-story-places.md#trainerencounterservice--trainer_encounters) | 5. Histoire et lieux |
| [`TrainerFactory`](02-pokemon-trainers.md#trainerfactory--trainer_factory) | 2. Pokémon et dresseurs |
| [`WorldService`](04-world.md#worldservice--world) | 4. Monde |

## Ce que tu peux remplacer

Pokélib **n'a pas de conteneur DI**. `create_game_context()` crée les services et les relie entre eux, et de l'extérieur tu ne peux pas lui en passer de tiens. Tu peux cependant changer le comportement de ces façons :

| Façon | Ce qui change | La bibliothèque utilise ton code ? |
|---|---|---|
| **Injection** : tu passes ton objet à une méthode | `BattleController`, `BattleObserver`, `BattleFight` | oui |
| **Registre** : tu enregistres ton objet sous un nom | `BattleAI`, `GameEvent`, `DescriptiveEvent` | oui |
| **Événements** : tu remplaces la règle d'une action (acheter, soigner, récompenser...) | [presque chaque action](07-events.md) | oui |
| **Données** : tu changes les fichiers JSON | espèces, capacités, cartes, règles numériques, textes | oui |
| **Enveloppe** : tu enveloppes un service dans une classe à toi | n'importe quelle interface de service | non, seulement ton jeu |

### Entité par entité

| Entité | Remplaçable ? | Comment |
|---|---|---|
| `BattleController` | oui | tu le passes à `battle_engine.run` ou `trainer_encounters.challenge` |
| `BattleObserver` | oui | comme ci-dessus |
| `BattleAI` | oui, même les standard | `battle_ais.add(id, fabrique)` |
| `GameEvent` | oui, même les standard | `events.add` ou `events.replace` |
| `DescriptiveEvent` | seulement ajouter | `descriptive_events.add` |
| `DataRepository` | non | tu changes les JSON |
| `LocalizationService` | non | tu changes les JSON dans `locales/` |
| `Random` | non | tu fixes seulement le seed |
| tous les autres services | non | événements, données ou enveloppe |
| modèles (`Pokemon`, `Player`, ...) | non | c'est la bibliothèque qui les crée ; tu ajoutes tes données avec drapeaux et `settings` |

Beaucoup de services se contentent de vérifier que l'action est licite, puis laissent la règle à un événement. Remplacer cet événement est la façon la plus forte de changer un service. Chaque fiche l'indique.

## Les options de démarrage

```python
game = pokelib.create_game_context(
    data_override_directory="my_game/data",
    language="fr",
    random_seed=42,
)
```

| Champ | S'il manque |
|---|---|
| `data_override_directory` | on n'utilise que les données incluses dans la bibliothèque |
| `language` | `"en"` |
| `random_seed` | partie toujours différente |

Tes fichiers recouvrent ceux inclus **un par un**. Tu peux ne garder que ceux que tu changes.

## L'enveloppe

Elle sert quand tu veux ajouter une règle à toi devant un service. Tu écris une classe avec la même interface, qui délègue à l'original :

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

Ton jeu utilise l'enveloppe à la place du service :

```python
shops = KeepMasterBall(game.shops)

shops.sell(player, "master_ball", 1)
```

Trois choses à savoir :

- `game.shops` renvoie toujours l'original. Passe l'enveloppe à tes classes, par exemple dans le constructeur.
- Les services de la bibliothèque qui s'utilisent entre eux ignorent l'enveloppe. Chaque fiche a la ligne **Utilisé par la bibliothèque dans** : si elle n'est pas vide, ton code n'y arrive pas.
- Dans un événement, `context.game` est le contexte d'origine. Si tu as besoin de l'enveloppe, passe-la au constructeur de l'événement.

Si tu as besoin que la bibliothèque utilise un service à toi de l'intérieur, aujourd'hui tu dois modifier `src/impl/GameContext.cpp`.
