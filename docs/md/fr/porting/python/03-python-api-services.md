# API Python : services

retour au [guide Python](01-python.md)

<!-- Généré par scripts/build_python_api.py à partir de porting/Python/pokelib/_native.pyi. Ne pas modifier à la main. -->

Tous les services de la bibliothèque, avec chaque membre que le paquet Python expose. La colonne **C++** est le correspondant dans la bibliothèque ; la sémantique est décrite dans la [référence](reference/00-index.md), liée sur chaque service. Un tiret indique que le membre n'existe qu'en Python (il adapte un idiome C++).

**Comment lire les tableaux.** Les types sont des types Python ; `X or None` signifie la valeur ou `None`. Les paramètres peuvent se passer par nom avec les noms indiqués. Les membres `propriété` se lisent sans parenthèses ; `propriété (l/é)` peuvent être assignés. Les listes et structures renvoyées par les propriétés sont des copies.

## Classes à étendre

Elles sont définies en Python (`pokelib/__init__.py`). Étends-les et passe une instance au service correspondant. Les méthodes non marquées **abstraite** ont un comportement par défaut que tu peux garder.

### BattleController

| Membre | Type | Description |
|---|---|---|
| `choose_action(battle)` | abstraite | Appelé quand le côté du joueur doit agir. Reçoit la vue `Battle` et renvoie une `BattleAction`. |
| `choose_switch(battle)` | abstraite | Appelé après un K.O. Renvoie l'index dans l'équipe à envoyer sur le terrain. |

### BattleObserver

| Membre | Type | Description |
|---|---|---|
| `on_event(event)` | abstraite | Appelé pour chaque `BattleEvent`. Utilise `describe_battle_event(event, game.localization)` pour le texte. |

### BattleAI

| Membre | Type | Description |
|---|---|---|
| `choose_action(battle, side, slot)` | abstraite | Comme le controller, pour une place d'un côté. |
| `choose_switch(battle, side)` | abstraite | Comme le controller, pour un côté. |

### GameEvent

| Membre | Type | Description |
|---|---|---|
| `id()` | abstraite | L'id de l'événement que cette classe implémente (`"level_up"`, un à toi, ...). |
| `run(context)` | abstraite | Reçoit un `EventContext` avec `game`, `player`, `subject`, `index`, `amount`. |

### DescriptiveEvent

| Membre | Type | Description |
|---|---|---|
| `id()` | abstraite | L'id de la scène. |
| `prepare(context)` | par défaut | Part en premier : fige le monde, prépare la scène. |
| `run(context)` | abstraite | La scène proprement dite. |
| `finish(context)` | par défaut | Part en dernier : rend le contrôle. |

### StatusEffect

| Membre | Type | Description |
|---|---|---|
| `id()` | abstraite | L'id du statut auquel appartient le comportement (`"burn"`, un à toi, ...). |
| `initial_counter(random, config)` | par défaut | Le compteur quand le statut est appliqué (par exemple les tours de sommeil). |
| `phase()` | par défaut | `StatusPhase.BEFORE_FLINCH` ou `AFTER_FLINCH` : quand `before_action` tourne. |
| `before_action(counter, random, config)` | par défaut | Tourne avant que le Pokémon agisse. Modifie `counter.value` et renvoie un `StatusTurn`. |
| `residual_damage(counter, max_hp, config)` | par défaut | PV perdus en fin de tour. Peut modifier `counter.value`. |
| `modify_speed(speed)` | par défaut | Renvoie la vitesse à utiliser. |
| `physical_attack_multiplier(config)` | par défaut | Multiplicateur sur les attaques physiques. |
| `catch_bonus(config)` | par défaut | Bonus sur la probabilité de capture. |
| `cured_by(cure)` | par défaut | Si un soin pour `cure` guérit ce statut. |

## GameContext

L'objet qui contient toute la bibliothèque. Chaque service est une propriété en lecture seule ; les deux méthodes créent une partie et ouvrent un dossier de sauvegardes.

