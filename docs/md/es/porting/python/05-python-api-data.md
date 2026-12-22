# API de Python: datos, valores y enums

volver a la [guía de Python](01-python.md)

<!-- Generado por scripts/build_python_api.py a partir de porting/Python/pokelib/_native.pyi. No editar a mano. -->

Los datos de solo lectura (especies, movimientos, objetos, mapas, configuración), las estructuras de resultado que devuelven los servicios, los enums y las funciones libres.

**Cómo leer las tablas.** Los tipos son tipos de Python; `X or None` significa el valor o `None`. Los parámetros se pueden pasar por nombre con los nombres indicados. Los miembros `propiedad` se leen sin paréntesis; `propiedad (l/e)` se pueden asignar. Las listas y estructuras que devuelven las propiedades son copias.

## Estructuras de datos (solo lectura)

### AbilityData

**Clase C++:** `AbilityData`

| Miembro | Tipo | C++ |
|---|---|---|
| `effects: list[TypeImmunityAbility or LowHpBoostAbility or ContactStatusAbility or StatusImmunityAbility or EncounterRateAbility or EntryStatStageAbility or ReflectStatusAbility]` | propiedad | `effects` |
| `id: str` | propiedad | `id` |

### AddEvEffect

**Clase C++:** `AddEvEffect`

| Miembro | Tipo | C++ |
|---|---|---|
| `amount: int` | propiedad | `amount` |
| `limit: int` | propiedad | `limit` |
| `stat: Stat` | propiedad | `stat` |

### BattleConfig

**Clase C++:** `BattleConfig`

| Miembro | Tipo | C++ |
|---|---|---|
| `active_per_side: int` | propiedad | `activePerSide` |
| `ai_heal_below_percent: int` | propiedad | `aiHealBelowPercent` |
| `ai_switch_chance_percent: int` | propiedad | `aiSwitchChancePercent` |
| `ai_switch_threat_multiplier: float` | propiedad | `aiSwitchThreatMultiplier` |
| `bad_poison_damage_denominator: int` | propiedad | `badPoisonDamageDenominator` |
| `burn_attack_multiplier: float` | propiedad | `burnAttackMultiplier` |
| `burn_damage_denominator: int` | propiedad | `burnDamageDenominator` |
| `catch_guaranteed_above: int` | propiedad | `catchGuaranteedAbove` |
| `catch_other_status_bonus: float` | propiedad | `catchOtherStatusBonus` |
| `catch_roll_range: int` | propiedad | `catchRollRange` |
| `catch_shake_denominator: float` | propiedad | `catchShakeDenominator` |
| `catch_shake_numerator: float` | propiedad | `catchShakeNumerator` |
| `catch_shakes: int` | propiedad | `catchShakes` |
| `catch_sleep_freeze_bonus: float` | propiedad | `catchSleepFreezeBonus` |
| `confusion_max_turns: int` | propiedad | `confusionMaxTurns` |
| `confusion_min_turns: int` | propiedad | `confusionMinTurns` |
| `confusion_self_hit_percent: int` | propiedad | `confusionSelfHitPercent` |
| `confusion_self_hit_power: int` | propiedad | `confusionSelfHitPower` |
| `critical_multiplier: float` | propiedad | `criticalMultiplier` |
| `critical_stage_denominators: list[int]` | propiedad | `criticalStageDenominators` |
| `custom_statuses: list[str]` | propiedad | `customStatuses` |
| `escape_attempt_bonus: int` | propiedad | `escapeAttemptBonus` |
| `escape_roll_range: int` | propiedad | `escapeRollRange` |
| `escape_speed_factor: int` | propiedad | `escapeSpeedFactor` |
| `experience_divisor: int` | propiedad | `experienceDivisor` |
| `grounded_except_type: str` | propiedad | `groundedExceptType` |
| `infatuation_immobilize_percent: int` | propiedad | `infatuationImmobilizePercent` |
| `paralysis_full_paralysis_percent: int` | propiedad | `paralysisFullParalysisPercent` |
| `poison_damage_denominator: int` | propiedad | `poisonDamageDenominator` |
| `random_damage_max_percent: int` | propiedad | `randomDamageMaxPercent` |
| `random_damage_min_percent: int` | propiedad | `randomDamageMinPercent` |
| `sleep_max_turns: int` | propiedad | `sleepMaxTurns` |
| `sleep_min_turns: int` | propiedad | `sleepMinTurns` |
| `spread_damage_multiplier: float` | propiedad | `spreadDamageMultiplier` |
| `stab_multiplier: float` | propiedad | `stabMultiplier` |
| `stat_stage_limit: int` | propiedad | `statStageLimit` |
| `status_immune_types: dict[Status, list[int]]` | propiedad | `statusImmuneTypes` |
| `struggle_move: str` | propiedad | `struggleMove` |
| `terrains: list[TerrainData]` | propiedad | `terrains` |
| `thaw_percent: int` | propiedad | `thawPercent` |
| `trainer_experience_percent: int` | propiedad | `trainerExperiencePercent` |
| `trap_damage_denominator: int` | propiedad | `trapDamageDenominator` |
| `weathers: list[WeatherData]` | propiedad | `weathers` |
| `find_status(id: str) -> Status or None` | método | `findStatus` |
| `find_terrain(id: str) -> TerrainData or None` | método | `findTerrain` |
| `find_weather(id: str) -> WeatherData or None` | método | `findWeather` |

### BattleForm

**Clase C++:** `BattleForm`

| Miembro | Tipo | C++ |
|---|---|---|
| `hp_below_percent: int` | propiedad | `hpBelowPercent` |
| `item_id: str` | propiedad | `itemId` |
| `species_id: str` | propiedad | `speciesId` |
| `trigger: FormTrigger` | propiedad | `trigger` |
| `weather_id: str` | propiedad | `weatherId` |

### BuildingData

**Clase C++:** `BuildingData`

