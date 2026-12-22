# API Python: serviços

voltar ao [guia Python](01-python.md)

<!-- Gerado por scripts/build_python_api.py a partir de porting/Python/pokelib/_native.pyi. Não edite à mão. -->

Todos os serviços da biblioteca, com cada membro que o pacote Python expõe. A coluna **C++** é o correspondente na biblioteca; a semântica está descrita na [referência](reference/00-index.md), com link em cada serviço. Um traço indica que o membro existe só em Python (ele adapta um idioma do C++).

**Como ler as tabelas.** Os tipos são tipos do Python; `X or None` significa o valor ou `None`. Os parâmetros podem ser passados por nome, com os nomes indicados. Os membros `propriedade` são lidos sem parênteses; `propriedade (l/e)` podem ser atribuídos. As listas e estruturas retornadas pelas propriedades são cópias.

## Classes para estender

Elas são definidas em Python (`pokelib/__init__.py`). Estenda-as e passe uma instância ao serviço correspondente. Os métodos não marcados como **abstrato** têm um comportamento padrão que você pode manter.

### BattleController

| Membro | Tipo | Descrição |
|---|---|---|
| `choose_action(battle)` | abstrato | Chamado quando o lado do jogador precisa agir. Recebe a vista `Battle`, retorna um `BattleAction`. |
| `choose_switch(battle)` | abstrato | Chamado depois que um Pokémon é nocauteado. Retorna o índice da equipe a enviar. |

### BattleObserver

| Membro | Tipo | Descrição |
|---|---|---|
| `on_event(event)` | abstrato | Uma chamada por `BattleEvent`; para o texto, use `describe_battle_event(event, game.localization)`. |

### BattleAI

| Membro | Tipo | Descrição |
|---|---|---|
| `choose_action(battle, side, slot)` | abstrato | Como o do controller, para uma posição de um lado. |
| `choose_switch(battle, side)` | abstrato | Como o do controller, para um lado. |

### GameEvent

| Membro | Tipo | Descrição |
|---|---|---|
| `id()` | abstrato | O id do evento que a classe implementa (`"level_up"`, um seu...). |
| `run(context)` | abstrato | Recebe um `EventContext` com `game`, `player`, `subject`, `index`, `amount`. |

### DescriptiveEvent

| Membro | Tipo | Descrição |
|---|---|---|
| `id()` | abstrato | O id da cena. |
| `prepare(context)` | padrão | Roda primeiro: para o mundo e monta a cena. |
| `run(context)` | abstrato | A cena em si. |
| `finish(context)` | padrão | Roda por último: devolve o controle. |

### StatusEffect

| Membro | Tipo | Descrição |
|---|---|---|
| `id()` | abstrato | O id do status ao qual o comportamento pertence (`"burn"`, um seu...). |
| `initial_counter(random, config)` | padrão | O contador quando o status é aplicado (os turnos de sono, por exemplo). |
| `phase()` | padrão | `StatusPhase.BEFORE_FLINCH` ou `AFTER_FLINCH`: quando `before_action` roda. |
| `before_action(counter, random, config)` | padrão | Roda antes de o Pokémon agir. Modifica `counter.value` e retorna um `StatusTurn`. |
| `residual_damage(counter, max_hp, config)` | padrão | HP perdidos no fim do turno; pode mudar `counter.value`. |
| `modify_speed(speed)` | padrão | Retorna a velocidade a usar. |
| `physical_attack_multiplier(config)` | padrão | Multiplicador para os golpes físicos. |
| `catch_bonus(config)` | padrão | Bônus da chance de captura. |
| `cured_by(cure)` | padrão | Se a cura `cure` resolve este status. |

## GameContext

O objeto que contém a biblioteca inteira. Cada serviço é uma propriedade somente leitura; dois métodos criam uma partida e abrem uma pasta de salvamentos.

