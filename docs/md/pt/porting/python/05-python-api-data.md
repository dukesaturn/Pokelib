# API Python: dados, valores e enums

voltar ao [guia Python](01-python.md)

<!-- Gerado por scripts/build_python_api.py a partir de porting/Python/pokelib/_native.pyi. Não edite à mão. -->

Os dados somente leitura (espécies, golpes, itens, mapas, configuração), as estruturas de resultado que os serviços retornam, os enums e as funções livres.

**Como ler as tabelas.** Os tipos são tipos do Python; `X or None` significa o valor ou `None`. Os parâmetros podem ser passados por nome, com os nomes indicados. Os membros `propriedade` são lidos sem parênteses; `propriedade (l/e)` podem ser atribuídos. As listas e estruturas retornadas pelas propriedades são cópias.

## Estruturas de dados (somente leitura)

### AbilityData

**Classe C++:** `AbilityData`

| Membro | Tipo | C++ |
|---|---|---|
| `effects: list[TypeImmunityAbility or LowHpBoostAbility or ContactStatusAbility or StatusImmunityAbility or EncounterRateAbility or EntryStatStageAbility or ReflectStatusAbility]` | propriedade | `effects` |
| `id: str` | propriedade | `id` |

### AddEvEffect

**Classe C++:** `AddEvEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `amount: int` | propriedade | `amount` |
| `limit: int` | propriedade | `limit` |
| `stat: Stat` | propriedade | `stat` |

### BattleConfig

**Classe C++:** `BattleConfig`

| Membro | Tipo | C++ |
|---|---|---|
| `active_per_side: int` | propriedade | `activePerSide` |
| `ai_heal_below_percent: int` | propriedade | `aiHealBelowPercent` |
| `ai_switch_chance_percent: int` | propriedade | `aiSwitchChancePercent` |
| `ai_switch_threat_multiplier: float` | propriedade | `aiSwitchThreatMultiplier` |
| `bad_poison_damage_denominator: int` | propriedade | `badPoisonDamageDenominator` |
| `burn_attack_multiplier: float` | propriedade | `burnAttackMultiplier` |
| `burn_damage_denominator: int` | propriedade | `burnDamageDenominator` |
| `catch_guaranteed_above: int` | propriedade | `catchGuaranteedAbove` |
| `catch_other_status_bonus: float` | propriedade | `catchOtherStatusBonus` |
| `catch_roll_range: int` | propriedade | `catchRollRange` |
| `catch_shake_denominator: float` | propriedade | `catchShakeDenominator` |
| `catch_shake_numerator: float` | propriedade | `catchShakeNumerator` |
| `catch_shakes: int` | propriedade | `catchShakes` |
| `catch_sleep_freeze_bonus: float` | propriedade | `catchSleepFreezeBonus` |
| `confusion_max_turns: int` | propriedade | `confusionMaxTurns` |
| `confusion_min_turns: int` | propriedade | `confusionMinTurns` |
| `confusion_self_hit_percent: int` | propriedade | `confusionSelfHitPercent` |
| `confusion_self_hit_power: int` | propriedade | `confusionSelfHitPower` |
| `critical_multiplier: float` | propriedade | `criticalMultiplier` |
| `critical_stage_denominators: list[int]` | propriedade | `criticalStageDenominators` |
| `custom_statuses: list[str]` | propriedade | `customStatuses` |
| `escape_attempt_bonus: int` | propriedade | `escapeAttemptBonus` |
| `escape_roll_range: int` | propriedade | `escapeRollRange` |
| `escape_speed_factor: int` | propriedade | `escapeSpeedFactor` |
| `experience_divisor: int` | propriedade | `experienceDivisor` |
| `grounded_except_type: str` | propriedade | `groundedExceptType` |
| `infatuation_immobilize_percent: int` | propriedade | `infatuationImmobilizePercent` |
| `paralysis_full_paralysis_percent: int` | propriedade | `paralysisFullParalysisPercent` |
| `poison_damage_denominator: int` | propriedade | `poisonDamageDenominator` |
| `random_damage_max_percent: int` | propriedade | `randomDamageMaxPercent` |
| `random_damage_min_percent: int` | propriedade | `randomDamageMinPercent` |
| `sleep_max_turns: int` | propriedade | `sleepMaxTurns` |
| `sleep_min_turns: int` | propriedade | `sleepMinTurns` |
| `spread_damage_multiplier: float` | propriedade | `spreadDamageMultiplier` |
| `stab_multiplier: float` | propriedade | `stabMultiplier` |
| `stat_stage_limit: int` | propriedade | `statStageLimit` |
| `status_immune_types: dict[Status, list[int]]` | propriedade | `statusImmuneTypes` |
| `struggle_move: str` | propriedade | `struggleMove` |
| `terrains: list[TerrainData]` | propriedade | `terrains` |
| `thaw_percent: int` | propriedade | `thawPercent` |
| `trainer_experience_percent: int` | propriedade | `trainerExperiencePercent` |
| `trap_damage_denominator: int` | propriedade | `trapDamageDenominator` |
| `weathers: list[WeatherData]` | propriedade | `weathers` |
| `find_status(id: str) -> Status or None` | método | `findStatus` |
| `find_terrain(id: str) -> TerrainData or None` | método | `findTerrain` |
| `find_weather(id: str) -> WeatherData or None` | método | `findWeather` |

### BattleForm

**Classe C++:** `BattleForm`

| Membro | Tipo | C++ |
|---|---|---|
| `hp_below_percent: int` | propriedade | `hpBelowPercent` |
| `item_id: str` | propriedade | `itemId` |
| `species_id: str` | propriedade | `speciesId` |
| `trigger: FormTrigger` | propriedade | `trigger` |
| `weather_id: str` | propriedade | `weatherId` |

### BuildingData

**Classe C++:** `BuildingData`

| Membro | Tipo | C++ |
|---|---|---|
| `door: Position` | propriedade | `door` |
| `facade: list[str]` | propriedade | `facade` |
| `has_interior: bool` | propriedade | `hasInterior` |
| `height: int` | propriedade | `height` |
| `id: str` | propriedade | `id` |
| `interior_entry: Position` | propriedade | `interiorEntry` |
| `interior_map: str` | propriedade | `interiorMap` |
| `kind: str` | propriedade | `kind` |
| `name_key: str` | propriedade | `nameKey` |
| `services: list[BuildingService]` | propriedade | `services` |
| `shop_id: str` | propriedade | `shopId` |
| `width: int` | propriedade | `width` |
| `has_service(service: BuildingService) -> bool` | método | `hasService` |

### BuildingPlacement

**Classe C++:** `BuildingPlacement`

| Membro | Tipo | C++ |
|---|---|---|
| `building_id: str` | propriedade | `buildingId` |
| `conditions: list[str]` | propriedade | `conditions` |
| `door: Position` | propriedade | `door` |
| `height: int` | propriedade | `height` |
| `origin: Position` | propriedade | `origin` |
| `width: int` | propriedade | `width` |
| `covers(position: Position) -> bool` | método | `covers` |

### CallMoveEffect

**Classe C++:** `CallMoveEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `from_target: bool` | propriedade | `fromTarget` |

