# API Python : modèles

retour au [guide Python](01-python.md)

<!-- Généré par scripts/build_python_api.py à partir de porting/Python/pokelib/_native.pyi. Ne pas modifier à la main. -->

Les modèles : Pokémon, dresseurs, conteneurs, la vue du combat et les types valeur que tu construis et fais circuler.

**Comment lire les tableaux.** Les types sont des types Python ; `X or None` signifie la valeur ou `None`. Les paramètres peuvent se passer par nom avec les noms indiqués. Les membres `propriété` se lisent sans parenthèses ; `propriété (l/é)` peuvent être assignés. Les listes et structures renvoyées par les propriétés sont des copies.

## Pokemon

Un Pokémon : statistiques, capacités, statut, expérience, amitié, évolutions. Les getters sont des propriétés.

**Classe C++:** [`Pokemon`](reference/06-models.md#pokemon)

| Membre | Type | C++ |
|---|---|---|
| `ability_id: str` | propriété | `abilityId` |
| `base_species: SpeciesData` | propriété | `baseSpecies` |
| `egg_steps: int` | propriété | `eggSteps` |
| `evs: Annotated[list[int], 'FixedSize(6)']` | propriété | `evs` |
| `experience: int` | propriété | `experience` |
| `experience_for_next_level: int` | propriété | `experienceForNextLevel` |
| `friendship: int` | propriété | `friendship` |
| `gender: Gender` | propriété | `gender` |
| `held_item_id: str` | propriété | `heldItemId` |
| `hp: int` | propriété | `hp` |
| `is_battle_form: bool` | propriété | `isBattleForm` |
| `is_egg: bool` | propriété | `isEgg` |
| `is_fainted: bool` | propriété | `isFainted` |
| `is_transformed: bool` | propriété | `isTransformed` |
| `ivs: Annotated[list[int], 'FixedSize(6)']` | propriété | `ivs` |
| `level: int` | propriété | `level` |
| `max_hp: int` | propriété | `maxHp` |
| `max_level: int` | propriété | `maxLevel` |
| `moves: list[MoveSlot]` | propriété | `moves` |
| `nature: Nature` | propriété | `nature` |
| `nickname: str` | propriété | `nickname` |
| `original_trainer_id: str` | propriété | `originalTrainerId` |
| `original_trainer_name: str` | propriété | `originalTrainerName` |
| `original_trainer_number: str` | propriété | `originalTrainerNumber` |
| `owner_id: str` | propriété | `ownerId` |
| `pending_moves: list[str]` | propriété | `pendingMoves` |
| `shiny: bool` | propriété | `shiny` |
| `species: SpeciesData` | propriété | `species` |
| `stats: Annotated[list[int], 'FixedSize(6)']` | propriété | `stats` |
| `status: Status` | propriété | `status` |
| `status_counter: int` | propriété | `statusCounter` |
| `total_evs: int` | propriété | `totalEvs` |
| `transform_state: TransformState or None` | propriété | `transformState` |
| `add_ev(stat: Stat, amount: int) -> int` | méthode | `addEv` |
| `assume_form(form: SpeciesData) -> None` | méthode | `assumeForm` |
| `can_forget_move(slot: int) -> bool` | méthode | `canForgetMove` |
| `can_have_status(status: Status) -> bool` | méthode | `canHaveStatus` |
| `can_learn_by_machine(move: str) -> bool` | méthode | `canLearnByMachine` |
| `change_friendship(delta: int) -> None` | méthode | `changeFriendship` |
| `clear_status() -> None` | méthode | `clearStatus` |
| `copy() -> Pokemon` | méthode | — |
| `discard_pending_move(move: str) -> None` | méthode | `discardPendingMove` |
| `ev(stat: Stat) -> int` | méthode | `ev` |
| `evolve_to(species: str) -> None` | méthode | `evolveTo` |
| `friendship_evolution(period: str) -> str or None` | méthode | `friendshipEvolution` |
| `gain_experience(amount: int) -> LevelUpResult` | méthode | `gainExperience` |
| `has_free_move_slot() -> bool` | méthode | `hasFreeMoveSlot` |
| `heal(amount: int) -> int` | méthode | `heal` |
| `item_evolution(item: str) -> str or None` | méthode | `itemEvolution` |
| `knows_move(move: str) -> bool` | méthode | `knowsMove` |
| `learn_move(move: str) -> bool` | méthode | `learnMove` |
| `learn_pending_move(move: str, slot: int) -> None` | méthode | `learnPendingMove` |
| `level_evolution() -> str or None` | méthode | `levelEvolution` |
| `override_move(slot: int, move: str, pp: int) -> None` | méthode | `overrideMove` |
| `raise_max_pp(slot: int, max_ups: int, percent: int) -> bool` | méthode | `raiseMaxPp` |
| `relearnable_moves() -> list[str]` | méthode | `relearnableMoves` |
| `replace_move(slot: int, move: str) -> None` | méthode | `replaceMove` |
| `restore_fully() -> None` | méthode | `restoreFully` |
| `restore_pp(slot: int, amount: int) -> int` | méthode | `restorePp` |
| `revert_transform() -> None` | méthode | `revertTransform` |
| `revive(hp: int) -> None` | méthode | `revive` |
| `set_held_item(item: str) -> None` | méthode | `setHeldItem` |
| `set_nickname(name: str) -> None` | méthode | `setNickname` |
| `set_original_trainer(name: str, number: str) -> None` | méthode | `setOriginalTrainer` |
| `set_owner(id: str) -> None` | méthode | `setOwner` |
| `set_status(status: Status, counter: int = 0) -> bool` | méthode | `setStatus` |
| `set_status_counter(counter: int) -> None` | méthode | `setStatusCounter` |
| `snapshot() -> PokemonState` | méthode | `snapshot` |
| `stat(stat: Stat) -> int` | méthode | `stat` |
| `step_egg(steps: int) -> bool` | méthode | `stepEgg` |
| `take_damage(amount: int) -> int` | méthode | `takeDamage` |
| `trade_evolution() -> str or None` | méthode | `tradeEvolution` |
| `transform_into(target: Pokemon, pp: int) -> None` | méthode | `transformInto` |
| `use_pp(slot: int) -> bool` | méthode | `usePp` |

## Trainer

Ce que joueurs et PNJ ont en commun : sac, argent et équipe.

**Classe C++:** [`Trainer`](reference/06-models.md#trainer-player-npc)

| Membre | Type | C++ |
|---|---|---|
| `able_count: int` | propriété | `ableCount` |
| `bag: Bag` | propriété | `bag` |
| `has_able_pokemon: bool` | propriété | `hasAblePokemon` |
| `id: str` | propriété | `id` |
| `money: int` | propriété | `money` |
| `party: list[Pokemon]` | propriété | `party` |
| `party_full: bool` | propriété | `partyFull` |
| `add_money(amount: int) -> None` | méthode | `addMoney` |
| `add_to_party(pokemon: Pokemon) -> bool` | méthode | `addToParty` |
| `first_able_index() -> int or None` | méthode | `firstAbleIndex` |
| `heal_all() -> None` | méthode | `healAll` |
| `party_member(index: int) -> Pokemon` | méthode | `partyMember` |
| `remove_from_party(index: int) -> Pokemon` | méthode | `removeFromParty` |
| `spend_money(amount: int) -> bool` | méthode | `spendMoney` |
| `swap_party(first: int, second: int) -> None` | méthode | `swapParty` |
| `gender: Gender` | constante | — |

## Player

Le joueur : un `Trainer` plus Pokédex, PC, pension, badges, position, drapeaux.

**Classe C++:** [`Player`](reference/06-models.md#trainer-player-npc)

| Membre | Type | C++ |
|---|---|---|
| `badges: set[str]` | propriété | `badges` |
| `day_care: DayCare` | propriété | `dayCare` |
| `flags: set[str]` | propriété | `flags` |
| `front: Position` | propriété | `front` |
| `last_center: Location or None` | propriété (l/é) | `lastCenter` |
| `name: str` | propriété | `name` |
| `obedience_level: int` | propriété (l/é) | `obedienceLevel` |
| `pc: PcStorage` | propriété | `pc` |
| `pc_items: Bag` | propriété | `pcItems` |
| `pokedex: Pokedex` | propriété | `pokedex` |
| `repel_steps: int` | propriété (l/é) | `repelSteps` |
| `tile_changes: list[TileChange]` | propriété | `tileChanges` |
| `trainer_number: str` | propriété | `trainerNumber` |
| `visited_maps: set[str]` | propriété | `visitedMaps` |
| `add_badge(badge_id: str) -> None` | méthode | `addBadge` |
| `change_tile(change: TileChange) -> None` | méthode | `changeTile` |
| `clear_flag(flag: str) -> None` | méthode | `clearFlag` |
| `deposit_to_pc(party_index: int) -> bool` | méthode | `depositToPc` |
| `has_badge(badge_id: str) -> bool` | méthode | `hasBadge` |
| `has_flag(flag: str) -> bool` | méthode | `hasFlag` |
| `has_visited(map_id: str) -> bool` | méthode | `hasVisited` |
| `mark_visited(map_id: str) -> None` | méthode | `markVisited` |
| `receive_pokemon(pokemon: Pokemon) -> ReceiveDestination` | méthode | `receivePokemon` |
| `set_flag(flag: str) -> None` | méthode | `setFlag` |
| `set_trainer_number(number: str) -> bool` | méthode | `setTrainerNumber` |
| `withdraw_from_pc(box: int, slot: int) -> bool` | méthode | `withdrawFromPc` |
| `facing: Direction` | constante | — |
| `location: Location` | constante | — |

## Npc

Un dresseur construit à partir des données : classe, récompense, IA et dialogues.

**Classe C++:** [`Npc`](reference/06-models.md#trainer-player-npc)

| Membre | Type | C++ |
|---|---|---|
| `active_per_side: int or None` | propriété | `activePerSide` |
| `ai_id: str` | propriété | `aiId` |
| `name_key: str` | propriété | `nameKey` |
| `reward: int` | propriété | `reward` |
| `trainer_class: str` | propriété | `trainerClass` |
| `dialogue_key(line: str) -> str or None` | méthode | `dialogueKey` |

## Bag

Les objets par poche, avec les limites de pile de la configuration.

**Classe C++:** [`Bag`](reference/06-models.md#bag-pcstorage-daycare-pokedex)

| Membre | Type | C++ |
|---|---|---|
| `Bag(data: DataRepository, owner_id: str = '')` | constructeur | `Bag` |
| `empty: bool` | propriété | `empty` |
| `add(item_id: str, quantity: int = 1) -> int` | méthode | `add` |
| `can_add(item_id: str, quantity: int = 1) -> bool` | méthode | `canAdd` |
| `count(item: str) -> int` | méthode | `count` |
| `entries() -> list[BagEntry]` | méthode | `entries` |
| `has(item: str) -> bool` | méthode | `has` |
| `pocket(category: ItemCategory) -> list[BagEntry]` | méthode | `pocket` |
| `remove(item_id: str, quantity: int = 1) -> bool` | méthode | `remove` |
| `owner_id: str` | constante | — |

## PcStorage

Les boîtes du PC.

**Classe C++:** [`PcStorage`](reference/06-models.md#bag-pcstorage-daycare-pokedex)

| Membre | Type | C++ |
|---|---|---|
| `PcStorage(data: DataRepository, owner_id: str = '')` | constructeur | `PcStorage` |
| `box_count: int` | propriété | `boxCount` |
| `box_size: int` | propriété | `boxSize` |
| `count: int` | propriété | `count` |
| `current_box: int` | propriété (l/é) | `currentBox` |
| `is_full: bool` | propriété | `isFull` |
| `owner_id: str` | propriété | `ownerId` |
| `at(box: int, slot: int) -> Pokemon or None` | méthode | `at` |
| `count_in_box(box: int) -> int` | méthode | `countInBox` |
| `deposit(pokemon: Pokemon, box: int or None = None) -> PcLocation or None` | méthode | `deposit` |
| `deposit_at(pokemon: Pokemon, box: int, slot: int) -> bool` | méthode | `depositAt` |
| `withdraw(box: int, slot: int) -> Pokemon or None` | méthode | `withdraw` |

## DayCare

Les Pokémon laissés à la pension, les pas faits et l'œuf.

**Classe C++:** [`DayCare`](reference/06-models.md#bag-pcstorage-daycare-pokedex)

| Membre | Type | C++ |
|---|---|---|
| `capacity: int` | propriété | `capacity` |
| `egg: Pokemon or None` | propriété | `egg` |
| `empty: bool` | propriété | `empty` |
| `full: bool` | propriété | `full` |
| `has_egg: bool` | propriété | `hasEgg` |
| `pokemon: list[Pokemon]` | propriété | `pokemon` |
| `steps: int` | propriété (l/é) | `steps` |
| `add(pokemon: Pokemon) -> None` | méthode | `add` |
| `set_egg(egg: Pokemon) -> None` | méthode | `setEgg` |
| `take(slot: int) -> Pokemon` | méthode | `take` |
| `take_egg() -> Pokemon` | méthode | `takeEgg` |

## Pokedex

Les espèces vues et capturées.

**Classe C++:** [`Pokedex`](reference/06-models.md#bag-pcstorage-daycare-pokedex)

| Membre | Type | C++ |
|---|---|---|
| `Pokedex(data: DataRepository, owner_id: str = '')` | constructeur | `Pokedex` |
| `caught_count: int` | propriété | `caughtCount` |
| `owner_id: str` | propriété | `ownerId` |
| `seen_count: int` | propriété | `seenCount` |
| `total_species: int` | propriété | `totalSpecies` |
| `entries() -> list[DexEntry]` | méthode | `entries` |
| `mark_caught(species: str) -> bool` | méthode | `markCaught` |
| `mark_seen(species: str) -> bool` | méthode | `markSeen` |
| `status(species: str) -> DexStatus` | méthode | `status` |

## GameState

Une partie en cours : le joueur plus temps de jeu, horloge et réglages. C'est ce qu'on sauvegarde.

**Classe C++:** [`GameState`](reference/06-models.md#gamestate)

| Membre | Type | C++ |
|---|---|---|
| `GameState(player: Player, game_seconds: int = 0)` | constructeur | `GameState` |
| `game_seconds: int` | propriété (l/é) | `gameSeconds` |
| `play_time_seconds: int` | propriété | `playTimeSeconds` |
| `player: Player` | propriété | `player` |
| `settings: dict[str, str]` | propriété | `settings` |
| `add_play_time(seconds: int) -> None` | méthode | `addPlayTime` |
| `clear_setting(key: str) -> None` | méthode | `clearSetting` |
| `set_setting(key: str, value: str) -> None` | méthode | `setSetting` |
| `setting(key: str, fallback: str or None = None) -> str or None` | méthode | `setting` |

## Battle

Une vue en lecture seule du combat, valable seulement dans l'appel du controller ou de l'IA qui l'a reçue.

**Classe C++:** `Battle`

| Membre | Type | C++ |
|---|---|---|
| `acting_slot: int` | propriété | `actingSlot` |
| `active_per_side: int` | propriété | `activePerSide` |
| `finished: bool` | propriété | `finished` |
| `history: BattleHistory` | propriété | `history` |
| `kind: BattleKind` | propriété | `kind` |
| `log: list[BattleEvent]` | propriété | `log` |
| `outcome: BattleOutcome` | propriété | `outcome` |
| `pending_switch_slot: int or None` | propriété | `pendingSwitchSlot` |
| `player: Player` | propriété | `player` |
| `state: BattleState` | propriété | `state` |
| `terrain: str` | propriété | `terrain` |
| `terrain_turns_left: int` | propriété | `terrainTurnsLeft` |
| `turn: int` | propriété | `turn` |
| `weather: str` | propriété | `weather` |
| `weather_turns_left: int` | propriété | `weatherTurnsLeft` |
| `active(side: int, slot: int = 0) -> Pokemon` | méthode | `active` |
| `active_count(side: int) -> int` | méthode | `activeCount` |
| `active_index(side: int, slot: int = 0) -> int` | méthode | `activeIndex` |
| `first_able_index(side: int) -> int or None` | méthode | — |
| `is_active(side: int, index: int) -> bool` | méthode | `isActive` |
| `is_trapped(side: int, slot: int) -> bool` | méthode | `isTrapped` |
| `party(side: int) -> list[Pokemon]` | méthode | `party` |
| `screen_multiplier(side: int, physical: bool) -> float` | méthode | `screenMultiplier` |
| `screen_turns_left(side: int, physical: bool) -> int` | méthode | `screenTurnsLeft` |
| `stage(side: int, stat: StageStat, slot: int = 0) -> int` | méthode | `stage` |
| `uid_at(side: int, slot: int) -> int` | méthode | `uidAt` |

## BattleHistory

Le registre des capacités utilisées, des changements et des K.O. du combat.

**Classe C++:** `BattleHistory`

| Membre | Type | C++ |
|---|---|---|
| `entries() -> list[HistoryEntry]` | méthode | `entries` |
| `last_move() -> HistoryEntry or None` | méthode | `lastMove` |
| `last_move_by(uid: int) -> HistoryEntry or None` | méthode | `lastMoveBy` |
| `moves_used_by(uid: int) -> int` | méthode | `movesUsedBy` |

## BattleSetup

Décrit un combat : construis-le avec `against_wild` ou `against_trainer` et passe-le au moteur.

**Classe C++:** `BattleSetup`

| Membre | Type | C++ |
|---|---|---|
| `against_trainer(player: Player, npc: Npc, *, active_per_side: int or None = None, weather: str = '', terrain: str = '') -> BattleSetup` | méthode statique | `againstTrainer` |
| `against_wild(player: Player, wild: Pokemon or Sequence[Pokemon], *, active_per_side: int or None = None, weather: str = '', terrain: str = '') -> BattleSetup` | méthode statique | `againstWild` |

## BattleAction

Ce que répond un controller : combattre, changer, utiliser un objet, lancer une ball, fuir.

**Classe C++:** `BattleAction`

| Membre | Type | C++ |
|---|---|---|
| `index: int` | propriété (l/é) | `index` |
| `slot: int` | propriété (l/é) | `slot` |
| `at(side: int, slot: int) -> BattleAction` | méthode | `at` |
| `fight(move_slot: int) -> BattleAction` | méthode statique | `fight` |
| `from_slot(slot: int) -> BattleAction` | méthode | — |
| `run() -> BattleAction` | méthode statique | `run` |
| `switch_to(party_index: int) -> BattleAction` | méthode statique | `switchTo` |
| `throw_ball(item_id: str) -> BattleAction` | méthode statique | `throwBall` |
| `use_item(item_id: str, party_index: int) -> BattleAction` | méthode statique | `useItem` |
| `item_id: str` | constante | — |
| `target: BattlePosition or None` | constante | — |
| `type: BattleActionType` | constante | — |

## BattleEvent

Quelque chose arrivé en combat, avec des paramètres nommés ; `describe_battle_event` le transforme en texte.

**Classe C++:** `BattleEvent`

| Membre | Type | C++ |
|---|---|---|
| `BattleEvent(arg0: str)` | constructeur | `BattleEvent` |
| `key: str` | propriété | `key` |
| `params: dict[str, int or str]` | propriété | `params` |
| `has(name: str) -> bool` | méthode | `has` |
| `number(name: str) -> int` | méthode | `number` |
| `text(name: str) -> str` | méthode | `text` |
| `with_param(name: str, value: int) -> None` | méthode | — |
| `with_param(name: str, value: str) -> None` | méthode | — |

## BattlePosition

**Classe C++:** `BattlePosition`

| Membre | Type | C++ |
|---|---|---|
| `BattlePosition(side: int = 0, slot: int = 0)` | constructeur | `BattlePosition` |
| `side: int` | propriété (l/é) | `side` |
| `slot: int` | propriété (l/é) | `slot` |
| `__hash__: None` | constante | — |

## MoveSlot

**Classe C++:** `MoveSlot`

| Membre | Type | C++ |
|---|---|---|
| `MoveSlot(move_id: str, pp: int, max_pp: int, pp_ups: int = 0)` | constructeur | `MoveSlot` |
| `max_pp: int` | propriété (l/é) | `maxPp` |
| `pp: int` | propriété (l/é) | `pp` |
| `pp_ups: int` | propriété (l/é) | `ppUps` |
| `move_id: str` | constante | — |

## PokemonState

**Classe C++:** `PokemonState`

| Membre | Type | C++ |
|---|---|---|
| `PokemonState()` | constructeur | `PokemonState` |
| `egg_steps: int` | propriété (l/é) | `eggSteps` |
| `evs: Annotated[list[int], 'FixedSize(6)']` | propriété (l/é) | `evs` |
| `experience: int or None` | propriété (l/é) | `experience` |
| `friendship: int` | propriété (l/é) | `friendship` |
| `hp: int or None` | propriété (l/é) | `hp` |
| `ivs: Annotated[list[int], 'FixedSize(6)']` | propriété (l/é) | `ivs` |
| `level: int` | propriété (l/é) | `level` |
| `moves: list[MoveSlot]` | propriété (l/é) | `moves` |
| `pending_moves: list[str]` | propriété (l/é) | `pendingMoves` |
| `status_counter: int` | propriété (l/é) | `statusCounter` |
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

| Membre | Type | C++ |
|---|---|---|
| `ability_id: str` | propriété | `abilityId` |
| `battle_form: bool` | propriété | `battleForm` |
| `moves: list[MoveSlot]` | propriété | `moves` |
| `species: SpeciesData` | propriété | `species` |
| `stats: Annotated[list[int], 'FixedSize(6)']` | propriété | `stats` |

## LevelUpResult

**Classe C++:** `LevelUpResult`

| Membre | Type | C++ |
|---|---|---|
| `learned_moves: list[str]` | propriété | `learnedMoves` |
| `levels_gained: int` | propriété | `levelsGained` |
| `new_level: int` | propriété | `newLevel` |
| `pending_moves: list[str]` | propriété | `pendingMoves` |

## PokemonSpec

**Classe C++:** `PokemonSpec`

| Membre | Type | C++ |
|---|---|---|
| `PokemonSpec()` | constructeur | `PokemonSpec` |
| `egg_steps: int` | propriété (l/é) | `eggSteps` |
| `ivs: Annotated[list[int], 'FixedSize(6)'] or None` | propriété (l/é) | `ivs` |
| `level: int` | propriété (l/é) | `level` |
| `moves: list[str] or None` | propriété (l/é) | `moves` |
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

| Membre | Type | C++ |
|---|---|---|
| `Position()` | constructeur | `Position` |
| `x: int` | propriété (l/é) | `x` |
| `y: int` | propriété (l/é) | `y` |
| `step(direction: Direction) -> Position` | méthode | `step` |
| `__hash__: None` | constante | — |

## Location

**Classe C++:** `Location`

| Membre | Type | C++ |
|---|---|---|
| `Location()` | constructeur | `Location` |
| `in_building: bool` | propriété | `inBuilding` |
| `__hash__: None` | constante | — |
| `building_id: str` | constante | — |
| `map_id: str` | constante | — |
| `position: Position` | constante | — |
| `return_map_id: str` | constante | — |
| `return_position: Position` | constante | — |

## TileChange

**Classe C++:** `TileChange`

| Membre | Type | C++ |
|---|---|---|
| `TileChange()` | constructeur | `TileChange` |
| `__hash__: None` | constante | — |
| `map_id: str` | constante | — |
| `position: Position` | constante | — |
| `tile_id: str` | constante | — |

## BagEntry

**Classe C++:** `BagEntry`

| Membre | Type | C++ |
|---|---|---|
| `BagEntry()` | constructeur | `BagEntry` |
| `quantity: int` | propriété (l/é) | `quantity` |
| `item_id: str` | constante | — |

## TypeChart

Le tableau des efficacités des types.

**Classe C++:** `TypeChart`

| Membre | Type | C++ |
|---|---|---|
| `TypeChart(ids: Sequence[str])` | constructeur | `TypeChart` |
| `ids: list[str]` | propriété | `ids` |
| `__len__() -> int` | méthode | — |
| `effectiveness(a: int, d: int) -> float` | méthode | `effectiveness` |
| `effectiveness(a: str, d: str) -> float` | méthode | `effectiveness` |
| `id(type_index: int) -> str` | méthode | `id` |
| `index_of(id: str) -> int or None` | méthode | `indexOf` |
| `set_effectiveness(attacker: int, defender: int, multiplier: float) -> None` | méthode | `setEffectiveness` |

## GrowthRate

Une courbe d'expérience.

**Classe C++:** `GrowthRate`

| Membre | Type | C++ |
|---|---|---|
| `GrowthRate(id: str, exp_by_level: Sequence[int])` | constructeur | `GrowthRate` |
| `id: str` | propriété | `id` |
| `max_level: int` | propriété | `maxLevel` |
| `exp_for_level(level: int) -> int` | méthode | `expForLevel` |
| `level_for_exp(total_exp: int) -> int` | méthode | `levelForExp` |