| Miembro | Tipo | C++ |
|---|---|---|
| `door: Position` | propiedad | `door` |
| `facade: list[str]` | propiedad | `facade` |
| `has_interior: bool` | propiedad | `hasInterior` |
| `height: int` | propiedad | `height` |
| `id: str` | propiedad | `id` |
| `interior_entry: Position` | propiedad | `interiorEntry` |
| `interior_map: str` | propiedad | `interiorMap` |
| `kind: str` | propiedad | `kind` |
| `name_key: str` | propiedad | `nameKey` |
| `services: list[BuildingService]` | propiedad | `services` |
| `shop_id: str` | propiedad | `shopId` |
| `width: int` | propiedad | `width` |
| `has_service(service: BuildingService) -> bool` | método | `hasService` |

### BuildingPlacement

**Clase C++:** `BuildingPlacement`

| Miembro | Tipo | C++ |
|---|---|---|
| `building_id: str` | propiedad | `buildingId` |
| `conditions: list[str]` | propiedad | `conditions` |
| `door: Position` | propiedad | `door` |
| `height: int` | propiedad | `height` |
| `origin: Position` | propiedad | `origin` |
| `width: int` | propiedad | `width` |
| `covers(position: Position) -> bool` | método | `covers` |

### CallMoveEffect

**Clase C++:** `CallMoveEffect`

| Miembro | Tipo | C++ |
|---|---|---|
| `from_target: bool` | propiedad | `fromTarget` |

### CatchEffect

**Clase C++:** `CatchEffect`

| Miembro | Tipo | C++ |
|---|---|---|
| `guaranteed: bool` | propiedad | `guaranteed` |
| `multiplier: float` | propiedad | `multiplier` |

### ChargeEffect

**Clase C++:** `ChargeEffect`

| Miembro | Tipo | C++ |
|---|---|---|
| `skip_weather: str` | propiedad | `skipWeather` |

### ClockConfig

**Clase C++:** `ClockConfig`

| Miembro | Tipo | C++ |
|---|---|---|
| `game_seconds_per_second: int` | propiedad | `gameSecondsPerSecond` |
| `start_hour: int` | propiedad | `startHour` |

### ContactStatusAbility

**Clase C++:** `ContactStatusAbility`

| Miembro | Tipo | C++ |
|---|---|---|
| `chance_percent: int` | propiedad | `chancePercent` |
| `status: Status` | propiedad | `status` |

### CopyMoveEffect

**Clase C++:** `CopyMoveEffect`

| Miembro | Tipo | C++ |
|---|---|---|
| `pp: int` | propiedad | `pp` |

### CriticalStageEffect

**Clase C++:** `CriticalStageEffect`

| Miembro | Tipo | C++ |
|---|---|---|
| `stage: int` | propiedad | `stage` |

### CureStatusEffect

**Clase C++:** `CureStatusEffect`

| Miembro | Tipo | C++ |
|---|---|---|
| `status: Status or None` | propiedad | `status` |

### DefeatRule

**Clase C++:** `DefeatRule`

| Miembro | Tipo | C++ |
|---|---|---|
| `building_id: str` | propiedad | `buildingId` |
| `money_loss_max: int` | propiedad | `moneyLossMax` |
| `money_loss_percent: int` | propiedad | `moneyLossPercent` |
| `return_to: DefeatReturn` | propiedad | `returnTo` |

### DrainEffect

**Clase C++:** `DrainEffect`

| Miembro | Tipo | C++ |
|---|---|---|
| `percent_of_damage: int` | propiedad | `percentOfDamage` |

### EncounterGroupOption

**Clase C++:** `EncounterGroupOption`

| Miembro | Tipo | C++ |
|---|---|---|
| `size: int` | propiedad | `size` |
| `weight: int` | propiedad | `weight` |

### EncounterRateAbility

**Clase C++:** `EncounterRateAbility`

| Miembro | Tipo | C++ |
|---|---|---|
| `percent: int` | propiedad | `percent` |

### EntryStatStageAbility

**Clase C++:** `EntryStatStageAbility`

| Miembro | Tipo | C++ |
|---|---|---|
| `stages: int` | propiedad | `stages` |
| `stat: StageStat` | propiedad | `stat` |

### EventPlacement

**Clase C++:** `EventPlacement`

| Miembro | Tipo | C++ |
|---|---|---|
| `at: Position` | propiedad | `at` |
| `conditions: list[str]` | propiedad | `conditions` |
| `event_id: str` | propiedad | `eventId` |
| `once: bool` | propiedad | `once` |
| `trigger: EventTrigger` | propiedad | `trigger` |

### Evolution

**Clase C++:** `Evolution`

| Miembro | Tipo | C++ |
|---|---|---|
| `friendship: int` | propiedad | `friendship` |
| `held_item_id: str` | propiedad | `heldItemId` |
| `item_id: str` | propiedad | `itemId` |
| `level: int` | propiedad | `level` |
| `period_id: str` | propiedad | `periodId` |
| `target_species_id: str` | propiedad | `targetSpeciesId` |
| `trigger: EvolutionTrigger` | propiedad | `trigger` |

### EvolveEffect

**Clase C++:** `EvolveEffect`

—

### FixedDamageEffect

**Clase C++:** `FixedDamageEffect`

| Miembro | Tipo | C++ |
|---|---|---|
| `amount: int` | propiedad | `amount` |
| `equals_level: bool` | propiedad | `equalsLevel` |

### FlinchEffect

**Clase C++:** `FlinchEffect`

| Miembro | Tipo | C++ |
|---|---|---|
| `chance_percent: int` | propiedad | `chancePercent` |

### FlyPoint

**Clase C++:** `FlyPoint`

| Miembro | Tipo | C++ |
|---|---|---|
| `map_id: str` | propiedad | `mapId` |
| `position: Position` | propiedad | `position` |

### FriendshipTier

**Clase C++:** `FriendshipTier`

| Miembro | Tipo | C++ |
|---|---|---|
| `below: int` | propiedad | `below` |
| `gain: int` | propiedad | `gain` |

### GainLevelsEffect

**Clase C++:** `GainLevelsEffect`

| Miembro | Tipo | C++ |
|---|---|---|
| `levels: int` | propiedad | `levels` |

### GameConfig

**Clase C++:** `GameConfig`

