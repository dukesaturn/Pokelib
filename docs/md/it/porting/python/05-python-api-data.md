# API Python: dati, valori ed enum

torna alla [guida Python](01-python.md)

<!-- Generato da scripts/build_python_api.py a partire da porting/Python/pokelib/_native.pyi. Non modificare a mano. -->

I dati in sola lettura (specie, mosse, oggetti, mappe, configurazione), le strutture di risultato che i servizi restituiscono, gli enum e le funzioni libere.

**Come leggere le tabelle.** I tipi sono tipi Python; `X or None` significa il valore oppure `None`. I parametri si possono passare per nome con i nomi indicati. I membri `proprietà` si leggono senza parentesi; `proprietà (l/s)` si possono assegnare. Le liste e le strutture restituite dalle proprietà sono copie.

## Strutture dati (sola lettura)

### AbilityData

**Classe C++:** `AbilityData`

| Membro | Tipo | C++ |
|---|---|---|
| `effects: list[TypeImmunityAbility or LowHpBoostAbility or ContactStatusAbility or StatusImmunityAbility or EncounterRateAbility or EntryStatStageAbility or ReflectStatusAbility]` | proprietà | `effects` |
| `id: str` | proprietà | `id` |

### AddEvEffect

**Classe C++:** `AddEvEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `amount: int` | proprietà | `amount` |
| `limit: int` | proprietà | `limit` |
| `stat: Stat` | proprietà | `stat` |

### BattleConfig

**Classe C++:** `BattleConfig`

| Membro | Tipo | C++ |
|---|---|---|
| `active_per_side: int` | proprietà | `activePerSide` |
| `ai_heal_below_percent: int` | proprietà | `aiHealBelowPercent` |
| `ai_switch_chance_percent: int` | proprietà | `aiSwitchChancePercent` |
| `ai_switch_threat_multiplier: float` | proprietà | `aiSwitchThreatMultiplier` |
| `bad_poison_damage_denominator: int` | proprietà | `badPoisonDamageDenominator` |
| `burn_attack_multiplier: float` | proprietà | `burnAttackMultiplier` |
| `burn_damage_denominator: int` | proprietà | `burnDamageDenominator` |
| `catch_guaranteed_above: int` | proprietà | `catchGuaranteedAbove` |
| `catch_other_status_bonus: float` | proprietà | `catchOtherStatusBonus` |
| `catch_roll_range: int` | proprietà | `catchRollRange` |
| `catch_shake_denominator: float` | proprietà | `catchShakeDenominator` |
| `catch_shake_numerator: float` | proprietà | `catchShakeNumerator` |
| `catch_shakes: int` | proprietà | `catchShakes` |
| `catch_sleep_freeze_bonus: float` | proprietà | `catchSleepFreezeBonus` |
| `confusion_max_turns: int` | proprietà | `confusionMaxTurns` |
| `confusion_min_turns: int` | proprietà | `confusionMinTurns` |
| `confusion_self_hit_percent: int` | proprietà | `confusionSelfHitPercent` |
| `confusion_self_hit_power: int` | proprietà | `confusionSelfHitPower` |
| `critical_multiplier: float` | proprietà | `criticalMultiplier` |
| `critical_stage_denominators: list[int]` | proprietà | `criticalStageDenominators` |
| `custom_statuses: list[str]` | proprietà | `customStatuses` |
| `escape_attempt_bonus: int` | proprietà | `escapeAttemptBonus` |
| `escape_roll_range: int` | proprietà | `escapeRollRange` |
| `escape_speed_factor: int` | proprietà | `escapeSpeedFactor` |
| `experience_divisor: int` | proprietà | `experienceDivisor` |
| `grounded_except_type: str` | proprietà | `groundedExceptType` |
| `infatuation_immobilize_percent: int` | proprietà | `infatuationImmobilizePercent` |
| `paralysis_full_paralysis_percent: int` | proprietà | `paralysisFullParalysisPercent` |
| `poison_damage_denominator: int` | proprietà | `poisonDamageDenominator` |
| `random_damage_max_percent: int` | proprietà | `randomDamageMaxPercent` |
| `random_damage_min_percent: int` | proprietà | `randomDamageMinPercent` |
| `sleep_max_turns: int` | proprietà | `sleepMaxTurns` |
| `sleep_min_turns: int` | proprietà | `sleepMinTurns` |
| `spread_damage_multiplier: float` | proprietà | `spreadDamageMultiplier` |
| `stab_multiplier: float` | proprietà | `stabMultiplier` |
| `stat_stage_limit: int` | proprietà | `statStageLimit` |
| `status_immune_types: dict[Status, list[int]]` | proprietà | `statusImmuneTypes` |
| `struggle_move: str` | proprietà | `struggleMove` |
| `terrains: list[TerrainData]` | proprietà | `terrains` |
| `thaw_percent: int` | proprietà | `thawPercent` |
| `trainer_experience_percent: int` | proprietà | `trainerExperiencePercent` |
| `trap_damage_denominator: int` | proprietà | `trapDamageDenominator` |
| `weathers: list[WeatherData]` | proprietà | `weathers` |
| `find_status(id: str) -> Status or None` | metodo | `findStatus` |
| `find_terrain(id: str) -> TerrainData or None` | metodo | `findTerrain` |
| `find_weather(id: str) -> WeatherData or None` | metodo | `findWeather` |

### BattleForm

**Classe C++:** `BattleForm`

| Membro | Tipo | C++ |
|---|---|---|
| `hp_below_percent: int` | proprietà | `hpBelowPercent` |
| `item_id: str` | proprietà | `itemId` |
| `species_id: str` | proprietà | `speciesId` |
| `trigger: FormTrigger` | proprietà | `trigger` |
| `weather_id: str` | proprietà | `weatherId` |

### BuildingData

**Classe C++:** `BuildingData`

| Membro | Tipo | C++ |
|---|---|---|
| `door: Position` | proprietà | `door` |
| `facade: list[str]` | proprietà | `facade` |
| `has_interior: bool` | proprietà | `hasInterior` |
| `height: int` | proprietà | `height` |
| `id: str` | proprietà | `id` |
| `interior_entry: Position` | proprietà | `interiorEntry` |
| `interior_map: str` | proprietà | `interiorMap` |
| `kind: str` | proprietà | `kind` |
| `name_key: str` | proprietà | `nameKey` |
| `services: list[BuildingService]` | proprietà | `services` |
| `shop_id: str` | proprietà | `shopId` |
| `width: int` | proprietà | `width` |
| `has_service(service: BuildingService) -> bool` | metodo | `hasService` |

### BuildingPlacement

**Classe C++:** `BuildingPlacement`

| Membro | Tipo | C++ |
|---|---|---|
| `building_id: str` | proprietà | `buildingId` |
| `conditions: list[str]` | proprietà | `conditions` |
| `door: Position` | proprietà | `door` |
| `height: int` | proprietà | `height` |
| `origin: Position` | proprietà | `origin` |
| `width: int` | proprietà | `width` |
| `covers(position: Position) -> bool` | metodo | `covers` |

### CallMoveEffect

**Classe C++:** `CallMoveEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `from_target: bool` | proprietà | `fromTarget` |