### CatchEffect

**Classe C++:** `CatchEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `guaranteed: bool` | propriedade | `guaranteed` |
| `multiplier: float` | propriedade | `multiplier` |

### ChargeEffect

**Classe C++:** `ChargeEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `skip_weather: str` | propriedade | `skipWeather` |

### ClockConfig

**Classe C++:** `ClockConfig`

| Membro | Tipo | C++ |
|---|---|---|
| `game_seconds_per_second: int` | propriedade | `gameSecondsPerSecond` |
| `start_hour: int` | propriedade | `startHour` |

### ContactStatusAbility

**Classe C++:** `ContactStatusAbility`

| Membro | Tipo | C++ |
|---|---|---|
| `chance_percent: int` | propriedade | `chancePercent` |
| `status: Status` | propriedade | `status` |

### CopyMoveEffect

**Classe C++:** `CopyMoveEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `pp: int` | propriedade | `pp` |

### CriticalStageEffect

**Classe C++:** `CriticalStageEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `stage: int` | propriedade | `stage` |

### CureStatusEffect

**Classe C++:** `CureStatusEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `status: Status or None` | propriedade | `status` |

### DefeatRule

**Classe C++:** `DefeatRule`

| Membro | Tipo | C++ |
|---|---|---|
| `building_id: str` | propriedade | `buildingId` |
| `money_loss_max: int` | propriedade | `moneyLossMax` |
| `money_loss_percent: int` | propriedade | `moneyLossPercent` |
| `return_to: DefeatReturn` | propriedade | `returnTo` |

### DrainEffect

**Classe C++:** `DrainEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `percent_of_damage: int` | propriedade | `percentOfDamage` |

### EncounterGroupOption

**Classe C++:** `EncounterGroupOption`

| Membro | Tipo | C++ |
|---|---|---|
| `size: int` | propriedade | `size` |
| `weight: int` | propriedade | `weight` |

### EncounterRateAbility

**Classe C++:** `EncounterRateAbility`

| Membro | Tipo | C++ |
|---|---|---|
| `percent: int` | propriedade | `percent` |

### EntryStatStageAbility

**Classe C++:** `EntryStatStageAbility`

| Membro | Tipo | C++ |
|---|---|---|
| `stages: int` | propriedade | `stages` |
| `stat: StageStat` | propriedade | `stat` |

### EventPlacement

**Classe C++:** `EventPlacement`

| Membro | Tipo | C++ |
|---|---|---|
| `at: Position` | propriedade | `at` |
| `conditions: list[str]` | propriedade | `conditions` |
| `event_id: str` | propriedade | `eventId` |
| `once: bool` | propriedade | `once` |
| `trigger: EventTrigger` | propriedade | `trigger` |

### Evolution

**Classe C++:** `Evolution`

| Membro | Tipo | C++ |
|---|---|---|
| `friendship: int` | propriedade | `friendship` |
| `held_item_id: str` | propriedade | `heldItemId` |
| `item_id: str` | propriedade | `itemId` |
| `level: int` | propriedade | `level` |
| `period_id: str` | propriedade | `periodId` |
| `target_species_id: str` | propriedade | `targetSpeciesId` |
| `trigger: EvolutionTrigger` | propriedade | `trigger` |

### EvolveEffect

**Classe C++:** `EvolveEffect`

—

### FixedDamageEffect

**Classe C++:** `FixedDamageEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `amount: int` | propriedade | `amount` |
| `equals_level: bool` | propriedade | `equalsLevel` |

### FlinchEffect

**Classe C++:** `FlinchEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `chance_percent: int` | propriedade | `chancePercent` |

### FlyPoint

**Classe C++:** `FlyPoint`

| Membro | Tipo | C++ |
|---|---|---|
| `map_id: str` | propriedade | `mapId` |
| `position: Position` | propriedade | `position` |

### FriendshipTier

**Classe C++:** `FriendshipTier`

| Membro | Tipo | C++ |
|---|---|---|
| `below: int` | propriedade | `below` |
| `gain: int` | propriedade | `gain` |

### GainLevelsEffect

**Classe C++:** `GainLevelsEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `levels: int` | propriedade | `levels` |

### GameConfig

**Classe C++:** `GameConfig`

| Membro | Tipo | C++ |
|---|---|---|
| `base_friendship: int` | propriedade | `baseFriendship` |
| `base_obedience_level: int` | propriedade | `baseObedienceLevel` |
| `day_care_capacity: int` | propriedade | `dayCareCapacity` |
| `default_hatch_steps: int` | propriedade | `defaultHatchSteps` |
| `egg_check_steps: int` | propriedade | `eggCheckSteps` |
| `egg_different_species_percent: int` | propriedade | `eggDifferentSpeciesPercent` |
| `egg_inherited_ivs: int` | propriedade | `eggInheritedIvs` |
| `egg_same_species_percent: int` | propriedade | `eggSameSpeciesPercent` |
| `friendship_on_faint: int` | propriedade | `friendshipOnFaint` |
| `friendship_on_hatch: int` | propriedade | `friendshipOnHatch` |
| `friendship_on_level_up: list[FriendshipTier]` | propriedade | `friendshipOnLevelUp` |
| `friendship_on_level_up_otherwise: int` | propriedade | `friendshipOnLevelUpOtherwise` |
| `hall_of_fame_badge: str` | propriedade | `hallOfFameBadge` |
| `hall_of_fame_money: int` | propriedade | `hallOfFameMoney` |
| `hp_level_bonus: int` | propriedade | `hpLevelBonus` |
| `max_ev_per_stat: int` | propriedade | `maxEvPerStat` |
| `max_ev_total: int` | propriedade | `maxEvTotal` |
| `max_item_stack: int` | propriedade | `maxItemStack` |
| `max_iv: int` | propriedade | `maxIv` |
| `max_level: int` | propriedade | `maxLevel` |
| `max_moves: int` | propriedade | `maxMoves` |
| `max_party_size: int` | propriedade | `maxPartySize` |
| `nature_decrease_percent: int` | propriedade | `natureDecreasePercent` |
| `nature_increase_percent: int` | propriedade | `natureIncreasePercent` |
| `pc_box_count: int` | propriedade | `pcBoxCount` |
| `pc_box_size: int` | propriedade | `pcBoxSize` |
| `shiny_odds: int` | propriedade | `shinyOdds` |
| `stat_base_multiplier: int` | propriedade | `statBaseMultiplier` |
| `stat_ev_divisor: int` | propriedade | `statEvDivisor` |
| `stat_flat_bonus: int` | propriedade | `statFlatBonus` |
| `stat_level_divisor: int` | propriedade | `statLevelDivisor` |

### HealEffect

**Classe C++:** `HealEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `percent_of_max_hp: int` | propriedade | `percentOfMaxHp` |