| Miembro | Tipo | C++ |
|---|---|---|
| `base_friendship: int` | propiedad | `baseFriendship` |
| `base_obedience_level: int` | propiedad | `baseObedienceLevel` |
| `day_care_capacity: int` | propiedad | `dayCareCapacity` |
| `default_hatch_steps: int` | propiedad | `defaultHatchSteps` |
| `egg_check_steps: int` | propiedad | `eggCheckSteps` |
| `egg_different_species_percent: int` | propiedad | `eggDifferentSpeciesPercent` |
| `egg_inherited_ivs: int` | propiedad | `eggInheritedIvs` |
| `egg_same_species_percent: int` | propiedad | `eggSameSpeciesPercent` |
| `friendship_on_faint: int` | propiedad | `friendshipOnFaint` |
| `friendship_on_hatch: int` | propiedad | `friendshipOnHatch` |
| `friendship_on_level_up: list[FriendshipTier]` | propiedad | `friendshipOnLevelUp` |
| `friendship_on_level_up_otherwise: int` | propiedad | `friendshipOnLevelUpOtherwise` |
| `hall_of_fame_badge: str` | propiedad | `hallOfFameBadge` |
| `hall_of_fame_money: int` | propiedad | `hallOfFameMoney` |
| `hp_level_bonus: int` | propiedad | `hpLevelBonus` |
| `max_ev_per_stat: int` | propiedad | `maxEvPerStat` |
| `max_ev_total: int` | propiedad | `maxEvTotal` |
| `max_item_stack: int` | propiedad | `maxItemStack` |
| `max_iv: int` | propiedad | `maxIv` |
| `max_level: int` | propiedad | `maxLevel` |
| `max_moves: int` | propiedad | `maxMoves` |
| `max_party_size: int` | propiedad | `maxPartySize` |
| `nature_decrease_percent: int` | propiedad | `natureDecreasePercent` |
| `nature_increase_percent: int` | propiedad | `natureIncreasePercent` |
| `pc_box_count: int` | propiedad | `pcBoxCount` |
| `pc_box_size: int` | propiedad | `pcBoxSize` |
| `shiny_odds: int` | propiedad | `shinyOdds` |
| `stat_base_multiplier: int` | propiedad | `statBaseMultiplier` |
| `stat_ev_divisor: int` | propiedad | `statEvDivisor` |
| `stat_flat_bonus: int` | propiedad | `statFlatBonus` |
| `stat_level_divisor: int` | propiedad | `statLevelDivisor` |

### HealEffect

**Clase C++:** `HealEffect`

| Miembro | Tipo | C++ |
|---|---|---|
| `percent_of_max_hp: int` | propiedad | `percentOfMaxHp` |

### HealHpEffect

**Clase C++:** `HealHpEffect`

| Miembro | Tipo | C++ |
|---|---|---|
| `amount: int` | propiedad | `amount` |
| `full: bool` | propiedad | `full` |

### HeldItemData

**Clase C++:** `HeldItemData`

| Miembro | Tipo | C++ |
|---|---|---|
| `boost_category: str` | propiedad | `boostCategory` |
| `boost_multiplier: float` | propiedad | `boostMultiplier` |
| `boost_type: int or None` | propiedad | `boostType` |
| `category_multiplier: float` | propiedad | `categoryMultiplier` |
| `consume: bool` | propiedad | `consume` |
| `contact_damage_percent: int` | propiedad | `contactDamagePercent` |
| `damage_multiplier: float` | propiedad | `damageMultiplier` |
| `heal_percent_max_hp: int` | propiedad | `healPercentMaxHp` |
| `hp_below_percent: int` | propiedad | `hpBelowPercent` |
| `recoil_percent: int` | propiedad | `recoilPercent` |
| `share_experience_percent: int` | propiedad | `shareExperiencePercent` |
| `stage_boost_stages: int` | propiedad | `stageBoostStages` |
| `stage_boost_stat: StageStat or None` | propiedad | `stageBoostStat` |
| `survive_at_full: bool` | propiedad | `surviveAtFull` |
| `trigger: HeldTrigger or None` | propiedad | `trigger` |

### InfatuateEffect

**Clase C++:** `InfatuateEffect`

| Miembro | Tipo | C++ |
|---|---|---|
| `chance_percent: int` | propiedad | `chancePercent` |

### InflictConfusionEffect

**Clase C++:** `InflictConfusionEffect`

| Miembro | Tipo | C++ |
|---|---|---|
| `chance_percent: int` | propiedad | `chancePercent` |
| `target: EffectTarget` | propiedad | `target` |

### InflictStatusEffect

**Clase C++:** `InflictStatusEffect`

| Miembro | Tipo | C++ |
|---|---|---|
| `chance_percent: int` | propiedad | `chancePercent` |
| `status: Status` | propiedad | `status` |
| `target: EffectTarget` | propiedad | `target` |

### ItemData

**Clase C++:** `ItemData`

| Miembro | Tipo | C++ |
|---|---|---|
| `category: ItemCategory` | propiedad | `category` |
| `effects: list[HealHpEffect or CureStatusEffect or ReviveEffect or RestorePpEffect or GainLevelsEffect or CatchEffect or TeachMoveEffect or EvolveEffect or AddEvEffect or RaisePpEffect]` | propiedad | `effects` |
| `held: HeldItemData or None` | propiedad | `held` |
| `id: str` | propiedad | `id` |
| `max_stack: int` | propiedad | `maxStack` |
| `price: int` | propiedad | `price` |
| `repel: RepelData or None` | propiedad | `repel` |
| `rod: RodData or None` | propiedad | `rod` |

### LearnsetEntry

**Clase C++:** `LearnsetEntry`

| Miembro | Tipo | C++ |
|---|---|---|
| `level: int` | propiedad | `level` |
| `move_id: str` | propiedad | `moveId` |

### LowHpBoostAbility

**Clase C++:** `LowHpBoostAbility`

| Miembro | Tipo | C++ |
|---|---|---|
| `hp_below_percent: int` | propiedad | `hpBelowPercent` |
| `move_type: int` | propiedad | `moveType` |
| `multiplier: float` | propiedad | `multiplier` |

### MapData

**Clase C++:** `MapData`