### CatchEffect

**Classe C++:** `CatchEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `guaranteed: bool` | proprietà | `guaranteed` |
| `multiplier: float` | proprietà | `multiplier` |

### ChargeEffect

**Classe C++:** `ChargeEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `skip_weather: str` | proprietà | `skipWeather` |

### ClockConfig

**Classe C++:** `ClockConfig`

| Membro | Tipo | C++ |
|---|---|---|
| `game_seconds_per_second: int` | proprietà | `gameSecondsPerSecond` |
| `start_hour: int` | proprietà | `startHour` |

### ContactStatusAbility

**Classe C++:** `ContactStatusAbility`

| Membro | Tipo | C++ |
|---|---|---|
| `chance_percent: int` | proprietà | `chancePercent` |
| `status: Status` | proprietà | `status` |

### CopyMoveEffect

**Classe C++:** `CopyMoveEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `pp: int` | proprietà | `pp` |

### CriticalStageEffect

**Classe C++:** `CriticalStageEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `stage: int` | proprietà | `stage` |

### CureStatusEffect

**Classe C++:** `CureStatusEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `status: Status or None` | proprietà | `status` |

### DefeatRule

**Classe C++:** `DefeatRule`

| Membro | Tipo | C++ |
|---|---|---|
| `building_id: str` | proprietà | `buildingId` |
| `money_loss_max: int` | proprietà | `moneyLossMax` |
| `money_loss_percent: int` | proprietà | `moneyLossPercent` |
| `return_to: DefeatReturn` | proprietà | `returnTo` |

### DrainEffect

**Classe C++:** `DrainEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `percent_of_damage: int` | proprietà | `percentOfDamage` |

### EncounterGroupOption

**Classe C++:** `EncounterGroupOption`

| Membro | Tipo | C++ |
|---|---|---|
| `size: int` | proprietà | `size` |
| `weight: int` | proprietà | `weight` |

### EncounterRateAbility

**Classe C++:** `EncounterRateAbility`

| Membro | Tipo | C++ |
|---|---|---|
| `percent: int` | proprietà | `percent` |

### EntryStatStageAbility

**Classe C++:** `EntryStatStageAbility`

| Membro | Tipo | C++ |
|---|---|---|
| `stages: int` | proprietà | `stages` |
| `stat: StageStat` | proprietà | `stat` |

### EventPlacement

**Classe C++:** `EventPlacement`

| Membro | Tipo | C++ |
|---|---|---|
| `at: Position` | proprietà | `at` |
| `conditions: list[str]` | proprietà | `conditions` |
| `event_id: str` | proprietà | `eventId` |
| `once: bool` | proprietà | `once` |
| `trigger: EventTrigger` | proprietà | `trigger` |

### Evolution

**Classe C++:** `Evolution`

| Membro | Tipo | C++ |
|---|---|---|
| `friendship: int` | proprietà | `friendship` |
| `held_item_id: str` | proprietà | `heldItemId` |
| `item_id: str` | proprietà | `itemId` |
| `level: int` | proprietà | `level` |
| `period_id: str` | proprietà | `periodId` |
| `target_species_id: str` | proprietà | `targetSpeciesId` |
| `trigger: EvolutionTrigger` | proprietà | `trigger` |

### EvolveEffect

**Classe C++:** `EvolveEffect`

—

### FixedDamageEffect

**Classe C++:** `FixedDamageEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `amount: int` | proprietà | `amount` |
| `equals_level: bool` | proprietà | `equalsLevel` |

### FlinchEffect

**Classe C++:** `FlinchEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `chance_percent: int` | proprietà | `chancePercent` |

### FlyPoint

**Classe C++:** `FlyPoint`

| Membro | Tipo | C++ |
|---|---|---|
| `map_id: str` | proprietà | `mapId` |
| `position: Position` | proprietà | `position` |

### FriendshipTier

**Classe C++:** `FriendshipTier`

| Membro | Tipo | C++ |
|---|---|---|
| `below: int` | proprietà | `below` |
| `gain: int` | proprietà | `gain` |

### GainLevelsEffect