### HealHpEffect

**Classe C++:** `HealHpEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `amount: int` | propriedade | `amount` |
| `full: bool` | propriedade | `full` |

### HeldItemData

**Classe C++:** `HeldItemData`

| Membro | Tipo | C++ |
|---|---|---|
| `boost_category: str` | propriedade | `boostCategory` |
| `boost_multiplier: float` | propriedade | `boostMultiplier` |
| `boost_type: int or None` | propriedade | `boostType` |
| `category_multiplier: float` | propriedade | `categoryMultiplier` |
| `consume: bool` | propriedade | `consume` |
| `contact_damage_percent: int` | propriedade | `contactDamagePercent` |
| `damage_multiplier: float` | propriedade | `damageMultiplier` |
| `heal_percent_max_hp: int` | propriedade | `healPercentMaxHp` |
| `hp_below_percent: int` | propriedade | `hpBelowPercent` |
| `recoil_percent: int` | propriedade | `recoilPercent` |
| `share_experience_percent: int` | propriedade | `shareExperiencePercent` |
| `stage_boost_stages: int` | propriedade | `stageBoostStages` |
| `stage_boost_stat: StageStat or None` | propriedade | `stageBoostStat` |
| `survive_at_full: bool` | propriedade | `surviveAtFull` |
| `trigger: HeldTrigger or None` | propriedade | `trigger` |

### InfatuateEffect

**Classe C++:** `InfatuateEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `chance_percent: int` | propriedade | `chancePercent` |

### InflictConfusionEffect

**Classe C++:** `InflictConfusionEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `chance_percent: int` | propriedade | `chancePercent` |
| `target: EffectTarget` | propriedade | `target` |

### InflictStatusEffect

**Classe C++:** `InflictStatusEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `chance_percent: int` | propriedade | `chancePercent` |
| `status: Status` | propriedade | `status` |
| `target: EffectTarget` | propriedade | `target` |

### ItemData

**Classe C++:** `ItemData`

| Membro | Tipo | C++ |
|---|---|---|
| `category: ItemCategory` | propriedade | `category` |
| `effects: list[HealHpEffect or CureStatusEffect or ReviveEffect or RestorePpEffect or GainLevelsEffect or CatchEffect or TeachMoveEffect or EvolveEffect or AddEvEffect or RaisePpEffect]` | propriedade | `effects` |
| `held: HeldItemData or None` | propriedade | `held` |
| `id: str` | propriedade | `id` |
| `max_stack: int` | propriedade | `maxStack` |
| `price: int` | propriedade | `price` |
| `repel: RepelData or None` | propriedade | `repel` |
| `rod: RodData or None` | propriedade | `rod` |

### LearnsetEntry

**Classe C++:** `LearnsetEntry`

| Membro | Tipo | C++ |
|---|---|---|
| `level: int` | propriedade | `level` |
| `move_id: str` | propriedade | `moveId` |

### LowHpBoostAbility

**Classe C++:** `LowHpBoostAbility`

| Membro | Tipo | C++ |
|---|---|---|
| `hp_below_percent: int` | propriedade | `hpBelowPercent` |
| `move_type: int` | propriedade | `moveType` |
| `multiplier: float` | propriedade | `multiplier` |

### MapData

**Classe C++:** `MapData`

| Membro | Tipo | C++ |
|---|---|---|
| `buildings: list[BuildingPlacement]` | propriedade | `buildings` |
| `events: list[EventPlacement]` | propriedade | `events` |
| `exits: list[MapExit]` | propriedade | `exits` |
| `height: int` | propriedade | `height` |
| `id: str` | propriedade | `id` |
| `name_key: str` | propriedade | `nameKey` |
| `pickups: list[PickupPlacement]` | propriedade | `pickups` |
| `talkers: list[TalkerPlacement]` | propriedade | `talkers` |
| `tiles: list[str]` | propriedade | `tiles` |
| `trainers: list[TrainerPlacement]` | propriedade | `trainers` |
| `width: int` | propriedade | `width` |
| `building_covering(key: Position) -> BuildingPlacement or None` | método | `buildingCovering` |
| `building_with_door_at(key: Position) -> BuildingPlacement or None` | método | `buildingWithDoorAt` |
| `event_at(key: Position) -> EventPlacement or None` | método | `eventAt` |
| `exit_at(key: Position) -> MapExit or None` | método | `exitAt` |
| `find_trainer(key: str) -> TrainerPlacement or None` | método | `findTrainer` |
| `in_bounds(position: Position) -> bool` | método | `inBounds` |
| `pickup_at(key: Position) -> PickupPlacement or None` | método | `pickupAt` |
| `talker_at(key: Position) -> TalkerPlacement or None` | método | `talkerAt` |
| `tile_id_at(position: Position) -> str` | método | `tileIdAt` |
| `trainer_at(key: Position) -> TrainerPlacement or None` | método | `trainerAt` |

### MapExit

**Classe C++:** `MapExit`

| Membro | Tipo | C++ |
|---|---|---|
| `at: Position` | propriedade | `at` |
| `conditions: list[str]` | propriedade | `conditions` |
| `to: Position` | propriedade | `to` |
| `to_map: str` | propriedade | `toMap` |

### MoveData

**Classe C++:** `MoveData`

| Membro | Tipo | C++ |
|---|---|---|
| `accuracy: int` | propriedade | `accuracy` |
| `category: MoveCategory` | propriedade | `category` |
| `effects: list[InflictStatusEffect or StatStageEffect or DrainEffect or RecoilEffect or HealEffect or MultiHitEffect or CriticalStageEffect or FlinchEffect or RecoilMaxHpEffect or SetWeatherEffect or FixedDamageEffect or OneHitKoEffect or ProtectEffect or InflictConfusionEffect or ChargeEffect or TrapEffect or InfatuateEffect or SwitchOutEffect or ScreenEffect or TransformEffect or CopyMoveEffect or CallMoveEffect or SetTerrainEffect]` | propriedade | `effects` |
| `hm: bool` | propriedade | `hm` |
| `id: str` | propriedade | `id` |
| `never_misses: bool` | propriedade | `neverMisses` |
| `power: int` | propriedade | `power` |
| `pp: int` | propriedade | `pp` |
| `priority: int` | propriedade | `priority` |
| `target: MoveTarget` | propriedade | `target` |
| `type: int` | propriedade | `type` |
| `typeless: bool` | propriedade | `typeless` |

