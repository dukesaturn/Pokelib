# API de Python: servicios

volver a la [guía de Python](01-python.md)

<!-- Generado por scripts/build_python_api.py a partir de porting/Python/pokelib/_native.pyi. No editar a mano. -->

Todos los servicios de la biblioteca, con cada miembro que expone el paquete de Python. La columna **C++** es el equivalente en la biblioteca; la semántica se describe en la [referencia](reference/00-index.md), enlazada en cada servicio. Un guion indica que el miembro solo existe en Python (adapta un idioma de C++).

**Cómo leer las tablas.** Los tipos son tipos de Python; `X or None` significa el valor o `None`. Los parámetros se pueden pasar por nombre con los nombres indicados. Los miembros `propiedad` se leen sin paréntesis; `propiedad (l/e)` se pueden asignar. Las listas y estructuras que devuelven las propiedades son copias.

## Clases que hay que extender

Están definidas en Python (`pokelib/__init__.py`). Extiéndelas y pasa una instancia al servicio correspondiente. Los métodos no marcados como **abstracto** tienen un comportamiento predeterminado que puedes conservar.

### BattleController

| Miembro | Tipo | Descripción |
|---|---|---|
| `choose_action(battle)` | abstracto | Se llama cuando el lado del jugador debe actuar. Recibe la vista `Battle` y devuelve una `BattleAction`. |
| `choose_switch(battle)` | abstracto | Se llama después de un KO. Devuelve el índice del equipo que hay que enviar al campo. |

### BattleObserver

| Miembro | Tipo | Descripción |
|---|---|---|
| `on_event(event)` | abstracto | Se llama por cada `BattleEvent`. Usa `describe_battle_event(event, game.localization)` para el texto. |

### BattleAI

| Miembro | Tipo | Descripción |
|---|---|---|
| `choose_action(battle, side, slot)` | abstracto | Como el controller, para un puesto de un lado. |
| `choose_switch(battle, side)` | abstracto | Como el controller, para un lado. |

### GameEvent

| Miembro | Tipo | Descripción |
|---|---|---|
| `id()` | abstracto | El id del evento que implementa esta clase (`"level_up"`, uno tuyo, ...). |
| `run(context)` | abstracto | Recibe un `EventContext` con `game`, `player`, `subject`, `index`, `amount`. |

### DescriptiveEvent

| Miembro | Tipo | Descripción |
|---|---|---|
| `id()` | abstracto | El id de la escena. |
| `prepare(context)` | predeterminado | Se lanza el primero: detiene el mundo, prepara la escena. |
| `run(context)` | abstracto | La escena propiamente dicha. |
| `finish(context)` | predeterminado | Se lanza el último: devuelve el control. |

### StatusEffect

| Miembro | Tipo | Descripción |
|---|---|---|
| `id()` | abstracto | El id del estado al que pertenece el comportamiento (`"burn"`, uno tuyo, ...). |
| `initial_counter(random, config)` | predeterminado | El contador cuando se aplica el estado (por ejemplo los turnos de sueño). |
| `phase()` | predeterminado | `StatusPhase.BEFORE_FLINCH` o `AFTER_FLINCH`: cuándo se ejecuta `before_action`. |
| `before_action(counter, random, config)` | predeterminado | Se ejecuta antes de que el Pokémon actúe. Modifica `counter.value` y devuelve un `StatusTurn`. |
| `residual_damage(counter, max_hp, config)` | predeterminado | PS perdidos al final del turno. Puede modificar `counter.value`. |
| `modify_speed(speed)` | predeterminado | Devuelve la velocidad que hay que usar. |
| `physical_attack_multiplier(config)` | predeterminado | Multiplicador de los ataques físicos. |
| `catch_bonus(config)` | predeterminado | Bonificación a la probabilidad de captura. |
| `cured_by(cure)` | predeterminado | Si una cura para `cure` sanea este estado. |

## GameContext

El objeto que contiene toda la biblioteca. Cada servicio es una propiedad de solo lectura; los dos métodos crean una partida y abren una carpeta de guardados.