**Classe C++:** `GainLevelsEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `levels: int` | proprietà | `levels` |

### GameConfig

**Classe C++:** `GameConfig`

| Membro | Tipo | C++ |
|---|---|---|
| `base_friendship: int` | proprietà | `baseFriendship` |
| `base_obedience_level: int` | proprietà | `baseObedienceLevel` |
| `day_care_capacity: int` | proprietà | `dayCareCapacity` |
| `default_hatch_steps: int` | proprietà | `defaultHatchSteps` |
| `egg_check_steps: int` | proprietà | `eggCheckSteps` |
| `egg_different_species_percent: int` | proprietà | `eggDifferentSpeciesPercent` |
| `egg_inherited_ivs: int` | proprietà | `eggInheritedIvs` |
| `egg_same_species_percent: int` | proprietà | `eggSameSpeciesPercent` |
| `friendship_on_faint: int` | proprietà | `friendshipOnFaint` |
| `friendship_on_hatch: int` | proprietà | `friendshipOnHatch` |
| `friendship_on_level_up: list[FriendshipTier]` | proprietà | `friendshipOnLevelUp` |
| `friendship_on_level_up_otherwise: int` | proprietà | `friendshipOnLevelUpOtherwise` |
| `hall_of_fame_badge: str` | proprietà | `hallOfFameBadge` |
| `hall_of_fame_money: int` | proprietà | `hallOfFameMoney` |
| `hp_level_bonus: int` | proprietà | `hpLevelBonus` |
| `max_ev_per_stat: int` | proprietà | `maxEvPerStat` |
| `max_ev_total: int` | proprietà | `maxEvTotal` |
| `max_item_stack: int` | proprietà | `maxItemStack` |
| `max_iv: int` | proprietà | `maxIv` |
| `max_level: int` | proprietà | `maxLevel` |
| `max_moves: int` | proprietà | `maxMoves` |
| `max_party_size: int` | proprietà | `maxPartySize` |
| `nature_decrease_percent: int` | proprietà | `natureDecreasePercent` |
| `nature_increase_percent: int` | proprietà | `natureIncreasePercent` |
| `pc_box_count: int` | proprietà | `pcBoxCount` |
| `pc_box_size: int` | proprietà | `pcBoxSize` |
| `shiny_odds: int` | proprietà | `shinyOdds` |
| `stat_base_multiplier: int` | proprietà | `statBaseMultiplier` |
| `stat_ev_divisor: int` | proprietà | `statEvDivisor` |
| `stat_flat_bonus: int` | proprietà | `statFlatBonus` |
| `stat_level_divisor: int` | proprietà | `statLevelDivisor` |

### HealEffect

**Classe C++:** `HealEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `percent_of_max_hp: int` | proprietà | `percentOfMaxHp` |

### HealHpEffect

**Classe C++:** `HealHpEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `amount: int` | proprietà | `amount` |
| `full: bool` | proprietà | `full` |

### HeldItemData

**Classe C++:** `HeldItemData`

| Membro | Tipo | C++ |
|---|---|---|
| `boost_category: str` | proprietà | `boostCategory` |
| `boost_multiplier: float` | proprietà | `boostMultiplier` |
| `boost_type: int or None` | proprietà | `boostType` |
| `category_multiplier: float` | proprietà | `categoryMultiplier` |
| `consume: bool` | proprietà | `consume` |
| `contact_damage_percent: int` | proprietà | `contactDamagePercent` |
| `damage_multiplier: float` | proprietà | `damageMultiplier` |
| `heal_percent_max_hp: int` | proprietà | `healPercentMaxHp` |
| `hp_below_percent: int` | proprietà | `hpBelowPercent` |
| `recoil_percent: int` | proprietà | `recoilPercent` |
| `share_experience_percent: int` | proprietà | `shareExperiencePercent` |
| `stage_boost_stages: int` | proprietà | `stageBoostStages` |
| `stage_boost_stat: StageStat or None` | proprietà | `stageBoostStat` |
| `survive_at_full: bool` | proprietà | `surviveAtFull` |
| `trigger: HeldTrigger or None` | proprietà | `trigger` |

### InfatuateEffect

**Classe C++:** `InfatuateEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `chance_percent: int` | proprietà | `chancePercent` |

### InflictConfusionEffect

**Classe C++:** `InflictConfusionEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `chance_percent: int` | proprietà | `chancePercent` |
| `target: EffectTarget` | proprietà | `target` |

### InflictStatusEffect

**Classe C++:** `InflictStatusEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `chance_percent: int` | proprietà | `chancePercent` |
| `status: Status` | proprietà | `status` |
| `target: EffectTarget` | proprietà | `target` |

### ItemData

**Classe C++:** `ItemData`

| Membro | Tipo | C++ |
|---|---|---|
| `category: ItemCategory` | proprietà | `category` |
| `effects: list[HealHpEffect or CureStatusEffect or ReviveEffect or RestorePpEffect or GainLevelsEffect or CatchEffect or TeachMoveEffect or EvolveEffect or AddEvEffect or RaisePpEffect]` | proprietà | `effects` |
| `held: HeldItemData or None` | proprietà | `held` |
| `id: str` | proprietà | `id` |
| `max_stack: int` | proprietà | `maxStack` |
| `price: int` | proprietà | `price` |
| `repel: RepelData or None` | proprietà | `repel` |
| `rod: RodData or None` | proprietà | `rod` |

### LearnsetEntry

**Classe C++:** `LearnsetEntry`

| Membro | Tipo | C++ |
|---|---|---|
| `level: int` | proprietà | `level` |
| `move_id: str` | proprietà | `moveId` |

### LowHpBoostAbility

**Classe C++:** `LowHpBoostAbility`

| Membro | Tipo | C++ |
|---|---|---|
| `hp_below_percent: int` | proprietà | `hpBelowPercent` |
| `move_type: int` | proprietà | `moveType` |
| `multiplier: float` | proprietà | `multiplier` |

### MapData

**Classe C++:** `MapData`

| Membro | Tipo | C++ |
|---|---|---|
| `buildings: list[BuildingPlacement]` | proprietà | `buildings` |
| `events: list[EventPlacement]` | proprietà | `events` |
| `exits: list[MapExit]` | proprietà | `exits` |
| `height: int` | proprietà | `height` |
| `id: str` | proprietà | `id` |
| `name_key: str` | proprietà | `nameKey` |
| `pickups: list[PickupPlacement]` | proprietà | `pickups` |
| `talkers: list[TalkerPlacement]` | proprietà | `talkers` |
| `tiles: list[str]` | proprietà | `tiles` |
| `trainers: list[TrainerPlacement]` | proprietà | `trainers` |
| `width: int` | proprietà | `width` |
| `building_covering(key: Position) -> BuildingPlacement or None` | metodo | `buildingCovering` |
| `building_with_door_at(key: Position) -> BuildingPlacement or None` | metodo | `buildingWithDoorAt` |
| `event_at(key: Position) -> EventPlacement or None` | metodo | `eventAt` |
| `exit_at(key: Position) -> MapExit or None` | metodo | `exitAt` |
| `find_trainer(key: str) -> TrainerPlacement or None` | metodo | `findTrainer` |
| `in_bounds(position: Position) -> bool` | metodo | `inBounds` |
| `pickup_at(key: Position) -> PickupPlacement or None` | metodo | `pickupAt` |
| `talker_at(key: Position) -> TalkerPlacement or None` | metodo | `talkerAt` |
| `tile_id_at(position: Position) -> str` | metodo | `tileIdAt` |
| `trainer_at(key: Position) -> TrainerPlacement or None` | metodo | `trainerAt` |

