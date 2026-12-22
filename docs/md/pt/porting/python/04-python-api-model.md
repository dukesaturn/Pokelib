# API Python: modelos

voltar ao [guia Python](01-python.md)

<!-- Gerado por scripts/build_python_api.py a partir de porting/Python/pokelib/_native.pyi. Não edite à mão. -->

Os modelos: Pokémon, treinadores, contêineres, a vista da batalha e os tipos valor que você constrói e passa adiante.

**Como ler as tabelas.** Os tipos são tipos do Python; `X or None` significa o valor ou `None`. Os parâmetros podem ser passados por nome, com os nomes indicados. Os membros `propriedade` são lidos sem parênteses; `propriedade (l/e)` podem ser atribuídos. As listas e estruturas retornadas pelas propriedades são cópias.

## Pokemon

Um Pokémon: estatísticas, golpes, status, experiência, amizade, evoluções. Os getters são propriedades.

**Classe C++:** [`Pokemon`](reference/06-models.md#pokemon)

| Membro | Tipo | C++ |
|---|---|---|
| `ability_id: str` | propriedade | `abilityId` |
| `base_species: SpeciesData` | propriedade | `baseSpecies` |
| `egg_steps: int` | propriedade | `eggSteps` |
| `evs: Annotated[list[int], 'FixedSize(6)']` | propriedade | `evs` |
| `experience: int` | propriedade | `experience` |
| `experience_for_next_level: int` | propriedade | `experienceForNextLevel` |
| `friendship: int` | propriedade | `friendship` |
| `gender: Gender` | propriedade | `gender` |
| `held_item_id: str` | propriedade | `heldItemId` |
| `hp: int` | propriedade | `hp` |
| `is_battle_form: bool` | propriedade | `isBattleForm` |
| `is_egg: bool` | propriedade | `isEgg` |
| `is_fainted: bool` | propriedade | `isFainted` |
| `is_transformed: bool` | propriedade | `isTransformed` |
| `ivs: Annotated[list[int], 'FixedSize(6)']` | propriedade | `ivs` |
| `level: int` | propriedade | `level` |
| `max_hp: int` | propriedade | `maxHp` |
| `max_level: int` | propriedade | `maxLevel` |
| `moves: list[MoveSlot]` | propriedade | `moves` |
| `nature: Nature` | propriedade | `nature` |
| `nickname: str` | propriedade | `nickname` |
| `original_trainer_id: str` | propriedade | `originalTrainerId` |
| `original_trainer_name: str` | propriedade | `originalTrainerName` |
| `original_trainer_number: str` | propriedade | `originalTrainerNumber` |
| `owner_id: str` | propriedade | `ownerId` |
| `pending_moves: list[str]` | propriedade | `pendingMoves` |
| `shiny: bool` | propriedade | `shiny` |
| `species: SpeciesData` | propriedade | `species` |
| `stats: Annotated[list[int], 'FixedSize(6)']` | propriedade | `stats` |
| `status: Status` | propriedade | `status` |
| `status_counter: int` | propriedade | `statusCounter` |
| `total_evs: int` | propriedade | `totalEvs` |
| `transform_state: TransformState or None` | propriedade | `transformState` |
| `add_ev(stat: Stat, amount: int) -> int` | método | `addEv` |
| `assume_form(form: SpeciesData) -> None` | método | `assumeForm` |
| `can_forget_move(slot: int) -> bool` | método | `canForgetMove` |
| `can_have_status(status: Status) -> bool` | método | `canHaveStatus` |
| `can_learn_by_machine(move: str) -> bool` | método | `canLearnByMachine` |
| `change_friendship(delta: int) -> None` | método | `changeFriendship` |
| `clear_status() -> None` | método | `clearStatus` |
| `copy() -> Pokemon` | método | — |
| `discard_pending_move(move: str) -> None` | método | `discardPendingMove` |
| `ev(stat: Stat) -> int` | método | `ev` |
| `evolve_to(species: str) -> None` | método | `evolveTo` |
| `friendship_evolution(period: str) -> str or None` | método | `friendshipEvolution` |
| `gain_experience(amount: int) -> LevelUpResult` | método | `gainExperience` |
| `has_free_move_slot() -> bool` | método | `hasFreeMoveSlot` |
| `heal(amount: int) -> int` | método | `heal` |
| `item_evolution(item: str) -> str or None` | método | `itemEvolution` |
| `knows_move(move: str) -> bool` | método | `knowsMove` |
| `learn_move(move: str) -> bool` | método | `learnMove` |
| `learn_pending_move(move: str, slot: int) -> None` | método | `learnPendingMove` |
| `level_evolution() -> str or None` | método | `levelEvolution` |
| `override_move(slot: int, move: str, pp: int) -> None` | método | `overrideMove` |
| `raise_max_pp(slot: int, max_ups: int, percent: int) -> bool` | método | `raiseMaxPp` |
| `relearnable_moves() -> list[str]` | método | `relearnableMoves` |
| `replace_move(slot: int, move: str) -> None` | método | `replaceMove` |
| `restore_fully() -> None` | método | `restoreFully` |
| `restore_pp(slot: int, amount: int) -> int` | método | `restorePp` |
| `revert_transform() -> None` | método | `revertTransform` |
| `revive(hp: int) -> None` | método | `revive` |
| `set_held_item(item: str) -> None` | método | `setHeldItem` |
| `set_nickname(name: str) -> None` | método | `setNickname` |
| `set_original_trainer(name: str, number: str) -> None` | método | `setOriginalTrainer` |
| `set_owner(id: str) -> None` | método | `setOwner` |
| `set_status(status: Status, counter: int = 0) -> bool` | método | `setStatus` |
| `set_status_counter(counter: int) -> None` | método | `setStatusCounter` |
| `snapshot() -> PokemonState` | método | `snapshot` |
| `stat(stat: Stat) -> int` | método | `stat` |
| `step_egg(steps: int) -> bool` | método | `stepEgg` |
| `take_damage(amount: int) -> int` | método | `takeDamage` |
| `trade_evolution() -> str or None` | método | `tradeEvolution` |
| `transform_into(target: Pokemon, pp: int) -> None` | método | `transformInto` |
| `use_pp(slot: int) -> bool` | método | `usePp` |

## Trainer

O que o jogador e os NPCs têm em comum: mochila, dinheiro e equipe.

**Classe C++:** [`Trainer`](reference/06-models.md#trainer-player-npc)

| Membro | Tipo | C++ |
|---|---|---|
| `able_count: int` | propriedade | `ableCount` |
| `bag: Bag` | propriedade | `bag` |
| `has_able_pokemon: bool` | propriedade | `hasAblePokemon` |
| `id: str` | propriedade | `id` |
| `money: int` | propriedade | `money` |
| `party: list[Pokemon]` | propriedade | `party` |
| `party_full: bool` | propriedade | `partyFull` |
| `add_money(amount: int) -> None` | método | `addMoney` |
| `add_to_party(pokemon: Pokemon) -> bool` | método | `addToParty` |
| `first_able_index() -> int or None` | método | `firstAbleIndex` |
| `heal_all() -> None` | método | `healAll` |
| `party_member(index: int) -> Pokemon` | método | `partyMember` |
| `remove_from_party(index: int) -> Pokemon` | método | `removeFromParty` |
| `spend_money(amount: int) -> bool` | método | `spendMoney` |
| `swap_party(first: int, second: int) -> None` | método | `swapParty` |
| `gender: Gender` | constante | — |

## Player

O jogador: além do `Trainer`, a Pokédex, o PC, a creche, as insígnias, a posição e as flags.

**Classe C++:** [`Player`](reference/06-models.md#trainer-player-npc)

| Membro | Tipo | C++ |
|---|---|---|
| `badges: set[str]` | propriedade | `badges` |
| `day_care: DayCare` | propriedade | `dayCare` |
| `flags: set[str]` | propriedade | `flags` |
| `front: Position` | propriedade | `front` |
| `last_center: Location or None` | propriedade (l/e) | `lastCenter` |
| `name: str` | propriedade | `name` |
| `obedience_level: int` | propriedade (l/e) | `obedienceLevel` |
| `pc: PcStorage` | propriedade | `pc` |
| `pc_items: Bag` | propriedade | `pcItems` |
| `pokedex: Pokedex` | propriedade | `pokedex` |
| `repel_steps: int` | propriedade (l/e) | `repelSteps` |
| `tile_changes: list[TileChange]` | propriedade | `tileChanges` |
| `trainer_number: str` | propriedade | `trainerNumber` |
| `visited_maps: set[str]` | propriedade | `visitedMaps` |
| `add_badge(badge_id: str) -> None` | método | `addBadge` |
| `change_tile(change: TileChange) -> None` | método | `changeTile` |
| `clear_flag(flag: str) -> None` | método | `clearFlag` |
| `deposit_to_pc(party_index: int) -> bool` | método | `depositToPc` |
| `has_badge(badge_id: str) -> bool` | método | `hasBadge` |
| `has_flag(flag: str) -> bool` | método | `hasFlag` |
| `has_visited(map_id: str) -> bool` | método | `hasVisited` |
| `mark_visited(map_id: str) -> None` | método | `markVisited` |
| `receive_pokemon(pokemon: Pokemon) -> ReceiveDestination` | método | `receivePokemon` |
| `set_flag(flag: str) -> None` | método | `setFlag` |
| `set_trainer_number(number: str) -> bool` | método | `setTrainerNumber` |
| `withdraw_from_pc(box: int, slot: int) -> bool` | método | `withdrawFromPc` |
| `facing: Direction` | constante | — |
| `location: Location` | constante | — |

## Npc

Um treinador construído a partir dos dados: classe, prêmio, IA e falas.

**Classe C++:** [`Npc`](reference/06-models.md#trainer-player-npc)

| Membro | Tipo | C++ |
|---|---|---|
| `active_per_side: int or None` | propriedade | `activePerSide` |
| `ai_id: str` | propriedade | `aiId` |
| `name_key: str` | propriedade | `nameKey` |
| `reward: int` | propriedade | `reward` |
| `trainer_class: str` | propriedade | `trainerClass` |
| `dialogue_key(line: str) -> str or None` | método | `dialogueKey` |

## Bag

Os itens divididos em bolsos. O limite por pilha vem da configuração.

**Classe C++:** [`Bag`](reference/06-models.md#bag-pcstorage-daycare-pokedex)

| Membro | Tipo | C++ |
|---|---|---|
| `Bag(data: DataRepository, owner_id: str = '')` | construtor | `Bag` |
| `empty: bool` | propriedade | `empty` |
| `add(item_id: str, quantity: int = 1) -> int` | método | `add` |
| `can_add(item_id: str, quantity: int = 1) -> bool` | método | `canAdd` |
| `count(item: str) -> int` | método | `count` |
| `entries() -> list[BagEntry]` | método | `entries` |
| `has(item: str) -> bool` | método | `has` |
| `pocket(category: ItemCategory) -> list[BagEntry]` | método | `pocket` |
| `remove(item_id: str, quantity: int = 1) -> bool` | método | `remove` |
| `owner_id: str` | constante | — |

## PcStorage

Os boxes do PC.

**Classe C++:** [`PcStorage`](reference/06-models.md#bag-pcstorage-daycare-pokedex)

| Membro | Tipo | C++ |
|---|---|---|
| `PcStorage(data: DataRepository, owner_id: str = '')` | construtor | `PcStorage` |
| `box_count: int` | propriedade | `boxCount` |
| `box_size: int` | propriedade | `boxSize` |
| `count: int` | propriedade | `count` |
| `current_box: int` | propriedade (l/e) | `currentBox` |
| `is_full: bool` | propriedade | `isFull` |
| `owner_id: str` | propriedade | `ownerId` |
| `at(box: int, slot: int) -> Pokemon or None` | método | `at` |
| `count_in_box(box: int) -> int` | método | `countInBox` |
| `deposit(pokemon: Pokemon, box: int or None = None) -> PcLocation or None` | método | `deposit` |
| `deposit_at(pokemon: Pokemon, box: int, slot: int) -> bool` | método | `depositAt` |
| `withdraw(box: int, slot: int) -> Pokemon or None` | método | `withdraw` |

## DayCare

Os Pokémon deixados na creche, os passos dados e o ovo.

**Classe C++:** [`DayCare`](reference/06-models.md#bag-pcstorage-daycare-pokedex)

| Membro | Tipo | C++ |
|---|---|---|
| `capacity: int` | propriedade | `capacity` |
| `egg: Pokemon or None` | propriedade | `egg` |
| `empty: bool` | propriedade | `empty` |
| `full: bool` | propriedade | `full` |
| `has_egg: bool` | propriedade | `hasEgg` |
| `pokemon: list[Pokemon]` | propriedade | `pokemon` |
| `steps: int` | propriedade (l/e) | `steps` |
| `add(pokemon: Pokemon) -> None` | método | `add` |
| `set_egg(egg: Pokemon) -> None` | método | `setEgg` |
| `take(slot: int) -> Pokemon` | método | `take` |
| `take_egg() -> Pokemon` | método | `takeEgg` |

## Pokedex

As espécies vistas e capturadas.

**Classe C++:** [`Pokedex`](reference/06-models.md#bag-pcstorage-daycare-pokedex)

| Membro | Tipo | C++ |
|---|---|---|
| `Pokedex(data: DataRepository, owner_id: str = '')` | construtor | `Pokedex` |
| `caught_count: int` | propriedade | `caughtCount` |
| `owner_id: str` | propriedade | `ownerId` |
| `seen_count: int` | propriedade | `seenCount` |
| `total_species: int` | propriedade | `totalSpecies` |
| `entries() -> list[DexEntry]` | método | `entries` |
| `mark_caught(species: str) -> bool` | método | `markCaught` |
| `mark_seen(species: str) -> bool` | método | `markSeen` |
| `status(species: str) -> DexStatus` | método | `status` |

## GameState

Uma partida em andamento: o jogador mais o tempo de jogo, o relógio e as configurações. É o que se salva.

**Classe C++:** [`GameState`](reference/06-models.md#gamestate)

| Membro | Tipo | C++ |
|---|---|---|
| `GameState(player: Player, game_seconds: int = 0)` | construtor | `GameState` |
| `game_seconds: int` | propriedade (l/e) | `gameSeconds` |
| `play_time_seconds: int` | propriedade | `playTimeSeconds` |
| `player: Player` | propriedade | `player` |
| `settings: dict[str, str]` | propriedade | `settings` |
| `add_play_time(seconds: int) -> None` | método | `addPlayTime` |
| `clear_setting(key: str) -> None` | método | `clearSetting` |
| `set_setting(key: str, value: str) -> None` | método | `setSetting` |
| `setting(key: str, fallback: str or None = None) -> str or None` | método | `setting` |

## Battle

Uma vista somente leitura da batalha, válida apenas durante a chamada do controller ou da IA que a recebe.

**Classe C++:** `Battle`

| Membro | Tipo | C++ |
|---|---|---|
| `acting_slot: int` | propriedade | `actingSlot` |
| `active_per_side: int` | propriedade | `activePerSide` |
| `finished: bool` | propriedade | `finished` |
| `history: BattleHistory` | propriedade | `history` |
| `kind: BattleKind` | propriedade | `kind` |
| `log: list[BattleEvent]` | propriedade | `log` |
| `outcome: BattleOutcome` | propriedade | `outcome` |
| `pending_switch_slot: int or None` | propriedade | `pendingSwitchSlot` |
| `player: Player` | propriedade | `player` |
| `state: BattleState` | propriedade | `state` |
| `terrain: str` | propriedade | `terrain` |
| `terrain_turns_left: int` | propriedade | `terrainTurnsLeft` |
| `turn: int` | propriedade | `turn` |
| `weather: str` | propriedade | `weather` |
| `weather_turns_left: int` | propriedade | `weatherTurnsLeft` |
| `active(side: int, slot: int = 0) -> Pokemon` | método | `active` |
| `active_count(side: int) -> int` | método | `activeCount` |
| `active_index(side: int, slot: int = 0) -> int` | método | `activeIndex` |
| `first_able_index(side: int) -> int or None` | método | — |
| `is_active(side: int, index: int) -> bool` | método | `isActive` |
| `is_trapped(side: int, slot: int) -> bool` | método | `isTrapped` |
| `party(side: int) -> list[Pokemon]` | método | `party` |
| `screen_multiplier(side: int, physical: bool) -> float` | método | `screenMultiplier` |
| `screen_turns_left(side: int, physical: bool) -> int` | método | `screenTurnsLeft` |
| `stage(side: int, stat: StageStat, slot: int = 0) -> int` | método | `stage` |
| `uid_at(side: int, slot: int) -> int` | método | `uidAt` |

## BattleHistory

O que aconteceu na batalha: golpes usados, trocas e nocautes.

**Classe C++:** `BattleHistory`

| Membro | Tipo | C++ |
|---|---|---|
| `entries() -> list[HistoryEntry]` | método | `entries` |
| `last_move() -> HistoryEntry or None` | método | `lastMove` |
| `last_move_by(uid: int) -> HistoryEntry or None` | método | `lastMoveBy` |
| `moves_used_by(uid: int) -> int` | método | `movesUsedBy` |

## BattleSetup

Do que é feita uma batalha; construa com `against_wild` ou `against_trainer` e passe ao motor.

**Classe C++:** `BattleSetup`

| Membro | Tipo | C++ |
|---|---|---|
| `against_trainer(player: Player, npc: Npc, *, active_per_side: int or None = None, weather: str = '', terrain: str = '') -> BattleSetup` | método estático | `againstTrainer` |
| `against_wild(player: Player, wild: Pokemon or Sequence[Pokemon], *, active_per_side: int or None = None, weather: str = '', terrain: str = '') -> BattleSetup` | método estático | `againstWild` |

## BattleAction

A resposta de um controller: lutar, trocar, usar um item, jogar uma bola ou fugir.

**Classe C++:** `BattleAction`

| Membro | Tipo | C++ |
|---|---|---|
| `index: int` | propriedade (l/e) | `index` |
| `slot: int` | propriedade (l/e) | `slot` |
| `at(side: int, slot: int) -> BattleAction` | método | `at` |
| `fight(move_slot: int) -> BattleAction` | método estático | `fight` |
| `from_slot(slot: int) -> BattleAction` | método | — |
| `run() -> BattleAction` | método estático | `run` |
| `switch_to(party_index: int) -> BattleAction` | método estático | `switchTo` |
| `throw_ball(item_id: str) -> BattleAction` | método estático | `throwBall` |
| `use_item(item_id: str, party_index: int) -> BattleAction` | método estático | `useItem` |
| `item_id: str` | constante | — |
| `target: BattlePosition or None` | constante | — |
| `type: BattleActionType` | constante | — |

## BattleEvent

Algo que aconteceu na batalha, com parâmetros nomeados; `describe_battle_event` o transforma em texto.

**Classe C++:** `BattleEvent`

| Membro | Tipo | C++ |
|---|---|---|
| `BattleEvent(arg0: str)` | construtor | `BattleEvent` |
| `key: str` | propriedade | `key` |
| `params: dict[str, int or str]` | propriedade | `params` |
| `has(name: str) -> bool` | método | `has` |
| `number(name: str) -> int` | método | `number` |
| `text(name: str) -> str` | método | `text` |
| `with_param(name: str, value: int) -> None` | método | — |
| `with_param(name: str, value: str) -> None` | método | — |

## BattlePosition

**Classe C++:** `BattlePosition`

| Membro | Tipo | C++ |
|---|---|---|
| `BattlePosition(side: int = 0, slot: int = 0)` | construtor | `BattlePosition` |
| `side: int` | propriedade (l/e) | `side` |
| `slot: int` | propriedade (l/e) | `slot` |
| `__hash__: None` | constante | — |

## MoveSlot

**Classe C++:** `MoveSlot`

| Membro | Tipo | C++ |
|---|---|---|
| `MoveSlot(move_id: str, pp: int, max_pp: int, pp_ups: int = 0)` | construtor | `MoveSlot` |
| `max_pp: int` | propriedade (l/e) | `maxPp` |
| `pp: int` | propriedade (l/e) | `pp` |
| `pp_ups: int` | propriedade (l/e) | `ppUps` |
| `move_id: str` | constante | — |

## PokemonState

**Classe C++:** `PokemonState`

| Membro | Tipo | C++ |
|---|---|---|
| `PokemonState()` | construtor | `PokemonState` |
| `egg_steps: int` | propriedade (l/e) | `eggSteps` |
| `evs: Annotated[list[int], 'FixedSize(6)']` | propriedade (l/e) | `evs` |
| `experience: int or None` | propriedade (l/e) | `experience` |
| `friendship: int` | propriedade (l/e) | `friendship` |
| `hp: int or None` | propriedade (l/e) | `hp` |
| `ivs: Annotated[list[int], 'FixedSize(6)']` | propriedade (l/e) | `ivs` |
| `level: int` | propriedade (l/e) | `level` |
| `moves: list[MoveSlot]` | propriedade (l/e) | `moves` |
| `pending_moves: list[str]` | propriedade (l/e) | `pendingMoves` |
| `status_counter: int` | propriedade (l/e) | `statusCounter` |
| `ability_id: str` | constante | — |
| `gender: Gender or None` | constante | — |
| `held_item_id: str` | constante | — |
| `nature_id: str` | constante | — |
| `nickname: str` | constante | — |
| `original_trainer_id: str` | constante | — |
| `original_trainer_name: str` | constante | — |
| `original_trainer_number: str` | constante | — |
| `owner_id: str` | constante | — |
| `shiny: bool` | constante | — |
| `species_id: str` | constante | — |
| `status: Status` | constante | — |

## TransformState

**Classe C++:** `TransformState`

| Membro | Tipo | C++ |
|---|---|---|
| `ability_id: str` | propriedade | `abilityId` |
| `battle_form: bool` | propriedade | `battleForm` |
| `moves: list[MoveSlot]` | propriedade | `moves` |
| `species: SpeciesData` | propriedade | `species` |
| `stats: Annotated[list[int], 'FixedSize(6)']` | propriedade | `stats` |

## LevelUpResult

**Classe C++:** `LevelUpResult`

| Membro | Tipo | C++ |
|---|---|---|
| `learned_moves: list[str]` | propriedade | `learnedMoves` |
| `levels_gained: int` | propriedade | `levelsGained` |
| `new_level: int` | propriedade | `newLevel` |
| `pending_moves: list[str]` | propriedade | `pendingMoves` |

## PokemonSpec

**Classe C++:** `PokemonSpec`

| Membro | Tipo | C++ |
|---|---|---|
| `PokemonSpec()` | construtor | `PokemonSpec` |
| `egg_steps: int` | propriedade (l/e) | `eggSteps` |
| `ivs: Annotated[list[int], 'FixedSize(6)'] or None` | propriedade (l/e) | `ivs` |
| `level: int` | propriedade (l/e) | `level` |
| `moves: list[str] or None` | propriedade (l/e) | `moves` |
| `ability_id: str or None` | constante | — |
| `gender: Gender or None` | constante | — |
| `held_item_id: str or None` | constante | — |
| `nature_id: str or None` | constante | — |
| `nickname: str or None` | constante | — |
| `original_trainer_id: str` | constante | — |
| `original_trainer_name: str` | constante | — |
| `original_trainer_number: str` | constante | — |
| `owner_id: str` | constante | — |
| `shiny: bool or None` | constante | — |
| `species_id: str` | constante | — |

## Position

**Classe C++:** `Position`

| Membro | Tipo | C++ |
|---|---|---|
| `Position()` | construtor | `Position` |
| `x: int` | propriedade (l/e) | `x` |
| `y: int` | propriedade (l/e) | `y` |
| `step(direction: Direction) -> Position` | método | `step` |
| `__hash__: None` | constante | — |

## Location

**Classe C++:** `Location`

| Membro | Tipo | C++ |
|---|---|---|
| `Location()` | construtor | `Location` |
| `in_building: bool` | propriedade | `inBuilding` |
| `__hash__: None` | constante | — |
| `building_id: str` | constante | — |
| `map_id: str` | constante | — |
| `position: Position` | constante | — |
| `return_map_id: str` | constante | — |
| `return_position: Position` | constante | — |

## TileChange

**Classe C++:** `TileChange`

| Membro | Tipo | C++ |
|---|---|---|
| `TileChange()` | construtor | `TileChange` |
| `__hash__: None` | constante | — |
| `map_id: str` | constante | — |
| `position: Position` | constante | — |
| `tile_id: str` | constante | — |

## BagEntry

**Classe C++:** `BagEntry`

| Membro | Tipo | C++ |
|---|---|---|
| `BagEntry()` | construtor | `BagEntry` |
| `quantity: int` | propriedade (l/e) | `quantity` |
| `item_id: str` | constante | — |

## TypeChart

A tabela de eficácia dos tipos.

**Classe C++:** `TypeChart`

| Membro | Tipo | C++ |
|---|---|---|
| `TypeChart(ids: Sequence[str])` | construtor | `TypeChart` |
| `ids: list[str]` | propriedade | `ids` |
| `__len__() -> int` | método | — |
| `effectiveness(a: int, d: int) -> float` | método | `effectiveness` |
| `effectiveness(a: str, d: str) -> float` | método | `effectiveness` |
| `id(type_index: int) -> str` | método | `id` |
| `index_of(id: str) -> int or None` | método | `indexOf` |
| `set_effectiveness(attacker: int, defender: int, multiplier: float) -> None` | método | `setEffectiveness` |

## GrowthRate

Uma curva de experiência.

**Classe C++:** `GrowthRate`

| Membro | Tipo | C++ |
|---|---|---|
| `GrowthRate(id: str, exp_by_level: Sequence[int])` | construtor | `GrowthRate` |
| `id: str` | propriedade | `id` |
| `max_level: int` | propriedade | `maxLevel` |
| `exp_for_level(level: int) -> int` | método | `expForLevel` |
| `level_for_exp(total_exp: int) -> int` | método | `levelForExp` |