### MultiHitEffect

**Classe C++:** `MultiHitEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `max_hits: int` | propriedade | `maxHits` |
| `min_hits: int` | propriedade | `minHits` |

### Nature

**Classe C++:** `Nature`

| Membro | Tipo | C++ |
|---|---|---|
| `decrease: Stat or None` | propriedade | `decrease` |
| `id: str` | propriedade | `id` |
| `increase: Stat or None` | propriedade | `increase` |
| `is_neutral: bool` | propriedade | `isNeutral` |
| `modifier_percent(stat: Stat, cfg: GameConfig) -> int` | método | `modifierPercent` |

### NewGameConfig

**Classe C++:** `NewGameConfig`

| Membro | Tipo | C++ |
|---|---|---|
| `bag: list[BagEntry]` | propriedade | `bag` |
| `facing: Direction` | propriedade | `facing` |
| `flags: list[str]` | propriedade | `flags` |
| `money: int` | propriedade | `money` |
| `party: list[PokemonSpec]` | propriedade | `party` |
| `start: Location or None` | propriedade | `start` |

### OneHitKoEffect

**Classe C++:** `OneHitKoEffect`

—

### PickupPlacement

**Classe C++:** `PickupPlacement`

| Membro | Tipo | C++ |
|---|---|---|
| `at: Position` | propriedade | `at` |
| `conditions: list[str]` | propriedade | `conditions` |
| `id: str` | propriedade | `id` |
| `item_id: str` | propriedade | `itemId` |
| `quantity: int` | propriedade | `quantity` |

### ProtectEffect

**Classe C++:** `ProtectEffect`

—

### QuestData

**Classe C++:** `QuestData`

| Membro | Tipo | C++ |
|---|---|---|
| `conditions: list[str]` | propriedade | `conditions` |
| `description_key: str` | propriedade | `descriptionKey` |
| `id: str` | propriedade | `id` |
| `name_key: str` | propriedade | `nameKey` |
| `objectives: list[QuestObjective]` | propriedade | `objectives` |
| `rewards: QuestRewards` | propriedade | `rewards` |

### QuestItemReward

**Classe C++:** `QuestItemReward`

| Membro | Tipo | C++ |
|---|---|---|
| `QuestItemReward()` | construtor | `QuestItemReward` |
| `quantity: int` | propriedade (l/e) | `quantity` |
| `item_id: str` | constante | — |

### QuestObjective

**Classe C++:** `QuestObjective`

| Membro | Tipo | C++ |
|---|---|---|
| `conditions: list[str]` | propriedade | `conditions` |
| `id: str` | propriedade | `id` |
| `text_key: str` | propriedade | `textKey` |

### QuestRewards

**Classe C++:** `QuestRewards`

| Membro | Tipo | C++ |
|---|---|---|
| `flags: list[str]` | propriedade | `flags` |
| `items: list[QuestItemReward]` | propriedade | `items` |
| `money: int` | propriedade | `money` |

### RaisePpEffect

**Classe C++:** `RaisePpEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `max_ups: int` | propriedade | `maxUps` |
| `percent_per_up: int` | propriedade | `percentPerUp` |

### RecoilEffect

**Classe C++:** `RecoilEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `percent_of_damage: int` | propriedade | `percentOfDamage` |

### RecoilMaxHpEffect

**Classe C++:** `RecoilMaxHpEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `percent_of_max_hp: int` | propriedade | `percentOfMaxHp` |

### ReflectStatusAbility

**Classe C++:** `ReflectStatusAbility`

—

### RepelData

**Classe C++:** `RepelData`

| Membro | Tipo | C++ |
|---|---|---|
| `steps: int` | propriedade | `steps` |

### RestorePpEffect

**Classe C++:** `RestorePpEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `all_moves: bool` | propriedade | `allMoves` |
| `amount: int` | propriedade | `amount` |

### ReviveEffect

**Classe C++:** `ReviveEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `percent_of_max_hp: int` | propriedade | `percentOfMaxHp` |

### RodData

**Classe C++:** `RodData`

| Membro | Tipo | C++ |
|---|---|---|
| `bite_chance: int` | propriedade | `biteChance` |
| `encounter_kind: str` | propriedade | `encounterKind` |

### ScreenEffect

**Classe C++:** `ScreenEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `category: MoveCategory` | propriedade | `category` |
| `multiplier: float` | propriedade | `multiplier` |
| `turns: int` | propriedade | `turns` |

### SetTerrainEffect

**Classe C++:** `SetTerrainEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `terrain_id: str` | propriedade | `terrainId` |

### SetWeatherEffect

**Classe C++:** `SetWeatherEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `weather_id: str` | propriedade | `weatherId` |

### ShopData

**Classe C++:** `ShopData`

| Membro | Tipo | C++ |
|---|---|---|
| `id: str` | propriedade | `id` |
| `name_key: str` | propriedade | `nameKey` |
| `stock: list[ShopEntry]` | propriedade | `stock` |

### ShopEntry

**Classe C++:** `ShopEntry`

| Membro | Tipo | C++ |
|---|---|---|
| `item_id: str` | propriedade | `itemId` |
| `price: int` | propriedade | `price` |

### SpeciesData

**Classe C++:** `SpeciesData`

| Membro | Tipo | C++ |
|---|---|---|
| `abilities: list[str]` | propriedade | `abilities` |
| `base_experience: int` | propriedade | `baseExperience` |
| `base_stats: Annotated[list[int], 'FixedSize(6)']` | propriedade | `baseStats` |
| `battle_forms: list[BattleForm]` | propriedade | `battleForms` |
| `catch_rate: int` | propriedade | `catchRate` |
| `dex_number: int` | propriedade | `dexNumber` |
| `egg_groups: list[str]` | propriedade | `eggGroups` |
| `encounters: list[SpeciesEncounter]` | propriedade | `encounters` |
| `ev_yield: Annotated[list[int], 'FixedSize(6)']` | propriedade | `evYield` |
| `evolutions: list[Evolution]` | propriedade | `evolutions` |
| `form_of: str` | propriedade | `formOf` |
| `growth_rate_id: str` | propriedade | `growthRateId` |
| `hatch_steps: int` | propriedade | `hatchSteps` |
| `height_dm: int` | propriedade | `heightDm` |
| `hidden_abilities: list[str]` | propriedade | `hiddenAbilities` |
| `id: str` | propriedade | `id` |
| `learnset: list[LearnsetEntry]` | propriedade | `learnset` |
| `machine_moves: list[str]` | propriedade | `machineMoves` |
| `male_percent: float or None` | propriedade | `malePercent` |
| `types: list[int]` | propriedade | `types` |
| `weight_hg: int` | propriedade | `weightHg` |

### SpeciesEncounter

**Classe C++:** `SpeciesEncounter`

| Membro | Tipo | C++ |
|---|---|---|
| `kind: str` | propriedade | `kind` |
| `map_id: str` | propriedade | `mapId` |
| `max_level: int` | propriedade | `maxLevel` |
| `min_level: int` | propriedade | `minLevel` |
| `periods: list[str]` | propriedade | `periods` |
| `weight: int` | propriedade | `weight` |

### StandardEvent

| Membro | Tipo |
|---|---|
| `StandardEvent(id: str)` | construtor |
| `id() -> str` | método |
| `run(context: EventContext) -> None` | método |

### StatStageEffect

**Classe C++:** `StatStageEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `chance_percent: int` | propriedade | `chancePercent` |
| `stages: int` | propriedade | `stages` |
| `stat: StageStat` | propriedade | `stat` |
| `target: EffectTarget` | propriedade | `target` |