### MapExit

**Classe C++:** `MapExit`

| Membro | Tipo | C++ |
|---|---|---|
| `at: Position` | proprietà | `at` |
| `conditions: list[str]` | proprietà | `conditions` |
| `to: Position` | proprietà | `to` |
| `to_map: str` | proprietà | `toMap` |

### MoveData

**Classe C++:** `MoveData`

| Membro | Tipo | C++ |
|---|---|---|
| `accuracy: int` | proprietà | `accuracy` |
| `category: MoveCategory` | proprietà | `category` |
| `effects: list[InflictStatusEffect or StatStageEffect or DrainEffect or RecoilEffect or HealEffect or MultiHitEffect or CriticalStageEffect or FlinchEffect or RecoilMaxHpEffect or SetWeatherEffect or FixedDamageEffect or OneHitKoEffect or ProtectEffect or InflictConfusionEffect or ChargeEffect or TrapEffect or InfatuateEffect or SwitchOutEffect or ScreenEffect or TransformEffect or CopyMoveEffect or CallMoveEffect or SetTerrainEffect]` | proprietà | `effects` |
| `hm: bool` | proprietà | `hm` |
| `id: str` | proprietà | `id` |
| `never_misses: bool` | proprietà | `neverMisses` |
| `power: int` | proprietà | `power` |
| `pp: int` | proprietà | `pp` |
| `priority: int` | proprietà | `priority` |
| `target: MoveTarget` | proprietà | `target` |
| `type: int` | proprietà | `type` |
| `typeless: bool` | proprietà | `typeless` |

### MultiHitEffect

**Classe C++:** `MultiHitEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `max_hits: int` | proprietà | `maxHits` |
| `min_hits: int` | proprietà | `minHits` |

### Nature

**Classe C++:** `Nature`

| Membro | Tipo | C++ |
|---|---|---|
| `decrease: Stat or None` | proprietà | `decrease` |
| `id: str` | proprietà | `id` |
| `increase: Stat or None` | proprietà | `increase` |
| `is_neutral: bool` | proprietà | `isNeutral` |
| `modifier_percent(stat: Stat, cfg: GameConfig) -> int` | metodo | `modifierPercent` |

### NewGameConfig

**Classe C++:** `NewGameConfig`

| Membro | Tipo | C++ |
|---|---|---|
| `bag: list[BagEntry]` | proprietà | `bag` |
| `facing: Direction` | proprietà | `facing` |
| `flags: list[str]` | proprietà | `flags` |
| `money: int` | proprietà | `money` |
| `party: list[PokemonSpec]` | proprietà | `party` |
| `start: Location or None` | proprietà | `start` |

### OneHitKoEffect

**Classe C++:** `OneHitKoEffect`

—

### PickupPlacement

**Classe C++:** `PickupPlacement`

| Membro | Tipo | C++ |
|---|---|---|
| `at: Position` | proprietà | `at` |
| `conditions: list[str]` | proprietà | `conditions` |
| `id: str` | proprietà | `id` |
| `item_id: str` | proprietà | `itemId` |
| `quantity: int` | proprietà | `quantity` |

### ProtectEffect

**Classe C++:** `ProtectEffect`

—

### QuestData

**Classe C++:** `QuestData`

| Membro | Tipo | C++ |
|---|---|---|
| `conditions: list[str]` | proprietà | `conditions` |
| `description_key: str` | proprietà | `descriptionKey` |
| `id: str` | proprietà | `id` |
| `name_key: str` | proprietà | `nameKey` |
| `objectives: list[QuestObjective]` | proprietà | `objectives` |
| `rewards: QuestRewards` | proprietà | `rewards` |

### QuestItemReward

**Classe C++:** `QuestItemReward`

| Membro | Tipo | C++ |
|---|---|---|
| `QuestItemReward()` | costruttore | `QuestItemReward` |
| `quantity: int` | proprietà (l/s) | `quantity` |
| `item_id: str` | costante | — |

### QuestObjective

**Classe C++:** `QuestObjective`

| Membro | Tipo | C++ |
|---|---|---|
| `conditions: list[str]` | proprietà | `conditions` |
| `id: str` | proprietà | `id` |
| `text_key: str` | proprietà | `textKey` |

### QuestRewards

**Classe C++:** `QuestRewards`

| Membro | Tipo | C++ |
|---|---|---|
| `flags: list[str]` | proprietà | `flags` |
| `items: list[QuestItemReward]` | proprietà | `items` |
| `money: int` | proprietà | `money` |

### RaisePpEffect

**Classe C++:** `RaisePpEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `max_ups: int` | proprietà | `maxUps` |
| `percent_per_up: int` | proprietà | `percentPerUp` |

### RecoilEffect

**Classe C++:** `RecoilEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `percent_of_damage: int` | proprietà | `percentOfDamage` |

### RecoilMaxHpEffect

**Classe C++:** `RecoilMaxHpEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `percent_of_max_hp: int` | proprietà | `percentOfMaxHp` |

### ReflectStatusAbility

**Classe C++:** `ReflectStatusAbility`

—

### RepelData

**Classe C++:** `RepelData`

| Membro | Tipo | C++ |
|---|---|---|
| `steps: int` | proprietà | `steps` |

### RestorePpEffect

**Classe C++:** `RestorePpEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `all_moves: bool` | proprietà | `allMoves` |
| `amount: int` | proprietà | `amount` |

### ReviveEffect

**Classe C++:** `ReviveEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `percent_of_max_hp: int` | proprietà | `percentOfMaxHp` |