| Miembro | Tipo | C++ |
|---|---|---|
| `buildings: list[BuildingPlacement]` | propiedad | `buildings` |
| `events: list[EventPlacement]` | propiedad | `events` |
| `exits: list[MapExit]` | propiedad | `exits` |
| `height: int` | propiedad | `height` |
| `id: str` | propiedad | `id` |
| `name_key: str` | propiedad | `nameKey` |
| `pickups: list[PickupPlacement]` | propiedad | `pickups` |
| `talkers: list[TalkerPlacement]` | propiedad | `talkers` |
| `tiles: list[str]` | propiedad | `tiles` |
| `trainers: list[TrainerPlacement]` | propiedad | `trainers` |
| `width: int` | propiedad | `width` |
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

**Clase C++:** `MapExit`

| Miembro | Tipo | C++ |
|---|---|---|
| `at: Position` | propiedad | `at` |
| `conditions: list[str]` | propiedad | `conditions` |
| `to: Position` | propiedad | `to` |
| `to_map: str` | propiedad | `toMap` |

### MoveData

**Clase C++:** `MoveData`

| Miembro | Tipo | C++ |
|---|---|---|
| `accuracy: int` | propiedad | `accuracy` |
| `category: MoveCategory` | propiedad | `category` |
| `effects: list[InflictStatusEffect or StatStageEffect or DrainEffect or RecoilEffect or HealEffect or MultiHitEffect or CriticalStageEffect or FlinchEffect or RecoilMaxHpEffect or SetWeatherEffect or FixedDamageEffect or OneHitKoEffect or ProtectEffect or InflictConfusionEffect or ChargeEffect or TrapEffect or InfatuateEffect or SwitchOutEffect or ScreenEffect or TransformEffect or CopyMoveEffect or CallMoveEffect or SetTerrainEffect]` | propiedad | `effects` |
| `hm: bool` | propiedad | `hm` |
| `id: str` | propiedad | `id` |
| `never_misses: bool` | propiedad | `neverMisses` |
| `power: int` | propiedad | `power` |
| `pp: int` | propiedad | `pp` |
| `priority: int` | propiedad | `priority` |
| `target: MoveTarget` | propiedad | `target` |
| `type: int` | propiedad | `type` |
| `typeless: bool` | propiedad | `typeless` |

### MultiHitEffect

**Clase C++:** `MultiHitEffect`

| Miembro | Tipo | C++ |
|---|---|---|
| `max_hits: int` | propiedad | `maxHits` |
| `min_hits: int` | propiedad | `minHits` |

### Nature

**Clase C++:** `Nature`

| Miembro | Tipo | C++ |
|---|---|---|
| `decrease: Stat or None` | propiedad | `decrease` |
| `id: str` | propiedad | `id` |
| `increase: Stat or None` | propiedad | `increase` |
| `is_neutral: bool` | propiedad | `isNeutral` |
| `modifier_percent(stat: Stat, cfg: GameConfig) -> int` | método | `modifierPercent` |

### NewGameConfig

**Clase C++:** `NewGameConfig`

| Miembro | Tipo | C++ |
|---|---|---|
| `bag: list[BagEntry]` | propiedad | `bag` |
| `facing: Direction` | propiedad | `facing` |
| `flags: list[str]` | propiedad | `flags` |
| `money: int` | propiedad | `money` |
| `party: list[PokemonSpec]` | propiedad | `party` |
| `start: Location or None` | propiedad | `start` |

### OneHitKoEffect

**Clase C++:** `OneHitKoEffect`

—

### PickupPlacement

**Clase C++:** `PickupPlacement`

| Miembro | Tipo | C++ |
|---|---|---|
| `at: Position` | propiedad | `at` |
| `conditions: list[str]` | propiedad | `conditions` |
| `id: str` | propiedad | `id` |
| `item_id: str` | propiedad | `itemId` |
| `quantity: int` | propiedad | `quantity` |

### ProtectEffect

**Clase C++:** `ProtectEffect`

—

### QuestData

**Clase C++:** `QuestData`

| Miembro | Tipo | C++ |
|---|---|---|
| `conditions: list[str]` | propiedad | `conditions` |
| `description_key: str` | propiedad | `descriptionKey` |
| `id: str` | propiedad | `id` |
| `name_key: str` | propiedad | `nameKey` |
| `objectives: list[QuestObjective]` | propiedad | `objectives` |
| `rewards: QuestRewards` | propiedad | `rewards` |

### QuestItemReward

**Clase C++:** `QuestItemReward`

| Miembro | Tipo | C++ |
|---|---|---|
| `QuestItemReward()` | constructor | `QuestItemReward` |
| `quantity: int` | propiedad (l/e) | `quantity` |
| `item_id: str` | constante | — |

### QuestObjective

**Clase C++:** `QuestObjective`

| Miembro | Tipo | C++ |
|---|---|---|
| `conditions: list[str]` | propiedad | `conditions` |
| `id: str` | propiedad | `id` |
| `text_key: str` | propiedad | `textKey` |

### QuestRewards

**Clase C++:** `QuestRewards`

| Miembro | Tipo | C++ |
|---|---|---|
| `flags: list[str]` | propiedad | `flags` |
| `items: list[QuestItemReward]` | propiedad | `items` |
| `money: int` | propiedad | `money` |

### RaisePpEffect

**Clase C++:** `RaisePpEffect`

| Miembro | Tipo | C++ |
|---|---|---|
| `max_ups: int` | propiedad | `maxUps` |
| `percent_per_up: int` | propiedad | `percentPerUp` |

### RecoilEffect

**Clase C++:** `RecoilEffect`

| Miembro | Tipo | C++ |
|---|---|---|
| `percent_of_damage: int` | propiedad | `percentOfDamage` |

### RecoilMaxHpEffect

**Clase C++:** `RecoilMaxHpEffect`

| Miembro | Tipo | C++ |
|---|---|---|
| `percent_of_max_hp: int` | propiedad | `percentOfMaxHp` |

### ReflectStatusAbility

**Clase C++:** `ReflectStatusAbility`

—

### RepelData

**Clase C++:** `RepelData`

| Miembro | Tipo | C++ |
|---|---|---|
| `steps: int` | propiedad | `steps` |

### RestorePpEffect

**Clase C++:** `RestorePpEffect`

| Miembro | Tipo | C++ |
|---|---|---|
| `all_moves: bool` | propiedad | `allMoves` |
| `amount: int` | propiedad | `amount` |

### ReviveEffect

**Clase C++:** `ReviveEffect`

