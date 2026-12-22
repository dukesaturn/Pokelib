# API Python: servizi

torna alla [guida Python](01-python.md)

<!-- Generato da scripts/build_python_api.py a partire da porting/Python/pokelib/_native.pyi. Non modificare a mano. -->

Tutti i servizi della libreria, con ogni membro che il pacchetto Python espone. La colonna **C++** è il corrispondente nella libreria; la semantica è descritta nella [reference](reference/00-index.md), collegata su ogni servizio. Un trattino indica che il membro esiste solo in Python (adatta un idioma C++).

**Come leggere le tabelle.** I tipi sono tipi Python; `X or None` significa il valore oppure `None`. I parametri si possono passare per nome con i nomi indicati. I membri `proprietà` si leggono senza parentesi; `proprietà (l/s)` si possono assegnare. Le liste e le strutture restituite dalle proprietà sono copie.

## Classi da estendere

Sono definite in Python (`pokelib/__init__.py`). Estendile e passa un'istanza al servizio corrispondente. I metodi non marcati **astratto** hanno un comportamento predefinito che puoi tenere.

### BattleController

| Membro | Tipo | Descrizione |
|---|---|---|
| `choose_action(battle)` | astratto | Chiamato quando il lato del giocatore deve agire. Riceve la vista `Battle` e restituisce una `BattleAction`. |
| `choose_switch(battle)` | astratto | Chiamato dopo un KO. Restituisce l'indice in squadra da mandare in campo. |

### BattleObserver

| Membro | Tipo | Descrizione |
|---|---|---|
| `on_event(event)` | astratto | Chiamato per ogni `BattleEvent`. Usa `describe_battle_event(event, game.localization)` per il testo. |

### BattleAI

| Membro | Tipo | Descrizione |
|---|---|---|
| `choose_action(battle, side, slot)` | astratto | Come il controller, per uno slot di un lato. |
| `choose_switch(battle, side)` | astratto | Come il controller, per un lato. |

### GameEvent

| Membro | Tipo | Descrizione |
|---|---|---|
| `id()` | astratto | L'id dell'evento che questa classe implementa (`"level_up"`, uno tuo, ...). |
| `run(context)` | astratto | Riceve un `EventContext` con `game`, `player`, `subject`, `index`, `amount`. |

### DescriptiveEvent

| Membro | Tipo | Descrizione |
|---|---|---|
| `id()` | astratto | L'id della scena. |
| `prepare(context)` | predefinito | Parte per prima: congela il mondo, prepara la scena. |
| `run(context)` | astratto | La scena vera e propria. |
| `finish(context)` | predefinito | Parte per ultima: restituisce il controllo. |

### StatusEffect

| Membro | Tipo | Descrizione |
|---|---|---|
| `id()` | astratto | L'id dello stato a cui appartiene il comportamento (`"burn"`, uno tuo, ...). |
| `initial_counter(random, config)` | predefinito | Il contatore quando lo stato viene applicato (per esempio i turni di sonno). |
| `phase()` | predefinito | `StatusPhase.BEFORE_FLINCH` o `AFTER_FLINCH`: quando gira `before_action`. |
| `before_action(counter, random, config)` | predefinito | Gira prima che il Pokémon agisca. Modifica `counter.value` e restituisci uno `StatusTurn`. |
| `residual_damage(counter, max_hp, config)` | predefinito | PS persi a fine turno. Può modificare `counter.value`. |
| `modify_speed(speed)` | predefinito | Restituisce la velocità da usare. |
| `physical_attack_multiplier(config)` | predefinito | Moltiplicatore sugli attacchi fisici. |
| `catch_bonus(config)` | predefinito | Bonus sulla probabilità di cattura. |
| `cured_by(cure)` | predefinito | Se una cura per `cure` guarisce questo stato. |

## GameContext

L'oggetto che contiene tutta la libreria. Ogni servizio è una proprietà di sola lettura; i due metodi creano una partita e aprono una cartella di salvataggi.

