# Python-API: Modelle

zurück zum [Python-Leitfaden](01-python.md)

<!-- Erzeugt von scripts/build_python_api.py aus porting/Python/pokelib/_native.pyi. Nicht von Hand ändern. -->

Die Modelle: Pokémon, Trainer, Container, die Ansicht des Kampfes und die Werttypen, die du baust und herumreichst.

**So liest du die Tabellen.** Die Typen sind Python-Typen; `X or None` bedeutet den Wert oder `None`. Die Parameter kannst du mit den angegebenen Namen per Name übergeben. Mitglieder vom Typ `Property` liest du ohne Klammern; `Property (l/s)` kannst du zuweisen. Die Listen und Strukturen, die Properties zurückgeben, sind Kopien.

## Pokemon

Ein Pokémon: Werte, Attacken, Status, Erfahrung, Freundschaft, Entwicklungen. Die Getter sind Properties.

**C++-Klasse:** [`Pokemon`](reference/06-models.md#pokemon)

| Mitglied | Art | C++ |
|---|---|---|
| `ability_id: str` | Property | `abilityId` |
| `base_species: SpeciesData` | Property | `baseSpecies` |
| `egg_steps: int` | Property | `eggSteps` |
| `evs: Annotated[list[int], 'FixedSize(6)']` | Property | `evs` |
| `experience: int` | Property | `experience` |
| `experience_for_next_level: int` | Property | `experienceForNextLevel` |
| `friendship: int` | Property | `friendship` |
| `gender: Gender` | Property | `gender` |
| `held_item_id: str` | Property | `heldItemId` |
| `hp: int` | Property | `hp` |
| `is_battle_form: bool` | Property | `isBattleForm` |
| `is_egg: bool` | Property | `isEgg` |
| `is_fainted: bool` | Property | `isFainted` |
| `is_transformed: bool` | Property | `isTransformed` |
| `ivs: Annotated[list[int], 'FixedSize(6)']` | Property | `ivs` |
| `level: int` | Property | `level` |
| `max_hp: int` | Property | `maxHp` |
| `max_level: int` | Property | `maxLevel` |
| `moves: list[MoveSlot]` | Property | `moves` |
| `nature: Nature` | Property | `nature` |
| `nickname: str` | Property | `nickname` |
| `original_trainer_id: str` | Property | `originalTrainerId` |
| `original_trainer_name: str` | Property | `originalTrainerName` |
| `original_trainer_number: str` | Property | `originalTrainerNumber` |
| `owner_id: str` | Property | `ownerId` |
| `pending_moves: list[str]` | Property | `pendingMoves` |
| `shiny: bool` | Property | `shiny` |
| `species: SpeciesData` | Property | `species` |
| `stats: Annotated[list[int], 'FixedSize(6)']` | Property | `stats` |
| `status: Status` | Property | `status` |
| `status_counter: int` | Property | `statusCounter` |
| `total_evs: int` | Property | `totalEvs` |
| `transform_state: TransformState or None` | Property | `transformState` |
| `add_ev(stat: Stat, amount: int) -> int` | Methode | `addEv` |
| `assume_form(form: SpeciesData) -> None` | Methode | `assumeForm` |
| `can_forget_move(slot: int) -> bool` | Methode | `canForgetMove` |
| `can_have_status(status: Status) -> bool` | Methode | `canHaveStatus` |
| `can_learn_by_machine(move: str) -> bool` | Methode | `canLearnByMachine` |
| `change_friendship(delta: int) -> None` | Methode | `changeFriendship` |
| `clear_status() -> None` | Methode | `clearStatus` |
| `copy() -> Pokemon` | Methode | — |
| `discard_pending_move(move: str) -> None` | Methode | `discardPendingMove` |
| `ev(stat: Stat) -> int` | Methode | `ev` |
| `evolve_to(species: str) -> None` | Methode | `evolveTo` |
| `friendship_evolution(period: str) -> str or None` | Methode | `friendshipEvolution` |
| `gain_experience(amount: int) -> LevelUpResult` | Methode | `gainExperience` |
| `has_free_move_slot() -> bool` | Methode | `hasFreeMoveSlot` |
| `heal(amount: int) -> int` | Methode | `heal` |
| `item_evolution(item: str) -> str or None` | Methode | `itemEvolution` |
| `knows_move(move: str) -> bool` | Methode | `knowsMove` |
| `learn_move(move: str) -> bool` | Methode | `learnMove` |
| `learn_pending_move(move: str, slot: int) -> None` | Methode | `learnPendingMove` |
| `level_evolution() -> str or None` | Methode | `levelEvolution` |
| `override_move(slot: int, move: str, pp: int) -> None` | Methode | `overrideMove` |
| `raise_max_pp(slot: int, max_ups: int, percent: int) -> bool` | Methode | `raiseMaxPp` |
| `relearnable_moves() -> list[str]` | Methode | `relearnableMoves` |
| `replace_move(slot: int, move: str) -> None` | Methode | `replaceMove` |
| `restore_fully() -> None` | Methode | `restoreFully` |
| `restore_pp(slot: int, amount: int) -> int` | Methode | `restorePp` |
| `revert_transform() -> None` | Methode | `revertTransform` |
| `revive(hp: int) -> None` | Methode | `revive` |
| `set_held_item(item: str) -> None` | Methode | `setHeldItem` |
| `set_nickname(name: str) -> None` | Methode | `setNickname` |
| `set_original_trainer(name: str, number: str) -> None` | Methode | `setOriginalTrainer` |
| `set_owner(id: str) -> None` | Methode | `setOwner` |
| `set_status(status: Status, counter: int = 0) -> bool` | Methode | `setStatus` |
| `set_status_counter(counter: int) -> None` | Methode | `setStatusCounter` |
| `snapshot() -> PokemonState` | Methode | `snapshot` |
| `stat(stat: Stat) -> int` | Methode | `stat` |
| `step_egg(steps: int) -> bool` | Methode | `stepEgg` |
| `take_damage(amount: int) -> int` | Methode | `takeDamage` |
| `trade_evolution() -> str or None` | Methode | `tradeEvolution` |
| `transform_into(target: Pokemon, pp: int) -> None` | Methode | `transformInto` |
| `use_pp(slot: int) -> bool` | Methode | `usePp` |

## Trainer

Was Spieler und NPCs gemeinsam haben: Beutel, Geld und Team.

**C++-Klasse:** [`Trainer`](reference/06-models.md#trainer-player-npc)

| Mitglied | Art | C++ |
|---|---|---|
| `able_count: int` | Property | `ableCount` |
| `bag: Bag` | Property | `bag` |
| `has_able_pokemon: bool` | Property | `hasAblePokemon` |
| `id: str` | Property | `id` |
| `money: int` | Property | `money` |
| `party: list[Pokemon]` | Property | `party` |
| `party_full: bool` | Property | `partyFull` |
| `add_money(amount: int) -> None` | Methode | `addMoney` |
| `add_to_party(pokemon: Pokemon) -> bool` | Methode | `addToParty` |
| `first_able_index() -> int or None` | Methode | `firstAbleIndex` |
| `heal_all() -> None` | Methode | `healAll` |
| `party_member(index: int) -> Pokemon` | Methode | `partyMember` |
| `remove_from_party(index: int) -> Pokemon` | Methode | `removeFromParty` |
| `spend_money(amount: int) -> bool` | Methode | `spendMoney` |
| `swap_party(first: int, second: int) -> None` | Methode | `swapParty` |
| `gender: Gender` | Konstante | — |

## Player

Der Spieler: ein `Trainer` plus Pokédex, PC, Pension, Orden, Position, Flags.

**C++-Klasse:** [`Player`](reference/06-models.md#trainer-player-npc)

| Mitglied | Art | C++ |
|---|---|---|
| `badges: set[str]` | Property | `badges` |
| `day_care: DayCare` | Property | `dayCare` |
| `flags: set[str]` | Property | `flags` |
| `front: Position` | Property | `front` |
| `last_center: Location or None` | Property (l/s) | `lastCenter` |
| `name: str` | Property | `name` |
| `obedience_level: int` | Property (l/s) | `obedienceLevel` |
| `pc: PcStorage` | Property | `pc` |
| `pc_items: Bag` | Property | `pcItems` |
| `pokedex: Pokedex` | Property | `pokedex` |
| `repel_steps: int` | Property (l/s) | `repelSteps` |
| `tile_changes: list[TileChange]` | Property | `tileChanges` |
| `trainer_number: str` | Property | `trainerNumber` |
| `visited_maps: set[str]` | Property | `visitedMaps` |
| `add_badge(badge_id: str) -> None` | Methode | `addBadge` |
| `change_tile(change: TileChange) -> None` | Methode | `changeTile` |
| `clear_flag(flag: str) -> None` | Methode | `clearFlag` |
| `deposit_to_pc(party_index: int) -> bool` | Methode | `depositToPc` |
| `has_badge(badge_id: str) -> bool` | Methode | `hasBadge` |
| `has_flag(flag: str) -> bool` | Methode | `hasFlag` |
| `has_visited(map_id: str) -> bool` | Methode | `hasVisited` |
| `mark_visited(map_id: str) -> None` | Methode | `markVisited` |
| `receive_pokemon(pokemon: Pokemon) -> ReceiveDestination` | Methode | `receivePokemon` |
| `set_flag(flag: str) -> None` | Methode | `setFlag` |
| `set_trainer_number(number: str) -> bool` | Methode | `setTrainerNumber` |
| `withdraw_from_pc(box: int, slot: int) -> bool` | Methode | `withdrawFromPc` |
| `facing: Direction` | Konstante | — |
| `location: Location` | Konstante | — |

## Npc

Ein aus den Daten gebauter Trainer: Klasse, Preisgeld, KI und Dialoge.

**C++-Klasse:** [`Npc`](reference/06-models.md#trainer-player-npc)

| Mitglied | Art | C++ |
|---|---|---|
| `active_per_side: int or None` | Property | `activePerSide` |
| `ai_id: str` | Property | `aiId` |
| `name_key: str` | Property | `nameKey` |
| `reward: int` | Property | `reward` |
| `trainer_class: str` | Property | `trainerClass` |
| `dialogue_key(line: str) -> str or None` | Methode | `dialogueKey` |

## Bag

Die Items nach Fach, mit den Stapelgrenzen aus der Konfiguration.

**C++-Klasse:** [`Bag`](reference/06-models.md#bag-pcstorage-daycare-pokedex)

| Mitglied | Art | C++ |
|---|---|---|
| `Bag(data: DataRepository, owner_id: str = '')` | Konstruktor | `Bag` |
| `empty: bool` | Property | `empty` |
| `add(item_id: str, quantity: int = 1) -> int` | Methode | `add` |
| `can_add(item_id: str, quantity: int = 1) -> bool` | Methode | `canAdd` |
| `count(item: str) -> int` | Methode | `count` |
| `entries() -> list[BagEntry]` | Methode | `entries` |
| `has(item: str) -> bool` | Methode | `has` |
| `pocket(category: ItemCategory) -> list[BagEntry]` | Methode | `pocket` |
| `remove(item_id: str, quantity: int = 1) -> bool` | Methode | `remove` |
| `owner_id: str` | Konstante | — |

## PcStorage

Die Boxen des PCs.

**C++-Klasse:** [`PcStorage`](reference/06-models.md#bag-pcstorage-daycare-pokedex)

| Mitglied | Art | C++ |
|---|---|---|
| `PcStorage(data: DataRepository, owner_id: str = '')` | Konstruktor | `PcStorage` |
| `box_count: int` | Property | `boxCount` |
| `box_size: int` | Property | `boxSize` |
| `count: int` | Property | `count` |
| `current_box: int` | Property (l/s) | `currentBox` |
| `is_full: bool` | Property | `isFull` |
| `owner_id: str` | Property | `ownerId` |
| `at(box: int, slot: int) -> Pokemon or None` | Methode | `at` |
| `count_in_box(box: int) -> int` | Methode | `countInBox` |
| `deposit(pokemon: Pokemon, box: int or None = None) -> PcLocation or None` | Methode | `deposit` |
| `deposit_at(pokemon: Pokemon, box: int, slot: int) -> bool` | Methode | `depositAt` |
| `withdraw(box: int, slot: int) -> Pokemon or None` | Methode | `withdraw` |

## DayCare

Die in der Pension abgegebenen Pokémon, die gegangenen Schritte und das Ei.

**C++-Klasse:** [`DayCare`](reference/06-models.md#bag-pcstorage-daycare-pokedex)

| Mitglied | Art | C++ |
|---|---|---|
| `capacity: int` | Property | `capacity` |
| `egg: Pokemon or None` | Property | `egg` |
| `empty: bool` | Property | `empty` |
| `full: bool` | Property | `full` |
| `has_egg: bool` | Property | `hasEgg` |
| `pokemon: list[Pokemon]` | Property | `pokemon` |
| `steps: int` | Property (l/s) | `steps` |
| `add(pokemon: Pokemon) -> None` | Methode | `add` |
| `set_egg(egg: Pokemon) -> None` | Methode | `setEgg` |
| `take(slot: int) -> Pokemon` | Methode | `take` |
| `take_egg() -> Pokemon` | Methode | `takeEgg` |

## Pokedex

Die gesehenen und gefangenen Arten.

**C++-Klasse:** [`Pokedex`](reference/06-models.md#bag-pcstorage-daycare-pokedex)

| Mitglied | Art | C++ |
|---|---|---|
| `Pokedex(data: DataRepository, owner_id: str = '')` | Konstruktor | `Pokedex` |
| `caught_count: int` | Property | `caughtCount` |
| `owner_id: str` | Property | `ownerId` |
| `seen_count: int` | Property | `seenCount` |
| `total_species: int` | Property | `totalSpecies` |
| `entries() -> list[DexEntry]` | Methode | `entries` |
| `mark_caught(species: str) -> bool` | Methode | `markCaught` |
| `mark_seen(species: str) -> bool` | Methode | `markSeen` |
| `status(species: str) -> DexStatus` | Methode | `status` |

## GameState

Ein laufendes Spiel: der Spieler plus Spielzeit, Uhr und Einstellungen. Das ist es, was gespeichert wird.

**C++-Klasse:** [`GameState`](reference/06-models.md#gamestate)

| Mitglied | Art | C++ |
|---|---|---|
| `GameState(player: Player, game_seconds: int = 0)` | Konstruktor | `GameState` |
| `game_seconds: int` | Property (l/s) | `gameSeconds` |
| `play_time_seconds: int` | Property | `playTimeSeconds` |
| `player: Player` | Property | `player` |
| `settings: dict[str, str]` | Property | `settings` |
| `add_play_time(seconds: int) -> None` | Methode | `addPlayTime` |
| `clear_setting(key: str) -> None` | Methode | `clearSetting` |
| `set_setting(key: str, value: str) -> None` | Methode | `setSetting` |
| `setting(key: str, fallback: str or None = None) -> str or None` | Methode | `setting` |

## Battle

Eine schreibgeschützte Ansicht des Kampfes, nur gültig innerhalb des Aufrufs des Controllers oder der KI, die sie erhalten hat.

**C++-Klasse:** `Battle`

| Mitglied | Art | C++ |
|---|---|---|
| `acting_slot: int` | Property | `actingSlot` |
| `active_per_side: int` | Property | `activePerSide` |
| `finished: bool` | Property | `finished` |
| `history: BattleHistory` | Property | `history` |
| `kind: BattleKind` | Property | `kind` |
| `log: list[BattleEvent]` | Property | `log` |
| `outcome: BattleOutcome` | Property | `outcome` |
| `pending_switch_slot: int or None` | Property | `pendingSwitchSlot` |
| `player: Player` | Property | `player` |
| `state: BattleState` | Property | `state` |
| `terrain: str` | Property | `terrain` |
| `terrain_turns_left: int` | Property | `terrainTurnsLeft` |
| `turn: int` | Property | `turn` |
| `weather: str` | Property | `weather` |
| `weather_turns_left: int` | Property | `weatherTurnsLeft` |
| `active(side: int, slot: int = 0) -> Pokemon` | Methode | `active` |
| `active_count(side: int) -> int` | Methode | `activeCount` |
| `active_index(side: int, slot: int = 0) -> int` | Methode | `activeIndex` |
| `first_able_index(side: int) -> int or None` | Methode | — |
| `is_active(side: int, index: int) -> bool` | Methode | `isActive` |
| `is_trapped(side: int, slot: int) -> bool` | Methode | `isTrapped` |
| `party(side: int) -> list[Pokemon]` | Methode | `party` |
| `screen_multiplier(side: int, physical: bool) -> float` | Methode | `screenMultiplier` |
| `screen_turns_left(side: int, physical: bool) -> int` | Methode | `screenTurnsLeft` |
| `stage(side: int, stat: StageStat, slot: int = 0) -> int` | Methode | `stage` |
| `uid_at(side: int, slot: int) -> int` | Methode | `uidAt` |

## BattleHistory

Das Protokoll der benutzten Attacken, der Wechsel und der Besiegten des Kampfes.

**C++-Klasse:** `BattleHistory`

| Mitglied | Art | C++ |
|---|---|---|
| `entries() -> list[HistoryEntry]` | Methode | `entries` |
| `last_move() -> HistoryEntry or None` | Methode | `lastMove` |
| `last_move_by(uid: int) -> HistoryEntry or None` | Methode | `lastMoveBy` |
| `moves_used_by(uid: int) -> int` | Methode | `movesUsedBy` |

## BattleSetup

Beschreibt einen Kampf: Baue ihn mit `against_wild` oder `against_trainer` und übergib ihn der Engine.

**C++-Klasse:** `BattleSetup`

| Mitglied | Art | C++ |
|---|---|---|
| `against_trainer(player: Player, npc: Npc, *, active_per_side: int or None = None, weather: str = '', terrain: str = '') -> BattleSetup` | statische Methode | `againstTrainer` |
| `against_wild(player: Player, wild: Pokemon or Sequence[Pokemon], *, active_per_side: int or None = None, weather: str = '', terrain: str = '') -> BattleSetup` | statische Methode | `againstWild` |

## BattleAction

Was ein Controller antwortet: kämpfen, wechseln, ein Item benutzen, einen Ball werfen, fliehen.

**C++-Klasse:** `BattleAction`

| Mitglied | Art | C++ |
|---|---|---|
| `index: int` | Property (l/s) | `index` |
| `slot: int` | Property (l/s) | `slot` |
| `at(side: int, slot: int) -> BattleAction` | Methode | `at` |
| `fight(move_slot: int) -> BattleAction` | statische Methode | `fight` |
| `from_slot(slot: int) -> BattleAction` | Methode | — |
| `run() -> BattleAction` | statische Methode | `run` |
| `switch_to(party_index: int) -> BattleAction` | statische Methode | `switchTo` |
| `throw_ball(item_id: str) -> BattleAction` | statische Methode | `throwBall` |
| `use_item(item_id: str, party_index: int) -> BattleAction` | statische Methode | `useItem` |
| `item_id: str` | Konstante | — |
| `target: BattlePosition or None` | Konstante | — |
| `type: BattleActionType` | Konstante | — |

## BattleEvent

Etwas, das im Kampf geschehen ist, mit benannten Parametern; `describe_battle_event` verwandelt es in Text.

**C++-Klasse:** `BattleEvent`

| Mitglied | Art | C++ |
|---|---|---|
| `BattleEvent(arg0: str)` | Konstruktor | `BattleEvent` |
| `key: str` | Property | `key` |
| `params: dict[str, int or str]` | Property | `params` |
| `has(name: str) -> bool` | Methode | `has` |
| `number(name: str) -> int` | Methode | `number` |
| `text(name: str) -> str` | Methode | `text` |
| `with_param(name: str, value: int) -> None` | Methode | — |
| `with_param(name: str, value: str) -> None` | Methode | — |

## BattlePosition

**C++-Klasse:** `BattlePosition`

| Mitglied | Art | C++ |
|---|---|---|
| `BattlePosition(side: int = 0, slot: int = 0)` | Konstruktor | `BattlePosition` |
| `side: int` | Property (l/s) | `side` |
| `slot: int` | Property (l/s) | `slot` |
| `__hash__: None` | Konstante | — |

## MoveSlot

**C++-Klasse:** `MoveSlot`

| Mitglied | Art | C++ |
|---|---|---|
| `MoveSlot(move_id: str, pp: int, max_pp: int, pp_ups: int = 0)` | Konstruktor | `MoveSlot` |
| `max_pp: int` | Property (l/s) | `maxPp` |
| `pp: int` | Property (l/s) | `pp` |
| `pp_ups: int` | Property (l/s) | `ppUps` |
| `move_id: str` | Konstante | — |

## PokemonState

**C++-Klasse:** `PokemonState`

| Mitglied | Art | C++ |
|---|---|---|
| `PokemonState()` | Konstruktor | `PokemonState` |
| `egg_steps: int` | Property (l/s) | `eggSteps` |
| `evs: Annotated[list[int], 'FixedSize(6)']` | Property (l/s) | `evs` |
| `experience: int or None` | Property (l/s) | `experience` |
| `friendship: int` | Property (l/s) | `friendship` |
| `hp: int or None` | Property (l/s) | `hp` |
| `ivs: Annotated[list[int], 'FixedSize(6)']` | Property (l/s) | `ivs` |
| `level: int` | Property (l/s) | `level` |
| `moves: list[MoveSlot]` | Property (l/s) | `moves` |
| `pending_moves: list[str]` | Property (l/s) | `pendingMoves` |
| `status_counter: int` | Property (l/s) | `statusCounter` |
| `ability_id: str` | Konstante | — |
| `gender: Gender or None` | Konstante | — |
| `held_item_id: str` | Konstante | — |
| `nature_id: str` | Konstante | — |
| `nickname: str` | Konstante | — |
| `original_trainer_id: str` | Konstante | — |
| `original_trainer_name: str` | Konstante | — |
| `original_trainer_number: str` | Konstante | — |
| `owner_id: str` | Konstante | — |
| `shiny: bool` | Konstante | — |
| `species_id: str` | Konstante | — |
| `status: Status` | Konstante | — |

## TransformState

**C++-Klasse:** `TransformState`

| Mitglied | Art | C++ |
|---|---|---|
| `ability_id: str` | Property | `abilityId` |
| `battle_form: bool` | Property | `battleForm` |
| `moves: list[MoveSlot]` | Property | `moves` |
| `species: SpeciesData` | Property | `species` |
| `stats: Annotated[list[int], 'FixedSize(6)']` | Property | `stats` |

## LevelUpResult

**C++-Klasse:** `LevelUpResult`

| Mitglied | Art | C++ |
|---|---|---|
| `learned_moves: list[str]` | Property | `learnedMoves` |
| `levels_gained: int` | Property | `levelsGained` |
| `new_level: int` | Property | `newLevel` |
| `pending_moves: list[str]` | Property | `pendingMoves` |

## PokemonSpec

**C++-Klasse:** `PokemonSpec`

| Mitglied | Art | C++ |
|---|---|---|
| `PokemonSpec()` | Konstruktor | `PokemonSpec` |
| `egg_steps: int` | Property (l/s) | `eggSteps` |
| `ivs: Annotated[list[int], 'FixedSize(6)'] or None` | Property (l/s) | `ivs` |
| `level: int` | Property (l/s) | `level` |
| `moves: list[str] or None` | Property (l/s) | `moves` |
| `ability_id: str or None` | Konstante | — |
| `gender: Gender or None` | Konstante | — |
| `held_item_id: str or None` | Konstante | — |
| `nature_id: str or None` | Konstante | — |
| `nickname: str or None` | Konstante | — |
| `original_trainer_id: str` | Konstante | — |
| `original_trainer_name: str` | Konstante | — |
| `original_trainer_number: str` | Konstante | — |
| `owner_id: str` | Konstante | — |
| `shiny: bool or None` | Konstante | — |
| `species_id: str` | Konstante | — |

## Position

**C++-Klasse:** `Position`

| Mitglied | Art | C++ |
|---|---|---|
| `Position()` | Konstruktor | `Position` |
| `x: int` | Property (l/s) | `x` |
| `y: int` | Property (l/s) | `y` |
| `step(direction: Direction) -> Position` | Methode | `step` |
| `__hash__: None` | Konstante | — |

## Location

**C++-Klasse:** `Location`

| Mitglied | Art | C++ |
|---|---|---|
| `Location()` | Konstruktor | `Location` |
| `in_building: bool` | Property | `inBuilding` |
| `__hash__: None` | Konstante | — |
| `building_id: str` | Konstante | — |
| `map_id: str` | Konstante | — |
| `position: Position` | Konstante | — |
| `return_map_id: str` | Konstante | — |
| `return_position: Position` | Konstante | — |

## TileChange

**C++-Klasse:** `TileChange`

| Mitglied | Art | C++ |
|---|---|---|
| `TileChange()` | Konstruktor | `TileChange` |
| `__hash__: None` | Konstante | — |
| `map_id: str` | Konstante | — |
| `position: Position` | Konstante | — |
| `tile_id: str` | Konstante | — |

## BagEntry

**C++-Klasse:** `BagEntry`

| Mitglied | Art | C++ |
|---|---|---|
| `BagEntry()` | Konstruktor | `BagEntry` |
| `quantity: int` | Property (l/s) | `quantity` |
| `item_id: str` | Konstante | — |

## TypeChart

Die Tabelle der Effektivitäten der Typen.

**C++-Klasse:** `TypeChart`

| Mitglied | Art | C++ |
|---|---|---|
| `TypeChart(ids: Sequence[str])` | Konstruktor | `TypeChart` |
| `ids: list[str]` | Property | `ids` |
| `__len__() -> int` | Methode | — |
| `effectiveness(a: int, d: int) -> float` | Methode | `effectiveness` |
| `effectiveness(a: str, d: str) -> float` | Methode | `effectiveness` |
| `id(type_index: int) -> str` | Methode | `id` |
| `index_of(id: str) -> int or None` | Methode | `indexOf` |
| `set_effectiveness(attacker: int, defender: int, multiplier: float) -> None` | Methode | `setEffectiveness` |

## GrowthRate

Eine Erfahrungskurve.

**C++-Klasse:** `GrowthRate`

| Mitglied | Art | C++ |
|---|---|---|
| `GrowthRate(id: str, exp_by_level: Sequence[int])` | Konstruktor | `GrowthRate` |
| `id: str` | Property | `id` |
| `max_level: int` | Property | `maxLevel` |
| `exp_for_level(level: int) -> int` | Methode | `expForLevel` |
| `level_for_exp(total_exp: int) -> int` | Methode | `levelForExp` |