| Miembro | Tipo | C++ |
|---|---|---|
| `percent_of_max_hp: int` | propiedad | `percentOfMaxHp` |

### RodData

**Clase C++:** `RodData`

| Miembro | Tipo | C++ |
|---|---|---|
| `bite_chance: int` | propiedad | `biteChance` |
| `encounter_kind: str` | propiedad | `encounterKind` |

### ScreenEffect

**Clase C++:** `ScreenEffect`

| Miembro | Tipo | C++ |
|---|---|---|
| `category: MoveCategory` | propiedad | `category` |
| `multiplier: float` | propiedad | `multiplier` |
| `turns: int` | propiedad | `turns` |

### SetTerrainEffect

**Clase C++:** `SetTerrainEffect`

| Miembro | Tipo | C++ |
|---|---|---|
| `terrain_id: str` | propiedad | `terrainId` |

### SetWeatherEffect

**Clase C++:** `SetWeatherEffect`

| Miembro | Tipo | C++ |
|---|---|---|
| `weather_id: str` | propiedad | `weatherId` |

### ShopData

**Clase C++:** `ShopData`

| Miembro | Tipo | C++ |
|---|---|---|
| `id: str` | propiedad | `id` |
| `name_key: str` | propiedad | `nameKey` |
| `stock: list[ShopEntry]` | propiedad | `stock` |

### ShopEntry

**Clase C++:** `ShopEntry`

| Miembro | Tipo | C++ |
|---|---|---|
| `item_id: str` | propiedad | `itemId` |
| `price: int` | propiedad | `price` |

### SpeciesData

**Clase C++:** `SpeciesData`

| Miembro | Tipo | C++ |
|---|---|---|
| `abilities: list[str]` | propiedad | `abilities` |
| `base_experience: int` | propiedad | `baseExperience` |
| `base_stats: Annotated[list[int], 'FixedSize(6)']` | propiedad | `baseStats` |
| `battle_forms: list[BattleForm]` | propiedad | `battleForms` |
| `catch_rate: int` | propiedad | `catchRate` |
| `dex_number: int` | propiedad | `dexNumber` |
| `egg_groups: list[str]` | propiedad | `eggGroups` |
| `encounters: list[SpeciesEncounter]` | propiedad | `encounters` |
| `ev_yield: Annotated[list[int], 'FixedSize(6)']` | propiedad | `evYield` |
| `evolutions: list[Evolution]` | propiedad | `evolutions` |
| `form_of: str` | propiedad | `formOf` |
| `growth_rate_id: str` | propiedad | `growthRateId` |
| `hatch_steps: int` | propiedad | `hatchSteps` |
| `height_dm: int` | propiedad | `heightDm` |
| `hidden_abilities: list[str]` | propiedad | `hiddenAbilities` |
| `id: str` | propiedad | `id` |
| `learnset: list[LearnsetEntry]` | propiedad | `learnset` |
| `machine_moves: list[str]` | propiedad | `machineMoves` |
| `male_percent: float or None` | propiedad | `malePercent` |
| `types: list[int]` | propiedad | `types` |
| `weight_hg: int` | propiedad | `weightHg` |

### SpeciesEncounter

**Clase C++:** `SpeciesEncounter`

| Miembro | Tipo | C++ |
|---|---|---|
| `kind: str` | propiedad | `kind` |
| `map_id: str` | propiedad | `mapId` |
| `max_level: int` | propiedad | `maxLevel` |
| `min_level: int` | propiedad | `minLevel` |
| `periods: list[str]` | propiedad | `periods` |
| `weight: int` | propiedad | `weight` |

### StandardEvent

| Miembro | Tipo |
|---|---|
| `StandardEvent(id: str)` | constructor |
| `id() -> str` | método |
| `run(context: EventContext) -> None` | método |

### StatStageEffect

**Clase C++:** `StatStageEffect`

| Miembro | Tipo | C++ |
|---|---|---|
| `chance_percent: int` | propiedad | `chancePercent` |
| `stages: int` | propiedad | `stages` |
| `stat: StageStat` | propiedad | `stat` |
| `target: EffectTarget` | propiedad | `target` |

### Status

**Clase C++:** `Status`

| Miembro | Tipo | C++ |
|---|---|---|
| `Status()` | constructor | `Status` |
| `Status(id: str)` | constructor | `Status` |
| `id: str` | propiedad | `id` |
| `is_none: bool` | propiedad | `isNone` |
| `BAD_POISON: Status` | constante | — |
| `BURN: Status` | constante | — |
| `FREEZE: Status` | constante | — |
| `NONE: Status` | constante | — |
| `PARALYSIS: Status` | constante | — |
| `POISON: Status` | constante | — |
| `SLEEP: Status` | constante | — |

### StatusImmunityAbility

**Clase C++:** `StatusImmunityAbility`

| Miembro | Tipo | C++ |
|---|---|---|
| `statuses: list[Status]` | propiedad | `statuses` |

### SwitchOutEffect

**Clase C++:** `SwitchOutEffect`

—

### TalkerPlacement

**Clase C++:** `TalkerPlacement`

| Miembro | Tipo | C++ |
|---|---|---|
| `at: Position` | propiedad | `at` |
| `conditions: list[str]` | propiedad | `conditions` |
| `id: str` | propiedad | `id` |
| `sets_flags: list[str]` | propiedad | `setsFlags` |
| `text_key: str` | propiedad | `textKey` |

### TeachMoveEffect

**Clase C++:** `TeachMoveEffect`

| Miembro | Tipo | C++ |
|---|---|---|
| `move_id: str` | propiedad | `moveId` |

### TerrainData

**Clase C++:** `TerrainData`

| Miembro | Tipo | C++ |
|---|---|---|
| `blocked_statuses: list[Status]` | propiedad | `blockedStatuses` |
| `damage_multipliers: dict[int, float]` | propiedad | `damageMultipliers` |
| `heal_denominator: int` | propiedad | `healDenominator` |
| `id: str` | propiedad | `id` |
| `turns: int` | propiedad | `turns` |

### TileData

**Clase C++:** `TileData`

