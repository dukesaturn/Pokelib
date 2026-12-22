# API de Python: modelos

volver a la [guía de Python](01-python.md)

<!-- Generado por scripts/build_python_api.py a partir de porting/Python/pokelib/_native.pyi. No editar a mano. -->

Los modelos: Pokémon, entrenadores, contenedores, la vista del combate y los tipos valor que construyes y haces circular.

**Cómo leer las tablas.** Los tipos son tipos de Python; `X or None` significa el valor o `None`. Los parámetros se pueden pasar por nombre con los nombres indicados. Los miembros `propiedad` se leen sin paréntesis; `propiedad (l/e)` se pueden asignar. Las listas y estructuras que devuelven las propiedades son copias.

## Pokemon

Un Pokémon: estadísticas, movimientos, estado, experiencia, amistad, evoluciones. Los getters son propiedades.

**Clase C++:** [`Pokemon`](reference/06-models.md#pokemon)

| Miembro | Tipo | C++ |
|---|---|---|
| `ability_id: str` | propiedad | `abilityId` |
| `base_species: SpeciesData` | propiedad | `baseSpecies` |
| `egg_steps: int` | propiedad | `eggSteps` |
| `evs: Annotated[list[int], 'FixedSize(6)']` | propiedad | `evs` |
| `experience: int` | propiedad | `experience` |
| `experience_for_next_level: int` | propiedad | `experienceForNextLevel` |
| `friendship: int` | propiedad | `friendship` |
| `gender: Gender` | propiedad | `gender` |
| `held_item_id: str` | propiedad | `heldItemId` |
| `hp: int` | propiedad | `hp` |
| `is_battle_form: bool` | propiedad | `isBattleForm` |
| `is_egg: bool` | propiedad | `isEgg` |
| `is_fainted: bool` | propiedad | `isFainted` |
| `is_transformed: bool` | propiedad | `isTransformed` |
| `ivs: Annotated[list[int], 'FixedSize(6)']` | propiedad | `ivs` |
| `level: int` | propiedad | `level` |
| `max_hp: int` | propiedad | `maxHp` |
| `max_level: int` | propiedad | `maxLevel` |
| `moves: list[MoveSlot]` | propiedad | `moves` |
| `nature: Nature` | propiedad | `nature` |
| `nickname: str` | propiedad | `nickname` |
| `original_trainer_id: str` | propiedad | `originalTrainerId` |
| `original_trainer_name: str` | propiedad | `originalTrainerName` |
| `original_trainer_number: str` | propiedad | `originalTrainerNumber` |
| `owner_id: str` | propiedad | `ownerId` |
| `pending_moves: list[str]` | propiedad | `pendingMoves` |
| `shiny: bool` | propiedad | `shiny` |
| `species: SpeciesData` | propiedad | `species` |
| `stats: Annotated[list[int], 'FixedSize(6)']` | propiedad | `stats` |
| `status: Status` | propiedad | `status` |
| `status_counter: int` | propiedad | `statusCounter` |
| `total_evs: int` | propiedad | `totalEvs` |
| `transform_state: TransformState or None` | propiedad | `transformState` |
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

Lo que tienen en común jugadores y NPC: mochila, dinero y equipo.

**Clase C++:** [`Trainer`](reference/06-models.md#trainer-player-npc)

| Miembro | Tipo | C++ |
|---|---|---|
| `able_count: int` | propiedad | `ableCount` |
| `bag: Bag` | propiedad | `bag` |
| `has_able_pokemon: bool` | propiedad | `hasAblePokemon` |
| `id: str` | propiedad | `id` |
| `money: int` | propiedad | `money` |
| `party: list[Pokemon]` | propiedad | `party` |
| `party_full: bool` | propiedad | `partyFull` |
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

El jugador: un `Trainer` más Pokédex, PC, guardería, medallas, posición, flags.

**Clase C++:** [`Player`](reference/06-models.md#trainer-player-npc)

| Miembro | Tipo | C++ |
|---|---|---|
| `badges: set[str]` | propiedad | `badges` |
| `day_care: DayCare` | propiedad | `dayCare` |
| `flags: set[str]` | propiedad | `flags` |
| `front: Position` | propiedad | `front` |
| `last_center: Location or None` | propiedad (l/e) | `lastCenter` |
| `name: str` | propiedad | `name` |
| `obedience_level: int` | propiedad (l/e) | `obedienceLevel` |
| `pc: PcStorage` | propiedad | `pc` |
| `pc_items: Bag` | propiedad | `pcItems` |
| `pokedex: Pokedex` | propiedad | `pokedex` |
| `repel_steps: int` | propiedad (l/e) | `repelSteps` |
| `tile_changes: list[TileChange]` | propiedad | `tileChanges` |
| `trainer_number: str` | propiedad | `trainerNumber` |
| `visited_maps: set[str]` | propiedad | `visitedMaps` |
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

Un entrenador construido a partir de los datos: clase, premio, IA y diálogos.

**Clase C++:** [`Npc`](reference/06-models.md#trainer-player-npc)

| Miembro | Tipo | C++ |
|---|---|---|
| `active_per_side: int or None` | propiedad | `activePerSide` |
| `ai_id: str` | propiedad | `aiId` |
| `name_key: str` | propiedad | `nameKey` |
| `reward: int` | propiedad | `reward` |
| `trainer_class: str` | propiedad | `trainerClass` |
| `dialogue_key(line: str) -> str or None` | método | `dialogueKey` |

## Bag

Los objetos por bolsillo, con los límites de pila de la configuración.

**Clase C++:** [`Bag`](reference/06-models.md#bag-pcstorage-daycare-pokedex)

| Miembro | Tipo | C++ |
|---|---|---|
| `Bag(data: DataRepository, owner_id: str = '')` | constructor | `Bag` |
| `empty: bool` | propiedad | `empty` |
| `add(item_id: str, quantity: int = 1) -> int` | método | `add` |
| `can_add(item_id: str, quantity: int = 1) -> bool` | método | `canAdd` |
| `count(item: str) -> int` | método | `count` |
| `entries() -> list[BagEntry]` | método | `entries` |
| `has(item: str) -> bool` | método | `has` |
| `pocket(category: ItemCategory) -> list[BagEntry]` | método | `pocket` |
| `remove(item_id: str, quantity: int = 1) -> bool` | método | `remove` |
| `owner_id: str` | constante | — |

## PcStorage

Las cajas del PC.

**Clase C++:** [`PcStorage`](reference/06-models.md#bag-pcstorage-daycare-pokedex)

| Miembro | Tipo | C++ |
|---|---|---|
| `PcStorage(data: DataRepository, owner_id: str = '')` | constructor | `PcStorage` |
| `box_count: int` | propiedad | `boxCount` |
| `box_size: int` | propiedad | `boxSize` |
| `count: int` | propiedad | `count` |
| `current_box: int` | propiedad (l/e) | `currentBox` |
| `is_full: bool` | propiedad | `isFull` |
| `owner_id: str` | propiedad | `ownerId` |
| `at(box: int, slot: int) -> Pokemon or None` | método | `at` |
| `count_in_box(box: int) -> int` | método | `countInBox` |
| `deposit(pokemon: Pokemon, box: int or None = None) -> PcLocation or None` | método | `deposit` |
| `deposit_at(pokemon: Pokemon, box: int, slot: int) -> bool` | método | `depositAt` |
| `withdraw(box: int, slot: int) -> Pokemon or None` | método | `withdraw` |

## DayCare

Los Pokémon dejados en la guardería, los pasos dados y el huevo.

**Clase C++:** [`DayCare`](reference/06-models.md#bag-pcstorage-daycare-pokedex)

| Miembro | Tipo | C++ |
|---|---|---|
| `capacity: int` | propiedad | `capacity` |
| `egg: Pokemon or None` | propiedad | `egg` |
| `empty: bool` | propiedad | `empty` |
| `full: bool` | propiedad | `full` |
| `has_egg: bool` | propiedad | `hasEgg` |
| `pokemon: list[Pokemon]` | propiedad | `pokemon` |
| `steps: int` | propiedad (l/e) | `steps` |
| `add(pokemon: Pokemon) -> None` | método | `add` |
| `set_egg(egg: Pokemon) -> None` | método | `setEgg` |
| `take(slot: int) -> Pokemon` | método | `take` |
| `take_egg() -> Pokemon` | método | `takeEgg` |

## Pokedex

Las especies vistas y capturadas.

**Clase C++:** [`Pokedex`](reference/06-models.md#bag-pcstorage-daycare-pokedex)

| Miembro | Tipo | C++ |
|---|---|---|
| `Pokedex(data: DataRepository, owner_id: str = '')` | constructor | `Pokedex` |
| `caught_count: int` | propiedad | `caughtCount` |
| `owner_id: str` | propiedad | `ownerId` |
| `seen_count: int` | propiedad | `seenCount` |
| `total_species: int` | propiedad | `totalSpecies` |
| `entries() -> list[DexEntry]` | método | `entries` |
| `mark_caught(species: str) -> bool` | método | `markCaught` |
| `mark_seen(species: str) -> bool` | método | `markSeen` |
| `status(species: str) -> DexStatus` | método | `status` |

## GameState

Una partida en curso: el jugador más tiempo de juego, reloj y ajustes. Es lo que se guarda.

**Clase C++:** [`GameState`](reference/06-models.md#gamestate)

| Miembro | Tipo | C++ |
|---|---|---|
| `GameState(player: Player, game_seconds: int = 0)` | constructor | `GameState` |
| `game_seconds: int` | propiedad (l/e) | `gameSeconds` |
| `play_time_seconds: int` | propiedad | `playTimeSeconds` |
| `player: Player` | propiedad | `player` |
| `settings: dict[str, str]` | propiedad | `settings` |
| `add_play_time(seconds: int) -> None` | método | `addPlayTime` |
| `clear_setting(key: str) -> None` | método | `clearSetting` |
| `set_setting(key: str, value: str) -> None` | método | `setSetting` |
| `setting(key: str, fallback: str or None = None) -> str or None` | método | `setting` |

## Battle

Una vista de solo lectura del combate, válida solo dentro de la llamada del controller o de la IA que la ha recibido.

**Clase C++:** `Battle`

| Miembro | Tipo | C++ |
|---|---|---|
| `acting_slot: int` | propiedad | `actingSlot` |
| `active_per_side: int` | propiedad | `activePerSide` |
| `finished: bool` | propiedad | `finished` |
| `history: BattleHistory` | propiedad | `history` |
| `kind: BattleKind` | propiedad | `kind` |
| `log: list[BattleEvent]` | propiedad | `log` |
| `outcome: BattleOutcome` | propiedad | `outcome` |
| `pending_switch_slot: int or None` | propiedad | `pendingSwitchSlot` |
| `player: Player` | propiedad | `player` |
| `state: BattleState` | propiedad | `state` |
| `terrain: str` | propiedad | `terrain` |
| `terrain_turns_left: int` | propiedad | `terrainTurnsLeft` |
| `turn: int` | propiedad | `turn` |
| `weather: str` | propiedad | `weather` |
| `weather_turns_left: int` | propiedad | `weatherTurnsLeft` |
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

El registro de los movimientos usados, los cambios y los KO del combate.

**Clase C++:** `BattleHistory`

| Miembro | Tipo | C++ |
|---|---|---|
| `entries() -> list[HistoryEntry]` | método | `entries` |
| `last_move() -> HistoryEntry or None` | método | `lastMove` |
| `last_move_by(uid: int) -> HistoryEntry or None` | método | `lastMoveBy` |
| `moves_used_by(uid: int) -> int` | método | `movesUsedBy` |

## BattleSetup

Describe un combate: constrúyelo con `against_wild` o `against_trainer` y pásalo al motor.

**Clase C++:** `BattleSetup`

| Miembro | Tipo | C++ |
|---|---|---|
| `against_trainer(player: Player, npc: Npc, *, active_per_side: int or None = None, weather: str = '', terrain: str = '') -> BattleSetup` | método estático | `againstTrainer` |
| `against_wild(player: Player, wild: Pokemon or Sequence[Pokemon], *, active_per_side: int or None = None, weather: str = '', terrain: str = '') -> BattleSetup` | método estático | `againstWild` |

## BattleAction

Lo que responde un controller: luchar, cambiar, usar un objeto, lanzar una ball, huir.

**Clase C++:** `BattleAction`

| Miembro | Tipo | C++ |
|---|---|---|
| `index: int` | propiedad (l/e) | `index` |
| `slot: int` | propiedad (l/e) | `slot` |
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

Algo ocurrido en combate, con parámetros con nombre; `describe_battle_event` lo transforma en texto.

**Clase C++:** `BattleEvent`

| Miembro | Tipo | C++ |
|---|---|---|
| `BattleEvent(arg0: str)` | constructor | `BattleEvent` |
| `key: str` | propiedad | `key` |
| `params: dict[str, int or str]` | propiedad | `params` |
| `has(name: str) -> bool` | método | `has` |
| `number(name: str) -> int` | método | `number` |
| `text(name: str) -> str` | método | `text` |
| `with_param(name: str, value: int) -> None` | método | — |
| `with_param(name: str, value: str) -> None` | método | — |

## BattlePosition

**Clase C++:** `BattlePosition`

| Miembro | Tipo | C++ |
|---|---|---|
| `BattlePosition(side: int = 0, slot: int = 0)` | constructor | `BattlePosition` |
| `side: int` | propiedad (l/e) | `side` |
| `slot: int` | propiedad (l/e) | `slot` |
| `__hash__: None` | constante | — |

## MoveSlot

**Clase C++:** `MoveSlot`

| Miembro | Tipo | C++ |
|---|---|---|
| `MoveSlot(move_id: str, pp: int, max_pp: int, pp_ups: int = 0)` | constructor | `MoveSlot` |
| `max_pp: int` | propiedad (l/e) | `maxPp` |
| `pp: int` | propiedad (l/e) | `pp` |
| `pp_ups: int` | propiedad (l/e) | `ppUps` |
| `move_id: str` | constante | — |

## PokemonState

**Clase C++:** `PokemonState`

| Miembro | Tipo | C++ |
|---|---|---|
| `PokemonState()` | constructor | `PokemonState` |
| `egg_steps: int` | propiedad (l/e) | `eggSteps` |
| `evs: Annotated[list[int], 'FixedSize(6)']` | propiedad (l/e) | `evs` |
| `experience: int or None` | propiedad (l/e) | `experience` |
| `friendship: int` | propiedad (l/e) | `friendship` |
| `hp: int or None` | propiedad (l/e) | `hp` |
| `ivs: Annotated[list[int], 'FixedSize(6)']` | propiedad (l/e) | `ivs` |
| `level: int` | propiedad (l/e) | `level` |
| `moves: list[MoveSlot]` | propiedad (l/e) | `moves` |
| `pending_moves: list[str]` | propiedad (l/e) | `pendingMoves` |
| `status_counter: int` | propiedad (l/e) | `statusCounter` |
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

**Clase C++:** `TransformState`

| Miembro | Tipo | C++ |
|---|---|---|
| `ability_id: str` | propiedad | `abilityId` |
| `battle_form: bool` | propiedad | `battleForm` |
| `moves: list[MoveSlot]` | propiedad | `moves` |
| `species: SpeciesData` | propiedad | `species` |
| `stats: Annotated[list[int], 'FixedSize(6)']` | propiedad | `stats` |

## LevelUpResult

**Clase C++:** `LevelUpResult`

| Miembro | Tipo | C++ |
|---|---|---|
| `learned_moves: list[str]` | propiedad | `learnedMoves` |
| `levels_gained: int` | propiedad | `levelsGained` |
| `new_level: int` | propiedad | `newLevel` |
| `pending_moves: list[str]` | propiedad | `pendingMoves` |

## PokemonSpec

**Clase C++:** `PokemonSpec`

| Miembro | Tipo | C++ |
|---|---|---|
| `PokemonSpec()` | constructor | `PokemonSpec` |
| `egg_steps: int` | propiedad (l/e) | `eggSteps` |
| `ivs: Annotated[list[int], 'FixedSize(6)'] or None` | propiedad (l/e) | `ivs` |
| `level: int` | propiedad (l/e) | `level` |
| `moves: list[str] or None` | propiedad (l/e) | `moves` |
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

**Clase C++:** `Position`

| Miembro | Tipo | C++ |
|---|---|---|
| `Position()` | constructor | `Position` |
| `x: int` | propiedad (l/e) | `x` |
| `y: int` | propiedad (l/e) | `y` |
| `step(direction: Direction) -> Position` | método | `step` |
| `__hash__: None` | constante | — |

## Location

**Clase C++:** `Location`

| Miembro | Tipo | C++ |
|---|---|---|
| `Location()` | constructor | `Location` |
| `in_building: bool` | propiedad | `inBuilding` |
| `__hash__: None` | constante | — |
| `building_id: str` | constante | — |
| `map_id: str` | constante | — |
| `position: Position` | constante | — |
| `return_map_id: str` | constante | — |
| `return_position: Position` | constante | — |

## TileChange

**Clase C++:** `TileChange`

| Miembro | Tipo | C++ |
|---|---|---|
| `TileChange()` | constructor | `TileChange` |
| `__hash__: None` | constante | — |
| `map_id: str` | constante | — |
| `position: Position` | constante | — |
| `tile_id: str` | constante | — |

## BagEntry

**Clase C++:** `BagEntry`

| Miembro | Tipo | C++ |
|---|---|---|
| `BagEntry()` | constructor | `BagEntry` |
| `quantity: int` | propiedad (l/e) | `quantity` |
| `item_id: str` | constante | — |

## TypeChart

La tabla de eficacias de los tipos.

**Clase C++:** `TypeChart`

| Miembro | Tipo | C++ |
|---|---|---|
| `TypeChart(ids: Sequence[str])` | constructor | `TypeChart` |
| `ids: list[str]` | propiedad | `ids` |
| `__len__() -> int` | método | — |
| `effectiveness(a: int, d: int) -> float` | método | `effectiveness` |
| `effectiveness(a: str, d: str) -> float` | método | `effectiveness` |
| `id(type_index: int) -> str` | método | `id` |
| `index_of(id: str) -> int or None` | método | `indexOf` |
| `set_effectiveness(attacker: int, defender: int, multiplier: float) -> None` | método | `setEffectiveness` |

## GrowthRate

Una curva de experiencia.

**Clase C++:** `GrowthRate`

| Miembro | Tipo | C++ |
|---|---|---|
| `GrowthRate(id: str, exp_by_level: Sequence[int])` | constructor | `GrowthRate` |
| `id: str` | propiedad | `id` |
| `max_level: int` | propiedad | `maxLevel` |
| `exp_for_level(level: int) -> int` | método | `expForLevel` |
| `level_for_exp(total_exp: int) -> int` | método | `levelForExp` |