### Status

**Classe C++:** `Status`

| Membro | Tipo | C++ |
|---|---|---|
| `Status()` | construtor | `Status` |
| `Status(id: str)` | construtor | `Status` |
| `id: str` | propriedade | `id` |
| `is_none: bool` | propriedade | `isNone` |
| `BAD_POISON: Status` | constante | — |
| `BURN: Status` | constante | — |
| `FREEZE: Status` | constante | — |
| `NONE: Status` | constante | — |
| `PARALYSIS: Status` | constante | — |
| `POISON: Status` | constante | — |
| `SLEEP: Status` | constante | — |

### StatusImmunityAbility

**Classe C++:** `StatusImmunityAbility`

| Membro | Tipo | C++ |
|---|---|---|
| `statuses: list[Status]` | propriedade | `statuses` |

### SwitchOutEffect

**Classe C++:** `SwitchOutEffect`

—

### TalkerPlacement

**Classe C++:** `TalkerPlacement`

| Membro | Tipo | C++ |
|---|---|---|
| `at: Position` | propriedade | `at` |
| `conditions: list[str]` | propriedade | `conditions` |
| `id: str` | propriedade | `id` |
| `sets_flags: list[str]` | propriedade | `setsFlags` |
| `text_key: str` | propriedade | `textKey` |

### TeachMoveEffect

**Classe C++:** `TeachMoveEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `move_id: str` | propriedade | `moveId` |

### TerrainData

**Classe C++:** `TerrainData`

| Membro | Tipo | C++ |
|---|---|---|
| `blocked_statuses: list[Status]` | propriedade | `blockedStatuses` |
| `damage_multipliers: dict[int, float]` | propriedade | `damageMultipliers` |
| `heal_denominator: int` | propriedade | `healDenominator` |
| `id: str` | propriedade | `id` |
| `turns: int` | propriedade | `turns` |

### TileData

**Classe C++:** `TileData`

| Membro | Tipo | C++ |
|---|---|---|
| `becomes: str` | propriedade | `becomes` |
| `break_with: str` | propriedade | `breakWith` |
| `encounter: str` | propriedade | `encounter` |
| `encounter_chance: int` | propriedade | `encounterChance` |
| `id: str` | propriedade | `id` |
| `kind: TileKind` | propriedade | `kind` |
| `requires_move: str` | propriedade | `requiresMove` |
| `symbol: str` | propriedade | `symbol` |

### TimePeriod

**Classe C++:** `TimePeriod`

| Membro | Tipo | C++ |
|---|---|---|
| `end_hour: int` | propriedade | — |
| `id: str` | propriedade | `id` |
| `start_hour: int` | propriedade | `startHour` |
| `contains(hour: int) -> bool` | método | `contains` |

### TrainerData

**Classe C++:** `TrainerData`

| Membro | Tipo | C++ |
|---|---|---|
| `active_per_side: int or None` | propriedade | `activePerSide` |
| `ai_id: str` | propriedade | `aiId` |
| `bag: list[BagEntry]` | propriedade | `bag` |
| `dialogue: dict[str, str]` | propriedade | `dialogue` |
| `gender: Gender` | propriedade | `gender` |
| `id: str` | propriedade | `id` |
| `name_key: str` | propriedade | `nameKey` |
| `obedience_level: int` | propriedade | `obedienceLevel` |
| `party: list[PokemonSpec]` | propriedade | `party` |
| `reward: int` | propriedade | `reward` |
| `trainer_class: str` | propriedade | `trainerClass` |

### TrainerPlacement

**Classe C++:** `TrainerPlacement`

| Membro | Tipo | C++ |
|---|---|---|
| `at: Position` | propriedade | `at` |
| `badge: str` | propriedade | `badge` |
| `conditions: list[str]` | propriedade | `conditions` |
| `facing: Direction` | propriedade | `facing` |
| `sets_flags: list[str]` | propriedade | `setsFlags` |
| `sight: int` | propriedade | `sight` |
| `trainer_id: str` | propriedade | `trainerId` |

### TransformEffect

**Classe C++:** `TransformEffect`

—

### TrapEffect

**Classe C++:** `TrapEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `max_turns: int` | propriedade | `maxTurns` |
| `min_turns: int` | propriedade | `minTurns` |

### TypeImmunityAbility

**Classe C++:** `TypeImmunityAbility`

| Membro | Tipo | C++ |
|---|---|---|
| `move_type: int` | propriedade | `moveType` |

### WeatherData

**Classe C++:** `WeatherData`

| Membro | Tipo | C++ |
|---|---|---|
| `damage_multipliers: dict[int, float]` | propriedade | `damageMultipliers` |
| `id: str` | propriedade | `id` |
| `immune_types: list[int]` | propriedade | `immuneTypes` |
| `residual_denominator: int` | propriedade | `residualDenominator` |
| `turns: int` | propriedade | `turns` |

### WorldConfig

**Classe C++:** `WorldConfig`

| Membro | Tipo | C++ |
|---|---|---|
| `building_kinds: list[str]` | propriedade | `buildingKinds` |
| `clock: ClockConfig` | propriedade | `clock` |
| `defeat: DefeatRule` | propriedade | `defeat` |
| `encounter_groups: dict[str, list[EncounterGroupOption]]` | propriedade | `encounterGroups` |
| `flags: list[str]` | propriedade | `flags` |
| `fly_points: list[FlyPoint]` | propriedade | `flyPoints` |
| `sell_percent: int` | propriedade | `sellPercent` |
| `start_map: str` | propriedade | `startMap` |
| `start_position: Position` | propriedade | `startPosition` |
| `tiles: list[TileData]` | propriedade | `tiles` |
| `time_of_day: list[TimePeriod]` | propriedade | `timeOfDay` |
| `find_fly_point(id: str) -> FlyPoint or None` | método | `findFlyPoint` |
| `find_period(id: str) -> TimePeriod or None` | método | `findPeriod` |
| `find_tile(id: str) -> TileData or None` | método | `findTile` |