| Miembro | Tipo | C++ |
|---|---|---|
| `becomes: str` | propiedad | `becomes` |
| `break_with: str` | propiedad | `breakWith` |
| `encounter: str` | propiedad | `encounter` |
| `encounter_chance: int` | propiedad | `encounterChance` |
| `id: str` | propiedad | `id` |
| `kind: TileKind` | propiedad | `kind` |
| `requires_move: str` | propiedad | `requiresMove` |
| `symbol: str` | propiedad | `symbol` |

### TimePeriod

**Clase C++:** `TimePeriod`

| Miembro | Tipo | C++ |
|---|---|---|
| `end_hour: int` | propiedad | — |
| `id: str` | propiedad | `id` |
| `start_hour: int` | propiedad | `startHour` |
| `contains(hour: int) -> bool` | método | `contains` |

### TrainerData

**Clase C++:** `TrainerData`

| Miembro | Tipo | C++ |
|---|---|---|
| `active_per_side: int or None` | propiedad | `activePerSide` |
| `ai_id: str` | propiedad | `aiId` |
| `bag: list[BagEntry]` | propiedad | `bag` |
| `dialogue: dict[str, str]` | propiedad | `dialogue` |
| `gender: Gender` | propiedad | `gender` |
| `id: str` | propiedad | `id` |
| `name_key: str` | propiedad | `nameKey` |
| `obedience_level: int` | propiedad | `obedienceLevel` |
| `party: list[PokemonSpec]` | propiedad | `party` |
| `reward: int` | propiedad | `reward` |
| `trainer_class: str` | propiedad | `trainerClass` |

### TrainerPlacement

**Clase C++:** `TrainerPlacement`

| Miembro | Tipo | C++ |
|---|---|---|
| `at: Position` | propiedad | `at` |
| `badge: str` | propiedad | `badge` |
| `conditions: list[str]` | propiedad | `conditions` |
| `facing: Direction` | propiedad | `facing` |
| `sets_flags: list[str]` | propiedad | `setsFlags` |
| `sight: int` | propiedad | `sight` |
| `trainer_id: str` | propiedad | `trainerId` |

### TransformEffect

**Clase C++:** `TransformEffect`

—

### TrapEffect

**Clase C++:** `TrapEffect`

| Miembro | Tipo | C++ |
|---|---|---|
| `max_turns: int` | propiedad | `maxTurns` |
| `min_turns: int` | propiedad | `minTurns` |

### TypeImmunityAbility

**Clase C++:** `TypeImmunityAbility`

| Miembro | Tipo | C++ |
|---|---|---|
| `move_type: int` | propiedad | `moveType` |

### WeatherData

**Clase C++:** `WeatherData`

| Miembro | Tipo | C++ |
|---|---|---|
| `damage_multipliers: dict[int, float]` | propiedad | `damageMultipliers` |
| `id: str` | propiedad | `id` |
| `immune_types: list[int]` | propiedad | `immuneTypes` |
| `residual_denominator: int` | propiedad | `residualDenominator` |
| `turns: int` | propiedad | `turns` |

### WorldConfig

**Clase C++:** `WorldConfig`

| Miembro | Tipo | C++ |
|---|---|---|
| `building_kinds: list[str]` | propiedad | `buildingKinds` |
| `clock: ClockConfig` | propiedad | `clock` |
| `defeat: DefeatRule` | propiedad | `defeat` |
| `encounter_groups: dict[str, list[EncounterGroupOption]]` | propiedad | `encounterGroups` |
| `flags: list[str]` | propiedad | `flags` |
| `fly_points: list[FlyPoint]` | propiedad | `flyPoints` |
| `sell_percent: int` | propiedad | `sellPercent` |
| `start_map: str` | propiedad | `startMap` |
| `start_position: Position` | propiedad | `startPosition` |
| `tiles: list[TileData]` | propiedad | `tiles` |
| `time_of_day: list[TimePeriod]` | propiedad | `timeOfDay` |
| `find_fly_point(id: str) -> FlyPoint or None` | método | `findFlyPoint` |
| `find_period(id: str) -> TimePeriod or None` | método | `findPeriod` |
| `find_tile(id: str) -> TileData or None` | método | `findTile` |

## Resultados y vistas

### BattleChange

**Clase C++:** `BattleChange`

| Miembro | Tipo | C++ |
|---|---|---|
| `fighter: BattleFighter` | propiedad | `fighter` |
| `kind: BattleChangeKind` | propiedad | `kind` |
| `type_id: str` | propiedad | `typeId` |

### BattleFighter

**Clase C++:** `BattleFighter`

| Miembro | Tipo | C++ |
|---|---|---|
| `fainted: bool` | propiedad | `fainted` |
| `hp: int` | propiedad | `hp` |
| `level: int` | propiedad | `level` |
| `max_hp: int` | propiedad | `maxHp` |
| `name: str` | propiedad | `name` |
| `side: int` | propiedad | `side` |
| `slot: int` | propiedad | `slot` |
| `species: str` | propiedad | `species` |
| `status: str` | propiedad | `status` |

### BattleFinished

**Clase C++:** `BattleFinished`

| Miembro | Tipo | C++ |
|---|---|---|
| `error: str` | propiedad | `error` |
| `outcome: BattleOutcome` | propiedad | `outcome` |

### BattleItemOption

**Clase C++:** `BattleItemOption`

| Miembro | Tipo | C++ |
|---|---|---|
| `ball: bool` | propiedad | `ball` |
| `count: int` | propiedad | `count` |
| `id: str` | propiedad | `id` |
| `name: str` | propiedad | `name` |
| `targets: list[BattleMemberOption]` | propiedad | `targets` |

### BattleMemberOption

**Clase C++:** `BattleMemberOption`

| Miembro | Tipo | C++ |
|---|---|---|
| `detail: str` | propiedad | `detail` |
| `index: int` | propiedad | `index` |
| `label: str` | propiedad | `label` |

### BattleMenu

**Clase C++:** `BattleMenu`

| Miembro | Tipo | C++ |
|---|---|---|
| `bench: list[BattleMemberOption]` | propiedad | `bench` |
| `can_run: bool` | propiedad | `canRun` |
| `can_switch: bool` | propiedad | `canSwitch` |
| `forced_switch: bool` | propiedad | `forcedSwitch` |
| `items: list[BattleItemOption]` | propiedad | `items` |
| `moves: list[BattleMoveOption]` | propiedad | `moves` |
| `slot: int` | propiedad | `slot` |