**Acceso:** `create_game_context()` · **Clase C++:** [`IGameContext`](reference/01-context-data.md#gamecontext)

| Miembro | Tipo | C++ | Descripción |
|---|---|---|---|
| `battle_ais: BattleAIRegistry` | propiedad | `battleAis` | Las IA rivales con nombre. Registra la tuya con una función de creación. |
| `battle_engine: BattleEngine` | propiedad | `battleEngine` | Ejecuta un combate entero a partir de un `BattleSetup`, preguntando a tu controller qué hacer. |
| `battle_sessions: BattleSessionService` | propiedad | `battleSessions` | Combates para juegos por fotogramas: corren en un hilo en segundo plano y tú llamas a `poll()` y `answer()` en cada fotograma. |
| `breeding: BreedingService` | propiedad | `breeding` | La guardería: compatibilidad, huevos, eclosión. |
| `center: CenterService` | propiedad | `center` | El Centro Pokémon: curas, PC y depósito de objetos. |
| `clock: ClockService` | propiedad | `clock` | El reloj de juego: día, hora, minuto, con la franja del día. |
| `data: DataRepository` | propiedad | `data` | Acceso de solo lectura a todos los datos del juego: especies, movimientos, objetos, mapas, entrenadores, misiones, tiendas y configuración. |
| `defeat: DefeatService` | propiedad | `defeat` | Lo que ocurre cuando el jugador pierde: dinero perdido, dónde despierta. |
| `descriptive_events: DescriptiveEventService` | propiedad | `descriptiveEvents` | Escenas con el mundo detenido (introducción, ceremonias): preparación, ejecución, encadenamiento. |
| `encounters: EncounterService` | propiedad | `encounters` | Los Pokémon salvajes: tablas, tiradas en la hierba alta, pesca y repelentes. |
| `events: EventService` | propiedad | `events` | Las reglas del juego como eventos: añadirlos, sustituirlos, lanzarlos y observarlos. |
| `evolutions: EvolutionService` | propiedad | `evolutions` | Comprueba y ejecuta las evoluciones de un miembro del equipo, lanzando el evento `evolution`. |
| `exploration: ExplorationService` | propiedad | `exploration` | Una llamada por tecla pulsada: `step` camina, `confirm` habla, recoge o entra; `view` dice qué dibujar. |
| `friendship: FriendshipService` | propiedad | `friendship` | Cambia la amistad de un miembro del equipo y lanza `friendship_changed`. |
| `gifts: GiftService` | propiedad | `gifts` | Da un Pokémon al jugador (equipo, después PC) o registra la elección de un inicial, con los eventos correctos. |
| `interactions: InteractionService` | propiedad | `interactions` | Lo que ocurre cuando el jugador pulsa la tecla de acción delante de algo. |
| `item_service: ItemService` | propiedad | `itemService` | Usa los objetos con los Pokémon: pociones, piedras evolutivas, MT, PP y así sucesivamente. |
| `localization: LocalizationService` | propiedad | `localization` | Los textos en el idioma actual: `text(clave, **parámetros)` rellena los `{parámetros}`. |
| `obedience: ObedienceService` | propiedad | `obedience` | Establece hasta qué nivel obedecen los Pokémon del jugador y si uno de ellos lo hace. |
| `pokedex: PokedexService` | propiedad | `pokedex` | Registra los Pokémon como vistos o capturados y los cuenta. |
| `pokemon_factory: PokemonFactory` | propiedad | `pokemonFactory` | Crea Pokémon a partir de una especie y un nivel, de una `PokemonSpec` completa o de un `PokemonState` guardado. |
| `pokemon_trade: PokemonTradeService` | propiedad | `pokemonTrade` | Intercambia dos Pokémon entre dos jugadores, con las evoluciones por intercambio. |
| `quests: QuestService` | propiedad | `quests` | Las misiones: estado, objetivos, inicio, finalización y progreso automático. |
| `random: Random` | propiedad | `random` | El generador de números aleatorios del contexto. Con `random_seed`, las partidas son reproducibles. |
| `save_service: SaveService` | propiedad | `saveService` | Convierte un `Player` o un `GameState` en texto JSON o en un archivo, y viceversa. |
| `shops: ShopService` | propiedad | `shops` | Compra y venta en la tienda donde está el jugador. |
| `status_effects: StatusRegistry` | propiedad | `statusEffects` | El comportamiento de cada estado alterado. Añade uno o sustituye uno con una subclase de `StatusEffect`. |
| `story: StoryService` | propiedad | `story` | Los flags de la historia: ponerlos, quitarlos, comprobarlos y controlar listas de condiciones. |
| `time_of_day: TimeOfDayService` | propiedad | `timeOfDay` | Las franjas del día (mañana, día, noche...) y a cuál pertenece una hora. |
| `trainer_encounters: TrainerEncounterService` | propiedad | `trainerEncounters` | Los entrenadores en el mapa: quién ve al jugador, si el desafío es posible y el propio combate. |
| `trainer_factory: TrainerFactory` | propiedad | `trainerFactory` | Crea al jugador y a los entrenadores NPC descritos en los datos. |
| `world: WorldService` | propiedad | `world` | El nivel bajo del mundo: dónde estás, si puedes caminar, entrar, salir, volar, romper una roca. |
| `new_game(id: str, name: str) -> GameState` | método | `newGame` |  |
| `save_slots(directory: str or PathLike) -> SaveSlotService` | método | `saveSlots` |  |

## DataRepository

Acceso de solo lectura a todos los datos del juego: especies, movimientos, objetos, mapas, entrenadores, misiones, tiendas y configuración.

**Acceso:** `game.data` · **Clase C++:** [`IDataRepository`](reference/01-context-data.md#datarepository-data)

| Miembro | Tipo | C++ |
|---|---|---|
| `ability(id: str) -> AbilityData` | método | `ability` |
| `all_abilities() -> list[AbilityData]` | método | `allAbilities` |
| `all_buildings() -> list[BuildingData]` | método | `allBuildings` |
| `all_items() -> list[ItemData]` | método | `allItems` |
| `all_maps() -> list[MapData]` | método | `allMaps` |
| `all_moves() -> list[MoveData]` | método | `allMoves` |
| `all_quests() -> list[QuestData]` | método | `allQuests` |
| `all_shops() -> list[ShopData]` | método | `allShops` |
| `all_species() -> list[SpeciesData]` | método | `allSpecies` |
| `all_trainers() -> list[TrainerData]` | método | `allTrainers` |
| `battle_config() -> BattleConfig` | método | `battleConfig` |
| `building(id: str) -> BuildingData` | método | `building` |
| `find_ability(id: str) -> AbilityData or None` | método | `findAbility` |
| `find_building(id: str) -> BuildingData or None` | método | `findBuilding` |
| `find_growth_rate(id: str) -> GrowthRate or None` | método | `findGrowthRate` |
| `find_item(id: str) -> ItemData or None` | método | `findItem` |
| `find_map(id: str) -> MapData or None` | método | `findMap` |
| `find_move(id: str) -> MoveData or None` | método | `findMove` |
| `find_nature(id: str) -> Nature or None` | método | `findNature` |
| `find_quest(id: str) -> QuestData or None` | método | `findQuest` |
| `find_shop(id: str) -> ShopData or None` | método | `findShop` |
| `find_species(id: str) -> SpeciesData or None` | método | `findSpecies` |
| `find_species_by_dex(number: int) -> SpeciesData or None` | método | `findSpeciesByDex` |
| `find_trainer(id: str) -> TrainerData or None` | método | `findTrainer` |
| `game_config() -> GameConfig` | método | `gameConfig` |
| `growth_rate(id: str) -> GrowthRate` | método | `growthRate` |
| `growth_rates() -> list[GrowthRate]` | método | `growthRates` |
| `is_known_flag(flag: str) -> bool` | método | `isKnownFlag` |
| `item(id: str) -> ItemData` | método | `item` |
| `map(id: str) -> MapData` | método | `map` |
| `move(id: str) -> MoveData` | método | `move` |
| `nature(id: str) -> Nature` | método | `nature` |
| `natures() -> list[Nature]` | método | `natures` |
| `new_game_config() -> NewGameConfig` | método | `newGameConfig` |
| `quest(id: str) -> QuestData` | método | `quest` |
| `shop(id: str) -> ShopData` | método | `shop` |
| `species(id: str) -> SpeciesData` | método | `species` |
| `status_effects() -> StatusRegistry` | método | `statusEffects` |
| `trainer(id: str) -> TrainerData` | método | `trainer` |
| `types() -> TypeChart` | método | `types` |
| `world_config() -> WorldConfig` | método | `worldConfig` |

## LocalizationService

Los textos en el idioma actual: `text(clave, **parámetros)` rellena los `{parámetros}`.

**Acceso:** `game.localization` · **Clase C++:** [`ILocalizationService`](reference/01-context-data.md#localizationservice-localization)

| Miembro | Tipo | C++ |
|---|---|---|
| `default_language: str` | propiedad | `defaultLanguage` |
| `has(key: str) -> bool` | método | `has` |
| `language_name(language: str) -> str` | método | `languageName` |
| `languages() -> list[str]` | método | `languages` |
| `text(arg0: str) -> str` | método | `text` |
| `language: str` | constante | — |

## Random

El generador de números aleatorios del contexto. Con `random_seed`, las partidas son reproducibles.

**Acceso:** `game.random` · **Clase C++:** [`IRandom`](reference/01-context-data.md#random-random)

| Miembro | Tipo | C++ |
|---|---|---|
| `chance(percent: int) -> bool` | método | `chance` |
| `next_double() -> float` | método | `nextDouble` |
| `next_int(min_inclusive: int, max_inclusive: int) -> int` | método | `nextInt` |

## SaveService

Convierte un `Player` o un `GameState` en texto JSON o en un archivo, y viceversa.

**Acceso:** `game.save_service` · **Clase C++:** [`ISaveService`](reference/01-context-data.md#saveservice-save_service)

| Miembro | Tipo | C++ |
|---|---|---|
| `describe(file: str or PathLike) -> SaveSummary` | método | `describe` |
| `deserialize(text: str) -> Player` | método | `deserialize` |
| `deserialize_state(text: str) -> GameState` | método | `deserializeState` |
| `load(file: str or PathLike) -> Player` | método | `load` |
| `load_state(file: str or PathLike) -> GameState` | método | `loadState` |
| `save(player: Player, file: str or PathLike) -> None` | método | `save` |
| `save(state: GameState, file: str or PathLike) -> None` | método | `save` |
| `save_game(state: GameState, file: str or PathLike) -> None` | método | `saveGame` |
| `serialize(player: Player) -> str` | método | `serialize` |
| `serialize(state: GameState) -> str` | método | `serialize` |

## SaveSlotService

Slots de guardado con nombre en una carpeta: lista, guardado, carga, borrado.

**Acceso:** `game.save_slots(directory)` · **Clase C++:** [`ISaveSlotService`](reference/01-context-data.md#saveslotservice-save_slotscarpeta)

| Miembro | Tipo | C++ |
|---|---|---|
| `directory: Path` | propiedad | `directory` |
| `exists(slot: str) -> bool` | método | `exists` |
| `list() -> list[SaveSlotInfo]` | método | `list` |
| `load(slot: str) -> GameState` | método | `load` |
| `path(slot: str) -> Path` | método | `path` |
| `remove(slot: str) -> bool` | método | `remove` |
| `save(slot: str, state: GameState) -> None` | método | `save` |

## PokemonFactory

Crea Pokémon a partir de una especie y un nivel, de una `PokemonSpec` completa o de un `PokemonState` guardado.

**Acceso:** `game.pokemon_factory` · **Clase C++:** [`IPokemonFactory`](reference/02-pokemon-trainers.md#pokemonfactory-pokemon_factory)

| Miembro | Tipo | C++ |
|---|---|---|
| `create(spec: PokemonSpec) -> Pokemon` | método | `create` |
| `create(species: str, level: int) -> Pokemon` | método | `create` |
| `restore(state: PokemonState) -> Pokemon` | método | `restore` |

## TrainerFactory

Crea al jugador y a los entrenadores NPC descritos en los datos.

**Acceso:** `game.trainer_factory` · **Clase C++:** [`ITrainerFactory`](reference/02-pokemon-trainers.md#trainerfactory-trainer_factory)

| Miembro | Tipo | C++ |
|---|---|---|
| `create_npc(id: str) -> Npc` | método | `createNpc` |
| `create_player(id: str, name: str) -> Player` | método | `createPlayer` |

## EvolutionService

Comprueba y ejecuta las evoluciones de un miembro del equipo, lanzando el evento `evolution`.

**Acceso:** `game.evolutions` · **Clase C++:** [`IEvolutionService`](reference/02-pokemon-trainers.md#evolutionservice-evolutions)

| Miembro | Tipo | C++ |
|---|---|---|
| `evolve(player: Player, party_index: int) -> str or None` | método | `evolve` |
| `evolve_to(player: Player, index: int, species: str) -> None` | método | `evolveTo` |
| `pending(player: Player, party_index: int) -> str or None` | método | `pending` |

## FriendshipService

Cambia la amistad de un miembro del equipo y lanza `friendship_changed`.

**Acceso:** `game.friendship` · **Clase C++:** [`IFriendshipService`](reference/02-pokemon-trainers.md#friendshipservice-friendship)

| Miembro | Tipo | C++ |
|---|---|---|
| `change(player: Player, party_index: int, delta: int) -> int` | método | `change` |

## GiftService

Da un Pokémon al jugador (equipo, después PC) o registra la elección de un inicial, con los eventos correctos.

**Acceso:** `game.gifts` · **Clase C++:** [`IGiftService`](reference/02-pokemon-trainers.md#giftservice-gifts)

| Miembro | Tipo | C++ |
|---|---|---|
| `choose_starter(player: Player, pokemon: Pokemon) -> ReceiveDestination` | método | `chooseStarter` |
| `give(player: Player, pokemon: Pokemon) -> ReceiveDestination` | método | `give` |

## ItemService

Usa los objetos con los Pokémon: pociones, piedras evolutivas, MT, PP y así sucesivamente.

**Acceso:** `game.item_service` · **Clase C++:** [`IItemService`](reference/02-pokemon-trainers.md#itemservice-item_service)

| Miembro | Tipo | C++ |
|---|---|---|
| `can_use(item: ItemData, target: Pokemon, context: ItemUseContext or None = None) -> bool` | método | `canUse` |
| `use(item: ItemData, target: Pokemon, context: ItemUseContext or None = None) -> ItemUseResult` | método | `use` |
| `use_from_bag(bag: Bag, item_id: str, target: Pokemon, context: ItemUseContext or None = None) -> ItemUseResult` | método | `useFromBag` |
| `use_on_party(player: Player, item_id: str, party_index: int, context: ItemUseContext or None = None) -> ItemUseResult` | método | `useOnParty` |

## PokedexService

Registra los Pokémon como vistos o capturados y los cuenta.

**Acceso:** `game.pokedex` · **Clase C++:** [`IPokedexService`](reference/02-pokemon-trainers.md#pokedexservice-pokedex)

| Miembro | Tipo | C++ |
|---|---|---|
| `caught_count(player: Player) -> int` | método | `caughtCount` |
| `register_caught(player: Player, species: str) -> None` | método | `registerCaught` |
| `register_seen(player: Player, species: str) -> None` | método | `registerSeen` |
| `seen_count(player: Player) -> int` | método | `seenCount` |

## ObedienceService

Establece hasta qué nivel obedecen los Pokémon del jugador y si uno de ellos lo hace.

**Acceso:** `game.obedience` · **Clase C++:** [`IObedienceService`](reference/02-pokemon-trainers.md#obedienceservice-obedience)

| Miembro | Tipo | C++ |
|---|---|---|
| `level(player: Player) -> int` | método | `level` |
| `obeys(player: Player, pokemon: Pokemon) -> bool` | método | `obeys` |
| `raise_level(player: Player, level: int) -> None` | método | — |

## BreedingService

La guardería: compatibilidad, huevos, eclosión.

**Acceso:** `game.breeding` · **Clase C++:** [`IBreedingService`](reference/02-pokemon-trainers.md#breedingservice-breeding)

| Miembro | Tipo | C++ |
|---|---|---|
| `collect_egg(player: Player) -> bool` | método | `collectEgg` |
| `compatible(a: Pokemon, b: Pokemon) -> bool` | método | `compatible` |
| `deposit(player: Player, party_index: int) -> bool` | método | `deposit` |
| `egg_chance_percent(a: Pokemon, b: Pokemon) -> int` | método | `eggChancePercent` |
| `has_egg(player: Player) -> bool` | método | `hasEgg` |
| `make_egg(player: Player, a: Pokemon, b: Pokemon) -> Pokemon` | método | `makeEgg` |
| `step(player: Player, steps: int) -> None` | método | `step` |
| `step_eggs(player: Player, steps: int) -> list[int]` | método | `stepEggs` |
| `withdraw(player: Player, slot: int) -> bool` | método | `withdraw` |

## PokemonTradeService

Intercambia dos Pokémon entre dos jugadores, con las evoluciones por intercambio.

**Acceso:** `game.pokemon_trade` · **Clase C++:** [`IPokemonTradeService`](reference/02-pokemon-trainers.md#pokemontradeservice-pokemon_trade)

| Miembro | Tipo | C++ |
|---|---|---|
| `can_trade(first: Player, first_index: int, second: Player, second_index: int) -> bool` | método | `canTrade` |
| `trade(first: Player, first_index: int, second: Player, second_index: int) -> PokemonTradeResult` | método | `trade` |

## BattleEngine

Ejecuta un combate entero a partir de un `BattleSetup`, preguntando a tu controller qué hacer.

**Acceso:** `game.battle_engine` · **Clase C++:** [`IBattleEngine`](reference/03-battle.md#battleengine-battle_engine)

| Miembro | Tipo | C++ |
|---|---|---|
| `run(setup: BattleSetup, controller: BattleController or NativeBattleController, observer: BattleObserver or NativeBattleObserver or None = None) -> BattleOutcome` | método | `run` |

## StatusRegistry

El comportamiento de cada estado alterado. Añade uno o sustituye uno con una subclase de `StatusEffect`.

**Acceso:** `game.status_effects` · **Clase C++:** [`IStatusRegistry`](reference/03-battle.md#statusregistry-status_effects)

| Miembro | Tipo | C++ |
|---|---|---|
| `add(effect: StatusEffect) -> None` | método | `add` |
| `has(id: str) -> bool` | método | `has` |
| `missing() -> list[str]` | método | `missing` |
| `replace(effect: StatusEffect) -> None` | método | `replace` |

## BattleAIRegistry

Las IA rivales con nombre. Registra la tuya con una función de creación.

**Acceso:** `game.battle_ais` · **Clase C++:** [`IBattleAIRegistry`](reference/03-battle.md#battleairegistry-battle_ais)

| Miembro | Tipo | C++ |
|---|---|---|
| `add(id: str, factory: Callable) -> None` | método | `add` |
| `create(id: str) -> NativeBattleAI` | método | `create` |
| `create_controller(id: str) -> NativeBattleController` | método | — |
| `has(id: str) -> bool` | método | `has` |
| `ids() -> list[str]` | método | `ids` |

## BattleSessionService

Combates para juegos por fotogramas: corren en un hilo en segundo plano y tú llamas a `poll()` y `answer()` en cada fotograma.

**Acceso:** `game.battle_sessions` · **Clase C++:** [`IBattleSessionService`](reference/03-battle.md#battlesessionservice-battle_sessions)

| Miembro | Tipo | C++ |
|---|---|---|
| `menu(battle: Battle, slot: int = 0, forced_switch: bool = False) -> BattleMenu` | método | `menu` |
| `start(player: Player, foes: Sequence[Pokemon], fight: Callable[[NativeBattleController, NativeBattleObserver], BattleOutcome]) -> BattleSession` | método | `start` |
| `trainer(player: Player, trainer_id: str) -> BattleSession` | método | `trainer` |
| `wild(player: Player, wild: Pokemon or Sequence[Pokemon]) -> BattleSession` | método | `wild` |

## BattleSession

Un combate en curso: `poll()` devuelve el siguiente `BattleStep`, `BattlePrompt` o `BattleFinished`, o `None`.

**Clase C++:** `IBattleSession`

| Miembro | Tipo | C++ |
|---|---|---|
| `answer(action: BattleAction) -> None` | método | `answer` |
| `poll() -> BattleStep or BattlePrompt or BattleFinished or None` | método | `poll` |

## ExplorationService

Una llamada por tecla pulsada: `step` camina, `confirm` habla, recoge o entra; `view` dice qué dibujar.

**Acceso:** `game.exploration` · **Clase C++:** [`IExplorationService`](reference/04-world.md#explorationservice-exploration)

| Miembro | Tipo | C++ |
|---|---|---|
| `confirm(state: GameState) -> ConfirmResult` | método | `confirm` |
| `finish_wild(player: Player, outcome: BattleOutcome, foes: Sequence[Pokemon]) -> None` | método | `finishWild` |
| `fly_to(player: Player, map: str) -> None` | método | `flyTo` |
| `step(state: GameState, direction: Direction) -> StepResult` | método | `step` |
| `view(player: Player) -> WorldView` | método | `view` |
| `wild_battle(player: Player, wild: Pokemon or Sequence[Pokemon]) -> BattleSetup` | método | `wildBattle` |

## WorldService

El nivel bajo del mundo: dónde estás, si puedes caminar, entrar, salir, volar, romper una roca.

**Acceso:** `game.world` · **Clase C++:** [`IWorldService`](reference/04-world.md#worldservice-world)

| Miembro | Tipo | C++ |
|---|---|---|
| `can_destroy(player: Player, direction: Direction or None = None) -> bool` | método | `canDestroy` |
| `can_enter(player: Player) -> bool` | método | `canEnter` |
| `can_fly(player: Player) -> bool` | método | `canFly` |
| `can_leave(player: Player) -> bool` | método | `canLeave` |
| `check(player: Player, direction: Direction or None = None) -> MoveCheck` | método | `check` |
| `current_building(player: Player) -> BuildingData or None` | método | `currentBuilding` |
| `current_map(player: Player) -> MapData` | método | `currentMap` |
| `destroy(player: Player, direction: Direction or None = None) -> None` | método | `destroy` |
| `enter(player: Player) -> None` | método | `enter` |
| `fly_destinations(player: Player) -> list[str]` | método | `flyDestinations` |
| `fly_to(player: Player, map: str) -> None` | método | `flyTo` |
| `leave(player: Player) -> None` | método | `leave` |
| `location_exists(player: Player) -> bool` | método | `locationExists` |
| `move(player: Player, direction: Direction) -> MoveCheck` | método | `move` |
| `move_to_start(player: Player) -> None` | método | `moveToStart` |
| `tile_at(player: Player, position: Position) -> TileData` | método | `tileAt` |

## EncounterService

Los Pokémon salvajes: tablas, tiradas en la hierba alta, pesca y repelentes.

**Acceso:** `game.encounters` · **Clase C++:** [`IEncounterService`](reference/04-world.md#encounterservice-encounters)

| Miembro | Tipo | C++ |
|---|---|---|
| `can_fish(player: Player, rod: str) -> bool` | método | `canFish` |
| `fish(player: Player, rod: str, hour: int) -> Pokemon or None` | método | `fish` |
| `fish(state: GameState, rod: str) -> Pokemon or None` | método | `fish` |
| `on_step(player: Player, hour: int) -> Pokemon or None` | método | `onStep` |
| `on_step(state: GameState) -> Pokemon or None` | método | `onStep` |
| `roll(map: str, kind: str, hour: int) -> Pokemon or None` | método | `roll` |
| `table(map: str, kind: str, hour: int) -> list[EncounterEntry]` | método | `table` |
| `use_repel(player: Player, item: str) -> bool` | método | `useRepel` |

## InteractionService

Lo que ocurre cuando el jugador pulsa la tecla de acción delante de algo.

**Acceso:** `game.interactions` · **Clase C++:** [`IInteractionService`](reference/04-world.md#interactionservice-interactions)

| Miembro | Tipo | C++ |
|---|---|---|
| `interact(player: Player, direction: Direction or None = None) -> InteractionResult` | método | `interact` |

## ClockService

El reloj de juego: día, hora, minuto, con la franja del día.

**Acceso:** `game.clock` · **Clase C++:** [`IClockService`](reference/04-world.md#clockservice-clock)

| Miembro | Tipo | C++ |
|---|---|---|
| `advance(state: GameState, real_seconds: int) -> None` | método | `advance` |
| `day(state: GameState) -> int` | método | `day` |
| `hour(state: GameState) -> int` | método | `hour` |
| `minute(state: GameState) -> int` | método | `minute` |
| `period(state: GameState) -> TimePeriod` | método | `period` |
| `set_time(state: GameState, hour: int, minute: int = 0) -> None` | método | `setTime` |
| `skip_minutes(state: GameState, game_minutes: int) -> None` | método | `skipMinutes` |

## TimeOfDayService

Las franjas del día (mañana, día, noche...) y a cuál pertenece una hora.

**Acceso:** `game.time_of_day` · **Clase C++:** [`ITimeOfDayService`](reference/04-world.md#timeofdayservice-time_of_day)

| Miembro | Tipo | C++ |
|---|---|---|
| `matches(period_ids: Sequence[str], hour: int) -> bool` | método | `matches` |
| `period_at(hour: int) -> TimePeriod` | método | `periodAt` |
| `periods() -> list[TimePeriod]` | método | `periods` |

## StoryService

Los flags de la historia: ponerlos, quitarlos, comprobarlos y controlar listas de condiciones.

**Acceso:** `game.story` · **Clase C++:** [`IStoryService`](reference/05-story-places.md#storyservice-story)

| Miembro | Tipo | C++ |
|---|---|---|
| `clear(player: Player, flag: str) -> None` | método | `clear` |
| `defeated_flag(id: str) -> str` | método | `defeatedFlag` |
| `has(player: Player, flag: str) -> bool` | método | `has` |
| `satisfied(player: Player, requirements: Sequence[str]) -> bool` | método | `satisfied` |
| `set(player: Player, flag: str) -> None` | método | `set` |

## QuestService

Las misiones: estado, objetivos, inicio, finalización y progreso automático.

**Acceso:** `game.quests` · **Clase C++:** [`IQuestService`](reference/05-story-places.md#questservice-quests)

| Miembro | Tipo | C++ |
|---|---|---|
| `active(player: Player) -> list[str]` | método | `active` |
| `advance(player: Player) -> QuestProgress` | método | `advance` |
| `available(player: Player) -> list[str]` | método | `available` |
| `complete(player: Player, id: str) -> QuestReward` | método | `complete` |
| `completed(player: Player) -> list[str]` | método | `completed` |
| `grant_rewards(player: Player, id: str) -> None` | método | `grantRewards` |
| `mark_started(player: Player, id: str) -> None` | método | `markStarted` |
| `objectives(player: Player, id: str) -> list[ObjectiveState]` | método | `objectives` |
| `start(player: Player, id: str) -> None` | método | `start` |
| `status(player: Player, id: str) -> QuestStatus` | método | `status` |

## EventService

Las reglas del juego como eventos: añadirlos, sustituirlos, lanzarlos y observarlos.

**Acceso:** `game.events` · **Clase C++:** [`IEventService`](reference/05-story-places.md#eventservice-events)

| Miembro | Tipo | C++ |
|---|---|---|
| `add(event: GameEvent) -> None` | método | `add` |
| `add_observer(callback: Callable) -> int` | método | `addObserver` |
| `has(id: str) -> bool` | método | `has` |
| `has_run(player: Player, id: str) -> bool` | método | `hasRun` |
| `missing() -> list[str]` | método | `missing` |
| `on_interact(player: Player, direction: Direction or None = None) -> str or None` | método | `onInteract` |
| `on_step(player: Player) -> str or None` | método | `onStep` |
| `remove_observer(handle: int) -> None` | método | `removeObserver` |
| `replace(event: GameEvent) -> None` | método | `replace` |
| `run(player: Player, event_id: str, subject: str = '', index: int or None = None, amount: int = 0) -> None` | método | `run` |
| `text_key(id: str) -> str` | método | `textKey` |

## DescriptiveEventService

Escenas con el mundo detenido (introducción, ceremonias): preparación, ejecución, encadenamiento.

**Acceso:** `game.descriptive_events` · **Clase C++:** [`IDescriptiveEventService`](reference/05-story-places.md#descriptiveeventservice-descriptive_events)

| Miembro | Tipo | C++ |
|---|---|---|
| `active: str or None` | propiedad | `active` |
| `frozen: bool` | propiedad | `frozen` |
| `phase: DescriptivePhase` | propiedad | `phase` |
| `add(event: DescriptiveEvent) -> None` | método | `add` |
| `cancel() -> None` | método | `cancel` |
| `execute(player: Player) -> None` | método | `execute` |
| `has(id: str) -> bool` | método | `has` |
| `has_next() -> bool` | método | `hasNext` |
| `has_run(player: Player, id: str) -> bool` | método | `hasRun` |
| `start(player: Player, id: str) -> None` | método | `start` |
| `start_next(player: Player) -> None` | método | `startNext` |
| `then(id: str) -> None` | método | `then` |

## ShopService

Compra y venta en la tienda donde está el jugador.

**Acceso:** `game.shops` · **Clase C++:** [`IShopService`](reference/05-story-places.md#shopservice-shops)

| Miembro | Tipo | C++ |
|---|---|---|
| `buy(player: Player, item: str, quantity: int) -> TradeResult` | método | `buy` |
| `can_buy(player: Player, item: str, quantity: int) -> TradeResult` | método | `canBuy` |
| `can_sell(player: Player, item: str, quantity: int) -> TradeResult` | método | `canSell` |
| `sell(player: Player, item: str, quantity: int) -> TradeResult` | método | `sell` |
| `sell_price(item: str) -> int` | método | `sellPrice` |
| `settle_purchase(player: Player, item: str, quantity: int) -> None` | método | `settlePurchase` |
| `settle_sale(player: Player, item: str, quantity: int) -> None` | método | `settleSale` |
| `shop_here(player: Player) -> ShopData or None` | método | `shopHere` |

## CenterService

El Centro Pokémon: curas, PC y depósito de objetos.

**Acceso:** `game.center` · **Clase C++:** [`ICenterService`](reference/05-story-places.md#centerservice-center)

| Miembro | Tipo | C++ |
|---|---|---|
| `box_contents(player: Player, box: int) -> list[PcSlotView]` | método | `boxContents` |
| `can_heal(player: Player) -> bool` | método | `canHeal` |
| `can_use_pc(player: Player) -> bool` | método | `canUsePc` |
| `current_box(player: Player) -> int` | método | `currentBox` |
| `deposit(player: Player, party_index: int) -> bool` | método | `deposit` |
| `fetch(player: Player, box: int, slot: int) -> bool` | método | `fetch` |
| `heal(player: Player) -> None` | método | `heal` |
| `open_pc(player: Player) -> None` | método | `openPc` |
| `open_storage(player: Player) -> None` | método | `openStorage` |
| `receive_item(player: Player, item_id: str, quantity: int = 1) -> ItemDestination` | método | `receiveItem` |
| `restore(player: Player) -> None` | método | `restore` |
| `select_box(player: Player, box: int) -> None` | método | `selectBox` |
| `store(player: Player, party_index: int) -> bool` | método | `store` |
| `withdraw(player: Player, box: int, slot: int) -> bool` | método | `withdraw` |

## DefeatService

Lo que ocurre cuando el jugador pierde: dinero perdido, dónde despierta.

**Acceso:** `game.defeat` · **Clase C++:** [`IDefeatService`](reference/05-story-places.md#defeatservice-defeat)

| Miembro | Tipo | C++ |
|---|---|---|
| `handle_defeat(player: Player) -> DefeatResult` | método | `handleDefeat` |
| `resolve(player: Player, outcome: BattleOutcome) -> DefeatResult or None` | método | `resolve` |

## TrainerEncounterService

Los entrenadores en el mapa: quién ve al jugador, si el desafío es posible y el propio combate.

**Acceso:** `game.trainer_encounters` · **Clase C++:** [`ITrainerEncounterService`](reference/05-story-places.md#trainerencounterservice-trainer_encounters)

| Miembro | Tipo | C++ |
|---|---|---|
| `can_challenge(player: Player, id: str) -> bool` | método | `canChallenge` |
| `challenge(player: Player, trainer_id: str, controller: BattleController or NativeBattleController, observer: BattleObserver or NativeBattleObserver or None = None) -> BattleOutcome` | método | `challenge` |
| `defeated(player: Player, id: str) -> bool` | método | `defeated` |
| `is_active(player: Player, placement: TrainerPlacement) -> bool` | método | `isActive` |
| `spotter(player: Player) -> str or None` | método | `spotter` |