**Accesso:** `create_game_context()` · **Classe C++:** [`IGameContext`](reference/01-context-data.md#gamecontext)

| Membro | Tipo | C++ | Descrizione |
|---|---|---|---|
| `battle_ais: BattleAIRegistry` | proprietà | `battleAis` | Le IA avversarie con nome. Registra la tua con una funzione di creazione. |
| `battle_engine: BattleEngine` | proprietà | `battleEngine` | Esegue una lotta intera da un `BattleSetup`, chiedendo al tuo controller cosa fare. |
| `battle_sessions: BattleSessionService` | proprietà | `battleSessions` | Lotte per giochi a fotogrammi: girano su un thread in secondo piano e tu fai `poll()` e `answer()` a ogni fotogramma. |
| `breeding: BreedingService` | proprietà | `breeding` | La pensione: compatibilità, uova, schiusa. |
| `center: CenterService` | proprietà | `center` | Il Centro Pokémon: cura, PC e deposito oggetti. |
| `clock: ClockService` | proprietà | `clock` | L'orologio di gioco: giorno, ora, minuto, con la fascia del giorno. |
| `data: DataRepository` | proprietà | `data` | Accesso in sola lettura a tutti i dati di gioco: specie, mosse, oggetti, mappe, allenatori, missioni, negozi e configurazione. |
| `defeat: DefeatService` | proprietà | `defeat` | Cosa succede quando il giocatore perde: soldi persi, dove si risveglia. |
| `descriptive_events: DescriptiveEventService` | proprietà | `descriptiveEvents` | Scene a mondo congelato (intro, cerimonie): preparazione, esecuzione, concatenamento. |
| `encounters: EncounterService` | proprietà | `encounters` | I Pokémon selvatici: tabelle, tiri nell'erba alta, pesca e repellenti. |
| `events: EventService` | proprietà | `events` | Le regole del gioco come eventi: aggiungerli, sostituirli, lanciarli e osservarli. |
| `evolutions: EvolutionService` | proprietà | `evolutions` | Controlla ed esegue le evoluzioni di un membro della squadra, lanciando l'evento `evolution`. |
| `exploration: ExplorationService` | proprietà | `exploration` | Una chiamata per tasto premuto: `step` cammina, `confirm` parla, raccoglie o entra; `view` dice cosa disegnare. |
| `friendship: FriendshipService` | proprietà | `friendship` | Cambia l'amicizia di un membro della squadra e lancia `friendship_changed`. |
| `gifts: GiftService` | proprietà | `gifts` | Dà un Pokémon al giocatore (squadra, poi PC) o registra la scelta di un iniziale, con gli eventi giusti. |
| `interactions: InteractionService` | proprietà | `interactions` | Cosa succede quando il giocatore preme il tasto azione davanti a qualcosa. |
| `item_service: ItemService` | proprietà | `itemService` | Usa gli oggetti sui Pokémon: pozioni, pietre evolutive, MT, PP e così via. |
| `localization: LocalizationService` | proprietà | `localization` | I testi nella lingua corrente: `text(chiave, **parametri)` riempie i `{segnaposto}`. |
| `obedience: ObedienceService` | proprietà | `obedience` | Stabilisce fino a che livello i Pokémon del giocatore obbediscono e se uno di loro lo fa. |
| `pokedex: PokedexService` | proprietà | `pokedex` | Registra i Pokémon come visti o catturati e li conta. |
| `pokemon_factory: PokemonFactory` | proprietà | `pokemonFactory` | Crea Pokémon da una specie e un livello, da una `PokemonSpec` completa o da uno `PokemonState` salvato. |
| `pokemon_trade: PokemonTradeService` | proprietà | `pokemonTrade` | Scambia due Pokémon tra due giocatori, con le evoluzioni da scambio. |
| `quests: QuestService` | proprietà | `quests` | Le missioni: stato, obiettivi, avvio, completamento e avanzamento automatico. |
| `random: Random` | proprietà | `random` | Il generatore di numeri casuali del contesto. Con `random_seed` le partite sono ripetibili. |
| `save_service: SaveService` | proprietà | `saveService` | Trasforma un `Player` o un `GameState` in testo JSON o in un file, e viceversa. |
| `shops: ShopService` | proprietà | `shops` | Compravendita nel negozio dove si trova il giocatore. |
| `status_effects: StatusRegistry` | proprietà | `statusEffects` | Il comportamento di ogni condizione di stato. Aggiungine o sostituiscine una con una sottoclasse di `StatusEffect`. |
| `story: StoryService` | proprietà | `story` | I flag della storia: impostarli, toglierli, verificarli e controllare elenchi di condizioni. |
| `time_of_day: TimeOfDayService` | proprietà | `timeOfDay` | Le fasce del giorno (mattina, giorno, notte...) e a quale appartiene un'ora. |
| `trainer_encounters: TrainerEncounterService` | proprietà | `trainerEncounters` | Gli allenatori sulla mappa: chi vede il giocatore, se la sfida è possibile e la lotta stessa. |
| `trainer_factory: TrainerFactory` | proprietà | `trainerFactory` | Crea il giocatore e gli allenatori NPC descritti nei dati. |
| `world: WorldService` | proprietà | `world` | Il livello basso del mondo: dove sei, se puoi camminare, entrare, uscire, volare, rompere una roccia. |
| `new_game(id: str, name: str) -> GameState` | metodo | `newGame` |  |
| `save_slots(directory: str or PathLike) -> SaveSlotService` | metodo | `saveSlots` |  |

## DataRepository

Accesso in sola lettura a tutti i dati di gioco: specie, mosse, oggetti, mappe, allenatori, missioni, negozi e configurazione.

**Accesso:** `game.data` · **Classe C++:** [`IDataRepository`](reference/01-context-data.md#datarepository-data)

| Membro | Tipo | C++ |
|---|---|---|
| `ability(id: str) -> AbilityData` | metodo | `ability` |
| `all_abilities() -> list[AbilityData]` | metodo | `allAbilities` |
| `all_buildings() -> list[BuildingData]` | metodo | `allBuildings` |
| `all_items() -> list[ItemData]` | metodo | `allItems` |
| `all_maps() -> list[MapData]` | metodo | `allMaps` |
| `all_moves() -> list[MoveData]` | metodo | `allMoves` |
| `all_quests() -> list[QuestData]` | metodo | `allQuests` |
| `all_shops() -> list[ShopData]` | metodo | `allShops` |
| `all_species() -> list[SpeciesData]` | metodo | `allSpecies` |
| `all_trainers() -> list[TrainerData]` | metodo | `allTrainers` |
| `battle_config() -> BattleConfig` | metodo | `battleConfig` |
| `building(id: str) -> BuildingData` | metodo | `building` |
| `find_ability(id: str) -> AbilityData or None` | metodo | `findAbility` |
| `find_building(id: str) -> BuildingData or None` | metodo | `findBuilding` |
| `find_growth_rate(id: str) -> GrowthRate or None` | metodo | `findGrowthRate` |
| `find_item(id: str) -> ItemData or None` | metodo | `findItem` |
| `find_map(id: str) -> MapData or None` | metodo | `findMap` |
| `find_move(id: str) -> MoveData or None` | metodo | `findMove` |
| `find_nature(id: str) -> Nature or None` | metodo | `findNature` |
| `find_quest(id: str) -> QuestData or None` | metodo | `findQuest` |
| `find_shop(id: str) -> ShopData or None` | metodo | `findShop` |
| `find_species(id: str) -> SpeciesData or None` | metodo | `findSpecies` |
| `find_species_by_dex(number: int) -> SpeciesData or None` | metodo | `findSpeciesByDex` |
| `find_trainer(id: str) -> TrainerData or None` | metodo | `findTrainer` |
| `game_config() -> GameConfig` | metodo | `gameConfig` |
| `growth_rate(id: str) -> GrowthRate` | metodo | `growthRate` |
| `growth_rates() -> list[GrowthRate]` | metodo | `growthRates` |
| `is_known_flag(flag: str) -> bool` | metodo | `isKnownFlag` |
| `item(id: str) -> ItemData` | metodo | `item` |
| `map(id: str) -> MapData` | metodo | `map` |
| `move(id: str) -> MoveData` | metodo | `move` |
| `nature(id: str) -> Nature` | metodo | `nature` |
| `natures() -> list[Nature]` | metodo | `natures` |
| `new_game_config() -> NewGameConfig` | metodo | `newGameConfig` |
| `quest(id: str) -> QuestData` | metodo | `quest` |
| `shop(id: str) -> ShopData` | metodo | `shop` |
| `species(id: str) -> SpeciesData` | metodo | `species` |
| `status_effects() -> StatusRegistry` | metodo | `statusEffects` |
| `trainer(id: str) -> TrainerData` | metodo | `trainer` |
| `types() -> TypeChart` | metodo | `types` |
| `world_config() -> WorldConfig` | metodo | `worldConfig` |

## LocalizationService

I testi nella lingua corrente: `text(chiave, **parametri)` riempie i `{segnaposto}`.

**Accesso:** `game.localization` · **Classe C++:** [`ILocalizationService`](reference/01-context-data.md#localizationservice-localization)

| Membro | Tipo | C++ |
|---|---|---|
| `default_language: str` | proprietà | `defaultLanguage` |
| `has(key: str) -> bool` | metodo | `has` |
| `language_name(language: str) -> str` | metodo | `languageName` |
| `languages() -> list[str]` | metodo | `languages` |
| `text(arg0: str) -> str` | metodo | `text` |
| `language: str` | costante | — |

## Random

Il generatore di numeri casuali del contesto. Con `random_seed` le partite sono ripetibili.

**Accesso:** `game.random` · **Classe C++:** [`IRandom`](reference/01-context-data.md#random-random)

| Membro | Tipo | C++ |
|---|---|---|
| `chance(percent: int) -> bool` | metodo | `chance` |
| `next_double() -> float` | metodo | `nextDouble` |
| `next_int(min_inclusive: int, max_inclusive: int) -> int` | metodo | `nextInt` |

## SaveService

Trasforma un `Player` o un `GameState` in testo JSON o in un file, e viceversa.

**Accesso:** `game.save_service` · **Classe C++:** [`ISaveService`](reference/01-context-data.md#saveservice-save_service)

| Membro | Tipo | C++ |
|---|---|---|
| `describe(file: str or PathLike) -> SaveSummary` | metodo | `describe` |
| `deserialize(text: str) -> Player` | metodo | `deserialize` |
| `deserialize_state(text: str) -> GameState` | metodo | `deserializeState` |
| `load(file: str or PathLike) -> Player` | metodo | `load` |
| `load_state(file: str or PathLike) -> GameState` | metodo | `loadState` |
| `save(player: Player, file: str or PathLike) -> None` | metodo | `save` |
| `save(state: GameState, file: str or PathLike) -> None` | metodo | `save` |
| `save_game(state: GameState, file: str or PathLike) -> None` | metodo | `saveGame` |
| `serialize(player: Player) -> str` | metodo | `serialize` |
| `serialize(state: GameState) -> str` | metodo | `serialize` |

## SaveSlotService

Slot di salvataggio con nome dentro una cartella: elenco, salvataggio, caricamento, eliminazione.

**Accesso:** `game.save_slots(directory)` · **Classe C++:** [`ISaveSlotService`](reference/01-context-data.md#saveslotservice-save_slotscartella)

| Membro | Tipo | C++ |
|---|---|---|
| `directory: Path` | proprietà | `directory` |
| `exists(slot: str) -> bool` | metodo | `exists` |
| `list() -> list[SaveSlotInfo]` | metodo | `list` |
| `load(slot: str) -> GameState` | metodo | `load` |
| `path(slot: str) -> Path` | metodo | `path` |
| `remove(slot: str) -> bool` | metodo | `remove` |
| `save(slot: str, state: GameState) -> None` | metodo | `save` |

## PokemonFactory

Crea Pokémon da una specie e un livello, da una `PokemonSpec` completa o da uno `PokemonState` salvato.

**Accesso:** `game.pokemon_factory` · **Classe C++:** [`IPokemonFactory`](reference/02-pokemon-trainers.md#pokemonfactory-pokemon_factory)

| Membro | Tipo | C++ |
|---|---|---|
| `create(spec: PokemonSpec) -> Pokemon` | metodo | `create` |
| `create(species: str, level: int) -> Pokemon` | metodo | `create` |
| `restore(state: PokemonState) -> Pokemon` | metodo | `restore` |

## TrainerFactory

Crea il giocatore e gli allenatori NPC descritti nei dati.

**Accesso:** `game.trainer_factory` · **Classe C++:** [`ITrainerFactory`](reference/02-pokemon-trainers.md#trainerfactory-trainer_factory)

| Membro | Tipo | C++ |
|---|---|---|
| `create_npc(id: str) -> Npc` | metodo | `createNpc` |
| `create_player(id: str, name: str) -> Player` | metodo | `createPlayer` |

## EvolutionService

Controlla ed esegue le evoluzioni di un membro della squadra, lanciando l'evento `evolution`.

**Accesso:** `game.evolutions` · **Classe C++:** [`IEvolutionService`](reference/02-pokemon-trainers.md#evolutionservice-evolutions)

| Membro | Tipo | C++ |
|---|---|---|
| `evolve(player: Player, party_index: int) -> str or None` | metodo | `evolve` |
| `evolve_to(player: Player, index: int, species: str) -> None` | metodo | `evolveTo` |
| `pending(player: Player, party_index: int) -> str or None` | metodo | `pending` |

## FriendshipService

Cambia l'amicizia di un membro della squadra e lancia `friendship_changed`.

**Accesso:** `game.friendship` · **Classe C++:** [`IFriendshipService`](reference/02-pokemon-trainers.md#friendshipservice-friendship)

| Membro | Tipo | C++ |
|---|---|---|
| `change(player: Player, party_index: int, delta: int) -> int` | metodo | `change` |

## GiftService

Dà un Pokémon al giocatore (squadra, poi PC) o registra la scelta di un iniziale, con gli eventi giusti.

**Accesso:** `game.gifts` · **Classe C++:** [`IGiftService`](reference/02-pokemon-trainers.md#giftservice-gifts)

| Membro | Tipo | C++ |
|---|---|---|
| `choose_starter(player: Player, pokemon: Pokemon) -> ReceiveDestination` | metodo | `chooseStarter` |
| `give(player: Player, pokemon: Pokemon) -> ReceiveDestination` | metodo | `give` |

## ItemService

Usa gli oggetti sui Pokémon: pozioni, pietre evolutive, MT, PP e così via.

**Accesso:** `game.item_service` · **Classe C++:** [`IItemService`](reference/02-pokemon-trainers.md#itemservice-item_service)

| Membro | Tipo | C++ |
|---|---|---|
| `can_use(item: ItemData, target: Pokemon, context: ItemUseContext or None = None) -> bool` | metodo | `canUse` |
| `use(item: ItemData, target: Pokemon, context: ItemUseContext or None = None) -> ItemUseResult` | metodo | `use` |
| `use_from_bag(bag: Bag, item_id: str, target: Pokemon, context: ItemUseContext or None = None) -> ItemUseResult` | metodo | `useFromBag` |
| `use_on_party(player: Player, item_id: str, party_index: int, context: ItemUseContext or None = None) -> ItemUseResult` | metodo | `useOnParty` |

## PokedexService

Registra i Pokémon come visti o catturati e li conta.

**Accesso:** `game.pokedex` · **Classe C++:** [`IPokedexService`](reference/02-pokemon-trainers.md#pokedexservice-pokedex)

| Membro | Tipo | C++ |
|---|---|---|
| `caught_count(player: Player) -> int` | metodo | `caughtCount` |
| `register_caught(player: Player, species: str) -> None` | metodo | `registerCaught` |
| `register_seen(player: Player, species: str) -> None` | metodo | `registerSeen` |
| `seen_count(player: Player) -> int` | metodo | `seenCount` |

## ObedienceService

Stabilisce fino a che livello i Pokémon del giocatore obbediscono e se uno di loro lo fa.

**Accesso:** `game.obedience` · **Classe C++:** [`IObedienceService`](reference/02-pokemon-trainers.md#obedienceservice-obedience)

| Membro | Tipo | C++ |
|---|---|---|
| `level(player: Player) -> int` | metodo | `level` |
| `obeys(player: Player, pokemon: Pokemon) -> bool` | metodo | `obeys` |
| `raise_level(player: Player, level: int) -> None` | metodo | — |

## BreedingService

La pensione: compatibilità, uova, schiusa.

**Accesso:** `game.breeding` · **Classe C++:** [`IBreedingService`](reference/02-pokemon-trainers.md#breedingservice-breeding)

| Membro | Tipo | C++ |
|---|---|---|
| `collect_egg(player: Player) -> bool` | metodo | `collectEgg` |
| `compatible(a: Pokemon, b: Pokemon) -> bool` | metodo | `compatible` |
| `deposit(player: Player, party_index: int) -> bool` | metodo | `deposit` |
| `egg_chance_percent(a: Pokemon, b: Pokemon) -> int` | metodo | `eggChancePercent` |
| `has_egg(player: Player) -> bool` | metodo | `hasEgg` |
| `make_egg(player: Player, a: Pokemon, b: Pokemon) -> Pokemon` | metodo | `makeEgg` |
| `step(player: Player, steps: int) -> None` | metodo | `step` |
| `step_eggs(player: Player, steps: int) -> list[int]` | metodo | `stepEggs` |
| `withdraw(player: Player, slot: int) -> bool` | metodo | `withdraw` |

## PokemonTradeService

Scambia due Pokémon tra due giocatori, con le evoluzioni da scambio.

**Accesso:** `game.pokemon_trade` · **Classe C++:** [`IPokemonTradeService`](reference/02-pokemon-trainers.md#pokemontradeservice-pokemon_trade)

| Membro | Tipo | C++ |
|---|---|---|
| `can_trade(first: Player, first_index: int, second: Player, second_index: int) -> bool` | metodo | `canTrade` |
| `trade(first: Player, first_index: int, second: Player, second_index: int) -> PokemonTradeResult` | metodo | `trade` |

## BattleEngine

Esegue una lotta intera da un `BattleSetup`, chiedendo al tuo controller cosa fare.

**Accesso:** `game.battle_engine` · **Classe C++:** [`IBattleEngine`](reference/03-battle.md#battleengine-battle_engine)

| Membro | Tipo | C++ |
|---|---|---|
| `run(setup: BattleSetup, controller: BattleController or NativeBattleController, observer: BattleObserver or NativeBattleObserver or None = None) -> BattleOutcome` | metodo | `run` |

## StatusRegistry

Il comportamento di ogni condizione di stato. Aggiungine o sostituiscine una con una sottoclasse di `StatusEffect`.

**Accesso:** `game.status_effects` · **Classe C++:** [`IStatusRegistry`](reference/03-battle.md#statusregistry-status_effects)

| Membro | Tipo | C++ |
|---|---|---|
| `add(effect: StatusEffect) -> None` | metodo | `add` |
| `has(id: str) -> bool` | metodo | `has` |
| `missing() -> list[str]` | metodo | `missing` |
| `replace(effect: StatusEffect) -> None` | metodo | `replace` |

## BattleAIRegistry

Le IA avversarie con nome. Registra la tua con una funzione di creazione.

**Accesso:** `game.battle_ais` · **Classe C++:** [`IBattleAIRegistry`](reference/03-battle.md#battleairegistry-battle_ais)

| Membro | Tipo | C++ |
|---|---|---|
| `add(id: str, factory: Callable) -> None` | metodo | `add` |
| `create(id: str) -> NativeBattleAI` | metodo | `create` |
| `create_controller(id: str) -> NativeBattleController` | metodo | — |
| `has(id: str) -> bool` | metodo | `has` |
| `ids() -> list[str]` | metodo | `ids` |

## BattleSessionService

Lotte per giochi a fotogrammi: girano su un thread in secondo piano e tu fai `poll()` e `answer()` a ogni fotogramma.

**Accesso:** `game.battle_sessions` · **Classe C++:** [`IBattleSessionService`](reference/03-battle.md#battlesessionservice-battle_sessions)

| Membro | Tipo | C++ |
|---|---|---|
| `menu(battle: Battle, slot: int = 0, forced_switch: bool = False) -> BattleMenu` | metodo | `menu` |
| `start(player: Player, foes: Sequence[Pokemon], fight: Callable[[NativeBattleController, NativeBattleObserver], BattleOutcome]) -> BattleSession` | metodo | `start` |
| `trainer(player: Player, trainer_id: str) -> BattleSession` | metodo | `trainer` |
| `wild(player: Player, wild: Pokemon or Sequence[Pokemon]) -> BattleSession` | metodo | `wild` |

## BattleSession

Una lotta in corso: `poll()` restituisce il prossimo `BattleStep`, `BattlePrompt` o `BattleFinished`, oppure `None`.

**Classe C++:** `IBattleSession`

| Membro | Tipo | C++ |
|---|---|---|
| `answer(action: BattleAction) -> None` | metodo | `answer` |
| `poll() -> BattleStep or BattlePrompt or BattleFinished or None` | metodo | `poll` |

## ExplorationService

Una chiamata per tasto premuto: `step` cammina, `confirm` parla, raccoglie o entra; `view` dice cosa disegnare.

**Accesso:** `game.exploration` · **Classe C++:** [`IExplorationService`](reference/04-world.md#explorationservice-exploration)

| Membro | Tipo | C++ |
|---|---|---|
| `confirm(state: GameState) -> ConfirmResult` | metodo | `confirm` |
| `finish_wild(player: Player, outcome: BattleOutcome, foes: Sequence[Pokemon]) -> None` | metodo | `finishWild` |
| `fly_to(player: Player, map: str) -> None` | metodo | `flyTo` |
| `step(state: GameState, direction: Direction) -> StepResult` | metodo | `step` |
| `view(player: Player) -> WorldView` | metodo | `view` |
| `wild_battle(player: Player, wild: Pokemon or Sequence[Pokemon]) -> BattleSetup` | metodo | `wildBattle` |

## WorldService

Il livello basso del mondo: dove sei, se puoi camminare, entrare, uscire, volare, rompere una roccia.

**Accesso:** `game.world` · **Classe C++:** [`IWorldService`](reference/04-world.md#worldservice-world)

| Membro | Tipo | C++ |
|---|---|---|
| `can_destroy(player: Player, direction: Direction or None = None) -> bool` | metodo | `canDestroy` |
| `can_enter(player: Player) -> bool` | metodo | `canEnter` |
| `can_fly(player: Player) -> bool` | metodo | `canFly` |
| `can_leave(player: Player) -> bool` | metodo | `canLeave` |
| `check(player: Player, direction: Direction or None = None) -> MoveCheck` | metodo | `check` |
| `current_building(player: Player) -> BuildingData or None` | metodo | `currentBuilding` |
| `current_map(player: Player) -> MapData` | metodo | `currentMap` |
| `destroy(player: Player, direction: Direction or None = None) -> None` | metodo | `destroy` |
| `enter(player: Player) -> None` | metodo | `enter` |
| `fly_destinations(player: Player) -> list[str]` | metodo | `flyDestinations` |
| `fly_to(player: Player, map: str) -> None` | metodo | `flyTo` |
| `leave(player: Player) -> None` | metodo | `leave` |
| `location_exists(player: Player) -> bool` | metodo | `locationExists` |
| `move(player: Player, direction: Direction) -> MoveCheck` | metodo | `move` |
| `move_to_start(player: Player) -> None` | metodo | `moveToStart` |
| `tile_at(player: Player, position: Position) -> TileData` | metodo | `tileAt` |

## EncounterService

I Pokémon selvatici: tabelle, tiri nell'erba alta, pesca e repellenti.

**Accesso:** `game.encounters` · **Classe C++:** [`IEncounterService`](reference/04-world.md#encounterservice-encounters)

| Membro | Tipo | C++ |
|---|---|---|
| `can_fish(player: Player, rod: str) -> bool` | metodo | `canFish` |
| `fish(player: Player, rod: str, hour: int) -> Pokemon or None` | metodo | `fish` |
| `fish(state: GameState, rod: str) -> Pokemon or None` | metodo | `fish` |
| `on_step(player: Player, hour: int) -> Pokemon or None` | metodo | `onStep` |
| `on_step(state: GameState) -> Pokemon or None` | metodo | `onStep` |
| `roll(map: str, kind: str, hour: int) -> Pokemon or None` | metodo | `roll` |
| `table(map: str, kind: str, hour: int) -> list[EncounterEntry]` | metodo | `table` |
| `use_repel(player: Player, item: str) -> bool` | metodo | `useRepel` |

## InteractionService

Cosa succede quando il giocatore preme il tasto azione davanti a qualcosa.

**Accesso:** `game.interactions` · **Classe C++:** [`IInteractionService`](reference/04-world.md#interactionservice-interactions)

| Membro | Tipo | C++ |
|---|---|---|
| `interact(player: Player, direction: Direction or None = None) -> InteractionResult` | metodo | `interact` |

## ClockService

L'orologio di gioco: giorno, ora, minuto, con la fascia del giorno.

**Accesso:** `game.clock` · **Classe C++:** [`IClockService`](reference/04-world.md#clockservice-clock)

| Membro | Tipo | C++ |
|---|---|---|
| `advance(state: GameState, real_seconds: int) -> None` | metodo | `advance` |
| `day(state: GameState) -> int` | metodo | `day` |
| `hour(state: GameState) -> int` | metodo | `hour` |
| `minute(state: GameState) -> int` | metodo | `minute` |
| `period(state: GameState) -> TimePeriod` | metodo | `period` |
| `set_time(state: GameState, hour: int, minute: int = 0) -> None` | metodo | `setTime` |
| `skip_minutes(state: GameState, game_minutes: int) -> None` | metodo | `skipMinutes` |

## TimeOfDayService

Le fasce del giorno (mattina, giorno, notte...) e a quale appartiene un'ora.

**Accesso:** `game.time_of_day` · **Classe C++:** [`ITimeOfDayService`](reference/04-world.md#timeofdayservice-time_of_day)

| Membro | Tipo | C++ |
|---|---|---|
| `matches(period_ids: Sequence[str], hour: int) -> bool` | metodo | `matches` |
| `period_at(hour: int) -> TimePeriod` | metodo | `periodAt` |
| `periods() -> list[TimePeriod]` | metodo | `periods` |

## StoryService

I flag della storia: impostarli, toglierli, verificarli e controllare elenchi di condizioni.

**Accesso:** `game.story` · **Classe C++:** [`IStoryService`](reference/05-story-places.md#storyservice-story)

| Membro | Tipo | C++ |
|---|---|---|
| `clear(player: Player, flag: str) -> None` | metodo | `clear` |
| `defeated_flag(id: str) -> str` | metodo | `defeatedFlag` |
| `has(player: Player, flag: str) -> bool` | metodo | `has` |
| `satisfied(player: Player, requirements: Sequence[str]) -> bool` | metodo | `satisfied` |
| `set(player: Player, flag: str) -> None` | metodo | `set` |

## QuestService

Le missioni: stato, obiettivi, avvio, completamento e avanzamento automatico.

**Accesso:** `game.quests` · **Classe C++:** [`IQuestService`](reference/05-story-places.md#questservice-quests)

| Membro | Tipo | C++ |
|---|---|---|
| `active(player: Player) -> list[str]` | metodo | `active` |
| `advance(player: Player) -> QuestProgress` | metodo | `advance` |
| `available(player: Player) -> list[str]` | metodo | `available` |
| `complete(player: Player, id: str) -> QuestReward` | metodo | `complete` |
| `completed(player: Player) -> list[str]` | metodo | `completed` |
| `grant_rewards(player: Player, id: str) -> None` | metodo | `grantRewards` |
| `mark_started(player: Player, id: str) -> None` | metodo | `markStarted` |
| `objectives(player: Player, id: str) -> list[ObjectiveState]` | metodo | `objectives` |
| `start(player: Player, id: str) -> None` | metodo | `start` |
| `status(player: Player, id: str) -> QuestStatus` | metodo | `status` |

## EventService

Le regole del gioco come eventi: aggiungerli, sostituirli, lanciarli e osservarli.

**Accesso:** `game.events` · **Classe C++:** [`IEventService`](reference/05-story-places.md#eventservice-events)

| Membro | Tipo | C++ |
|---|---|---|
| `add(event: GameEvent) -> None` | metodo | `add` |
| `add_observer(callback: Callable) -> int` | metodo | `addObserver` |
| `has(id: str) -> bool` | metodo | `has` |
| `has_run(player: Player, id: str) -> bool` | metodo | `hasRun` |
| `missing() -> list[str]` | metodo | `missing` |
| `on_interact(player: Player, direction: Direction or None = None) -> str or None` | metodo | `onInteract` |
| `on_step(player: Player) -> str or None` | metodo | `onStep` |
| `remove_observer(handle: int) -> None` | metodo | `removeObserver` |
| `replace(event: GameEvent) -> None` | metodo | `replace` |
| `run(player: Player, event_id: str, subject: str = '', index: int or None = None, amount: int = 0) -> None` | metodo | `run` |
| `text_key(id: str) -> str` | metodo | `textKey` |

## DescriptiveEventService

Scene a mondo congelato (intro, cerimonie): preparazione, esecuzione, concatenamento.

**Accesso:** `game.descriptive_events` · **Classe C++:** [`IDescriptiveEventService`](reference/05-story-places.md#descriptiveeventservice-descriptive_events)

| Membro | Tipo | C++ |
|---|---|---|
| `active: str or None` | proprietà | `active` |
| `frozen: bool` | proprietà | `frozen` |
| `phase: DescriptivePhase` | proprietà | `phase` |
| `add(event: DescriptiveEvent) -> None` | metodo | `add` |
| `cancel() -> None` | metodo | `cancel` |
| `execute(player: Player) -> None` | metodo | `execute` |
| `has(id: str) -> bool` | metodo | `has` |
| `has_next() -> bool` | metodo | `hasNext` |
| `has_run(player: Player, id: str) -> bool` | metodo | `hasRun` |
| `start(player: Player, id: str) -> None` | metodo | `start` |
| `start_next(player: Player) -> None` | metodo | `startNext` |
| `then(id: str) -> None` | metodo | `then` |

## ShopService

Compravendita nel negozio dove si trova il giocatore.

**Accesso:** `game.shops` · **Classe C++:** [`IShopService`](reference/05-story-places.md#shopservice-shops)

| Membro | Tipo | C++ |
|---|---|---|
| `buy(player: Player, item: str, quantity: int) -> TradeResult` | metodo | `buy` |
| `can_buy(player: Player, item: str, quantity: int) -> TradeResult` | metodo | `canBuy` |
| `can_sell(player: Player, item: str, quantity: int) -> TradeResult` | metodo | `canSell` |
| `sell(player: Player, item: str, quantity: int) -> TradeResult` | metodo | `sell` |
| `sell_price(item: str) -> int` | metodo | `sellPrice` |
| `settle_purchase(player: Player, item: str, quantity: int) -> None` | metodo | `settlePurchase` |
| `settle_sale(player: Player, item: str, quantity: int) -> None` | metodo | `settleSale` |
| `shop_here(player: Player) -> ShopData or None` | metodo | `shopHere` |

## CenterService

Il Centro Pokémon: cura, PC e deposito oggetti.

**Accesso:** `game.center` · **Classe C++:** [`ICenterService`](reference/05-story-places.md#centerservice-center)

| Membro | Tipo | C++ |
|---|---|---|
| `box_contents(player: Player, box: int) -> list[PcSlotView]` | metodo | `boxContents` |
| `can_heal(player: Player) -> bool` | metodo | `canHeal` |
| `can_use_pc(player: Player) -> bool` | metodo | `canUsePc` |
| `current_box(player: Player) -> int` | metodo | `currentBox` |
| `deposit(player: Player, party_index: int) -> bool` | metodo | `deposit` |
| `fetch(player: Player, box: int, slot: int) -> bool` | metodo | `fetch` |
| `heal(player: Player) -> None` | metodo | `heal` |
| `open_pc(player: Player) -> None` | metodo | `openPc` |
| `open_storage(player: Player) -> None` | metodo | `openStorage` |
| `receive_item(player: Player, item_id: str, quantity: int = 1) -> ItemDestination` | metodo | `receiveItem` |
| `restore(player: Player) -> None` | metodo | `restore` |
| `select_box(player: Player, box: int) -> None` | metodo | `selectBox` |
| `store(player: Player, party_index: int) -> bool` | metodo | `store` |
| `withdraw(player: Player, box: int, slot: int) -> bool` | metodo | `withdraw` |

## DefeatService

Cosa succede quando il giocatore perde: soldi persi, dove si risveglia.

**Accesso:** `game.defeat` · **Classe C++:** [`IDefeatService`](reference/05-story-places.md#defeatservice-defeat)

| Membro | Tipo | C++ |
|---|---|---|
| `handle_defeat(player: Player) -> DefeatResult` | metodo | `handleDefeat` |
| `resolve(player: Player, outcome: BattleOutcome) -> DefeatResult or None` | metodo | `resolve` |

## TrainerEncounterService

Gli allenatori sulla mappa: chi vede il giocatore, se la sfida è possibile e la lotta stessa.

**Accesso:** `game.trainer_encounters` · **Classe C++:** [`ITrainerEncounterService`](reference/05-story-places.md#trainerencounterservice-trainer_encounters)

| Membro | Tipo | C++ |
|---|---|---|
| `can_challenge(player: Player, id: str) -> bool` | metodo | `canChallenge` |
| `challenge(player: Player, trainer_id: str, controller: BattleController or NativeBattleController, observer: BattleObserver or NativeBattleObserver or None = None) -> BattleOutcome` | metodo | `challenge` |
| `defeated(player: Player, id: str) -> bool` | metodo | `defeated` |
| `is_active(player: Player, placement: TrainerPlacement) -> bool` | metodo | `isActive` |
| `spotter(player: Player) -> str or None` | metodo | `spotter` |