### BattleMoveOption

**Clase C++:** `BattleMoveOption`

| Miembro | Tipo | C++ |
|---|---|---|
| `index: int` | propiedad | `index` |
| `max_pp: int` | propiedad | `maxPp` |
| `name: str` | propiedad | `name` |
| `needs_target: bool` | propiedad | `needsTarget` |
| `pp: int` | propiedad | `pp` |
| `type_id: str` | propiedad | `typeId` |
| `type_name: str` | propiedad | `typeName` |

### BattlePrompt

**Clase C++:** `BattlePrompt`

| Miembro | Tipo | C++ |
|---|---|---|
| `fighters: list[BattleFighter]` | propiedad | `fighters` |
| `menu: BattleMenu` | propiedad | `menu` |

### BattleStep

**Clase C++:** `BattleStep`

| Miembro | Tipo | C++ |
|---|---|---|
| `change: BattleChange or None` | propiedad | `change` |
| `message: str` | propiedad | `message` |

### CompletedQuest

**Clase C++:** `CompletedQuest`

| Miembro | Tipo | C++ |
|---|---|---|
| `id: str` | propiedad | `id` |
| `reward: QuestReward` | propiedad | `reward` |

### ConfirmResult

**Clase C++:** `ConfirmResult`

| Miembro | Tipo | C++ |
|---|---|---|
| `event: TriggeredEvent or None` | propiedad | `event` |
| `item_id: str` | propiedad | `itemId` |
| `outcome: ConfirmOutcome` | propiedad | `outcome` |
| `quantity: int` | propiedad | `quantity` |
| `text_key: str` | propiedad | `textKey` |

### DefeatResult

**Clase C++:** `DefeatResult`

| Miembro | Tipo | C++ |
|---|---|---|
| `at_last_center: bool` | propiedad | `atLastCenter` |
| `destination: Location` | propiedad | `destination` |
| `money_lost: int` | propiedad | `moneyLost` |

### DescriptiveContext

**Clase C++:** `DescriptiveContext`

| Miembro | Tipo | C++ |
|---|---|---|
| `events: DescriptiveEventService` | propiedad | `events` |
| `game: GameContext` | propiedad | `game` |
| `player: Player` | propiedad | `player` |

### DexEntry

**Clase C++:** `DexEntry`

| Miembro | Tipo | C++ |
|---|---|---|
| `dex_number: int` | propiedad | `dexNumber` |
| `species_id: str` | propiedad | `speciesId` |
| `status: DexStatus` | propiedad | `status` |

### EncounterEntry

**Clase C++:** `EncounterEntry`

| Miembro | Tipo | C++ |
|---|---|---|
| `max_level: int` | propiedad | `maxLevel` |
| `min_level: int` | propiedad | `minLevel` |
| `species_id: str` | propiedad | `speciesId` |
| `weight: int` | propiedad | `weight` |

### EventContext

**Clase C++:** `EventContext`

| Miembro | Tipo | C++ |
|---|---|---|
| `amount: int` | propiedad | `amount` |
| `game: GameContext` | propiedad | `game` |
| `index: int or None` | propiedad | `index` |
| `player: Player` | propiedad | `player` |
| `subject: str` | propiedad | `subject` |

### EventNotice

**Clase C++:** `EventNotice`

| Miembro | Tipo | C++ |
|---|---|---|
| `amount: int` | propiedad | `amount` |
| `id: str` | propiedad | `id` |
| `index: int or None` | propiedad | `index` |
| `subject: str` | propiedad | `subject` |

### HistoryEntry

**Clase C++:** `HistoryEntry`

| Miembro | Tipo | C++ |
|---|---|---|
| `kind: HistoryKind` | propiedad | `kind` |
| `move_id: str` | propiedad | `moveId` |
| `side: int` | propiedad | `side` |
| `slot: int` | propiedad | `slot` |
| `target_uid: int` | propiedad | `targetUid` |
| `turn: int` | propiedad | `turn` |
| `uid: int` | propiedad | `uid` |

### InteractionResult

**Clase C++:** `InteractionResult`

| Miembro | Tipo | C++ |
|---|---|---|
| `event_id: str` | propiedad | `eventId` |
| `id: str` | propiedad | `id` |
| `item_id: str` | propiedad | `itemId` |
| `kind: InteractionKind` | propiedad | `kind` |
| `quantity: int` | propiedad | `quantity` |
| `text_key: str` | propiedad | `textKey` |

### ItemUseContext

**Clase C++:** `ItemUseContext`

| Miembro | Tipo | C++ |
|---|---|---|
| `ItemUseContext(move_slot: int or None = None, replace_move_slot: int or None = None)` | constructor | `ItemUseContext` |
| `move_slot: int or None` | propiedad (l/e) | `moveSlot` |
| `replace_move_slot: int or None` | propiedad (l/e) | `replaceMoveSlot` |

### ItemUseResult

**Clase C++:** `ItemUseResult`

| Miembro | Tipo | C++ |
|---|---|---|
| `evolved_into: str or None` | propiedad | `evolvedInto` |
| `level_up: LevelUpResult or None` | propiedad | `levelUp` |
| `messages: list[str]` | propiedad | `messages` |
| `used: bool` | propiedad | `used` |

### MoveCheck

**Clase C++:** `MoveCheck`

| Miembro | Tipo | C++ |
|---|---|---|
| `allowed: bool` | propiedad | `allowed` |
| `outcome: MoveOutcome` | propiedad | `outcome` |
| `required_move: str` | propiedad | `requiredMove` |
| `used_move: str` | propiedad | `usedMove` |

### NativeBattleAI

| Miembro | Tipo |
|---|---|
| `choose_action(battle: Battle, side: int, slot: int) -> BattleAction` | método |
| `choose_switch(battle: Battle, side: int) -> int` | método |

### NativeBattleController

| Miembro | Tipo |
|---|---|
| `choose_action(battle: Battle) -> BattleAction` | método |
| `choose_switch(battle: Battle) -> int` | método |

### NativeBattleObserver

| Miembro | Tipo |
|---|---|
| `on_event(event: BattleEvent) -> None` | método |