**Acesso:** `create_game_context()` · **Classe C++:** [`IGameContext`](reference/01-context-data.md#gamecontext)

| Membro | Tipo | C++ | Descrição |
|---|---|---|---|
| `battle_ais: BattleAIRegistry` | propriedade | `battleAis` | As IAs adversárias com nome; registre a sua com uma função que a cria. |
| `battle_engine: BattleEngine` | propriedade | `battleEngine` | Executa uma batalha inteira a partir de um `BattleSetup`, perguntando ao seu controller o que fazer. |
| `battle_sessions: BattleSessionService` | propriedade | `battleSessions` | Batalhas para jogos que rodam por quadros: rodam em uma thread interna e você chama `poll()` e `answer()` a cada quadro. |
| `breeding: BreedingService` | propriedade | `breeding` | A creche: compatibilidade, ovos e eclosão. |
| `center: CenterService` | propriedade | `center` | O Centro Pokémon: cura, PC e depósito de itens. |
| `clock: ClockService` | propriedade | `clock` | O relógio do jogo: dia, hora, minuto e período. |
| `data: DataRepository` | propriedade | `data` | Acesso somente leitura a todos os dados do jogo: espécies, golpes, itens, mapas, treinadores, missões, lojas e configuração. |
| `defeat: DefeatService` | propriedade | `defeat` | O que acontece quando o jogador perde: dinheiro perdido e onde ele acorda. |
| `descriptive_events: DescriptiveEventService` | propriedade | `descriptiveEvents` | Cenas que param o mundo (introdução, cerimônias): preparar, executar, encadear. |
| `encounters: EncounterService` | propriedade | `encounters` | Pokémon selvagens: tabelas de aparição, sorteio na grama, pesca e repelentes. |
| `events: EventService` | propriedade | `events` | As regras do jogo como eventos: adicionar, substituir, disparar e observar. |
| `evolutions: EvolutionService` | propriedade | `evolutions` | Verifica e aplica as evoluções dos Pokémon da equipe, disparando o evento `evolution`. |
| `exploration: ExplorationService` | propriedade | `exploration` | Uma chamada por tecla: `step` anda, `confirm` conversa, recolhe e entra. `view` diz o que desenhar. |
| `friendship: FriendshipService` | propriedade | `friendship` | Muda a amizade de um Pokémon da equipe e dispara `friendship_changed`. |
| `gifts: GiftService` | propriedade | `gifts` | Entrega um Pokémon ao jogador (na equipe, ou no PC se estiver cheia) e registra a escolha do inicial com o evento certo. |
| `interactions: InteractionService` | propriedade | `interactions` | O que acontece quando o jogador aperta o botão de ação diante de algo. |
| `item_service: ItemService` | propriedade | `itemService` | Usa itens nos Pokémon: poções, pedras evolutivas, TMs, PP e muito mais. |
| `localization: LocalizationService` | propriedade | `localization` | Os textos no idioma atual: `text(key, **params)` preenche os `{marcadores}`. |
| `obedience: ObedienceService` | propriedade | `obedience` | Até que nível os Pokémon do jogador obedecem, e se um deles obedece. |
| `pokedex: PokedexService` | propriedade | `pokedex` | Registra os Pokémon como vistos ou capturados e os conta. |
| `pokemon_factory: PokemonFactory` | propriedade | `pokemonFactory` | Cria Pokémon a partir de espécie e nível, de um `PokemonSpec` completo ou de um `PokemonState` salvo. |
| `pokemon_trade: PokemonTradeService` | propriedade | `pokemonTrade` | Troca dois Pokémon entre dois jogadores, incluindo as evoluções por troca. |
| `quests: QuestService` | propriedade | `quests` | As missões: status, metas, início, conclusão, avanço automático. |
| `random: Random` | propriedade | `random` | O gerador aleatório do contexto. Com `random_seed` a partida fica reproduzível. |
| `save_service: SaveService` | propriedade | `saveService` | Transforma um `Player` e um `GameState` em texto ou arquivo JSON, e vice-versa. |
| `shops: ShopService` | propriedade | `shops` | Comprar e vender na loja em que o jogador está. |
| `status_effects: StatusRegistry` | propriedade | `statusEffects` | O comportamento de cada status; adicione ou substitua com uma subclasse de `StatusEffect`. |
| `story: StoryService` | propriedade | `story` | As flags da história: definir, remover, ler e verificar um conjunto de condições. |
| `time_of_day: TimeOfDayService` | propriedade | `timeOfDay` | Os períodos do dia (amanhecer, dia, noite...) e a qual deles pertence uma hora. |
| `trainer_encounters: TrainerEncounterService` | propriedade | `trainerEncounters` | Os treinadores no mapa: quem avistou o jogador, se pode ser desafiado e a própria batalha. |
| `trainer_factory: TrainerFactory` | propriedade | `trainerFactory` | Cria o jogador e os treinadores NPC escritos nos dados. |
| `world: WorldService` | propriedade | `world` | O nível baixo do mundo: onde você está e se pode andar, entrar, sair, voar ou quebrar rochas. |
| `new_game(id: str, name: str) -> GameState` | método | `newGame` |  |
| `save_slots(directory: str or PathLike) -> SaveSlotService` | método | `saveSlots` |  |

## DataRepository

Acesso somente leitura a todos os dados do jogo: espécies, golpes, itens, mapas, treinadores, missões, lojas e configuração.

**Acesso:** `game.data` · **Classe C++:** [`IDataRepository`](reference/01-context-data.md#datarepository-data)

| Membro | Tipo | C++ |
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

Os textos no idioma atual: `text(key, **params)` preenche os `{marcadores}`.

**Acesso:** `game.localization` · **Classe C++:** [`ILocalizationService`](reference/01-context-data.md#localizationservice-localization)

| Membro | Tipo | C++ |
|---|---|---|
| `default_language: str` | propriedade | `defaultLanguage` |
| `has(key: str) -> bool` | método | `has` |
| `language_name(language: str) -> str` | método | `languageName` |
| `languages() -> list[str]` | método | `languages` |
| `text(arg0: str) -> str` | método | `text` |
| `language: str` | constante | — |

## Random

O gerador aleatório do contexto. Com `random_seed` a partida fica reproduzível.

**Acesso:** `game.random` · **Classe C++:** [`IRandom`](reference/01-context-data.md#random-random)

| Membro | Tipo | C++ |
|---|---|---|
| `chance(percent: int) -> bool` | método | `chance` |
| `next_double() -> float` | método | `nextDouble` |
| `next_int(min_inclusive: int, max_inclusive: int) -> int` | método | `nextInt` |

## SaveService

Transforma um `Player` e um `GameState` em texto ou arquivo JSON, e vice-versa.

**Acesso:** `game.save_service` · **Classe C++:** [`ISaveService`](reference/01-context-data.md#saveservice-save_service)

| Membro | Tipo | C++ |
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

Os slots com nome em uma pasta: listar, salvar, carregar, excluir.

**Acesso:** `game.save_slots(directory)` · **Classe C++:** [`ISaveSlotService`](reference/01-context-data.md#saveslotservice-save_slotspasta)

| Membro | Tipo | C++ |
|---|---|---|
| `directory: Path` | propriedade | `directory` |
| `exists(slot: str) -> bool` | método | `exists` |
| `list() -> list[SaveSlotInfo]` | método | `list` |
| `load(slot: str) -> GameState` | método | `load` |
| `path(slot: str) -> Path` | método | `path` |
| `remove(slot: str) -> bool` | método | `remove` |
| `save(slot: str, state: GameState) -> None` | método | `save` |

## PokemonFactory

Cria Pokémon a partir de espécie e nível, de um `PokemonSpec` completo ou de um `PokemonState` salvo.

**Acesso:** `game.pokemon_factory` · **Classe C++:** [`IPokemonFactory`](reference/02-pokemon-trainers.md#pokemonfactory-pokemon_factory)

| Membro | Tipo | C++ |
|---|---|---|
| `create(spec: PokemonSpec) -> Pokemon` | método | `create` |
| `create(species: str, level: int) -> Pokemon` | método | `create` |
| `restore(state: PokemonState) -> Pokemon` | método | `restore` |

## TrainerFactory

Cria o jogador e os treinadores NPC escritos nos dados.

**Acesso:** `game.trainer_factory` · **Classe C++:** [`ITrainerFactory`](reference/02-pokemon-trainers.md#trainerfactory-trainer_factory)

| Membro | Tipo | C++ |
|---|---|---|
| `create_npc(id: str) -> Npc` | método | `createNpc` |
| `create_player(id: str, name: str) -> Player` | método | `createPlayer` |

## EvolutionService

Verifica e aplica as evoluções dos Pokémon da equipe, disparando o evento `evolution`.

**Acesso:** `game.evolutions` · **Classe C++:** [`IEvolutionService`](reference/02-pokemon-trainers.md#evolutionservice-evolutions)

| Membro | Tipo | C++ |
|---|---|---|
| `evolve(player: Player, party_index: int) -> str or None` | método | `evolve` |
| `evolve_to(player: Player, index: int, species: str) -> None` | método | `evolveTo` |
| `pending(player: Player, party_index: int) -> str or None` | método | `pending` |

## FriendshipService

Muda a amizade de um Pokémon da equipe e dispara `friendship_changed`.

**Acesso:** `game.friendship` · **Classe C++:** [`IFriendshipService`](reference/02-pokemon-trainers.md#friendshipservice-friendship)

| Membro | Tipo | C++ |
|---|---|---|
| `change(player: Player, party_index: int, delta: int) -> int` | método | `change` |

## GiftService

Entrega um Pokémon ao jogador (na equipe, ou no PC se estiver cheia) e registra a escolha do inicial com o evento certo.

**Acesso:** `game.gifts` · **Classe C++:** [`IGiftService`](reference/02-pokemon-trainers.md#giftservice-gifts)

| Membro | Tipo | C++ |
|---|---|---|
| `choose_starter(player: Player, pokemon: Pokemon) -> ReceiveDestination` | método | `chooseStarter` |
| `give(player: Player, pokemon: Pokemon) -> ReceiveDestination` | método | `give` |

## ItemService

Usa itens nos Pokémon: poções, pedras evolutivas, TMs, PP e muito mais.

**Acesso:** `game.item_service` · **Classe C++:** [`IItemService`](reference/02-pokemon-trainers.md#itemservice-item_service)

| Membro | Tipo | C++ |
|---|---|---|
| `can_use(item: ItemData, target: Pokemon, context: ItemUseContext or None = None) -> bool` | método | `canUse` |
| `use(item: ItemData, target: Pokemon, context: ItemUseContext or None = None) -> ItemUseResult` | método | `use` |
| `use_from_bag(bag: Bag, item_id: str, target: Pokemon, context: ItemUseContext or None = None) -> ItemUseResult` | método | `useFromBag` |
| `use_on_party(player: Player, item_id: str, party_index: int, context: ItemUseContext or None = None) -> ItemUseResult` | método | `useOnParty` |

## PokedexService

Registra os Pokémon como vistos ou capturados e os conta.

**Acesso:** `game.pokedex` · **Classe C++:** [`IPokedexService`](reference/02-pokemon-trainers.md#pokedexservice-pokedex)

| Membro | Tipo | C++ |
|---|---|---|
| `caught_count(player: Player) -> int` | método | `caughtCount` |
| `register_caught(player: Player, species: str) -> None` | método | `registerCaught` |
| `register_seen(player: Player, species: str) -> None` | método | `registerSeen` |
| `seen_count(player: Player) -> int` | método | `seenCount` |

## ObedienceService

Até que nível os Pokémon do jogador obedecem, e se um deles obedece.

**Acesso:** `game.obedience` · **Classe C++:** [`IObedienceService`](reference/02-pokemon-trainers.md#obedienceservice-obedience)

| Membro | Tipo | C++ |
|---|---|---|
| `level(player: Player) -> int` | método | `level` |
| `obeys(player: Player, pokemon: Pokemon) -> bool` | método | `obeys` |
| `raise_level(player: Player, level: int) -> None` | método | — |

## BreedingService

A creche: compatibilidade, ovos e eclosão.

**Acesso:** `game.breeding` · **Classe C++:** [`IBreedingService`](reference/02-pokemon-trainers.md#breedingservice-breeding)

| Membro | Tipo | C++ |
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

Troca dois Pokémon entre dois jogadores, incluindo as evoluções por troca.

**Acesso:** `game.pokemon_trade` · **Classe C++:** [`IPokemonTradeService`](reference/02-pokemon-trainers.md#pokemontradeservice-pokemon_trade)

| Membro | Tipo | C++ |
|---|---|---|
| `can_trade(first: Player, first_index: int, second: Player, second_index: int) -> bool` | método | `canTrade` |
| `trade(first: Player, first_index: int, second: Player, second_index: int) -> PokemonTradeResult` | método | `trade` |

## BattleEngine

Executa uma batalha inteira a partir de um `BattleSetup`, perguntando ao seu controller o que fazer.

**Acesso:** `game.battle_engine` · **Classe C++:** [`IBattleEngine`](reference/03-battle.md#battleengine-battle_engine)

| Membro | Tipo | C++ |
|---|---|---|
| `run(setup: BattleSetup, controller: BattleController or NativeBattleController, observer: BattleObserver or NativeBattleObserver or None = None) -> BattleOutcome` | método | `run` |

## StatusRegistry

O comportamento de cada status; adicione ou substitua com uma subclasse de `StatusEffect`.

**Acesso:** `game.status_effects` · **Classe C++:** [`IStatusRegistry`](reference/03-battle.md#statusregistry-status_effects)

| Membro | Tipo | C++ |
|---|---|---|
| `add(effect: StatusEffect) -> None` | método | `add` |
| `has(id: str) -> bool` | método | `has` |
| `missing() -> list[str]` | método | `missing` |
| `replace(effect: StatusEffect) -> None` | método | `replace` |

## BattleAIRegistry

As IAs adversárias com nome; registre a sua com uma função que a cria.

**Acesso:** `game.battle_ais` · **Classe C++:** [`IBattleAIRegistry`](reference/03-battle.md#battleairegistry-battle_ais)

| Membro | Tipo | C++ |
|---|---|---|
| `add(id: str, factory: Callable) -> None` | método | `add` |
| `create(id: str) -> NativeBattleAI` | método | `create` |
| `create_controller(id: str) -> NativeBattleController` | método | — |
| `has(id: str) -> bool` | método | `has` |
| `ids() -> list[str]` | método | `ids` |

## BattleSessionService

Batalhas para jogos que rodam por quadros: rodam em uma thread interna e você chama `poll()` e `answer()` a cada quadro.

**Acesso:** `game.battle_sessions` · **Classe C++:** [`IBattleSessionService`](reference/03-battle.md#battlesessionservice-battle_sessions)

| Membro | Tipo | C++ |
|---|---|---|
| `menu(battle: Battle, slot: int = 0, forced_switch: bool = False) -> BattleMenu` | método | `menu` |
| `start(player: Player, foes: Sequence[Pokemon], fight: Callable[[NativeBattleController, NativeBattleObserver], BattleOutcome]) -> BattleSession` | método | `start` |
| `trainer(player: Player, trainer_id: str) -> BattleSession` | método | `trainer` |
| `wild(player: Player, wild: Pokemon or Sequence[Pokemon]) -> BattleSession` | método | `wild` |

## BattleSession

Uma batalha em andamento: `poll()` retorna o próximo `BattleStep`, `BattlePrompt`, `BattleFinished` ou `None`.

**Classe C++:** `IBattleSession`

| Membro | Tipo | C++ |
|---|---|---|
| `answer(action: BattleAction) -> None` | método | `answer` |
| `poll() -> BattleStep or BattlePrompt or BattleFinished or None` | método | `poll` |

## ExplorationService

Uma chamada por tecla: `step` anda, `confirm` conversa, recolhe e entra. `view` diz o que desenhar.

**Acesso:** `game.exploration` · **Classe C++:** [`IExplorationService`](reference/04-world.md#explorationservice-exploration)

| Membro | Tipo | C++ |
|---|---|---|
| `confirm(state: GameState) -> ConfirmResult` | método | `confirm` |
| `finish_wild(player: Player, outcome: BattleOutcome, foes: Sequence[Pokemon]) -> None` | método | `finishWild` |
| `fly_to(player: Player, map: str) -> None` | método | `flyTo` |
| `step(state: GameState, direction: Direction) -> StepResult` | método | `step` |
| `view(player: Player) -> WorldView` | método | `view` |
| `wild_battle(player: Player, wild: Pokemon or Sequence[Pokemon]) -> BattleSetup` | método | `wildBattle` |

## WorldService

O nível baixo do mundo: onde você está e se pode andar, entrar, sair, voar ou quebrar rochas.

**Acesso:** `game.world` · **Classe C++:** [`IWorldService`](reference/04-world.md#worldservice-world)

| Membro | Tipo | C++ |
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

Pokémon selvagens: tabelas de aparição, sorteio na grama, pesca e repelentes.

**Acesso:** `game.encounters` · **Classe C++:** [`IEncounterService`](reference/04-world.md#encounterservice-encounters)

| Membro | Tipo | C++ |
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

O que acontece quando o jogador aperta o botão de ação diante de algo.

**Acesso:** `game.interactions` · **Classe C++:** [`IInteractionService`](reference/04-world.md#interactionservice-interactions)

| Membro | Tipo | C++ |
|---|---|---|
| `interact(player: Player, direction: Direction or None = None) -> InteractionResult` | método | `interact` |

## ClockService

O relógio do jogo: dia, hora, minuto e período.

**Acesso:** `game.clock` · **Classe C++:** [`IClockService`](reference/04-world.md#clockservice-clock)

| Membro | Tipo | C++ |
|---|---|---|
| `advance(state: GameState, real_seconds: int) -> None` | método | `advance` |
| `day(state: GameState) -> int` | método | `day` |
| `hour(state: GameState) -> int` | método | `hour` |
| `minute(state: GameState) -> int` | método | `minute` |
| `period(state: GameState) -> TimePeriod` | método | `period` |
| `set_time(state: GameState, hour: int, minute: int = 0) -> None` | método | `setTime` |
| `skip_minutes(state: GameState, game_minutes: int) -> None` | método | `skipMinutes` |

## TimeOfDayService

Os períodos do dia (amanhecer, dia, noite...) e a qual deles pertence uma hora.

**Acesso:** `game.time_of_day` · **Classe C++:** [`ITimeOfDayService`](reference/04-world.md#timeofdayservice-time_of_day)

| Membro | Tipo | C++ |
|---|---|---|
| `matches(period_ids: Sequence[str], hour: int) -> bool` | método | `matches` |
| `period_at(hour: int) -> TimePeriod` | método | `periodAt` |
| `periods() -> list[TimePeriod]` | método | `periods` |

## StoryService

As flags da história: definir, remover, ler e verificar um conjunto de condições.

**Acesso:** `game.story` · **Classe C++:** [`IStoryService`](reference/05-story-places.md#storyservice-story)

| Membro | Tipo | C++ |
|---|---|---|
| `clear(player: Player, flag: str) -> None` | método | `clear` |
| `defeated_flag(id: str) -> str` | método | `defeatedFlag` |
| `has(player: Player, flag: str) -> bool` | método | `has` |
| `satisfied(player: Player, requirements: Sequence[str]) -> bool` | método | `satisfied` |
| `set(player: Player, flag: str) -> None` | método | `set` |

## QuestService

As missões: status, metas, início, conclusão, avanço automático.

**Acesso:** `game.quests` · **Classe C++:** [`IQuestService`](reference/05-story-places.md#questservice-quests)

| Membro | Tipo | C++ |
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

As regras do jogo como eventos: adicionar, substituir, disparar e observar.

**Acesso:** `game.events` · **Classe C++:** [`IEventService`](reference/05-story-places.md#eventservice-events)

| Membro | Tipo | C++ |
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

Cenas que param o mundo (introdução, cerimônias): preparar, executar, encadear.

**Acesso:** `game.descriptive_events` · **Classe C++:** [`IDescriptiveEventService`](reference/05-story-places.md#descriptiveeventservice-descriptive_events)

| Membro | Tipo | C++ |
|---|---|---|
| `active: str or None` | propriedade | `active` |
| `frozen: bool` | propriedade | `frozen` |
| `phase: DescriptivePhase` | propriedade | `phase` |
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

Comprar e vender na loja em que o jogador está.

**Acesso:** `game.shops` · **Classe C++:** [`IShopService`](reference/05-story-places.md#shopservice-shops)

| Membro | Tipo | C++ |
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

O Centro Pokémon: cura, PC e depósito de itens.

**Acesso:** `game.center` · **Classe C++:** [`ICenterService`](reference/05-story-places.md#centerservice-center)

| Membro | Tipo | C++ |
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

O que acontece quando o jogador perde: dinheiro perdido e onde ele acorda.

**Acesso:** `game.defeat` · **Classe C++:** [`IDefeatService`](reference/05-story-places.md#defeatservice-defeat)

| Membro | Tipo | C++ |
|---|---|---|
| `handle_defeat(player: Player) -> DefeatResult` | método | `handleDefeat` |
| `resolve(player: Player, outcome: BattleOutcome) -> DefeatResult or None` | método | `resolve` |

## TrainerEncounterService

Os treinadores no mapa: quem avistou o jogador, se pode ser desafiado e a própria batalha.

**Acesso:** `game.trainer_encounters` · **Classe C++:** [`ITrainerEncounterService`](reference/05-story-places.md#trainerencounterservice-trainer_encounters)

| Membro | Tipo | C++ |
|---|---|---|
| `can_challenge(player: Player, id: str) -> bool` | método | `canChallenge` |
| `challenge(player: Player, trainer_id: str, controller: BattleController or NativeBattleController, observer: BattleObserver or NativeBattleObserver or None = None) -> BattleOutcome` | método | `challenge` |
| `defeated(player: Player, id: str) -> bool` | método | `defeated` |
| `is_active(player: Player, placement: TrainerPlacement) -> bool` | método | `isActive` |
| `spotter(player: Player) -> str or None` | método | `spotter` |