## Resultados e vistas

### BattleChange

**Classe C++:** `BattleChange`

| Membro | Tipo | C++ |
|---|---|---|
| `fighter: BattleFighter` | propriedade | `fighter` |
| `kind: BattleChangeKind` | propriedade | `kind` |
| `type_id: str` | propriedade | `typeId` |

### BattleFighter

**Classe C++:** `BattleFighter`

| Membro | Tipo | C++ |
|---|---|---|
| `fainted: bool` | propriedade | `fainted` |
| `hp: int` | propriedade | `hp` |
| `level: int` | propriedade | `level` |
| `max_hp: int` | propriedade | `maxHp` |
| `name: str` | propriedade | `name` |
| `side: int` | propriedade | `side` |
| `slot: int` | propriedade | `slot` |
| `species: str` | propriedade | `species` |
| `status: str` | propriedade | `status` |

### BattleFinished

**Classe C++:** `BattleFinished`

| Membro | Tipo | C++ |
|---|---|---|
| `error: str` | propriedade | `error` |
| `outcome: BattleOutcome` | propriedade | `outcome` |

### BattleItemOption

**Classe C++:** `BattleItemOption`

| Membro | Tipo | C++ |
|---|---|---|
| `ball: bool` | propriedade | `ball` |
| `count: int` | propriedade | `count` |
| `id: str` | propriedade | `id` |
| `name: str` | propriedade | `name` |
| `targets: list[BattleMemberOption]` | propriedade | `targets` |

### BattleMemberOption

**Classe C++:** `BattleMemberOption`

| Membro | Tipo | C++ |
|---|---|---|
| `detail: str` | propriedade | `detail` |
| `index: int` | propriedade | `index` |
| `label: str` | propriedade | `label` |

### BattleMenu

**Classe C++:** `BattleMenu`

| Membro | Tipo | C++ |
|---|---|---|
| `bench: list[BattleMemberOption]` | propriedade | `bench` |
| `can_run: bool` | propriedade | `canRun` |
| `can_switch: bool` | propriedade | `canSwitch` |
| `forced_switch: bool` | propriedade | `forcedSwitch` |
| `items: list[BattleItemOption]` | propriedade | `items` |
| `moves: list[BattleMoveOption]` | propriedade | `moves` |
| `slot: int` | propriedade | `slot` |

### BattleMoveOption

**Classe C++:** `BattleMoveOption`

| Membro | Tipo | C++ |
|---|---|---|
| `index: int` | propriedade | `index` |
| `max_pp: int` | propriedade | `maxPp` |
| `name: str` | propriedade | `name` |
| `needs_target: bool` | propriedade | `needsTarget` |
| `pp: int` | propriedade | `pp` |
| `type_id: str` | propriedade | `typeId` |
| `type_name: str` | propriedade | `typeName` |

### BattlePrompt

**Classe C++:** `BattlePrompt`

| Membro | Tipo | C++ |
|---|---|---|
| `fighters: list[BattleFighter]` | propriedade | `fighters` |
| `menu: BattleMenu` | propriedade | `menu` |

### BattleStep

**Classe C++:** `BattleStep`

| Membro | Tipo | C++ |
|---|---|---|
| `change: BattleChange or None` | propriedade | `change` |
| `message: str` | propriedade | `message` |

### CompletedQuest

**Classe C++:** `CompletedQuest`

| Membro | Tipo | C++ |
|---|---|---|
| `id: str` | propriedade | `id` |
| `reward: QuestReward` | propriedade | `reward` |

### ConfirmResult

**Classe C++:** `ConfirmResult`

| Membro | Tipo | C++ |
|---|---|---|
| `event: TriggeredEvent or None` | propriedade | `event` |
| `item_id: str` | propriedade | `itemId` |
| `outcome: ConfirmOutcome` | propriedade | `outcome` |
| `quantity: int` | propriedade | `quantity` |
| `text_key: str` | propriedade | `textKey` |

### DefeatResult

**Classe C++:** `DefeatResult`

| Membro | Tipo | C++ |
|---|---|---|
| `at_last_center: bool` | propriedade | `atLastCenter` |
| `destination: Location` | propriedade | `destination` |
| `money_lost: int` | propriedade | `moneyLost` |

### DescriptiveContext

**Classe C++:** `DescriptiveContext`

| Membro | Tipo | C++ |
|---|---|---|
| `events: DescriptiveEventService` | propriedade | `events` |
| `game: GameContext` | propriedade | `game` |
| `player: Player` | propriedade | `player` |

### DexEntry

**Classe C++:** `DexEntry`

| Membro | Tipo | C++ |
|---|---|---|
| `dex_number: int` | propriedade | `dexNumber` |
| `species_id: str` | propriedade | `speciesId` |
| `status: DexStatus` | propriedade | `status` |

### EncounterEntry

**Classe C++:** `EncounterEntry`

| Membro | Tipo | C++ |
|---|---|---|
| `max_level: int` | propriedade | `maxLevel` |
| `min_level: int` | propriedade | `minLevel` |
| `species_id: str` | propriedade | `speciesId` |
| `weight: int` | propriedade | `weight` |

### EventContext

**Classe C++:** `EventContext`

| Membro | Tipo | C++ |
|---|---|---|
| `amount: int` | propriedade | `amount` |
| `game: GameContext` | propriedade | `game` |
| `index: int or None` | propriedade | `index` |
| `player: Player` | propriedade | `player` |
| `subject: str` | propriedade | `subject` |

### EventNotice

**Classe C++:** `EventNotice`

| Membro | Tipo | C++ |
|---|---|---|
| `amount: int` | propriedade | `amount` |
| `id: str` | propriedade | `id` |
| `index: int or None` | propriedade | `index` |
| `subject: str` | propriedade | `subject` |

### HistoryEntry

**Classe C++:** `HistoryEntry`

| Membro | Tipo | C++ |
|---|---|---|
| `kind: HistoryKind` | propriedade | `kind` |
| `move_id: str` | propriedade | `moveId` |
| `side: int` | propriedade | `side` |
| `slot: int` | propriedade | `slot` |
| `target_uid: int` | propriedade | `targetUid` |
| `turn: int` | propriedade | `turn` |
| `uid: int` | propriedade | `uid` |

### InteractionResult

**Classe C++:** `InteractionResult`