**Accès:** `create_game_context()` · **Classe C++:** [`IGameContext`](reference/01-context-data.md#gamecontext)

| Membre | Type | C++ | Description |
|---|---|---|---|
| `battle_ais: BattleAIRegistry` | propriété | `battleAis` | Les IA adverses nommées. Enregistre la tienne avec une fonction de création. |
| `battle_engine: BattleEngine` | propriété | `battleEngine` | Exécute un combat entier à partir d'un `BattleSetup`, en demandant à ton controller quoi faire. |
| `battle_sessions: BattleSessionService` | propriété | `battleSessions` | Combats pour jeux à images : ils tournent sur un thread en arrière-plan et tu fais `poll()` et `answer()` à chaque image. |
| `breeding: BreedingService` | propriété | `breeding` | La pension : compatibilité, œufs, éclosion. |
| `center: CenterService` | propriété | `center` | Le Centre Pokémon : soins, PC et dépôt d'objets. |
| `clock: ClockService` | propriété | `clock` | L'horloge de jeu : jour, heure, minute, avec la plage de la journée. |
| `data: DataRepository` | propriété | `data` | Accès en lecture seule à toutes les données de jeu : espèces, capacités, objets, cartes, dresseurs, quêtes, boutiques et configuration. |
| `defeat: DefeatService` | propriété | `defeat` | Ce qui se passe quand le joueur perd : argent perdu, où il se réveille. |
| `descriptive_events: DescriptiveEventService` | propriété | `descriptiveEvents` | Scènes à monde figé (intro, cérémonies) : préparation, exécution, enchaînement. |
| `encounters: EncounterService` | propriété | `encounters` | Les Pokémon sauvages : tables, tirages dans les hautes herbes, pêche et repousses. |
| `events: EventService` | propriété | `events` | Les règles du jeu comme événements : les ajouter, les remplacer, les lancer et les observer. |
| `evolutions: EvolutionService` | propriété | `evolutions` | Contrôle et exécute les évolutions d'un membre de l'équipe, en lançant l'événement `evolution`. |
| `exploration: ExplorationService` | propriété | `exploration` | Un appel par touche appuyée : `step` marche, `confirm` parle, ramasse ou entre ; `view` dit quoi dessiner. |
| `friendship: FriendshipService` | propriété | `friendship` | Change l'amitié d'un membre de l'équipe et lance `friendship_changed`. |
| `gifts: GiftService` | propriété | `gifts` | Donne un Pokémon au joueur (équipe, puis PC) ou enregistre le choix d'un starter, avec les bons événements. |
| `interactions: InteractionService` | propriété | `interactions` | Ce qui se passe quand le joueur appuie sur la touche action devant quelque chose. |
| `item_service: ItemService` | propriété | `itemService` | Utilise les objets sur les Pokémon : potions, pierres d'évolution, CT, PP et ainsi de suite. |
| `localization: LocalizationService` | propriété | `localization` | Les textes dans la langue courante : `text(clé, **paramètres)` remplit les `{paramètres}`. |
| `obedience: ObedienceService` | propriété | `obedience` | Établit jusqu'à quel niveau les Pokémon du joueur obéissent et si l'un d'eux le fait. |
| `pokedex: PokedexService` | propriété | `pokedex` | Enregistre les Pokémon comme vus ou capturés et les compte. |
| `pokemon_factory: PokemonFactory` | propriété | `pokemonFactory` | Crée des Pokémon à partir d'une espèce et d'un niveau, d'une `PokemonSpec` complète ou d'un `PokemonState` sauvegardé. |
| `pokemon_trade: PokemonTradeService` | propriété | `pokemonTrade` | Échange deux Pokémon entre deux joueurs, avec les évolutions par échange. |
| `quests: QuestService` | propriété | `quests` | Les quêtes : état, objectifs, démarrage, achèvement et progression automatique. |
| `random: Random` | propriété | `random` | Le générateur de nombres aléatoires du contexte. Avec `random_seed`, les parties sont reproductibles. |
| `save_service: SaveService` | propriété | `saveService` | Transforme un `Player` ou un `GameState` en texte JSON ou en fichier, et inversement. |
| `shops: ShopService` | propriété | `shops` | Achat et vente dans la boutique où se trouve le joueur. |
| `status_effects: StatusRegistry` | propriété | `statusEffects` | Le comportement de chaque condition de statut. Ajoute-en ou remplace-en une avec une sous-classe de `StatusEffect`. |
| `story: StoryService` | propriété | `story` | Les drapeaux de l'histoire : les poser, les retirer, les vérifier et contrôler des listes de conditions. |
| `time_of_day: TimeOfDayService` | propriété | `timeOfDay` | Les plages de la journée (matin, jour, nuit...) et celle à laquelle appartient une heure. |
| `trainer_encounters: TrainerEncounterService` | propriété | `trainerEncounters` | Les dresseurs sur la carte : qui voit le joueur, si le défi est possible et le combat lui-même. |
| `trainer_factory: TrainerFactory` | propriété | `trainerFactory` | Crée le joueur et les dresseurs PNJ décrits dans les données. |
| `world: WorldService` | propriété | `world` | Le bas niveau du monde : où tu es, si tu peux marcher, entrer, sortir, voler, casser un rocher. |
| `new_game(id: str, name: str) -> GameState` | méthode | `newGame` |  |
| `save_slots(directory: str or PathLike) -> SaveSlotService` | méthode | `saveSlots` |  |

## DataRepository

Accès en lecture seule à toutes les données de jeu : espèces, capacités, objets, cartes, dresseurs, quêtes, boutiques et configuration.

**Accès:** `game.data` · **Classe C++:** [`IDataRepository`](reference/01-context-data.md#datarepository--data)

| Membre | Type | C++ |
|---|---|---|
| `ability(id: str) -> AbilityData` | méthode | `ability` |
| `all_abilities() -> list[AbilityData]` | méthode | `allAbilities` |
| `all_buildings() -> list[BuildingData]` | méthode | `allBuildings` |
| `all_items() -> list[ItemData]` | méthode | `allItems` |
| `all_maps() -> list[MapData]` | méthode | `allMaps` |
| `all_moves() -> list[MoveData]` | méthode | `allMoves` |
| `all_quests() -> list[QuestData]` | méthode | `allQuests` |
| `all_shops() -> list[ShopData]` | méthode | `allShops` |
| `all_species() -> list[SpeciesData]` | méthode | `allSpecies` |
| `all_trainers() -> list[TrainerData]` | méthode | `allTrainers` |
| `battle_config() -> BattleConfig` | méthode | `battleConfig` |
| `building(id: str) -> BuildingData` | méthode | `building` |
| `find_ability(id: str) -> AbilityData or None` | méthode | `findAbility` |
| `find_building(id: str) -> BuildingData or None` | méthode | `findBuilding` |
| `find_growth_rate(id: str) -> GrowthRate or None` | méthode | `findGrowthRate` |
| `find_item(id: str) -> ItemData or None` | méthode | `findItem` |
| `find_map(id: str) -> MapData or None` | méthode | `findMap` |
| `find_move(id: str) -> MoveData or None` | méthode | `findMove` |
| `find_nature(id: str) -> Nature or None` | méthode | `findNature` |
| `find_quest(id: str) -> QuestData or None` | méthode | `findQuest` |
| `find_shop(id: str) -> ShopData or None` | méthode | `findShop` |
| `find_species(id: str) -> SpeciesData or None` | méthode | `findSpecies` |
| `find_species_by_dex(number: int) -> SpeciesData or None` | méthode | `findSpeciesByDex` |
| `find_trainer(id: str) -> TrainerData or None` | méthode | `findTrainer` |
| `game_config() -> GameConfig` | méthode | `gameConfig` |
| `growth_rate(id: str) -> GrowthRate` | méthode | `growthRate` |
| `growth_rates() -> list[GrowthRate]` | méthode | `growthRates` |
| `is_known_flag(flag: str) -> bool` | méthode | `isKnownFlag` |
| `item(id: str) -> ItemData` | méthode | `item` |
| `map(id: str) -> MapData` | méthode | `map` |
| `move(id: str) -> MoveData` | méthode | `move` |
| `nature(id: str) -> Nature` | méthode | `nature` |
| `natures() -> list[Nature]` | méthode | `natures` |
| `new_game_config() -> NewGameConfig` | méthode | `newGameConfig` |
| `quest(id: str) -> QuestData` | méthode | `quest` |
| `shop(id: str) -> ShopData` | méthode | `shop` |
| `species(id: str) -> SpeciesData` | méthode | `species` |
| `status_effects() -> StatusRegistry` | méthode | `statusEffects` |
| `trainer(id: str) -> TrainerData` | méthode | `trainer` |
| `types() -> TypeChart` | méthode | `types` |
| `world_config() -> WorldConfig` | méthode | `worldConfig` |

## LocalizationService

Les textes dans la langue courante : `text(clé, **paramètres)` remplit les `{paramètres}`.

**Accès:** `game.localization` · **Classe C++:** [`ILocalizationService`](reference/01-context-data.md#localizationservice--localization)

| Membre | Type | C++ |
|---|---|---|
| `default_language: str` | propriété | `defaultLanguage` |
| `has(key: str) -> bool` | méthode | `has` |
| `language_name(language: str) -> str` | méthode | `languageName` |
| `languages() -> list[str]` | méthode | `languages` |
| `text(arg0: str) -> str` | méthode | `text` |
| `language: str` | constante | — |

## Random

Le générateur de nombres aléatoires du contexte. Avec `random_seed`, les parties sont reproductibles.

**Accès:** `game.random` · **Classe C++:** [`IRandom`](reference/01-context-data.md#random--random)

| Membre | Type | C++ |
|---|---|---|
| `chance(percent: int) -> bool` | méthode | `chance` |
| `next_double() -> float` | méthode | `nextDouble` |
| `next_int(min_inclusive: int, max_inclusive: int) -> int` | méthode | `nextInt` |

## SaveService

Transforme un `Player` ou un `GameState` en texte JSON ou en fichier, et inversement.

**Accès:** `game.save_service` · **Classe C++:** [`ISaveService`](reference/01-context-data.md#saveservice--save_service)

| Membre | Type | C++ |
|---|---|---|
| `describe(file: str or PathLike) -> SaveSummary` | méthode | `describe` |
| `deserialize(text: str) -> Player` | méthode | `deserialize` |
| `deserialize_state(text: str) -> GameState` | méthode | `deserializeState` |
| `load(file: str or PathLike) -> Player` | méthode | `load` |
| `load_state(file: str or PathLike) -> GameState` | méthode | `loadState` |
| `save(player: Player, file: str or PathLike) -> None` | méthode | `save` |
| `save(state: GameState, file: str or PathLike) -> None` | méthode | `save` |
| `save_game(state: GameState, file: str or PathLike) -> None` | méthode | `saveGame` |
| `serialize(player: Player) -> str` | méthode | `serialize` |
| `serialize(state: GameState) -> str` | méthode | `serialize` |

## SaveSlotService

Des slots de sauvegarde nommés dans un dossier : liste, sauvegarde, chargement, suppression.

**Accès:** `game.save_slots(directory)` · **Classe C++:** [`ISaveSlotService`](reference/01-context-data.md#saveslotservice--save_slotsdossier)

| Membre | Type | C++ |
|---|---|---|
| `directory: Path` | propriété | `directory` |
| `exists(slot: str) -> bool` | méthode | `exists` |
| `list() -> list[SaveSlotInfo]` | méthode | `list` |
| `load(slot: str) -> GameState` | méthode | `load` |
| `path(slot: str) -> Path` | méthode | `path` |
| `remove(slot: str) -> bool` | méthode | `remove` |
| `save(slot: str, state: GameState) -> None` | méthode | `save` |

## PokemonFactory

Crée des Pokémon à partir d'une espèce et d'un niveau, d'une `PokemonSpec` complète ou d'un `PokemonState` sauvegardé.

**Accès:** `game.pokemon_factory` · **Classe C++:** [`IPokemonFactory`](reference/02-pokemon-trainers.md#pokemonfactory--pokemon_factory)

| Membre | Type | C++ |
|---|---|---|
| `create(spec: PokemonSpec) -> Pokemon` | méthode | `create` |
| `create(species: str, level: int) -> Pokemon` | méthode | `create` |
| `restore(state: PokemonState) -> Pokemon` | méthode | `restore` |

## TrainerFactory

Crée le joueur et les dresseurs PNJ décrits dans les données.

**Accès:** `game.trainer_factory` · **Classe C++:** [`ITrainerFactory`](reference/02-pokemon-trainers.md#trainerfactory--trainer_factory)

| Membre | Type | C++ |
|---|---|---|
| `create_npc(id: str) -> Npc` | méthode | `createNpc` |
| `create_player(id: str, name: str) -> Player` | méthode | `createPlayer` |

## EvolutionService

Contrôle et exécute les évolutions d'un membre de l'équipe, en lançant l'événement `evolution`.

**Accès:** `game.evolutions` · **Classe C++:** [`IEvolutionService`](reference/02-pokemon-trainers.md#evolutionservice--evolutions)

| Membre | Type | C++ |
|---|---|---|
| `evolve(player: Player, party_index: int) -> str or None` | méthode | `evolve` |
| `evolve_to(player: Player, index: int, species: str) -> None` | méthode | `evolveTo` |
| `pending(player: Player, party_index: int) -> str or None` | méthode | `pending` |

## FriendshipService

Change l'amitié d'un membre de l'équipe et lance `friendship_changed`.

**Accès:** `game.friendship` · **Classe C++:** [`IFriendshipService`](reference/02-pokemon-trainers.md#friendshipservice--friendship)

| Membre | Type | C++ |
|---|---|---|
| `change(player: Player, party_index: int, delta: int) -> int` | méthode | `change` |

## GiftService

Donne un Pokémon au joueur (équipe, puis PC) ou enregistre le choix d'un starter, avec les bons événements.

**Accès:** `game.gifts` · **Classe C++:** [`IGiftService`](reference/02-pokemon-trainers.md#giftservice--gifts)

| Membre | Type | C++ |
|---|---|---|
| `choose_starter(player: Player, pokemon: Pokemon) -> ReceiveDestination` | méthode | `chooseStarter` |
| `give(player: Player, pokemon: Pokemon) -> ReceiveDestination` | méthode | `give` |

## ItemService

Utilise les objets sur les Pokémon : potions, pierres d'évolution, CT, PP et ainsi de suite.

**Accès:** `game.item_service` · **Classe C++:** [`IItemService`](reference/02-pokemon-trainers.md#itemservice--item_service)

| Membre | Type | C++ |
|---|---|---|
| `can_use(item: ItemData, target: Pokemon, context: ItemUseContext or None = None) -> bool` | méthode | `canUse` |
| `use(item: ItemData, target: Pokemon, context: ItemUseContext or None = None) -> ItemUseResult` | méthode | `use` |
| `use_from_bag(bag: Bag, item_id: str, target: Pokemon, context: ItemUseContext or None = None) -> ItemUseResult` | méthode | `useFromBag` |
| `use_on_party(player: Player, item_id: str, party_index: int, context: ItemUseContext or None = None) -> ItemUseResult` | méthode | `useOnParty` |

## PokedexService

Enregistre les Pokémon comme vus ou capturés et les compte.

**Accès:** `game.pokedex` · **Classe C++:** [`IPokedexService`](reference/02-pokemon-trainers.md#pokedexservice--pokedex)

| Membre | Type | C++ |
|---|---|---|
| `caught_count(player: Player) -> int` | méthode | `caughtCount` |
| `register_caught(player: Player, species: str) -> None` | méthode | `registerCaught` |
| `register_seen(player: Player, species: str) -> None` | méthode | `registerSeen` |
| `seen_count(player: Player) -> int` | méthode | `seenCount` |

## ObedienceService

Établit jusqu'à quel niveau les Pokémon du joueur obéissent et si l'un d'eux le fait.

**Accès:** `game.obedience` · **Classe C++:** [`IObedienceService`](reference/02-pokemon-trainers.md#obedienceservice--obedience)

| Membre | Type | C++ |
|---|---|---|
| `level(player: Player) -> int` | méthode | `level` |
| `obeys(player: Player, pokemon: Pokemon) -> bool` | méthode | `obeys` |
| `raise_level(player: Player, level: int) -> None` | méthode | — |

## BreedingService

La pension : compatibilité, œufs, éclosion.

**Accès:** `game.breeding` · **Classe C++:** [`IBreedingService`](reference/02-pokemon-trainers.md#breedingservice--breeding)

| Membre | Type | C++ |
|---|---|---|
| `collect_egg(player: Player) -> bool` | méthode | `collectEgg` |
| `compatible(a: Pokemon, b: Pokemon) -> bool` | méthode | `compatible` |
| `deposit(player: Player, party_index: int) -> bool` | méthode | `deposit` |
| `egg_chance_percent(a: Pokemon, b: Pokemon) -> int` | méthode | `eggChancePercent` |
| `has_egg(player: Player) -> bool` | méthode | `hasEgg` |
| `make_egg(player: Player, a: Pokemon, b: Pokemon) -> Pokemon` | méthode | `makeEgg` |
| `step(player: Player, steps: int) -> None` | méthode | `step` |
| `step_eggs(player: Player, steps: int) -> list[int]` | méthode | `stepEggs` |
| `withdraw(player: Player, slot: int) -> bool` | méthode | `withdraw` |

## PokemonTradeService

Échange deux Pokémon entre deux joueurs, avec les évolutions par échange.

**Accès:** `game.pokemon_trade` · **Classe C++:** [`IPokemonTradeService`](reference/02-pokemon-trainers.md#pokemontradeservice--pokemon_trade)

| Membre | Type | C++ |
|---|---|---|
| `can_trade(first: Player, first_index: int, second: Player, second_index: int) -> bool` | méthode | `canTrade` |
| `trade(first: Player, first_index: int, second: Player, second_index: int) -> PokemonTradeResult` | méthode | `trade` |

## BattleEngine

Exécute un combat entier à partir d'un `BattleSetup`, en demandant à ton controller quoi faire.

**Accès:** `game.battle_engine` · **Classe C++:** [`IBattleEngine`](reference/03-battle.md#battleengine--battle_engine)

| Membre | Type | C++ |
|---|---|---|
| `run(setup: BattleSetup, controller: BattleController or NativeBattleController, observer: BattleObserver or NativeBattleObserver or None = None) -> BattleOutcome` | méthode | `run` |

## StatusRegistry

Le comportement de chaque condition de statut. Ajoute-en ou remplace-en une avec une sous-classe de `StatusEffect`.

**Accès:** `game.status_effects` · **Classe C++:** [`IStatusRegistry`](reference/03-battle.md#statusregistry--status_effects)

| Membre | Type | C++ |
|---|---|---|
| `add(effect: StatusEffect) -> None` | méthode | `add` |
| `has(id: str) -> bool` | méthode | `has` |
| `missing() -> list[str]` | méthode | `missing` |
| `replace(effect: StatusEffect) -> None` | méthode | `replace` |

## BattleAIRegistry

Les IA adverses nommées. Enregistre la tienne avec une fonction de création.

**Accès:** `game.battle_ais` · **Classe C++:** [`IBattleAIRegistry`](reference/03-battle.md#battleairegistry--battle_ais)

| Membre | Type | C++ |
|---|---|---|
| `add(id: str, factory: Callable) -> None` | méthode | `add` |
| `create(id: str) -> NativeBattleAI` | méthode | `create` |
| `create_controller(id: str) -> NativeBattleController` | méthode | — |
| `has(id: str) -> bool` | méthode | `has` |
| `ids() -> list[str]` | méthode | `ids` |

## BattleSessionService

Combats pour jeux à images : ils tournent sur un thread en arrière-plan et tu fais `poll()` et `answer()` à chaque image.

**Accès:** `game.battle_sessions` · **Classe C++:** [`IBattleSessionService`](reference/03-battle.md#battlesessionservice--battle_sessions)

| Membre | Type | C++ |
|---|---|---|
| `menu(battle: Battle, slot: int = 0, forced_switch: bool = False) -> BattleMenu` | méthode | `menu` |
| `start(player: Player, foes: Sequence[Pokemon], fight: Callable[[NativeBattleController, NativeBattleObserver], BattleOutcome]) -> BattleSession` | méthode | `start` |
| `trainer(player: Player, trainer_id: str) -> BattleSession` | méthode | `trainer` |
| `wild(player: Player, wild: Pokemon or Sequence[Pokemon]) -> BattleSession` | méthode | `wild` |

## BattleSession

Un combat en cours : `poll()` renvoie le prochain `BattleStep`, `BattlePrompt` ou `BattleFinished`, ou `None`.

**Classe C++:** `IBattleSession`

| Membre | Type | C++ |
|---|---|---|
| `answer(action: BattleAction) -> None` | méthode | `answer` |
| `poll() -> BattleStep or BattlePrompt or BattleFinished or None` | méthode | `poll` |

## ExplorationService

Un appel par touche appuyée : `step` marche, `confirm` parle, ramasse ou entre ; `view` dit quoi dessiner.

**Accès:** `game.exploration` · **Classe C++:** [`IExplorationService`](reference/04-world.md#explorationservice--exploration)

| Membre | Type | C++ |
|---|---|---|
| `confirm(state: GameState) -> ConfirmResult` | méthode | `confirm` |
| `finish_wild(player: Player, outcome: BattleOutcome, foes: Sequence[Pokemon]) -> None` | méthode | `finishWild` |
| `fly_to(player: Player, map: str) -> None` | méthode | `flyTo` |
| `step(state: GameState, direction: Direction) -> StepResult` | méthode | `step` |
| `view(player: Player) -> WorldView` | méthode | `view` |
| `wild_battle(player: Player, wild: Pokemon or Sequence[Pokemon]) -> BattleSetup` | méthode | `wildBattle` |

## WorldService

Le bas niveau du monde : où tu es, si tu peux marcher, entrer, sortir, voler, casser un rocher.

**Accès:** `game.world` · **Classe C++:** [`IWorldService`](reference/04-world.md#worldservice--world)

| Membre | Type | C++ |
|---|---|---|
| `can_destroy(player: Player, direction: Direction or None = None) -> bool` | méthode | `canDestroy` |
| `can_enter(player: Player) -> bool` | méthode | `canEnter` |
| `can_fly(player: Player) -> bool` | méthode | `canFly` |
| `can_leave(player: Player) -> bool` | méthode | `canLeave` |
| `check(player: Player, direction: Direction or None = None) -> MoveCheck` | méthode | `check` |
| `current_building(player: Player) -> BuildingData or None` | méthode | `currentBuilding` |
| `current_map(player: Player) -> MapData` | méthode | `currentMap` |
| `destroy(player: Player, direction: Direction or None = None) -> None` | méthode | `destroy` |
| `enter(player: Player) -> None` | méthode | `enter` |
| `fly_destinations(player: Player) -> list[str]` | méthode | `flyDestinations` |
| `fly_to(player: Player, map: str) -> None` | méthode | `flyTo` |
| `leave(player: Player) -> None` | méthode | `leave` |
| `location_exists(player: Player) -> bool` | méthode | `locationExists` |
| `move(player: Player, direction: Direction) -> MoveCheck` | méthode | `move` |
| `move_to_start(player: Player) -> None` | méthode | `moveToStart` |
| `tile_at(player: Player, position: Position) -> TileData` | méthode | `tileAt` |

## EncounterService

Les Pokémon sauvages : tables, tirages dans les hautes herbes, pêche et repousses.

**Accès:** `game.encounters` · **Classe C++:** [`IEncounterService`](reference/04-world.md#encounterservice--encounters)

| Membre | Type | C++ |
|---|---|---|
| `can_fish(player: Player, rod: str) -> bool` | méthode | `canFish` |
| `fish(player: Player, rod: str, hour: int) -> Pokemon or None` | méthode | `fish` |
| `fish(state: GameState, rod: str) -> Pokemon or None` | méthode | `fish` |
| `on_step(player: Player, hour: int) -> Pokemon or None` | méthode | `onStep` |
| `on_step(state: GameState) -> Pokemon or None` | méthode | `onStep` |
| `roll(map: str, kind: str, hour: int) -> Pokemon or None` | méthode | `roll` |
| `table(map: str, kind: str, hour: int) -> list[EncounterEntry]` | méthode | `table` |
| `use_repel(player: Player, item: str) -> bool` | méthode | `useRepel` |

## InteractionService

Ce qui se passe quand le joueur appuie sur la touche action devant quelque chose.

**Accès:** `game.interactions` · **Classe C++:** [`IInteractionService`](reference/04-world.md#interactionservice--interactions)

| Membre | Type | C++ |
|---|---|---|
| `interact(player: Player, direction: Direction or None = None) -> InteractionResult` | méthode | `interact` |

## ClockService

L'horloge de jeu : jour, heure, minute, avec la plage de la journée.

**Accès:** `game.clock` · **Classe C++:** [`IClockService`](reference/04-world.md#clockservice--clock)

| Membre | Type | C++ |
|---|---|---|
| `advance(state: GameState, real_seconds: int) -> None` | méthode | `advance` |
| `day(state: GameState) -> int` | méthode | `day` |
| `hour(state: GameState) -> int` | méthode | `hour` |
| `minute(state: GameState) -> int` | méthode | `minute` |
| `period(state: GameState) -> TimePeriod` | méthode | `period` |
| `set_time(state: GameState, hour: int, minute: int = 0) -> None` | méthode | `setTime` |
| `skip_minutes(state: GameState, game_minutes: int) -> None` | méthode | `skipMinutes` |

## TimeOfDayService

Les plages de la journée (matin, jour, nuit...) et celle à laquelle appartient une heure.

**Accès:** `game.time_of_day` · **Classe C++:** [`ITimeOfDayService`](reference/04-world.md#timeofdayservice--time_of_day)

| Membre | Type | C++ |
|---|---|---|
| `matches(period_ids: Sequence[str], hour: int) -> bool` | méthode | `matches` |
| `period_at(hour: int) -> TimePeriod` | méthode | `periodAt` |
| `periods() -> list[TimePeriod]` | méthode | `periods` |

## StoryService

Les drapeaux de l'histoire : les poser, les retirer, les vérifier et contrôler des listes de conditions.

**Accès:** `game.story` · **Classe C++:** [`IStoryService`](reference/05-story-places.md#storyservice--story)

| Membre | Type | C++ |
|---|---|---|
| `clear(player: Player, flag: str) -> None` | méthode | `clear` |
| `defeated_flag(id: str) -> str` | méthode | `defeatedFlag` |
| `has(player: Player, flag: str) -> bool` | méthode | `has` |
| `satisfied(player: Player, requirements: Sequence[str]) -> bool` | méthode | `satisfied` |
| `set(player: Player, flag: str) -> None` | méthode | `set` |

## QuestService

Les quêtes : état, objectifs, démarrage, achèvement et progression automatique.

**Accès:** `game.quests` · **Classe C++:** [`IQuestService`](reference/05-story-places.md#questservice--quests)

| Membre | Type | C++ |
|---|---|---|
| `active(player: Player) -> list[str]` | méthode | `active` |
| `advance(player: Player) -> QuestProgress` | méthode | `advance` |
| `available(player: Player) -> list[str]` | méthode | `available` |
| `complete(player: Player, id: str) -> QuestReward` | méthode | `complete` |
| `completed(player: Player) -> list[str]` | méthode | `completed` |
| `grant_rewards(player: Player, id: str) -> None` | méthode | `grantRewards` |
| `mark_started(player: Player, id: str) -> None` | méthode | `markStarted` |
| `objectives(player: Player, id: str) -> list[ObjectiveState]` | méthode | `objectives` |
| `start(player: Player, id: str) -> None` | méthode | `start` |
| `status(player: Player, id: str) -> QuestStatus` | méthode | `status` |

## EventService

Les règles du jeu comme événements : les ajouter, les remplacer, les lancer et les observer.

**Accès:** `game.events` · **Classe C++:** [`IEventService`](reference/05-story-places.md#eventservice--events)

| Membre | Type | C++ |
|---|---|---|
| `add(event: GameEvent) -> None` | méthode | `add` |
| `add_observer(callback: Callable) -> int` | méthode | `addObserver` |
| `has(id: str) -> bool` | méthode | `has` |
| `has_run(player: Player, id: str) -> bool` | méthode | `hasRun` |
| `missing() -> list[str]` | méthode | `missing` |
| `on_interact(player: Player, direction: Direction or None = None) -> str or None` | méthode | `onInteract` |
| `on_step(player: Player) -> str or None` | méthode | `onStep` |
| `remove_observer(handle: int) -> None` | méthode | `removeObserver` |
| `replace(event: GameEvent) -> None` | méthode | `replace` |
| `run(player: Player, event_id: str, subject: str = '', index: int or None = None, amount: int = 0) -> None` | méthode | `run` |
| `text_key(id: str) -> str` | méthode | `textKey` |

## DescriptiveEventService

Scènes à monde figé (intro, cérémonies) : préparation, exécution, enchaînement.

**Accès:** `game.descriptive_events` · **Classe C++:** [`IDescriptiveEventService`](reference/05-story-places.md#descriptiveeventservice--descriptive_events)

| Membre | Type | C++ |
|---|---|---|
| `active: str or None` | propriété | `active` |
| `frozen: bool` | propriété | `frozen` |
| `phase: DescriptivePhase` | propriété | `phase` |
| `add(event: DescriptiveEvent) -> None` | méthode | `add` |
| `cancel() -> None` | méthode | `cancel` |
| `execute(player: Player) -> None` | méthode | `execute` |
| `has(id: str) -> bool` | méthode | `has` |
| `has_next() -> bool` | méthode | `hasNext` |
| `has_run(player: Player, id: str) -> bool` | méthode | `hasRun` |
| `start(player: Player, id: str) -> None` | méthode | `start` |
| `start_next(player: Player) -> None` | méthode | `startNext` |
| `then(id: str) -> None` | méthode | `then` |

## ShopService

Achat et vente dans la boutique où se trouve le joueur.

**Accès:** `game.shops` · **Classe C++:** [`IShopService`](reference/05-story-places.md#shopservice--shops)

| Membre | Type | C++ |
|---|---|---|
| `buy(player: Player, item: str, quantity: int) -> TradeResult` | méthode | `buy` |
| `can_buy(player: Player, item: str, quantity: int) -> TradeResult` | méthode | `canBuy` |
| `can_sell(player: Player, item: str, quantity: int) -> TradeResult` | méthode | `canSell` |
| `sell(player: Player, item: str, quantity: int) -> TradeResult` | méthode | `sell` |
| `sell_price(item: str) -> int` | méthode | `sellPrice` |
| `settle_purchase(player: Player, item: str, quantity: int) -> None` | méthode | `settlePurchase` |
| `settle_sale(player: Player, item: str, quantity: int) -> None` | méthode | `settleSale` |
| `shop_here(player: Player) -> ShopData or None` | méthode | `shopHere` |

## CenterService

Le Centre Pokémon : soins, PC et dépôt d'objets.

**Accès:** `game.center` · **Classe C++:** [`ICenterService`](reference/05-story-places.md#centerservice--center)

| Membre | Type | C++ |
|---|---|---|
| `box_contents(player: Player, box: int) -> list[PcSlotView]` | méthode | `boxContents` |
| `can_heal(player: Player) -> bool` | méthode | `canHeal` |
| `can_use_pc(player: Player) -> bool` | méthode | `canUsePc` |
| `current_box(player: Player) -> int` | méthode | `currentBox` |
| `deposit(player: Player, party_index: int) -> bool` | méthode | `deposit` |
| `fetch(player: Player, box: int, slot: int) -> bool` | méthode | `fetch` |
| `heal(player: Player) -> None` | méthode | `heal` |
| `open_pc(player: Player) -> None` | méthode | `openPc` |
| `open_storage(player: Player) -> None` | méthode | `openStorage` |
| `receive_item(player: Player, item_id: str, quantity: int = 1) -> ItemDestination` | méthode | `receiveItem` |
| `restore(player: Player) -> None` | méthode | `restore` |
| `select_box(player: Player, box: int) -> None` | méthode | `selectBox` |
| `store(player: Player, party_index: int) -> bool` | méthode | `store` |
| `withdraw(player: Player, box: int, slot: int) -> bool` | méthode | `withdraw` |

## DefeatService

Ce qui se passe quand le joueur perd : argent perdu, où il se réveille.

**Accès:** `game.defeat` · **Classe C++:** [`IDefeatService`](reference/05-story-places.md#defeatservice--defeat)

| Membre | Type | C++ |
|---|---|---|
| `handle_defeat(player: Player) -> DefeatResult` | méthode | `handleDefeat` |
| `resolve(player: Player, outcome: BattleOutcome) -> DefeatResult or None` | méthode | `resolve` |

## TrainerEncounterService

Les dresseurs sur la carte : qui voit le joueur, si le défi est possible et le combat lui-même.

**Accès:** `game.trainer_encounters` · **Classe C++:** [`ITrainerEncounterService`](reference/05-story-places.md#trainerencounterservice--trainer_encounters)

| Membre | Type | C++ |
|---|---|---|
| `can_challenge(player: Player, id: str) -> bool` | méthode | `canChallenge` |
| `challenge(player: Player, trainer_id: str, controller: BattleController or NativeBattleController, observer: BattleObserver or NativeBattleObserver or None = None) -> BattleOutcome` | méthode | `challenge` |
| `defeated(player: Player, id: str) -> bool` | méthode | `defeated` |
| `is_active(player: Player, placement: TrainerPlacement) -> bool` | méthode | `isActive` |
| `spotter(player: Player) -> str or None` | méthode | `spotter` |