### RodData

**Classe C++:** `RodData`

| Membro | Tipo | C++ |
|---|---|---|
| `bite_chance: int` | proprietà | `biteChance` |
| `encounter_kind: str` | proprietà | `encounterKind` |

### ScreenEffect

**Classe C++:** `ScreenEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `category: MoveCategory` | proprietà | `category` |
| `multiplier: float` | proprietà | `multiplier` |
| `turns: int` | proprietà | `turns` |

### SetTerrainEffect

**Classe C++:** `SetTerrainEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `terrain_id: str` | proprietà | `terrainId` |

### SetWeatherEffect

**Classe C++:** `SetWeatherEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `weather_id: str` | proprietà | `weatherId` |

### ShopData

**Classe C++:** `ShopData`

| Membro | Tipo | C++ |
|---|---|---|
| `id: str` | proprietà | `id` |
| `name_key: str` | proprietà | `nameKey` |
| `stock: list[ShopEntry]` | proprietà | `stock` |

### ShopEntry

**Classe C++:** `ShopEntry`

| Membro | Tipo | C++ |
|---|---|---|
| `item_id: str` | proprietà | `itemId` |
| `price: int` | proprietà | `price` |

### SpeciesData

**Classe C++:** `SpeciesData`

| Membro | Tipo | C++ |
|---|---|---|
| `abilities: list[str]` | proprietà | `abilities` |
| `base_experience: int` | proprietà | `baseExperience` |
| `base_stats: Annotated[list[int], 'FixedSize(6)']` | proprietà | `baseStats` |
| `battle_forms: list[BattleForm]` | proprietà | `battleForms` |
| `catch_rate: int` | proprietà | `catchRate` |
| `dex_number: int` | proprietà | `dexNumber` |
| `egg_groups: list[str]` | proprietà | `eggGroups` |
| `encounters: list[SpeciesEncounter]` | proprietà | `encounters` |
| `ev_yield: Annotated[list[int], 'FixedSize(6)']` | proprietà | `evYield` |
| `evolutions: list[Evolution]` | proprietà | `evolutions` |
| `form_of: str` | proprietà | `formOf` |
| `growth_rate_id: str` | proprietà | `growthRateId` |
| `hatch_steps: int` | proprietà | `hatchSteps` |
| `height_dm: int` | proprietà | `heightDm` |
| `hidden_abilities: list[str]` | proprietà | `hiddenAbilities` |
| `id: str` | proprietà | `id` |
| `learnset: list[LearnsetEntry]` | proprietà | `learnset` |
| `machine_moves: list[str]` | proprietà | `machineMoves` |
| `male_percent: float or None` | proprietà | `malePercent` |
| `types: list[int]` | proprietà | `types` |
| `weight_hg: int` | proprietà | `weightHg` |

### SpeciesEncounter

**Classe C++:** `SpeciesEncounter`

| Membro | Tipo | C++ |
|---|---|---|
| `kind: str` | proprietà | `kind` |
| `map_id: str` | proprietà | `mapId` |
| `max_level: int` | proprietà | `maxLevel` |
| `min_level: int` | proprietà | `minLevel` |
| `periods: list[str]` | proprietà | `periods` |
| `weight: int` | proprietà | `weight` |

### StandardEvent

| Membro | Tipo |
|---|---|
| `StandardEvent(id: str)` | costruttore |
| `id() -> str` | metodo |
| `run(context: EventContext) -> None` | metodo |

### StatStageEffect

**Classe C++:** `StatStageEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `chance_percent: int` | proprietà | `chancePercent` |
| `stages: int` | proprietà | `stages` |
| `stat: StageStat` | proprietà | `stat` |
| `target: EffectTarget` | proprietà | `target` |

### Status

**Classe C++:** `Status`

| Membro | Tipo | C++ |
|---|---|---|
| `Status()` | costruttore | `Status` |
| `Status(id: str)` | costruttore | `Status` |
| `id: str` | proprietà | `id` |
| `is_none: bool` | proprietà | `isNone` |
| `BAD_POISON: Status` | costante | — |
| `BURN: Status` | costante | — |
| `FREEZE: Status` | costante | — |
| `NONE: Status` | costante | — |
| `PARALYSIS: Status` | costante | — |
| `POISON: Status` | costante | — |
| `SLEEP: Status` | costante | — |

### StatusImmunityAbility

**Classe C++:** `StatusImmunityAbility`

| Membro | Tipo | C++ |
|---|---|---|
| `statuses: list[Status]` | proprietà | `statuses` |

### SwitchOutEffect

**Classe C++:** `SwitchOutEffect`

—

### TalkerPlacement

**Classe C++:** `TalkerPlacement`

| Membro | Tipo | C++ |
|---|---|---|
| `at: Position` | proprietà | `at` |
| `conditions: list[str]` | proprietà | `conditions` |
| `id: str` | proprietà | `id` |
| `sets_flags: list[str]` | proprietà | `setsFlags` |
| `text_key: str` | proprietà | `textKey` |

### TeachMoveEffect