### ObjectiveState

**Clase C++:** `ObjectiveState`

| Miembro | Tipo | C++ |
|---|---|---|
| `done: bool` | propiedad | `done` |
| `id: str` | propiedad | `id` |
| `text_key: str` | propiedad | `textKey` |

### PcLocation

**Clase C++:** `PcLocation`

| Miembro | Tipo | C++ |
|---|---|---|
| `box: int` | propiedad | `box` |
| `slot: int` | propiedad | `slot` |

### PcSlotView

**Clase C++:** `PcSlotView`

| Miembro | Tipo | C++ |
|---|---|---|
| `level: int` | propiedad | `level` |
| `nickname: str` | propiedad | `nickname` |
| `slot: int` | propiedad | `slot` |
| `species_id: str` | propiedad | `speciesId` |

### PokemonTradeResult

**Clase C++:** `PokemonTradeResult`

| Miembro | Tipo | C++ |
|---|---|---|
| `first_evolved_into: str or None` | propiedad | `firstEvolvedInto` |
| `second_evolved_into: str or None` | propiedad | `secondEvolvedInto` |

### QuestProgress

**Clase C++:** `QuestProgress`

| Miembro | Tipo | C++ |
|---|---|---|
| `completed: list[CompletedQuest]` | propiedad | `completed` |
| `empty: bool` | propiedad | `empty` |
| `started: list[str]` | propiedad | `started` |

### QuestReward

**Clase C++:** `QuestReward`

| Miembro | Tipo | C++ |
|---|---|---|
| `items: list[QuestItemReward]` | propiedad | `items` |
| `money: int` | propiedad | `money` |
| `not_given: list[QuestItemReward]` | propiedad | `notGiven` |

### SaveSlotInfo

**Clase C++:** `SaveSlotInfo`

| Miembro | Tipo | C++ |
|---|---|---|
| `error: str` | propiedad | `error` |
| `file: Path` | propiedad | `file` |
| `modified: float` | propiedad | `modified` |
| `slot: str` | propiedad | `slot` |
| `summary: SaveSummary` | propiedad | `summary` |
| `valid: bool` | propiedad | `valid` |

### SaveSummary

**Clase C++:** `SaveSummary`

| Miembro | Tipo | C++ |
|---|---|---|
| `badges: int` | propiedad | `badges` |
| `map_id: str` | propiedad | `mapId` |
| `money: int` | propiedad | `money` |
| `party_size: int` | propiedad | `partySize` |
| `play_time_seconds: int` | propiedad | `playTimeSeconds` |
| `player_name: str` | propiedad | `playerName` |
| `pokedex_caught: int` | propiedad | `pokedexCaught` |
| `version: int` | propiedad | `version` |

### StatusCounter

| Miembro | Tipo |
|---|---|
| `StatusCounter(value: int = 0)` | constructor |
| `value: int` | propiedad (l/e) |

### StatusTurn

**Clase C++:** `StatusTurn`

| Miembro | Tipo | C++ |
|---|---|---|
| `StatusTurn(acts: bool = True, cure: bool = False, event: str = '')` | constructor | `StatusTurn` |
| `acts: bool` | constante | — |
| `cure: bool` | constante | — |
| `event: str` | constante | — |

### StepResult

**Clase C++:** `StepResult`

| Miembro | Tipo | C++ |
|---|---|---|
| `event: TriggeredEvent or None` | propiedad | `event` |
| `moved: bool` | propiedad | `moved` |
| `outcome: StepOutcome` | propiedad | `outcome` |
| `required_move: str` | propiedad | `requiredMove` |
| `trainer_id: str or None` | propiedad | `trainerId` |
| `wild: list[Pokemon]` | propiedad | `wild` |
| `wild_encounter: bool` | propiedad | `wildEncounter` |

### TriggeredEvent

**Clase C++:** `TriggeredEvent`

| Miembro | Tipo | C++ |
|---|---|---|
| `id: str` | propiedad | `id` |
| `text_key: str` | propiedad | `textKey` |

### ViewActor

**Clase C++:** `ViewActor`

| Miembro | Tipo | C++ |
|---|---|---|
| `at: Position` | propiedad | `at` |
| `facing: Direction` | propiedad | `facing` |
| `id: str` | propiedad | `id` |

### ViewBuilding

**Clase C++:** `ViewBuilding`

| Miembro | Tipo | C++ |
|---|---|---|
| `door: Position` | propiedad | `door` |
| `facade: list[str]` | propiedad | `facade` |
| `height: int` | propiedad | `height` |
| `id: str` | propiedad | `id` |
| `kind: str` | propiedad | `kind` |
| `name_key: str` | propiedad | `nameKey` |
| `origin: Position` | propiedad | `origin` |
| `width: int` | propiedad | `width` |

### WorldView

**Clase C++:** `WorldView`

| Miembro | Tipo | C++ |
|---|---|---|
| `buildings: list[ViewBuilding]` | propiedad | `buildings` |
| `can_enter: bool` | propiedad | `canEnter` |
| `can_heal: bool` | propiedad | `canHeal` |
| `can_leave: bool` | propiedad | `canLeave` |
| `exit: Position` | propiedad | `exit` |
| `height: int` | propiedad | `height` |
| `interior: bool` | propiedad | `interior` |
| `map_id: str` | propiedad | `mapId` |
| `name_key: str` | propiedad | `nameKey` |
| `pickups: list[ViewActor]` | propiedad | `pickups` |
| `player: ViewActor` | propiedad | `player` |
| `room_kind: str` | propiedad | `roomKind` |
| `talkers: list[ViewActor]` | propiedad | `talkers` |
| `tiles: list[str]` | propiedad | `tiles` |
| `trainers: list[ViewActor]` | propiedad | `trainers` |
| `width: int` | propiedad | `width` |

## Enums

Cada enum se usa como `Enum.MIEMBRO`, por ejemplo `Direction.UP`.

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

## Errores

Todos derivan de `RuntimeError`. `std::out_of_range` de C++ se convierte en `IndexError` y `std::invalid_argument` en `ValueError`.

- `DataError`
- `SaveError`
- `WorldError`

## Funciones

Funciones libres del módulo `pokelib`.

| Miembro |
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