| Membro | Tipo | C++ |
|---|---|---|
| `event_id: str` | propriedade | `eventId` |
| `id: str` | propriedade | `id` |
| `item_id: str` | propriedade | `itemId` |
| `kind: InteractionKind` | propriedade | `kind` |
| `quantity: int` | propriedade | `quantity` |
| `text_key: str` | propriedade | `textKey` |

### ItemUseContext

**Classe C++:** `ItemUseContext`

| Membro | Tipo | C++ |
|---|---|---|
| `ItemUseContext(move_slot: int or None = None, replace_move_slot: int or None = None)` | construtor | `ItemUseContext` |
| `move_slot: int or None` | propriedade (l/e) | `moveSlot` |
| `replace_move_slot: int or None` | propriedade (l/e) | `replaceMoveSlot` |

### ItemUseResult

**Classe C++:** `ItemUseResult`

| Membro | Tipo | C++ |
|---|---|---|
| `evolved_into: str or None` | propriedade | `evolvedInto` |
| `level_up: LevelUpResult or None` | propriedade | `levelUp` |
| `messages: list[str]` | propriedade | `messages` |
| `used: bool` | propriedade | `used` |

### MoveCheck

**Classe C++:** `MoveCheck`

| Membro | Tipo | C++ |
|---|---|---|
| `allowed: bool` | propriedade | `allowed` |
| `outcome: MoveOutcome` | propriedade | `outcome` |
| `required_move: str` | propriedade | `requiredMove` |
| `used_move: str` | propriedade | `usedMove` |

### NativeBattleAI

| Membro | Tipo |
|---|---|
| `choose_action(battle: Battle, side: int, slot: int) -> BattleAction` | método |
| `choose_switch(battle: Battle, side: int) -> int` | método |

### NativeBattleController

| Membro | Tipo |
|---|---|
| `choose_action(battle: Battle) -> BattleAction` | método |
| `choose_switch(battle: Battle) -> int` | método |

### NativeBattleObserver

| Membro | Tipo |
|---|---|
| `on_event(event: BattleEvent) -> None` | método |

### ObjectiveState

**Classe C++:** `ObjectiveState`

| Membro | Tipo | C++ |
|---|---|---|
| `done: bool` | propriedade | `done` |
| `id: str` | propriedade | `id` |
| `text_key: str` | propriedade | `textKey` |

### PcLocation

**Classe C++:** `PcLocation`

| Membro | Tipo | C++ |
|---|---|---|
| `box: int` | propriedade | `box` |
| `slot: int` | propriedade | `slot` |

### PcSlotView

**Classe C++:** `PcSlotView`

| Membro | Tipo | C++ |
|---|---|---|
| `level: int` | propriedade | `level` |
| `nickname: str` | propriedade | `nickname` |
| `slot: int` | propriedade | `slot` |
| `species_id: str` | propriedade | `speciesId` |

### PokemonTradeResult

**Classe C++:** `PokemonTradeResult`

| Membro | Tipo | C++ |
|---|---|---|
| `first_evolved_into: str or None` | propriedade | `firstEvolvedInto` |
| `second_evolved_into: str or None` | propriedade | `secondEvolvedInto` |

### QuestProgress

**Classe C++:** `QuestProgress`

| Membro | Tipo | C++ |
|---|---|---|
| `completed: list[CompletedQuest]` | propriedade | `completed` |
| `empty: bool` | propriedade | `empty` |
| `started: list[str]` | propriedade | `started` |

### QuestReward

**Classe C++:** `QuestReward`

| Membro | Tipo | C++ |
|---|---|---|
| `items: list[QuestItemReward]` | propriedade | `items` |
| `money: int` | propriedade | `money` |
| `not_given: list[QuestItemReward]` | propriedade | `notGiven` |

### SaveSlotInfo

**Classe C++:** `SaveSlotInfo`

| Membro | Tipo | C++ |
|---|---|---|
| `error: str` | propriedade | `error` |
| `file: Path` | propriedade | `file` |
| `modified: float` | propriedade | `modified` |
| `slot: str` | propriedade | `slot` |
| `summary: SaveSummary` | propriedade | `summary` |
| `valid: bool` | propriedade | `valid` |

### SaveSummary

**Classe C++:** `SaveSummary`

| Membro | Tipo | C++ |
|---|---|---|
| `badges: int` | propriedade | `badges` |
| `map_id: str` | propriedade | `mapId` |
| `money: int` | propriedade | `money` |
| `party_size: int` | propriedade | `partySize` |
| `play_time_seconds: int` | propriedade | `playTimeSeconds` |
| `player_name: str` | propriedade | `playerName` |
| `pokedex_caught: int` | propriedade | `pokedexCaught` |
| `version: int` | propriedade | `version` |

### StatusCounter

| Membro | Tipo |
|---|---|
| `StatusCounter(value: int = 0)` | construtor |
| `value: int` | propriedade (l/e) |

### StatusTurn

**Classe C++:** `StatusTurn`

| Membro | Tipo | C++ |
|---|---|---|
| `StatusTurn(acts: bool = True, cure: bool = False, event: str = '')` | construtor | `StatusTurn` |
| `acts: bool` | constante | — |
| `cure: bool` | constante | — |
| `event: str` | constante | — |

### StepResult

**Classe C++:** `StepResult`

| Membro | Tipo | C++ |
|---|---|---|
| `event: TriggeredEvent or None` | propriedade | `event` |
| `moved: bool` | propriedade | `moved` |
| `outcome: StepOutcome` | propriedade | `outcome` |
| `required_move: str` | propriedade | `requiredMove` |
| `trainer_id: str or None` | propriedade | `trainerId` |
| `wild: list[Pokemon]` | propriedade | `wild` |
| `wild_encounter: bool` | propriedade | `wildEncounter` |

### TriggeredEvent

**Classe C++:** `TriggeredEvent`

| Membro | Tipo | C++ |
|---|---|---|
| `id: str` | propriedade | `id` |
| `text_key: str` | propriedade | `textKey` |

### ViewActor

**Classe C++:** `ViewActor`

| Membro | Tipo | C++ |
|---|---|---|
| `at: Position` | propriedade | `at` |
| `facing: Direction` | propriedade | `facing` |
| `id: str` | propriedade | `id` |

### ViewBuilding

**Classe C++:** `ViewBuilding`

| Membro | Tipo | C++ |
|---|---|---|
| `door: Position` | propriedade | `door` |
| `facade: list[str]` | propriedade | `facade` |
| `height: int` | propriedade | `height` |
| `id: str` | propriedade | `id` |
| `kind: str` | propriedade | `kind` |
| `name_key: str` | propriedade | `nameKey` |
| `origin: Position` | propriedade | `origin` |
| `width: int` | propriedade | `width` |

### WorldView

**Classe C++:** `WorldView`