**Classe C++:** `TeachMoveEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `move_id: str` | proprietà | `moveId` |

### TerrainData

**Classe C++:** `TerrainData`

| Membro | Tipo | C++ |
|---|---|---|
| `blocked_statuses: list[Status]` | proprietà | `blockedStatuses` |
| `damage_multipliers: dict[int, float]` | proprietà | `damageMultipliers` |
| `heal_denominator: int` | proprietà | `healDenominator` |
| `id: str` | proprietà | `id` |
| `turns: int` | proprietà | `turns` |

### TileData

**Classe C++:** `TileData`

| Membro | Tipo | C++ |
|---|---|---|
| `becomes: str` | proprietà | `becomes` |
| `break_with: str` | proprietà | `breakWith` |
| `encounter: str` | proprietà | `encounter` |
| `encounter_chance: int` | proprietà | `encounterChance` |
| `id: str` | proprietà | `id` |
| `kind: TileKind` | proprietà | `kind` |
| `requires_move: str` | proprietà | `requiresMove` |
| `symbol: str` | proprietà | `symbol` |

### TimePeriod

**Classe C++:** `TimePeriod`

| Membro | Tipo | C++ |
|---|---|---|
| `end_hour: int` | proprietà | — |
| `id: str` | proprietà | `id` |
| `start_hour: int` | proprietà | `startHour` |
| `contains(hour: int) -> bool` | metodo | `contains` |

### TrainerData

**Classe C++:** `TrainerData`

| Membro | Tipo | C++ |
|---|---|---|
| `active_per_side: int or None` | proprietà | `activePerSide` |
| `ai_id: str` | proprietà | `aiId` |
| `bag: list[BagEntry]` | proprietà | `bag` |
| `dialogue: dict[str, str]` | proprietà | `dialogue` |
| `gender: Gender` | proprietà | `gender` |
| `id: str` | proprietà | `id` |
| `name_key: str` | proprietà | `nameKey` |
| `obedience_level: int` | proprietà | `obedienceLevel` |
| `party: list[PokemonSpec]` | proprietà | `party` |
| `reward: int` | proprietà | `reward` |
| `trainer_class: str` | proprietà | `trainerClass` |

### TrainerPlacement

**Classe C++:** `TrainerPlacement`

| Membro | Tipo | C++ |
|---|---|---|
| `at: Position` | proprietà | `at` |
| `badge: str` | proprietà | `badge` |
| `conditions: list[str]` | proprietà | `conditions` |
| `facing: Direction` | proprietà | `facing` |
| `sets_flags: list[str]` | proprietà | `setsFlags` |
| `sight: int` | proprietà | `sight` |
| `trainer_id: str` | proprietà | `trainerId` |

### TransformEffect

**Classe C++:** `TransformEffect`

—

### TrapEffect

**Classe C++:** `TrapEffect`

| Membro | Tipo | C++ |
|---|---|---|
| `max_turns: int` | proprietà | `maxTurns` |
| `min_turns: int` | proprietà | `minTurns` |

### TypeImmunityAbility

**Classe C++:** `TypeImmunityAbility`

| Membro | Tipo | C++ |
|---|---|---|
| `move_type: int` | proprietà | `moveType` |

### WeatherData

**Classe C++:** `WeatherData`

| Membro | Tipo | C++ |
|---|---|---|
| `damage_multipliers: dict[int, float]` | proprietà | `damageMultipliers` |
| `id: str` | proprietà | `id` |
| `immune_types: list[int]` | proprietà | `immuneTypes` |
| `residual_denominator: int` | proprietà | `residualDenominator` |
| `turns: int` | proprietà | `turns` |

### WorldConfig

**Classe C++:** `WorldConfig`

| Membro | Tipo | C++ |
|---|---|---|
| `building_kinds: list[str]` | proprietà | `buildingKinds` |
| `clock: ClockConfig` | proprietà | `clock` |
| `defeat: DefeatRule` | proprietà | `defeat` |
| `encounter_groups: dict[str, list[EncounterGroupOption]]` | proprietà | `encounterGroups` |
| `flags: list[str]` | proprietà | `flags` |
| `fly_points: list[FlyPoint]` | proprietà | `flyPoints` |
| `sell_percent: int` | proprietà | `sellPercent` |
| `start_map: str` | proprietà | `startMap` |
| `start_position: Position` | proprietà | `startPosition` |
| `tiles: list[TileData]` | proprietà | `tiles` |
| `time_of_day: list[TimePeriod]` | proprietà | `timeOfDay` |
| `find_fly_point(id: str) -> FlyPoint or None` | metodo | `findFlyPoint` |
| `find_period(id: str) -> TimePeriod or None` | metodo | `findPeriod` |
| `find_tile(id: str) -> TileData or None` | metodo | `findTile` |

## Risultati e viste

### BattleChange

**Classe C++:** `BattleChange`

| Membro | Tipo | C++ |
|---|---|---|
| `fighter: BattleFighter` | proprietà | `fighter` |
| `kind: BattleChangeKind` | proprietà | `kind` |
| `type_id: str` | proprietà | `typeId` |

### BattleFighter

**Classe C++:** `BattleFighter`

| Membro | Tipo | C++ |
|---|---|---|
| `fainted: bool` | proprietà | `fainted` |
| `hp: int` | proprietà | `hp` |
| `level: int` | proprietà | `level` |
| `max_hp: int` | proprietà | `maxHp` |
| `name: str` | proprietà | `name` |
| `side: int` | proprietà | `side` |
| `slot: int` | proprietà | `slot` |
| `species: str` | proprietà | `species` |
| `status: str` | proprietà | `status` |

### BattleFinished

**Classe C++:** `BattleFinished`

| Membro | Tipo | C++ |
|---|---|---|
| `error: str` | proprietà | `error` |
| `outcome: BattleOutcome` | proprietà | `outcome` |

### BattleItemOption

**Classe C++:** `BattleItemOption`

| Membro | Tipo | C++ |
|---|---|---|
| `ball: bool` | proprietà | `ball` |
| `count: int` | proprietà | `count` |
| `id: str` | proprietà | `id` |
| `name: str` | proprietà | `name` |
| `targets: list[BattleMemberOption]` | proprietà | `targets` |

### BattleMemberOption

**Classe C++:** `BattleMemberOption`

| Membro | Tipo | C++ |
|---|---|---|
| `detail: str` | proprietà | `detail` |
| `index: int` | proprietà | `index` |
| `label: str` | proprietà | `label` |

### BattleMenu

**Classe C++:** `BattleMenu`

| Membro | Tipo | C++ |
|---|---|---|
| `bench: list[BattleMemberOption]` | proprietà | `bench` |
| `can_run: bool` | proprietà | `canRun` |
| `can_switch: bool` | proprietà | `canSwitch` |
| `forced_switch: bool` | proprietà | `forcedSwitch` |
| `items: list[BattleItemOption]` | proprietà | `items` |
| `moves: list[BattleMoveOption]` | proprietà | `moves` |
| `slot: int` | proprietà | `slot` |

### BattleMoveOption

**Classe C++:** `BattleMoveOption`

| Membro | Tipo | C++ |
|---|---|---|
| `index: int` | proprietà | `index` |
| `max_pp: int` | proprietà | `maxPp` |
| `name: str` | proprietà | `name` |
| `needs_target: bool` | proprietà | `needsTarget` |
| `pp: int` | proprietà | `pp` |
| `type_id: str` | proprietà | `typeId` |
| `type_name: str` | proprietà | `typeName` |

### BattlePrompt

**Classe C++:** `BattlePrompt`

| Membro | Tipo | C++ |
|---|---|---|
| `fighters: list[BattleFighter]` | proprietà | `fighters` |
| `menu: BattleMenu` | proprietà | `menu` |

### BattleStep

**Classe C++:** `BattleStep`

| Membro | Tipo | C++ |
|---|---|---|
| `change: BattleChange or None` | proprietà | `change` |
| `message: str` | proprietà | `message` |

### CompletedQuest

**Classe C++:** `CompletedQuest`

| Membro | Tipo | C++ |
|---|---|---|
| `id: str` | proprietà | `id` |
| `reward: QuestReward` | proprietà | `reward` |

### ConfirmResult

**Classe C++:** `ConfirmResult`

| Membro | Tipo | C++ |
|---|---|---|
| `event: TriggeredEvent or None` | proprietà | `event` |
| `item_id: str` | proprietà | `itemId` |
| `outcome: ConfirmOutcome` | proprietà | `outcome` |
| `quantity: int` | proprietà | `quantity` |
| `text_key: str` | proprietà | `textKey` |

### DefeatResult

**Classe C++:** `DefeatResult`

| Membro | Tipo | C++ |
|---|---|---|
| `at_last_center: bool` | proprietà | `atLastCenter` |
| `destination: Location` | proprietà | `destination` |
| `money_lost: int` | proprietà | `moneyLost` |

### DescriptiveContext

**Classe C++:** `DescriptiveContext`

| Membro | Tipo | C++ |
|---|---|---|
| `events: DescriptiveEventService` | proprietà | `events` |
| `game: GameContext` | proprietà | `game` |
| `player: Player` | proprietà | `player` |

### DexEntry

**Classe C++:** `DexEntry`

| Membro | Tipo | C++ |
|---|---|---|
| `dex_number: int` | proprietà | `dexNumber` |
| `species_id: str` | proprietà | `speciesId` |
| `status: DexStatus` | proprietà | `status` |

### EncounterEntry

**Classe C++:** `EncounterEntry`

| Membro | Tipo | C++ |
|---|---|---|
| `max_level: int` | proprietà | `maxLevel` |
| `min_level: int` | proprietà | `minLevel` |
| `species_id: str` | proprietà | `speciesId` |
| `weight: int` | proprietà | `weight` |

### EventContext

**Classe C++:** `EventContext`

| Membro | Tipo | C++ |
|---|---|---|
| `amount: int` | proprietà | `amount` |
| `game: GameContext` | proprietà | `game` |
| `index: int or None` | proprietà | `index` |
| `player: Player` | proprietà | `player` |
| `subject: str` | proprietà | `subject` |

### EventNotice

**Classe C++:** `EventNotice`

| Membro | Tipo | C++ |
|---|---|---|
| `amount: int` | proprietà | `amount` |
| `id: str` | proprietà | `id` |
| `index: int or None` | proprietà | `index` |
| `subject: str` | proprietà | `subject` |

### HistoryEntry

**Classe C++:** `HistoryEntry`

| Membro | Tipo | C++ |
|---|---|---|
| `kind: HistoryKind` | proprietà | `kind` |
| `move_id: str` | proprietà | `moveId` |
| `side: int` | proprietà | `side` |
| `slot: int` | proprietà | `slot` |
| `target_uid: int` | proprietà | `targetUid` |
| `turn: int` | proprietà | `turn` |
| `uid: int` | proprietà | `uid` |

### InteractionResult

**Classe C++:** `InteractionResult`

| Membro | Tipo | C++ |
|---|---|---|
| `event_id: str` | proprietà | `eventId` |
| `id: str` | proprietà | `id` |
| `item_id: str` | proprietà | `itemId` |
| `kind: InteractionKind` | proprietà | `kind` |
| `quantity: int` | proprietà | `quantity` |
| `text_key: str` | proprietà | `textKey` |

### ItemUseContext

**Classe C++:** `ItemUseContext`

| Membro | Tipo | C++ |
|---|---|---|
| `ItemUseContext(move_slot: int or None = None, replace_move_slot: int or None = None)` | costruttore | `ItemUseContext` |
| `move_slot: int or None` | proprietà (l/s) | `moveSlot` |
| `replace_move_slot: int or None` | proprietà (l/s) | `replaceMoveSlot` |

### ItemUseResult

**Classe C++:** `ItemUseResult`

| Membro | Tipo | C++ |
|---|---|---|
| `evolved_into: str or None` | proprietà | `evolvedInto` |
| `level_up: LevelUpResult or None` | proprietà | `levelUp` |
| `messages: list[str]` | proprietà | `messages` |
| `used: bool` | proprietà | `used` |

### MoveCheck

**Classe C++:** `MoveCheck`

| Membro | Tipo | C++ |
|---|---|---|
| `allowed: bool` | proprietà | `allowed` |
| `outcome: MoveOutcome` | proprietà | `outcome` |
| `required_move: str` | proprietà | `requiredMove` |
| `used_move: str` | proprietà | `usedMove` |

### NativeBattleAI

| Membro | Tipo |
|---|---|
| `choose_action(battle: Battle, side: int, slot: int) -> BattleAction` | metodo |
| `choose_switch(battle: Battle, side: int) -> int` | metodo |

### NativeBattleController

| Membro | Tipo |
|---|---|
| `choose_action(battle: Battle) -> BattleAction` | metodo |
| `choose_switch(battle: Battle) -> int` | metodo |

### NativeBattleObserver

| Membro | Tipo |
|---|---|
| `on_event(event: BattleEvent) -> None` | metodo |

### ObjectiveState

**Classe C++:** `ObjectiveState`

| Membro | Tipo | C++ |
|---|---|---|
| `done: bool` | proprietà | `done` |
| `id: str` | proprietà | `id` |
| `text_key: str` | proprietà | `textKey` |

### PcLocation

**Classe C++:** `PcLocation`

| Membro | Tipo | C++ |
|---|---|---|
| `box: int` | proprietà | `box` |
| `slot: int` | proprietà | `slot` |

### PcSlotView

**Classe C++:** `PcSlotView`

| Membro | Tipo | C++ |
|---|---|---|
| `level: int` | proprietà | `level` |
| `nickname: str` | proprietà | `nickname` |
| `slot: int` | proprietà | `slot` |
| `species_id: str` | proprietà | `speciesId` |

### PokemonTradeResult

**Classe C++:** `PokemonTradeResult`

| Membro | Tipo | C++ |
|---|---|---|
| `first_evolved_into: str or None` | proprietà | `firstEvolvedInto` |
| `second_evolved_into: str or None` | proprietà | `secondEvolvedInto` |

### QuestProgress

**Classe C++:** `QuestProgress`

| Membro | Tipo | C++ |
|---|---|---|
| `completed: list[CompletedQuest]` | proprietà | `completed` |
| `empty: bool` | proprietà | `empty` |
| `started: list[str]` | proprietà | `started` |

### QuestReward

**Classe C++:** `QuestReward`

| Membro | Tipo | C++ |
|---|---|---|
| `items: list[QuestItemReward]` | proprietà | `items` |
| `money: int` | proprietà | `money` |
| `not_given: list[QuestItemReward]` | proprietà | `notGiven` |

### SaveSlotInfo

**Classe C++:** `SaveSlotInfo`

| Membro | Tipo | C++ |
|---|---|---|
| `error: str` | proprietà | `error` |
| `file: Path` | proprietà | `file` |
| `modified: float` | proprietà | `modified` |
| `slot: str` | proprietà | `slot` |
| `summary: SaveSummary` | proprietà | `summary` |
| `valid: bool` | proprietà | `valid` |

### SaveSummary

**Classe C++:** `SaveSummary`

| Membro | Tipo | C++ |
|---|---|---|
| `badges: int` | proprietà | `badges` |
| `map_id: str` | proprietà | `mapId` |
| `money: int` | proprietà | `money` |
| `party_size: int` | proprietà | `partySize` |
| `play_time_seconds: int` | proprietà | `playTimeSeconds` |
| `player_name: str` | proprietà | `playerName` |
| `pokedex_caught: int` | proprietà | `pokedexCaught` |
| `version: int` | proprietà | `version` |

### StatusCounter

| Membro | Tipo |
|---|---|
| `StatusCounter(value: int = 0)` | costruttore |
| `value: int` | proprietà (l/s) |

### StatusTurn

**Classe C++:** `StatusTurn`

| Membro | Tipo | C++ |
|---|---|---|
| `StatusTurn(acts: bool = True, cure: bool = False, event: str = '')` | costruttore | `StatusTurn` |
| `acts: bool` | costante | — |
| `cure: bool` | costante | — |
| `event: str` | costante | — |

### StepResult

**Classe C++:** `StepResult`

| Membro | Tipo | C++ |
|---|---|---|
| `event: TriggeredEvent or None` | proprietà | `event` |
| `moved: bool` | proprietà | `moved` |
| `outcome: StepOutcome` | proprietà | `outcome` |
| `required_move: str` | proprietà | `requiredMove` |
| `trainer_id: str or None` | proprietà | `trainerId` |
| `wild: list[Pokemon]` | proprietà | `wild` |
| `wild_encounter: bool` | proprietà | `wildEncounter` |

### TriggeredEvent

**Classe C++:** `TriggeredEvent`

| Membro | Tipo | C++ |
|---|---|---|
| `id: str` | proprietà | `id` |
| `text_key: str` | proprietà | `textKey` |

### ViewActor

**Classe C++:** `ViewActor`

| Membro | Tipo | C++ |
|---|---|---|
| `at: Position` | proprietà | `at` |
| `facing: Direction` | proprietà | `facing` |
| `id: str` | proprietà | `id` |

### ViewBuilding

**Classe C++:** `ViewBuilding`

| Membro | Tipo | C++ |
|---|---|---|
| `door: Position` | proprietà | `door` |
| `facade: list[str]` | proprietà | `facade` |
| `height: int` | proprietà | `height` |
| `id: str` | proprietà | `id` |
| `kind: str` | proprietà | `kind` |
| `name_key: str` | proprietà | `nameKey` |
| `origin: Position` | proprietà | `origin` |
| `width: int` | proprietà | `width` |

### WorldView

**Classe C++:** `WorldView`

| Membro | Tipo | C++ |
|---|---|---|
| `buildings: list[ViewBuilding]` | proprietà | `buildings` |
| `can_enter: bool` | proprietà | `canEnter` |
| `can_heal: bool` | proprietà | `canHeal` |
| `can_leave: bool` | proprietà | `canLeave` |
| `exit: Position` | proprietà | `exit` |
| `height: int` | proprietà | `height` |
| `interior: bool` | proprietà | `interior` |
| `map_id: str` | proprietà | `mapId` |
| `name_key: str` | proprietà | `nameKey` |
| `pickups: list[ViewActor]` | proprietà | `pickups` |
| `player: ViewActor` | proprietà | `player` |
| `room_kind: str` | proprietà | `roomKind` |
| `talkers: list[ViewActor]` | proprietà | `talkers` |
| `tiles: list[str]` | proprietà | `tiles` |
| `trainers: list[ViewActor]` | proprietà | `trainers` |
| `width: int` | proprietà | `width` |

## Enum

Ogni enum si usa come `Enum.MEMBRO`, per esempio `Direction.UP`.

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

## Errori

Derivano tutti da `RuntimeError`. `std::out_of_range` di C++ diventa `IndexError` e `std::invalid_argument` diventa `ValueError`.

- `DataError`
- `SaveError`
- `WorldError`

## Funzioni

Funzioni libere del modulo `pokelib`.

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
