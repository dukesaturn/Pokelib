# API Python: modelli

torna alla [guida Python](01-python.md)

<!-- Generato da scripts/build_python_api.py a partire da porting/Python/pokelib/_native.pyi. Non modificare a mano. -->

I modelli: Pokémon, allenatori, contenitori, la vista della lotta e i tipi valore che costruisci e fai passare.

**Come leggere le tabelle.** I tipi sono tipi Python; `X or None` significa il valore oppure `None`. I parametri si possono passare per nome con i nomi indicati. I membri `proprietà` si leggono senza parentesi; `proprietà (l/s)` si possono assegnare. Le liste e le strutture restituite dalle proprietà sono copie.

## Pokemon

Un Pokémon: statistiche, mosse, stato, esperienza, amicizia, evoluzioni. I getter sono proprietà.

**Classe C++:** [`Pokemon`](reference/06-models.md#pokemon)

| Membro | Tipo | C++ |
|---|---|---|
| `ability_id: str` | proprietà | `abilityId` |
| `base_species: SpeciesData` | proprietà | `baseSpecies` |
| `egg_steps: int` | proprietà | `eggSteps` |
| `evs: Annotated[list[int], 'FixedSize(6)']` | proprietà | `evs` |
| `experience: int` | proprietà | `experience` |
| `experience_for_next_level: int` | proprietà | `experienceForNextLevel` |
| `friendship: int` | proprietà | `friendship` |
| `gender: Gender` | proprietà | `gender` |
| `held_item_id: str` | proprietà | `heldItemId` |
| `hp: int` | proprietà | `hp` |
| `is_battle_form: bool` | proprietà | `isBattleForm` |
| `is_egg: bool` | proprietà | `isEgg` |
| `is_fainted: bool` | proprietà | `isFainted` |
| `is_transformed: bool` | proprietà | `isTransformed` |
| `ivs: Annotated[list[int], 'FixedSize(6)']` | proprietà | `ivs` |
| `level: int` | proprietà | `level` |
| `max_hp: int` | proprietà | `maxHp` |
| `max_level: int` | proprietà | `maxLevel` |
| `moves: list[MoveSlot]` | proprietà | `moves` |
| `nature: Nature` | proprietà | `nature` |
| `nickname: str` | proprietà | `nickname` |
| `original_trainer_id: str` | proprietà | `originalTrainerId` |
| `original_trainer_name: str` | proprietà | `originalTrainerName` |
| `original_trainer_number: str` | proprietà | `originalTrainerNumber` |
| `owner_id: str` | proprietà | `ownerId` |
| `pending_moves: list[str]` | proprietà | `pendingMoves` |
| `shiny: bool` | proprietà | `shiny` |
| `species: SpeciesData` | proprietà | `species` |
| `stats: Annotated[list[int], 'FixedSize(6)']` | proprietà | `stats` |
| `status: Status` | proprietà | `status` |
| `status_counter: int` | proprietà | `statusCounter` |
| `total_evs: int` | proprietà | `totalEvs` |
| `transform_state: TransformState or None` | proprietà | `transformState` |
| `add_ev(stat: Stat, amount: int) -> int` | metodo | `addEv` |
| `assume_form(form: SpeciesData) -> None` | metodo | `assumeForm` |
| `can_forget_move(slot: int) -> bool` | metodo | `canForgetMove` |
| `can_have_status(status: Status) -> bool` | metodo | `canHaveStatus` |
| `can_learn_by_machine(move: str) -> bool` | metodo | `canLearnByMachine` |
| `change_friendship(delta: int) -> None` | metodo | `changeFriendship` |
| `clear_status() -> None` | metodo | `clearStatus` |
| `copy() -> Pokemon` | metodo | — |
| `discard_pending_move(move: str) -> None` | metodo | `discardPendingMove` |
| `ev(stat: Stat) -> int` | metodo | `ev` |
| `evolve_to(species: str) -> None` | metodo | `evolveTo` |
| `friendship_evolution(period: str) -> str or None` | metodo | `friendshipEvolution` |
| `gain_experience(amount: int) -> LevelUpResult` | metodo | `gainExperience` |
| `has_free_move_slot() -> bool` | metodo | `hasFreeMoveSlot` |
| `heal(amount: int) -> int` | metodo | `heal` |
| `item_evolution(item: str) -> str or None` | metodo | `itemEvolution` |
| `knows_move(move: str) -> bool` | metodo | `knowsMove` |
| `learn_move(move: str) -> bool` | metodo | `learnMove` |
| `learn_pending_move(move: str, slot: int) -> None` | metodo | `learnPendingMove` |
| `level_evolution() -> str or None` | metodo | `levelEvolution` |
| `override_move(slot: int, move: str, pp: int) -> None` | metodo | `overrideMove` |
| `raise_max_pp(slot: int, max_ups: int, percent: int) -> bool` | metodo | `raiseMaxPp` |
| `relearnable_moves() -> list[str]` | metodo | `relearnableMoves` |
| `replace_move(slot: int, move: str) -> None` | metodo | `replaceMove` |
| `restore_fully() -> None` | metodo | `restoreFully` |
| `restore_pp(slot: int, amount: int) -> int` | metodo | `restorePp` |
| `revert_transform() -> None` | metodo | `revertTransform` |
| `revive(hp: int) -> None` | metodo | `revive` |
| `set_held_item(item: str) -> None` | metodo | `setHeldItem` |
| `set_nickname(name: str) -> None` | metodo | `setNickname` |
| `set_original_trainer(name: str, number: str) -> None` | metodo | `setOriginalTrainer` |
| `set_owner(id: str) -> None` | metodo | `setOwner` |
| `set_status(status: Status, counter: int = 0) -> bool` | metodo | `setStatus` |
| `set_status_counter(counter: int) -> None` | metodo | `setStatusCounter` |
| `snapshot() -> PokemonState` | metodo | `snapshot` |
| `stat(stat: Stat) -> int` | metodo | `stat` |
| `step_egg(steps: int) -> bool` | metodo | `stepEgg` |
| `take_damage(amount: int) -> int` | metodo | `takeDamage` |
| `trade_evolution() -> str or None` | metodo | `tradeEvolution` |
| `transform_into(target: Pokemon, pp: int) -> None` | metodo | `transformInto` |
| `use_pp(slot: int) -> bool` | metodo | `usePp` |

## Trainer

Ciò che giocatori e NPC hanno in comune: zaino, soldi e squadra.

**Classe C++:** [`Trainer`](reference/06-models.md#trainer-player-npc)

| Membro | Tipo | C++ |
|---|---|---|
| `able_count: int` | proprietà | `ableCount` |
| `bag: Bag` | proprietà | `bag` |
| `has_able_pokemon: bool` | proprietà | `hasAblePokemon` |
| `id: str` | proprietà | `id` |
| `money: int` | proprietà | `money` |
| `party: list[Pokemon]` | proprietà | `party` |
| `party_full: bool` | proprietà | `partyFull` |
| `add_money(amount: int) -> None` | metodo | `addMoney` |
| `add_to_party(pokemon: Pokemon) -> bool` | metodo | `addToParty` |
| `first_able_index() -> int or None` | metodo | `firstAbleIndex` |
| `heal_all() -> None` | metodo | `healAll` |
| `party_member(index: int) -> Pokemon` | metodo | `partyMember` |
| `remove_from_party(index: int) -> Pokemon` | metodo | `removeFromParty` |
| `spend_money(amount: int) -> bool` | metodo | `spendMoney` |
| `swap_party(first: int, second: int) -> None` | metodo | `swapParty` |
| `gender: Gender` | costante | — |

## Player

Il giocatore: un `Trainer` più Pokédex, PC, pensione, medaglie, posizione, flag.

**Classe C++:** [`Player`](reference/06-models.md#trainer-player-npc)

| Membro | Tipo | C++ |
|---|---|---|
| `badges: set[str]` | proprietà | `badges` |
| `day_care: DayCare` | proprietà | `dayCare` |
| `flags: set[str]` | proprietà | `flags` |
| `front: Position` | proprietà | `front` |
| `last_center: Location or None` | proprietà (l/s) | `lastCenter` |
| `name: str` | proprietà | `name` |
| `obedience_level: int` | proprietà (l/s) | `obedienceLevel` |
| `pc: PcStorage` | proprietà | `pc` |
| `pc_items: Bag` | proprietà | `pcItems` |
| `pokedex: Pokedex` | proprietà | `pokedex` |
| `repel_steps: int` | proprietà (l/s) | `repelSteps` |
| `tile_changes: list[TileChange]` | proprietà | `tileChanges` |
| `trainer_number: str` | proprietà | `trainerNumber` |
| `visited_maps: set[str]` | proprietà | `visitedMaps` |
| `add_badge(badge_id: str) -> None` | metodo | `addBadge` |
| `change_tile(change: TileChange) -> None` | metodo | `changeTile` |
| `clear_flag(flag: str) -> None` | metodo | `clearFlag` |
| `deposit_to_pc(party_index: int) -> bool` | metodo | `depositToPc` |
| `has_badge(badge_id: str) -> bool` | metodo | `hasBadge` |
| `has_flag(flag: str) -> bool` | metodo | `hasFlag` |
| `has_visited(map_id: str) -> bool` | metodo | `hasVisited` |
| `mark_visited(map_id: str) -> None` | metodo | `markVisited` |
| `receive_pokemon(pokemon: Pokemon) -> ReceiveDestination` | metodo | `receivePokemon` |
| `set_flag(flag: str) -> None` | metodo | `setFlag` |
| `set_trainer_number(number: str) -> bool` | metodo | `setTrainerNumber` |
| `withdraw_from_pc(box: int, slot: int) -> bool` | metodo | `withdrawFromPc` |
| `facing: Direction` | costante | — |
| `location: Location` | costante | — |

## Npc

Un allenatore costruito dai dati: classe, premio, IA e dialoghi.

**Classe C++:** [`Npc`](reference/06-models.md#trainer-player-npc)

| Membro | Tipo | C++ |
|---|---|---|
| `active_per_side: int or None` | proprietà | `activePerSide` |
| `ai_id: str` | proprietà | `aiId` |
| `name_key: str` | proprietà | `nameKey` |
| `reward: int` | proprietà | `reward` |
| `trainer_class: str` | proprietà | `trainerClass` |
| `dialogue_key(line: str) -> str or None` | metodo | `dialogueKey` |

## Bag

Gli oggetti per tasca, con i limiti di pila della configurazione.

**Classe C++:** [`Bag`](reference/06-models.md#bag-pcstorage-daycare-pokedex)

| Membro | Tipo | C++ |
|---|---|---|
| `Bag(data: DataRepository, owner_id: str = '')` | costruttore | `Bag` |
| `empty: bool` | proprietà | `empty` |
| `add(item_id: str, quantity: int = 1) -> int` | metodo | `add` |
| `can_add(item_id: str, quantity: int = 1) -> bool` | metodo | `canAdd` |
| `count(item: str) -> int` | metodo | `count` |
| `entries() -> list[BagEntry]` | metodo | `entries` |
| `has(item: str) -> bool` | metodo | `has` |
| `pocket(category: ItemCategory) -> list[BagEntry]` | metodo | `pocket` |
| `remove(item_id: str, quantity: int = 1) -> bool` | metodo | `remove` |
| `owner_id: str` | costante | — |

## PcStorage

Le caselle del PC.

**Classe C++:** [`PcStorage`](reference/06-models.md#bag-pcstorage-daycare-pokedex)

| Membro | Tipo | C++ |
|---|---|---|
| `PcStorage(data: DataRepository, owner_id: str = '')` | costruttore | `PcStorage` |
| `box_count: int` | proprietà | `boxCount` |
| `box_size: int` | proprietà | `boxSize` |
| `count: int` | proprietà | `count` |
| `current_box: int` | proprietà (l/s) | `currentBox` |
| `is_full: bool` | proprietà | `isFull` |
| `owner_id: str` | proprietà | `ownerId` |
| `at(box: int, slot: int) -> Pokemon or None` | metodo | `at` |
| `count_in_box(box: int) -> int` | metodo | `countInBox` |
| `deposit(pokemon: Pokemon, box: int or None = None) -> PcLocation or None` | metodo | `deposit` |
| `deposit_at(pokemon: Pokemon, box: int, slot: int) -> bool` | metodo | `depositAt` |
| `withdraw(box: int, slot: int) -> Pokemon or None` | metodo | `withdraw` |

## DayCare

I Pokémon lasciati alla pensione, i passi fatti e l'uovo.

**Classe C++:** [`DayCare`](reference/06-models.md#bag-pcstorage-daycare-pokedex)

| Membro | Tipo | C++ |
|---|---|---|
| `capacity: int` | proprietà | `capacity` |
| `egg: Pokemon or None` | proprietà | `egg` |
| `empty: bool` | proprietà | `empty` |
| `full: bool` | proprietà | `full` |
| `has_egg: bool` | proprietà | `hasEgg` |
| `pokemon: list[Pokemon]` | proprietà | `pokemon` |
| `steps: int` | proprietà (l/s) | `steps` |
| `add(pokemon: Pokemon) -> None` | metodo | `add` |
| `set_egg(egg: Pokemon) -> None` | metodo | `setEgg` |
| `take(slot: int) -> Pokemon` | metodo | `take` |
| `take_egg() -> Pokemon` | metodo | `takeEgg` |

## Pokedex

Le specie viste e catturate.

**Classe C++:** [`Pokedex`](reference/06-models.md#bag-pcstorage-daycare-pokedex)

| Membro | Tipo | C++ |
|---|---|---|
| `Pokedex(data: DataRepository, owner_id: str = '')` | costruttore | `Pokedex` |
| `caught_count: int` | proprietà | `caughtCount` |
| `owner_id: str` | proprietà | `ownerId` |
| `seen_count: int` | proprietà | `seenCount` |
| `total_species: int` | proprietà | `totalSpecies` |
| `entries() -> list[DexEntry]` | metodo | `entries` |
| `mark_caught(species: str) -> bool` | metodo | `markCaught` |
| `mark_seen(species: str) -> bool` | metodo | `markSeen` |
| `status(species: str) -> DexStatus` | metodo | `status` |

## GameState

Una partita in corso: il giocatore più tempo di gioco, orologio e impostazioni. È ciò che si salva.

**Classe C++:** [`GameState`](reference/06-models.md#gamestate)

| Membro | Tipo | C++ |
|---|---|---|
| `GameState(player: Player, game_seconds: int = 0)` | costruttore | `GameState` |
| `game_seconds: int` | proprietà (l/s) | `gameSeconds` |
| `play_time_seconds: int` | proprietà | `playTimeSeconds` |
| `player: Player` | proprietà | `player` |
| `settings: dict[str, str]` | proprietà | `settings` |
| `add_play_time(seconds: int) -> None` | metodo | `addPlayTime` |
| `clear_setting(key: str) -> None` | metodo | `clearSetting` |
| `set_setting(key: str, value: str) -> None` | metodo | `setSetting` |
| `setting(key: str, fallback: str or None = None) -> str or None` | metodo | `setting` |

## Battle

Una vista in sola lettura della lotta, valida solo dentro la chiamata del controller o dell'IA che l'ha ricevuta.

**Classe C++:** `Battle`

| Membro | Tipo | C++ |
|---|---|---|
| `acting_slot: int` | proprietà | `actingSlot` |
| `active_per_side: int` | proprietà | `activePerSide` |
| `finished: bool` | proprietà | `finished` |
| `history: BattleHistory` | proprietà | `history` |
| `kind: BattleKind` | proprietà | `kind` |
| `log: list[BattleEvent]` | proprietà | `log` |
| `outcome: BattleOutcome` | proprietà | `outcome` |
| `pending_switch_slot: int or None` | proprietà | `pendingSwitchSlot` |
| `player: Player` | proprietà | `player` |
| `state: BattleState` | proprietà | `state` |
| `terrain: str` | proprietà | `terrain` |
| `terrain_turns_left: int` | proprietà | `terrainTurnsLeft` |
| `turn: int` | proprietà | `turn` |
| `weather: str` | proprietà | `weather` |
| `weather_turns_left: int` | proprietà | `weatherTurnsLeft` |
| `active(side: int, slot: int = 0) -> Pokemon` | metodo | `active` |
| `active_count(side: int) -> int` | metodo | `activeCount` |
| `active_index(side: int, slot: int = 0) -> int` | metodo | `activeIndex` |
| `first_able_index(side: int) -> int or None` | metodo | — |
| `is_active(side: int, index: int) -> bool` | metodo | `isActive` |
| `is_trapped(side: int, slot: int) -> bool` | metodo | `isTrapped` |
| `party(side: int) -> list[Pokemon]` | metodo | `party` |
| `screen_multiplier(side: int, physical: bool) -> float` | metodo | `screenMultiplier` |
| `screen_turns_left(side: int, physical: bool) -> int` | metodo | `screenTurnsLeft` |
| `stage(side: int, stat: StageStat, slot: int = 0) -> int` | metodo | `stage` |
| `uid_at(side: int, slot: int) -> int` | metodo | `uidAt` |

## BattleHistory

Il registro di mosse usate, cambi e KO della lotta.

**Classe C++:** `BattleHistory`

| Membro | Tipo | C++ |
|---|---|---|
| `entries() -> list[HistoryEntry]` | metodo | `entries` |
| `last_move() -> HistoryEntry or None` | metodo | `lastMove` |
| `last_move_by(uid: int) -> HistoryEntry or None` | metodo | `lastMoveBy` |
| `moves_used_by(uid: int) -> int` | metodo | `movesUsedBy` |

## BattleSetup

Descrive una lotta: costruiscila con `against_wild` o `against_trainer` e passala al motore.

**Classe C++:** `BattleSetup`

| Membro | Tipo | C++ |
|---|---|---|
| `against_trainer(player: Player, npc: Npc, *, active_per_side: int or None = None, weather: str = '', terrain: str = '') -> BattleSetup` | metodo statico | `againstTrainer` |
| `against_wild(player: Player, wild: Pokemon or Sequence[Pokemon], *, active_per_side: int or None = None, weather: str = '', terrain: str = '') -> BattleSetup` | metodo statico | `againstWild` |

## BattleAction

Ciò che risponde un controller: lottare, cambiare, usare un oggetto, lanciare una ball, scappare.

**Classe C++:** `BattleAction`

| Membro | Tipo | C++ |
|---|---|---|
| `index: int` | proprietà (l/s) | `index` |
| `slot: int` | proprietà (l/s) | `slot` |
| `at(side: int, slot: int) -> BattleAction` | metodo | `at` |
| `fight(move_slot: int) -> BattleAction` | metodo statico | `fight` |
| `from_slot(slot: int) -> BattleAction` | metodo | — |
| `run() -> BattleAction` | metodo statico | `run` |
| `switch_to(party_index: int) -> BattleAction` | metodo statico | `switchTo` |
| `throw_ball(item_id: str) -> BattleAction` | metodo statico | `throwBall` |
| `use_item(item_id: str, party_index: int) -> BattleAction` | metodo statico | `useItem` |
| `item_id: str` | costante | — |
| `target: BattlePosition or None` | costante | — |
| `type: BattleActionType` | costante | — |

## BattleEvent

Qualcosa accaduto in lotta, con parametri con nome; `describe_battle_event` lo trasforma in testo.

**Classe C++:** `BattleEvent`

| Membro | Tipo | C++ |
|---|---|---|
| `BattleEvent(arg0: str)` | costruttore | `BattleEvent` |
| `key: str` | proprietà | `key` |
| `params: dict[str, int or str]` | proprietà | `params` |
| `has(name: str) -> bool` | metodo | `has` |
| `number(name: str) -> int` | metodo | `number` |
| `text(name: str) -> str` | metodo | `text` |
| `with_param(name: str, value: int) -> None` | metodo | — |
| `with_param(name: str, value: str) -> None` | metodo | — |

## BattlePosition

**Classe C++:** `BattlePosition`

| Membro | Tipo | C++ |
|---|---|---|
| `BattlePosition(side: int = 0, slot: int = 0)` | costruttore | `BattlePosition` |
| `side: int` | proprietà (l/s) | `side` |
| `slot: int` | proprietà (l/s) | `slot` |
| `__hash__: None` | costante | — |

## MoveSlot

**Classe C++:** `MoveSlot`

| Membro | Tipo | C++ |
|---|---|---|
| `MoveSlot(move_id: str, pp: int, max_pp: int, pp_ups: int = 0)` | costruttore | `MoveSlot` |
| `max_pp: int` | proprietà (l/s) | `maxPp` |
| `pp: int` | proprietà (l/s) | `pp` |
| `pp_ups: int` | proprietà (l/s) | `ppUps` |
| `move_id: str` | costante | — |

## PokemonState

**Classe C++:** `PokemonState`

| Membro | Tipo | C++ |
|---|---|---|
| `PokemonState()` | costruttore | `PokemonState` |
| `egg_steps: int` | proprietà (l/s) | `eggSteps` |
| `evs: Annotated[list[int], 'FixedSize(6)']` | proprietà (l/s) | `evs` |
| `experience: int or None` | proprietà (l/s) | `experience` |
| `friendship: int` | proprietà (l/s) | `friendship` |
| `hp: int or None` | proprietà (l/s) | `hp` |
| `ivs: Annotated[list[int], 'FixedSize(6)']` | proprietà (l/s) | `ivs` |
| `level: int` | proprietà (l/s) | `level` |
| `moves: list[MoveSlot]` | proprietà (l/s) | `moves` |
| `pending_moves: list[str]` | proprietà (l/s) | `pendingMoves` |
| `status_counter: int` | proprietà (l/s) | `statusCounter` |
| `ability_id: str` | costante | — |
| `gender: Gender or None` | costante | — |
| `held_item_id: str` | costante | — |
| `nature_id: str` | costante | — |
| `nickname: str` | costante | — |
| `original_trainer_id: str` | costante | — |
| `original_trainer_name: str` | costante | — |
| `original_trainer_number: str` | costante | — |
| `owner_id: str` | costante | — |
| `shiny: bool` | costante | — |
| `species_id: str` | costante | — |
| `status: Status` | costante | — |

## TransformState

**Classe C++:** `TransformState`

| Membro | Tipo | C++ |
|---|---|---|
| `ability_id: str` | proprietà | `abilityId` |
| `battle_form: bool` | proprietà | `battleForm` |
| `moves: list[MoveSlot]` | proprietà | `moves` |
| `species: SpeciesData` | proprietà | `species` |
| `stats: Annotated[list[int], 'FixedSize(6)']` | proprietà | `stats` |

## LevelUpResult

**Classe C++:** `LevelUpResult`

| Membro | Tipo | C++ |
|---|---|---|
| `learned_moves: list[str]` | proprietà | `learnedMoves` |
| `levels_gained: int` | proprietà | `levelsGained` |
| `new_level: int` | proprietà | `newLevel` |
| `pending_moves: list[str]` | proprietà | `pendingMoves` |

## PokemonSpec

**Classe C++:** `PokemonSpec`

| Membro | Tipo | C++ |
|---|---|---|
| `PokemonSpec()` | costruttore | `PokemonSpec` |
| `egg_steps: int` | proprietà (l/s) | `eggSteps` |
| `ivs: Annotated[list[int], 'FixedSize(6)'] or None` | proprietà (l/s) | `ivs` |
| `level: int` | proprietà (l/s) | `level` |
| `moves: list[str] or None` | proprietà (l/s) | `moves` |
| `ability_id: str or None` | costante | — |
| `gender: Gender or None` | costante | — |
| `held_item_id: str or None` | costante | — |
| `nature_id: str or None` | costante | — |
| `nickname: str or None` | costante | — |
| `original_trainer_id: str` | costante | — |
| `original_trainer_name: str` | costante | — |
| `original_trainer_number: str` | costante | — |
| `owner_id: str` | costante | — |
| `shiny: bool or None` | costante | — |
| `species_id: str` | costante | — |

## Position

**Classe C++:** `Position`

| Membro | Tipo | C++ |
|---|---|---|
| `Position()` | costruttore | `Position` |
| `x: int` | proprietà (l/s) | `x` |
| `y: int` | proprietà (l/s) | `y` |
| `step(direction: Direction) -> Position` | metodo | `step` |
| `__hash__: None` | costante | — |

## Location

**Classe C++:** `Location`

| Membro | Tipo | C++ |
|---|---|---|
| `Location()` | costruttore | `Location` |
| `in_building: bool` | proprietà | `inBuilding` |
| `__hash__: None` | costante | — |
| `building_id: str` | costante | — |
| `map_id: str` | costante | — |
| `position: Position` | costante | — |
| `return_map_id: str` | costante | — |
| `return_position: Position` | costante | — |

## TileChange

**Classe C++:** `TileChange`

| Membro | Tipo | C++ |
|---|---|---|
| `TileChange()` | costruttore | `TileChange` |
| `__hash__: None` | costante | — |
| `map_id: str` | costante | — |
| `position: Position` | costante | — |
| `tile_id: str` | costante | — |

## BagEntry

**Classe C++:** `BagEntry`

| Membro | Tipo | C++ |
|---|---|---|
| `BagEntry()` | costruttore | `BagEntry` |
| `quantity: int` | proprietà (l/s) | `quantity` |
| `item_id: str` | costante | — |

## TypeChart

La tabella delle efficacie dei tipi.

**Classe C++:** `TypeChart`

| Membro | Tipo | C++ |
|---|---|---|
| `TypeChart(ids: Sequence[str])` | costruttore | `TypeChart` |
| `ids: list[str]` | proprietà | `ids` |
| `__len__() -> int` | metodo | — |
| `effectiveness(a: int, d: int) -> float` | metodo | `effectiveness` |
| `effectiveness(a: str, d: str) -> float` | metodo | `effectiveness` |
| `id(type_index: int) -> str` | metodo | `id` |
| `index_of(id: str) -> int or None` | metodo | `indexOf` |
| `set_effectiveness(attacker: int, defender: int, multiplier: float) -> None` | metodo | `setEffectiveness` |

## GrowthRate

Una curva di esperienza.

**Classe C++:** `GrowthRate`

| Membro | Tipo | C++ |
|---|---|---|
| `GrowthRate(id: str, exp_by_level: Sequence[int])` | costruttore | `GrowthRate` |
| `id: str` | proprietà | `id` |
| `max_level: int` | proprietà | `maxLevel` |
| `exp_for_level(level: int) -> int` | metodo | `expForLevel` |
| `level_for_exp(total_exp: int) -> int` | metodo | `levelForExp` |