| Membro | Tipo | C++ |
|---|---|---|
| `buildings: list[ViewBuilding]` | propriedade | `buildings` |
| `can_enter: bool` | propriedade | `canEnter` |
| `can_heal: bool` | propriedade | `canHeal` |
| `can_leave: bool` | propriedade | `canLeave` |
| `exit: Position` | propriedade | `exit` |
| `height: int` | propriedade | `height` |
| `interior: bool` | propriedade | `interior` |
| `map_id: str` | propriedade | `mapId` |
| `name_key: str` | propriedade | `nameKey` |
| `pickups: list[ViewActor]` | propriedade | `pickups` |
| `player: ViewActor` | propriedade | `player` |
| `room_kind: str` | propriedade | `roomKind` |
| `talkers: list[ViewActor]` | propriedade | `talkers` |
| `tiles: list[str]` | propriedade | `tiles` |
| `trainers: list[ViewActor]` | propriedade | `trainers` |
| `width: int` | propriedade | `width` |

## Enums

Cada enum é usado como `Enum.MEMBRO`, por exemplo `Direction.UP`.

- **BattleActionType**: `FIGHT`, `RUN`, `SWITCH`, `THROW_BALL`, `USE_ITEM`
- **BattleChangeKind**: `ATTACK`, `ENTER`, `FAINT`, `HEALTH`, `LEAVE`
- **BattleKind**: `TRAINER`, `WILD`
- **BattleOutcome**: `CAUGHT`, `ESCAPED`, `LOST`, `NONE`, `WON`
- **BattleState**: `AWAITING_ACTION`, `AWAITING_SWITCH`, `FINISHED`
- **BuildingService**: `HEAL`, `PC`
- **ConfirmOutcome**: `ENTERED_BUILDING`, `EVENT`, `LEFT_BUILDING`, `NOTHING`, `PICKUP`, `PICKUP_BAG_FULL`, `PICKUP_TO_PC`, `TALK`
- **DefeatReturn**: `BUILDING`, `LAST_CENTER`, `START`
- **DescriptivePhase**: `IDLE`, `PREPARED`
- **DexStatus**: `CAUGHT`, `SEEN`, `UNSEEN`
- **Direction**: `DOWN`, `LEFT`, `RIGHT`, `UP`
- **EffectTarget**: `SELF`, `TARGET`
- **EventTrigger**: `INTERACT`, `STEP`
- **EvolutionTrigger**: `FRIENDSHIP`, `ITEM`, `LEVEL`, `TRADE`
- **FormTrigger**: `HELD_ITEM`, `HP_BELOW`, `WEATHER`
- **Gender**: `FEMALE`, `GENDERLESS`, `MALE`
- **HeldTrigger**: `END_OF_TURN`, `HP_BELOW`, `STATUS`
- **HistoryKind**: `FAINTED`, `MOVE_USED`, `SWITCHED_IN`
- **InteractionKind**: `EVENT`, `NOTHING`, `PICKUP`, `PICKUP_BAG_FULL`, `TALK`
- **ItemCategory**: `BALL`, `BATTLE`, `BERRY`, `EVOLUTION`, `HIDDEN_MACHINE`, `KEY`, `MACHINE`, `MEDICINE`, `MISC`
- **ItemDestination**: `BAG`, `NONE`, `PC`
- **MoveCategory**: `PHYSICAL`, `SPECIAL`, `STATUS`
- **MoveOutcome**: `BLOCKED`, `MOVED`, `NEEDS_MOVE`, `WARPED`
- **MoveTarget**: `ALL_OPPONENTS`, `ALL_OTHERS`, `SELECTED`, `SELF`
- **QuestStatus**: `ACTIVE`, `AVAILABLE`, `COMPLETABLE`, `COMPLETED`, `UNAVAILABLE`
- **ReceiveDestination**: `NONE`, `PARTY`, `PC`
- **StageStat**: `ACCURACY`, `ATTACK`, `DEFENSE`, `EVASION`, `SPEED`, `SP_ATTACK`, `SP_DEFENSE`
- **Stat**: `ATTACK`, `DEFENSE`, `HP`, `SPEED`, `SP_ATTACK`, `SP_DEFENSE`
- **StatusPhase**: `AFTER_FLINCH`, `BEFORE_FLINCH`
- **StepOutcome**: `BLOCKED`, `ENTERED_BUILDING`, `LEFT_BUILDING`, `MOVED`, `NEEDS_MOVE`
- **TileKind**: `AIR`, `BLOCKED`, `BREAKABLE`, `WALKABLE`, `WATER`
- **TradeResult**: `BAG_FULL`, `INVALID_QUANTITY`, `NOT_ENOUGH_MONEY`, `NOT_HERE`, `NOT_IN_BAG`, `NOT_IN_STOCK`, `NOT_SELLABLE`, `OK`

## Erros

Todos derivam de `RuntimeError`. `std::out_of_range` do C++ vira `IndexError` e `std::invalid_argument` vira `ValueError`.

- `DataError`
- `SaveError`
- `WorldError`

## Funções

Funções livres do módulo `pokelib`.

| Membro |
|---|
| `building_service_from_id(id: str) -> BuildingService or None` |
| `building_service_id(value: BuildingService) -> str` |
| `create_game_context(*, data_override_directory: str or PathLike or None = None, language: str = 'en', random_seed: int or None = None) -> GameContext` |
| `defeat_return_from_id(id: str) -> DefeatReturn or None` |
| `defeat_return_id(value: DefeatReturn) -> str` |
| `describe_battle_event(arg0: BattleEvent, arg1: LocalizationService) -> str` |
| `direction_from_id(id: str) -> Direction or None` |
| `direction_id(value: Direction) -> str` |
| `event_trigger_from_id(id: str) -> EventTrigger or None` |
| `event_trigger_id(value: EventTrigger) -> str` |
| `gender_from_id(id: str) -> Gender or None` |
| `gender_from_roll(arg0: SpeciesData, arg1: int) -> Gender` |
| `gender_id(value: Gender) -> str` |
| `item_category_from_id(id: str) -> ItemCategory or None` |
| `item_category_id(value: ItemCategory) -> str` |
| `pickup_flag(map: str, pickup: str) -> str` |
| `species_allows_gender(arg0: SpeciesData, arg1: Gender) -> bool` |
| `stage_stat_from_id(id: str) -> StageStat or None` |
| `stage_stat_id(value: StageStat) -> str` |
| `stat_from_id(id: str) -> Stat or None` |
| `stat_id(value: Stat) -> str` |
| `status_from_id(id: str) -> Status or None` |
| `status_id(value: Status) -> str` |
| `tile_kind_from_id(id: str) -> TileKind or None` |
| `tile_kind_id(value: TileKind) -> str` |
