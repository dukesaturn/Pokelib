# Python-API: Daten, Werte und Enums

zurück zum [Python-Leitfaden](01-python.md)

<!-- Erzeugt von scripts/build_python_api.py aus porting/Python/pokelib/_native.pyi. Nicht von Hand ändern. -->

Die schreibgeschützten Daten (Arten, Attacken, Items, Karten, Konfiguration), die Ergebnisstrukturen, die die Services zurückgeben, die Enums und die freien Funktionen.

**So liest du die Tabellen.** Die Typen sind Python-Typen; `X or None` bedeutet den Wert oder `None`. Die Parameter kannst du mit den angegebenen Namen per Name übergeben. Mitglieder vom Typ `Property` liest du ohne Klammern; `Property (l/s)` kannst du zuweisen. Die Listen und Strukturen, die Properties zurückgeben, sind Kopien.

## Datenstrukturen (schreibgeschützt)

### AbilityData

**C++-Klasse:** `AbilityData`

| Mitglied | Art | C++ |
|---|---|---|
| `effects: list[TypeImmunityAbility or LowHpBoostAbility or ContactStatusAbility or StatusImmunityAbility or EncounterRateAbility or EntryStatStageAbility or ReflectStatusAbility]` | Property | `effects` |
| `id: str` | Property | `id` |

### AddEvEffect

**C++-Klasse:** `AddEvEffect`

| Mitglied | Art | C++ |
|---|---|---|
| `amount: int` | Property | `amount` |
| `limit: int` | Property | `limit` |
| `stat: Stat` | Property | `stat` |

### BattleConfig

**C++-Klasse:** `BattleConfig`

| Mitglied | Art | C++ |
|---|---|---|
| `active_per_side: int` | Property | `activePerSide` |
| `ai_heal_below_percent: int` | Property | `aiHealBelowPercent` |
| `ai_switch_chance_percent: int` | Property | `aiSwitchChancePercent` |
| `ai_switch_threat_multiplier: float` | Property | `aiSwitchThreatMultiplier` |
| `bad_poison_damage_denominator: int` | Property | `badPoisonDamageDenominator` |
| `burn_attack_multiplier: float` | Property | `burnAttackMultiplier` |
| `burn_damage_denominator: int` | Property | `burnDamageDenominator` |
| `catch_guaranteed_above: int` | Property | `catchGuaranteedAbove` |
| `catch_other_status_bonus: float` | Property | `catchOtherStatusBonus` |
| `catch_roll_range: int` | Property | `catchRollRange` |
| `catch_shake_denominator: float` | Property | `catchShakeDenominator` |
| `catch_shake_numerator: float` | Property | `catchShakeNumerator` |
| `catch_shakes: int` | Property | `catchShakes` |
| `catch_sleep_freeze_bonus: float` | Property | `catchSleepFreezeBonus` |
| `confusion_max_turns: int` | Property | `confusionMaxTurns` |
| `confusion_min_turns: int` | Property | `confusionMinTurns` |
| `confusion_self_hit_percent: int` | Property | `confusionSelfHitPercent` |
| `confusion_self_hit_power: int` | Property | `confusionSelfHitPower` |
| `critical_multiplier: float` | Property | `criticalMultiplier` |
| `critical_stage_denominators: list[int]` | Property | `criticalStageDenominators` |
| `custom_statuses: list[str]` | Property | `customStatuses` |
| `escape_attempt_bonus: int` | Property | `escapeAttemptBonus` |
| `escape_roll_range: int` | Property | `escapeRollRange` |
| `escape_speed_factor: int` | Property | `escapeSpeedFactor` |
| `experience_divisor: int` | Property | `experienceDivisor` |
| `grounded_except_type: str` | Property | `groundedExceptType` |
| `infatuation_immobilize_percent: int` | Property | `infatuationImmobilizePercent` |
| `paralysis_full_paralysis_percent: int` | Property | `paralysisFullParalysisPercent` |
| `poison_damage_denominator: int` | Property | `poisonDamageDenominator` |
| `random_damage_max_percent: int` | Property | `randomDamageMaxPercent` |
| `random_damage_min_percent: int` | Property | `randomDamageMinPercent` |
| `sleep_max_turns: int` | Property | `sleepMaxTurns` |
| `sleep_min_turns: int` | Property | `sleepMinTurns` |
| `spread_damage_multiplier: float` | Property | `spreadDamageMultiplier` |
| `stab_multiplier: float` | Property | `stabMultiplier` |
| `stat_stage_limit: int` | Property | `statStageLimit` |
| `status_immune_types: dict[Status, list[int]]` | Property | `statusImmuneTypes` |
| `struggle_move: str` | Property | `struggleMove` |
| `terrains: list[TerrainData]` | Property | `terrains` |
| `thaw_percent: int` | Property | `thawPercent` |
| `trainer_experience_percent: int` | Property | `trainerExperiencePercent` |
| `trap_damage_denominator: int` | Property | `trapDamageDenominator` |
| `weathers: list[WeatherData]` | Property | `weathers` |
| `find_status(id: str) -> Status or None` | Methode | `findStatus` |
| `find_terrain(id: str) -> TerrainData or None` | Methode | `findTerrain` |
| `find_weather(id: str) -> WeatherData or None` | Methode | `findWeather` |

### BattleForm

**C++-Klasse:** `BattleForm`

| Mitglied | Art | C++ |
|---|---|---|
| `hp_below_percent: int` | Property | `hpBelowPercent` |
| `item_id: str` | Property | `itemId` |
| `species_id: str` | Property | `speciesId` |
| `trigger: FormTrigger` | Property | `trigger` |
| `weather_id: str` | Property | `weatherId` |

### BuildingData

**C++-Klasse:** `BuildingData`

| Mitglied | Art | C++ |
|---|---|---|
| `door: Position` | Property | `door` |
| `facade: list[str]` | Property | `facade` |
| `has_interior: bool` | Property | `hasInterior` |
| `height: int` | Property | `height` |
| `id: str` | Property | `id` |
| `interior_entry: Position` | Property | `interiorEntry` |
| `interior_map: str` | Property | `interiorMap` |
| `kind: str` | Property | `kind` |
| `name_key: str` | Property | `nameKey` |
| `services: list[BuildingService]` | Property | `services` |
| `shop_id: str` | Property | `shopId` |
| `width: int` | Property | `width` |
| `has_service(service: BuildingService) -> bool` | Methode | `hasService` |

### BuildingPlacement

**C++-Klasse:** `BuildingPlacement`

| Mitglied | Art | C++ |
|---|---|---|
| `building_id: str` | Property | `buildingId` |
| `conditions: list[str]` | Property | `conditions` |
| `door: Position` | Property | `door` |
| `height: int` | Property | `height` |
| `origin: Position` | Property | `origin` |
| `width: int` | Property | `width` |
| `covers(position: Position) -> bool` | Methode | `covers` |

### CallMoveEffect

**C++-Klasse:** `CallMoveEffect`

| Mitglied | Art | C++ |
|---|---|---|
| `from_target: bool` | Property | `fromTarget` |

### CatchEffect

**C++-Klasse:** `CatchEffect`

| Mitglied | Art | C++ |
|---|---|---|
| `guaranteed: bool` | Property | `guaranteed` |
| `multiplier: float` | Property | `multiplier` |

### ChargeEffect

**C++-Klasse:** `ChargeEffect`

| Mitglied | Art | C++ |
|---|---|---|
| `skip_weather: str` | Property | `skipWeather` |

### ClockConfig

**C++-Klasse:** `ClockConfig`

| Mitglied | Art | C++ |
|---|---|---|
| `game_seconds_per_second: int` | Property | `gameSecondsPerSecond` |
| `start_hour: int` | Property | `startHour` |

### ContactStatusAbility

**C++-Klasse:** `ContactStatusAbility`

| Mitglied | Art | C++ |
|---|---|---|
| `chance_percent: int` | Property | `chancePercent` |
| `status: Status` | Property | `status` |

### CopyMoveEffect

**C++-Klasse:** `CopyMoveEffect`

| Mitglied | Art | C++ |
|---|---|---|
| `pp: int` | Property | `pp` |

### CriticalStageEffect

**C++-Klasse:** `CriticalStageEffect`

| Mitglied | Art | C++ |
|---|---|---|
| `stage: int` | Property | `stage` |

### CureStatusEffect

**C++-Klasse:** `CureStatusEffect`

| Mitglied | Art | C++ |
|---|---|---|
| `status: Status or None` | Property | `status` |

### DefeatRule

**C++-Klasse:** `DefeatRule`

| Mitglied | Art | C++ |
|---|---|---|
| `building_id: str` | Property | `buildingId` |
| `money_loss_max: int` | Property | `moneyLossMax` |
| `money_loss_percent: int` | Property | `moneyLossPercent` |
| `return_to: DefeatReturn` | Property | `returnTo` |

### DrainEffect

**C++-Klasse:** `DrainEffect`

| Mitglied | Art | C++ |
|---|---|---|
| `percent_of_damage: int` | Property | `percentOfDamage` |

### EncounterGroupOption

**C++-Klasse:** `EncounterGroupOption`

| Mitglied | Art | C++ |
|---|---|---|
| `size: int` | Property | `size` |
| `weight: int` | Property | `weight` |

### EncounterRateAbility

**C++-Klasse:** `EncounterRateAbility`

| Mitglied | Art | C++ |
|---|---|---|
| `percent: int` | Property | `percent` |

### EntryStatStageAbility

**C++-Klasse:** `EntryStatStageAbility`

| Mitglied | Art | C++ |
|---|---|---|
| `stages: int` | Property | `stages` |
| `stat: StageStat` | Property | `stat` |

### EventPlacement

**C++-Klasse:** `EventPlacement`

| Mitglied | Art | C++ |
|---|---|---|
| `at: Position` | Property | `at` |
| `conditions: list[str]` | Property | `conditions` |
| `event_id: str` | Property | `eventId` |
| `once: bool` | Property | `once` |
| `trigger: EventTrigger` | Property | `trigger` |

### Evolution

**C++-Klasse:** `Evolution`

| Mitglied | Art | C++ |
|---|---|---|
| `friendship: int` | Property | `friendship` |
| `held_item_id: str` | Property | `heldItemId` |
| `item_id: str` | Property | `itemId` |
| `level: int` | Property | `level` |
| `period_id: str` | Property | `periodId` |
| `target_species_id: str` | Property | `targetSpeciesId` |
| `trigger: EvolutionTrigger` | Property | `trigger` |

### EvolveEffect

**C++-Klasse:** `EvolveEffect`

—

### FixedDamageEffect

**C++-Klasse:** `FixedDamageEffect`

| Mitglied | Art | C++ |
|---|---|---|
| `amount: int` | Property | `amount` |
| `equals_level: bool` | Property | `equalsLevel` |

### FlinchEffect

**C++-Klasse:** `FlinchEffect`

| Mitglied | Art | C++ |
|---|---|---|
| `chance_percent: int` | Property | `chancePercent` |

### FlyPoint

**C++-Klasse:** `FlyPoint`

| Mitglied | Art | C++ |
|---|---|---|
| `map_id: str` | Property | `mapId` |
| `position: Position` | Property | `position` |

### FriendshipTier

**C++-Klasse:** `FriendshipTier`

| Mitglied | Art | C++ |
|---|---|---|
| `below: int` | Property | `below` |
| `gain: int` | Property | `gain` |

### GainLevelsEffect

**C++-Klasse:** `GainLevelsEffect`

| Mitglied | Art | C++ |
|---|---|---|
| `levels: int` | Property | `levels` |

### GameConfig

**C++-Klasse:** `GameConfig`

| Mitglied | Art | C++ |
|---|---|---|
| `base_friendship: int` | Property | `baseFriendship` |
| `base_obedience_level: int` | Property | `baseObedienceLevel` |
| `day_care_capacity: int` | Property | `dayCareCapacity` |
| `default_hatch_steps: int` | Property | `defaultHatchSteps` |
| `egg_check_steps: int` | Property | `eggCheckSteps` |
| `egg_different_species_percent: int` | Property | `eggDifferentSpeciesPercent` |
| `egg_inherited_ivs: int` | Property | `eggInheritedIvs` |
| `egg_same_species_percent: int` | Property | `eggSameSpeciesPercent` |
| `friendship_on_faint: int` | Property | `friendshipOnFaint` |
| `friendship_on_hatch: int` | Property | `friendshipOnHatch` |
| `friendship_on_level_up: list[FriendshipTier]` | Property | `friendshipOnLevelUp` |
| `friendship_on_level_up_otherwise: int` | Property | `friendshipOnLevelUpOtherwise` |
| `hall_of_fame_badge: str` | Property | `hallOfFameBadge` |
| `hall_of_fame_money: int` | Property | `hallOfFameMoney` |
| `hp_level_bonus: int` | Property | `hpLevelBonus` |
| `max_ev_per_stat: int` | Property | `maxEvPerStat` |
| `max_ev_total: int` | Property | `maxEvTotal` |
| `max_item_stack: int` | Property | `maxItemStack` |
| `max_iv: int` | Property | `maxIv` |
| `max_level: int` | Property | `maxLevel` |
| `max_moves: int` | Property | `maxMoves` |
| `max_party_size: int` | Property | `maxPartySize` |
| `nature_decrease_percent: int` | Property | `natureDecreasePercent` |
| `nature_increase_percent: int` | Property | `natureIncreasePercent` |
| `pc_box_count: int` | Property | `pcBoxCount` |
| `pc_box_size: int` | Property | `pcBoxSize` |
| `shiny_odds: int` | Property | `shinyOdds` |
| `stat_base_multiplier: int` | Property | `statBaseMultiplier` |
| `stat_ev_divisor: int` | Property | `statEvDivisor` |
| `stat_flat_bonus: int` | Property | `statFlatBonus` |
| `stat_level_divisor: int` | Property | `statLevelDivisor` |

### HealEffect

**C++-Klasse:** `HealEffect`

| Mitglied | Art | C++ |
|---|---|---|
| `percent_of_max_hp: int` | Property | `percentOfMaxHp` |

### HealHpEffect

**C++-Klasse:** `HealHpEffect`

| Mitglied | Art | C++ |
|---|---|---|
| `amount: int` | Property | `amount` |
| `full: bool` | Property | `full` |

### HeldItemData

**C++-Klasse:** `HeldItemData`

| Mitglied | Art | C++ |
|---|---|---|
| `boost_category: str` | Property | `boostCategory` |
| `boost_multiplier: float` | Property | `boostMultiplier` |
| `boost_type: int or None` | Property | `boostType` |
| `category_multiplier: float` | Property | `categoryMultiplier` |
| `consume: bool` | Property | `consume` |
| `contact_damage_percent: int` | Property | `contactDamagePercent` |
| `damage_multiplier: float` | Property | `damageMultiplier` |
| `heal_percent_max_hp: int` | Property | `healPercentMaxHp` |
| `hp_below_percent: int` | Property | `hpBelowPercent` |
| `recoil_percent: int` | Property | `recoilPercent` |
| `share_experience_percent: int` | Property | `shareExperiencePercent` |
| `stage_boost_stages: int` | Property | `stageBoostStages` |
| `stage_boost_stat: StageStat or None` | Property | `stageBoostStat` |
| `survive_at_full: bool` | Property | `surviveAtFull` |
| `trigger: HeldTrigger or None` | Property | `trigger` |

### InfatuateEffect

**C++-Klasse:** `InfatuateEffect`

| Mitglied | Art | C++ |
|---|---|---|
| `chance_percent: int` | Property | `chancePercent` |

### InflictConfusionEffect

**C++-Klasse:** `InflictConfusionEffect`

| Mitglied | Art | C++ |
|---|---|---|
| `chance_percent: int` | Property | `chancePercent` |
| `target: EffectTarget` | Property | `target` |

### InflictStatusEffect

**C++-Klasse:** `InflictStatusEffect`

| Mitglied | Art | C++ |
|---|---|---|
| `chance_percent: int` | Property | `chancePercent` |
| `status: Status` | Property | `status` |
| `target: EffectTarget` | Property | `target` |

### ItemData

**C++-Klasse:** `ItemData`

| Mitglied | Art | C++ |
|---|---|---|
| `category: ItemCategory` | Property | `category` |
| `effects: list[HealHpEffect or CureStatusEffect or ReviveEffect or RestorePpEffect or GainLevelsEffect or CatchEffect or TeachMoveEffect or EvolveEffect or AddEvEffect or RaisePpEffect]` | Property | `effects` |
| `held: HeldItemData or None` | Property | `held` |
| `id: str` | Property | `id` |
| `max_stack: int` | Property | `maxStack` |
| `price: int` | Property | `price` |
| `repel: RepelData or None` | Property | `repel` |
| `rod: RodData or None` | Property | `rod` |

### LearnsetEntry

**C++-Klasse:** `LearnsetEntry`

| Mitglied | Art | C++ |
|---|---|---|
| `level: int` | Property | `level` |
| `move_id: str` | Property | `moveId` |

### LowHpBoostAbility

**C++-Klasse:** `LowHpBoostAbility`

| Mitglied | Art | C++ |
|---|---|---|
| `hp_below_percent: int` | Property | `hpBelowPercent` |
| `move_type: int` | Property | `moveType` |
| `multiplier: float` | Property | `multiplier` |

### MapData

**C++-Klasse:** `MapData`

| Mitglied | Art | C++ |
|---|---|---|
| `buildings: list[BuildingPlacement]` | Property | `buildings` |
| `events: list[EventPlacement]` | Property | `events` |
| `exits: list[MapExit]` | Property | `exits` |
| `height: int` | Property | `height` |
| `id: str` | Property | `id` |
| `name_key: str` | Property | `nameKey` |
| `pickups: list[PickupPlacement]` | Property | `pickups` |
| `talkers: list[TalkerPlacement]` | Property | `talkers` |
| `tiles: list[str]` | Property | `tiles` |
| `trainers: list[TrainerPlacement]` | Property | `trainers` |
| `width: int` | Property | `width` |
| `building_covering(key: Position) -> BuildingPlacement or None` | Methode | `buildingCovering` |
| `building_with_door_at(key: Position) -> BuildingPlacement or None` | Methode | `buildingWithDoorAt` |
| `event_at(key: Position) -> EventPlacement or None` | Methode | `eventAt` |
| `exit_at(key: Position) -> MapExit or None` | Methode | `exitAt` |
| `find_trainer(key: str) -> TrainerPlacement or None` | Methode | `findTrainer` |
| `in_bounds(position: Position) -> bool` | Methode | `inBounds` |
| `pickup_at(key: Position) -> PickupPlacement or None` | Methode | `pickupAt` |
| `talker_at(key: Position) -> TalkerPlacement or None` | Methode | `talkerAt` |
| `tile_id_at(position: Position) -> str` | Methode | `tileIdAt` |
| `trainer_at(key: Position) -> TrainerPlacement or None` | Methode | `trainerAt` |

### MapExit

**C++-Klasse:** `MapExit`

| Mitglied | Art | C++ |
|---|---|---|
| `at: Position` | Property | `at` |
| `conditions: list[str]` | Property | `conditions` |
| `to: Position` | Property | `to` |
| `to_map: str` | Property | `toMap` |

### MoveData

**C++-Klasse:** `MoveData`

| Mitglied | Art | C++ |
|---|---|---|
| `accuracy: int` | Property | `accuracy` |
| `category: MoveCategory` | Property | `category` |
| `effects: list[InflictStatusEffect or StatStageEffect or DrainEffect or RecoilEffect or HealEffect or MultiHitEffect or CriticalStageEffect or FlinchEffect or RecoilMaxHpEffect or SetWeatherEffect or FixedDamageEffect or OneHitKoEffect or ProtectEffect or InflictConfusionEffect or ChargeEffect or TrapEffect or InfatuateEffect or SwitchOutEffect or ScreenEffect or TransformEffect or CopyMoveEffect or CallMoveEffect or SetTerrainEffect]` | Property | `effects` |
| `hm: bool` | Property | `hm` |
| `id: str` | Property | `id` |
| `never_misses: bool` | Property | `neverMisses` |
| `power: int` | Property | `power` |
| `pp: int` | Property | `pp` |
| `priority: int` | Property | `priority` |
| `target: MoveTarget` | Property | `target` |
| `type: int` | Property | `type` |
| `typeless: bool` | Property | `typeless` |

### MultiHitEffect

**C++-Klasse:** `MultiHitEffect`

| Mitglied | Art | C++ |
|---|---|---|
| `max_hits: int` | Property | `maxHits` |
| `min_hits: int` | Property | `minHits` |

### Nature

**C++-Klasse:** `Nature`

| Mitglied | Art | C++ |
|---|---|---|
| `decrease: Stat or None` | Property | `decrease` |
| `id: str` | Property | `id` |
| `increase: Stat or None` | Property | `increase` |
| `is_neutral: bool` | Property | `isNeutral` |
| `modifier_percent(stat: Stat, cfg: GameConfig) -> int` | Methode | `modifierPercent` |

### NewGameConfig

**C++-Klasse:** `NewGameConfig`

| Mitglied | Art | C++ |
|---|---|---|
| `bag: list[BagEntry]` | Property | `bag` |
| `facing: Direction` | Property | `facing` |
| `flags: list[str]` | Property | `flags` |
| `money: int` | Property | `money` |
| `party: list[PokemonSpec]` | Property | `party` |
| `start: Location or None` | Property | `start` |

### OneHitKoEffect

**C++-Klasse:** `OneHitKoEffect`

—

### PickupPlacement

**C++-Klasse:** `PickupPlacement`

| Mitglied | Art | C++ |
|---|---|---|
| `at: Position` | Property | `at` |
| `conditions: list[str]` | Property | `conditions` |
| `id: str` | Property | `id` |
| `item_id: str` | Property | `itemId` |
| `quantity: int` | Property | `quantity` |

### ProtectEffect

**C++-Klasse:** `ProtectEffect`

—

### QuestData

**C++-Klasse:** `QuestData`

| Mitglied | Art | C++ |
|---|---|---|
| `conditions: list[str]` | Property | `conditions` |
| `description_key: str` | Property | `descriptionKey` |
| `id: str` | Property | `id` |
| `name_key: str` | Property | `nameKey` |
| `objectives: list[QuestObjective]` | Property | `objectives` |
| `rewards: QuestRewards` | Property | `rewards` |

### QuestItemReward

**C++-Klasse:** `QuestItemReward`

| Mitglied | Art | C++ |
|---|---|---|
| `QuestItemReward()` | Konstruktor | `QuestItemReward` |
| `quantity: int` | Property (l/s) | `quantity` |
| `item_id: str` | Konstante | — |

### QuestObjective

**C++-Klasse:** `QuestObjective`

| Mitglied | Art | C++ |
|---|---|---|
| `conditions: list[str]` | Property | `conditions` |
| `id: str` | Property | `id` |
| `text_key: str` | Property | `textKey` |

### QuestRewards

**C++-Klasse:** `QuestRewards`

| Mitglied | Art | C++ |
|---|---|---|
| `flags: list[str]` | Property | `flags` |
| `items: list[QuestItemReward]` | Property | `items` |
| `money: int` | Property | `money` |

### RaisePpEffect

**C++-Klasse:** `RaisePpEffect`

| Mitglied | Art | C++ |
|---|---|---|
| `max_ups: int` | Property | `maxUps` |
| `percent_per_up: int` | Property | `percentPerUp` |

### RecoilEffect

**C++-Klasse:** `RecoilEffect`

| Mitglied | Art | C++ |
|---|---|---|
| `percent_of_damage: int` | Property | `percentOfDamage` |

### RecoilMaxHpEffect

**C++-Klasse:** `RecoilMaxHpEffect`

| Mitglied | Art | C++ |
|---|---|---|
| `percent_of_max_hp: int` | Property | `percentOfMaxHp` |

### ReflectStatusAbility

**C++-Klasse:** `ReflectStatusAbility`

—

### RepelData

**C++-Klasse:** `RepelData`

| Mitglied | Art | C++ |
|---|---|---|
| `steps: int` | Property | `steps` |

### RestorePpEffect

**C++-Klasse:** `RestorePpEffect`

| Mitglied | Art | C++ |
|---|---|---|
| `all_moves: bool` | Property | `allMoves` |
| `amount: int` | Property | `amount` |

### ReviveEffect

**C++-Klasse:** `ReviveEffect`

| Mitglied | Art | C++ |
|---|---|---|
| `percent_of_max_hp: int` | Property | `percentOfMaxHp` |

### RodData

**C++-Klasse:** `RodData`

| Mitglied | Art | C++ |
|---|---|---|
| `bite_chance: int` | Property | `biteChance` |
| `encounter_kind: str` | Property | `encounterKind` |

### ScreenEffect

**C++-Klasse:** `ScreenEffect`

| Mitglied | Art | C++ |
|---|---|---|
| `category: MoveCategory` | Property | `category` |
| `multiplier: float` | Property | `multiplier` |
| `turns: int` | Property | `turns` |

### SetTerrainEffect

**C++-Klasse:** `SetTerrainEffect`

| Mitglied | Art | C++ |
|---|---|---|
| `terrain_id: str` | Property | `terrainId` |

### SetWeatherEffect

**C++-Klasse:** `SetWeatherEffect`

| Mitglied | Art | C++ |
|---|---|---|
| `weather_id: str` | Property | `weatherId` |

### ShopData

**C++-Klasse:** `ShopData`

| Mitglied | Art | C++ |
|---|---|---|
| `id: str` | Property | `id` |
| `name_key: str` | Property | `nameKey` |
| `stock: list[ShopEntry]` | Property | `stock` |

### ShopEntry

**C++-Klasse:** `ShopEntry`

| Mitglied | Art | C++ |
|---|---|---|
| `item_id: str` | Property | `itemId` |
| `price: int` | Property | `price` |

### SpeciesData

**C++-Klasse:** `SpeciesData`

| Mitglied | Art | C++ |
|---|---|---|
| `abilities: list[str]` | Property | `abilities` |
| `base_experience: int` | Property | `baseExperience` |
| `base_stats: Annotated[list[int], 'FixedSize(6)']` | Property | `baseStats` |
| `battle_forms: list[BattleForm]` | Property | `battleForms` |
| `catch_rate: int` | Property | `catchRate` |
| `dex_number: int` | Property | `dexNumber` |
| `egg_groups: list[str]` | Property | `eggGroups` |
| `encounters: list[SpeciesEncounter]` | Property | `encounters` |
| `ev_yield: Annotated[list[int], 'FixedSize(6)']` | Property | `evYield` |
| `evolutions: list[Evolution]` | Property | `evolutions` |
| `form_of: str` | Property | `formOf` |
| `growth_rate_id: str` | Property | `growthRateId` |
| `hatch_steps: int` | Property | `hatchSteps` |
| `height_dm: int` | Property | `heightDm` |
| `hidden_abilities: list[str]` | Property | `hiddenAbilities` |
| `id: str` | Property | `id` |
| `learnset: list[LearnsetEntry]` | Property | `learnset` |
| `machine_moves: list[str]` | Property | `machineMoves` |
| `male_percent: float or None` | Property | `malePercent` |
| `types: list[int]` | Property | `types` |
| `weight_hg: int` | Property | `weightHg` |

### SpeciesEncounter

**C++-Klasse:** `SpeciesEncounter`

| Mitglied | Art | C++ |
|---|---|---|
| `kind: str` | Property | `kind` |
| `map_id: str` | Property | `mapId` |
| `max_level: int` | Property | `maxLevel` |
| `min_level: int` | Property | `minLevel` |
| `periods: list[str]` | Property | `periods` |
| `weight: int` | Property | `weight` |

### StandardEvent

| Mitglied | Art |
|---|---|
| `StandardEvent(id: str)` | Konstruktor |
| `id() -> str` | Methode |
| `run(context: EventContext) -> None` | Methode |

### StatStageEffect

**C++-Klasse:** `StatStageEffect`

| Mitglied | Art | C++ |
|---|---|---|
| `chance_percent: int` | Property | `chancePercent` |
| `stages: int` | Property | `stages` |
| `stat: StageStat` | Property | `stat` |
| `target: EffectTarget` | Property | `target` |

### Status

**C++-Klasse:** `Status`

| Mitglied | Art | C++ |
|---|---|---|
| `Status()` | Konstruktor | `Status` |
| `Status(id: str)` | Konstruktor | `Status` |
| `id: str` | Property | `id` |
| `is_none: bool` | Property | `isNone` |
| `BAD_POISON: Status` | Konstante | — |
| `BURN: Status` | Konstante | — |
| `FREEZE: Status` | Konstante | — |
| `NONE: Status` | Konstante | — |
| `PARALYSIS: Status` | Konstante | — |
| `POISON: Status` | Konstante | — |
| `SLEEP: Status` | Konstante | — |

### StatusImmunityAbility

**C++-Klasse:** `StatusImmunityAbility`

| Mitglied | Art | C++ |
|---|---|---|
| `statuses: list[Status]` | Property | `statuses` |

### SwitchOutEffect

**C++-Klasse:** `SwitchOutEffect`

—

### TalkerPlacement

**C++-Klasse:** `TalkerPlacement`

| Mitglied | Art | C++ |
|---|---|---|
| `at: Position` | Property | `at` |
| `conditions: list[str]` | Property | `conditions` |
| `id: str` | Property | `id` |
| `sets_flags: list[str]` | Property | `setsFlags` |
| `text_key: str` | Property | `textKey` |

### TeachMoveEffect

**C++-Klasse:** `TeachMoveEffect`

| Mitglied | Art | C++ |
|---|---|---|
| `move_id: str` | Property | `moveId` |

### TerrainData

**C++-Klasse:** `TerrainData`

| Mitglied | Art | C++ |
|---|---|---|
| `blocked_statuses: list[Status]` | Property | `blockedStatuses` |
| `damage_multipliers: dict[int, float]` | Property | `damageMultipliers` |
| `heal_denominator: int` | Property | `healDenominator` |
| `id: str` | Property | `id` |
| `turns: int` | Property | `turns` |

### TileData

**C++-Klasse:** `TileData`

| Mitglied | Art | C++ |
|---|---|---|
| `becomes: str` | Property | `becomes` |
| `break_with: str` | Property | `breakWith` |
| `encounter: str` | Property | `encounter` |
| `encounter_chance: int` | Property | `encounterChance` |
| `id: str` | Property | `id` |
| `kind: TileKind` | Property | `kind` |
| `requires_move: str` | Property | `requiresMove` |
| `symbol: str` | Property | `symbol` |

### TimePeriod

**C++-Klasse:** `TimePeriod`

| Mitglied | Art | C++ |
|---|---|---|
| `end_hour: int` | Property | — |
| `id: str` | Property | `id` |
| `start_hour: int` | Property | `startHour` |
| `contains(hour: int) -> bool` | Methode | `contains` |

### TrainerData

**C++-Klasse:** `TrainerData`

| Mitglied | Art | C++ |
|---|---|---|
| `active_per_side: int or None` | Property | `activePerSide` |
| `ai_id: str` | Property | `aiId` |
| `bag: list[BagEntry]` | Property | `bag` |
| `dialogue: dict[str, str]` | Property | `dialogue` |
| `gender: Gender` | Property | `gender` |
| `id: str` | Property | `id` |
| `name_key: str` | Property | `nameKey` |
| `obedience_level: int` | Property | `obedienceLevel` |
| `party: list[PokemonSpec]` | Property | `party` |
| `reward: int` | Property | `reward` |
| `trainer_class: str` | Property | `trainerClass` |

### TrainerPlacement

**C++-Klasse:** `TrainerPlacement`

| Mitglied | Art | C++ |
|---|---|---|
| `at: Position` | Property | `at` |
| `badge: str` | Property | `badge` |
| `conditions: list[str]` | Property | `conditions` |
| `facing: Direction` | Property | `facing` |
| `sets_flags: list[str]` | Property | `setsFlags` |
| `sight: int` | Property | `sight` |
| `trainer_id: str` | Property | `trainerId` |

### TransformEffect

**C++-Klasse:** `TransformEffect`

—

### TrapEffect

**C++-Klasse:** `TrapEffect`

| Mitglied | Art | C++ |
|---|---|---|
| `max_turns: int` | Property | `maxTurns` |
| `min_turns: int` | Property | `minTurns` |

### TypeImmunityAbility

**C++-Klasse:** `TypeImmunityAbility`

| Mitglied | Art | C++ |
|---|---|---|
| `move_type: int` | Property | `moveType` |

### WeatherData

**C++-Klasse:** `WeatherData`

| Mitglied | Art | C++ |
|---|---|---|
| `damage_multipliers: dict[int, float]` | Property | `damageMultipliers` |
| `id: str` | Property | `id` |
| `immune_types: list[int]` | Property | `immuneTypes` |
| `residual_denominator: int` | Property | `residualDenominator` |
| `turns: int` | Property | `turns` |

### WorldConfig

**C++-Klasse:** `WorldConfig`

| Mitglied | Art | C++ |
|---|---|---|
| `building_kinds: list[str]` | Property | `buildingKinds` |
| `clock: ClockConfig` | Property | `clock` |
| `defeat: DefeatRule` | Property | `defeat` |
| `encounter_groups: dict[str, list[EncounterGroupOption]]` | Property | `encounterGroups` |
| `flags: list[str]` | Property | `flags` |
| `fly_points: list[FlyPoint]` | Property | `flyPoints` |
| `sell_percent: int` | Property | `sellPercent` |
| `start_map: str` | Property | `startMap` |
| `start_position: Position` | Property | `startPosition` |
| `tiles: list[TileData]` | Property | `tiles` |
| `time_of_day: list[TimePeriod]` | Property | `timeOfDay` |
| `find_fly_point(id: str) -> FlyPoint or None` | Methode | `findFlyPoint` |
| `find_period(id: str) -> TimePeriod or None` | Methode | `findPeriod` |
| `find_tile(id: str) -> TileData or None` | Methode | `findTile` |

## Ergebnisse und Ansichten

### BattleChange

**C++-Klasse:** `BattleChange`

| Mitglied | Art | C++ |
|---|---|---|
| `fighter: BattleFighter` | Property | `fighter` |
| `kind: BattleChangeKind` | Property | `kind` |
| `type_id: str` | Property | `typeId` |

### BattleFighter

**C++-Klasse:** `BattleFighter`

| Mitglied | Art | C++ |
|---|---|---|
| `fainted: bool` | Property | `fainted` |
| `hp: int` | Property | `hp` |
| `level: int` | Property | `level` |
| `max_hp: int` | Property | `maxHp` |
| `name: str` | Property | `name` |
| `side: int` | Property | `side` |
| `slot: int` | Property | `slot` |
| `species: str` | Property | `species` |
| `status: str` | Property | `status` |

### BattleFinished

**C++-Klasse:** `BattleFinished`

| Mitglied | Art | C++ |
|---|---|---|
| `error: str` | Property | `error` |
| `outcome: BattleOutcome` | Property | `outcome` |

### BattleItemOption

**C++-Klasse:** `BattleItemOption`

| Mitglied | Art | C++ |
|---|---|---|
| `ball: bool` | Property | `ball` |
| `count: int` | Property | `count` |
| `id: str` | Property | `id` |
| `name: str` | Property | `name` |
| `targets: list[BattleMemberOption]` | Property | `targets` |

### BattleMemberOption

**C++-Klasse:** `BattleMemberOption`

| Mitglied | Art | C++ |
|---|---|---|
| `detail: str` | Property | `detail` |
| `index: int` | Property | `index` |
| `label: str` | Property | `label` |

### BattleMenu

**C++-Klasse:** `BattleMenu`

| Mitglied | Art | C++ |
|---|---|---|
| `bench: list[BattleMemberOption]` | Property | `bench` |
| `can_run: bool` | Property | `canRun` |
| `can_switch: bool` | Property | `canSwitch` |
| `forced_switch: bool` | Property | `forcedSwitch` |
| `items: list[BattleItemOption]` | Property | `items` |
| `moves: list[BattleMoveOption]` | Property | `moves` |
| `slot: int` | Property | `slot` |

### BattleMoveOption

**C++-Klasse:** `BattleMoveOption`

| Mitglied | Art | C++ |
|---|---|---|
| `index: int` | Property | `index` |
| `max_pp: int` | Property | `maxPp` |
| `name: str` | Property | `name` |
| `needs_target: bool` | Property | `needsTarget` |
| `pp: int` | Property | `pp` |
| `type_id: str` | Property | `typeId` |
| `type_name: str` | Property | `typeName` |

### BattlePrompt

**C++-Klasse:** `BattlePrompt`

| Mitglied | Art | C++ |
|---|---|---|
| `fighters: list[BattleFighter]` | Property | `fighters` |
| `menu: BattleMenu` | Property | `menu` |

### BattleStep

**C++-Klasse:** `BattleStep`

| Mitglied | Art | C++ |
|---|---|---|
| `change: BattleChange or None` | Property | `change` |
| `message: str` | Property | `message` |

### CompletedQuest

**C++-Klasse:** `CompletedQuest`

| Mitglied | Art | C++ |
|---|---|---|
| `id: str` | Property | `id` |
| `reward: QuestReward` | Property | `reward` |

### ConfirmResult

**C++-Klasse:** `ConfirmResult`

| Mitglied | Art | C++ |
|---|---|---|
| `event: TriggeredEvent or None` | Property | `event` |
| `item_id: str` | Property | `itemId` |
| `outcome: ConfirmOutcome` | Property | `outcome` |
| `quantity: int` | Property | `quantity` |
| `text_key: str` | Property | `textKey` |

### DefeatResult

**C++-Klasse:** `DefeatResult`

| Mitglied | Art | C++ |
|---|---|---|
| `at_last_center: bool` | Property | `atLastCenter` |
| `destination: Location` | Property | `destination` |
| `money_lost: int` | Property | `moneyLost` |

### DescriptiveContext

**C++-Klasse:** `DescriptiveContext`

| Mitglied | Art | C++ |
|---|---|---|
| `events: DescriptiveEventService` | Property | `events` |
| `game: GameContext` | Property | `game` |
| `player: Player` | Property | `player` |

### DexEntry

**C++-Klasse:** `DexEntry`

| Mitglied | Art | C++ |
|---|---|---|
| `dex_number: int` | Property | `dexNumber` |
| `species_id: str` | Property | `speciesId` |
| `status: DexStatus` | Property | `status` |

### EncounterEntry

**C++-Klasse:** `EncounterEntry`

| Mitglied | Art | C++ |
|---|---|---|
| `max_level: int` | Property | `maxLevel` |
| `min_level: int` | Property | `minLevel` |
| `species_id: str` | Property | `speciesId` |
| `weight: int` | Property | `weight` |

### EventContext

**C++-Klasse:** `EventContext`

| Mitglied | Art | C++ |
|---|---|---|
| `amount: int` | Property | `amount` |
| `game: GameContext` | Property | `game` |
| `index: int or None` | Property | `index` |
| `player: Player` | Property | `player` |
| `subject: str` | Property | `subject` |

### EventNotice

**C++-Klasse:** `EventNotice`

| Mitglied | Art | C++ |
|---|---|---|
| `amount: int` | Property | `amount` |
| `id: str` | Property | `id` |
| `index: int or None` | Property | `index` |
| `subject: str` | Property | `subject` |

### HistoryEntry

**C++-Klasse:** `HistoryEntry`

| Mitglied | Art | C++ |
|---|---|---|
| `kind: HistoryKind` | Property | `kind` |
| `move_id: str` | Property | `moveId` |
| `side: int` | Property | `side` |
| `slot: int` | Property | `slot` |
| `target_uid: int` | Property | `targetUid` |
| `turn: int` | Property | `turn` |
| `uid: int` | Property | `uid` |

### InteractionResult

**C++-Klasse:** `InteractionResult`

| Mitglied | Art | C++ |
|---|---|---|
| `event_id: str` | Property | `eventId` |
| `id: str` | Property | `id` |
| `item_id: str` | Property | `itemId` |
| `kind: InteractionKind` | Property | `kind` |
| `quantity: int` | Property | `quantity` |
| `text_key: str` | Property | `textKey` |

### ItemUseContext

**C++-Klasse:** `ItemUseContext`

| Mitglied | Art | C++ |
|---|---|---|
| `ItemUseContext(move_slot: int or None = None, replace_move_slot: int or None = None)` | Konstruktor | `ItemUseContext` |
| `move_slot: int or None` | Property (l/s) | `moveSlot` |
| `replace_move_slot: int or None` | Property (l/s) | `replaceMoveSlot` |

### ItemUseResult

**C++-Klasse:** `ItemUseResult`

| Mitglied | Art | C++ |
|---|---|---|
| `evolved_into: str or None` | Property | `evolvedInto` |
| `level_up: LevelUpResult or None` | Property | `levelUp` |
| `messages: list[str]` | Property | `messages` |
| `used: bool` | Property | `used` |

### MoveCheck

**C++-Klasse:** `MoveCheck`

| Mitglied | Art | C++ |
|---|---|---|
| `allowed: bool` | Property | `allowed` |
| `outcome: MoveOutcome` | Property | `outcome` |
| `required_move: str` | Property | `requiredMove` |
| `used_move: str` | Property | `usedMove` |

### NativeBattleAI

| Mitglied | Art |
|---|---|
| `choose_action(battle: Battle, side: int, slot: int) -> BattleAction` | Methode |
| `choose_switch(battle: Battle, side: int) -> int` | Methode |

### NativeBattleController

| Mitglied | Art |
|---|---|
| `choose_action(battle: Battle) -> BattleAction` | Methode |
| `choose_switch(battle: Battle) -> int` | Methode |

### NativeBattleObserver

| Mitglied | Art |
|---|---|
| `on_event(event: BattleEvent) -> None` | Methode |

### ObjectiveState

**C++-Klasse:** `ObjectiveState`

| Mitglied | Art | C++ |
|---|---|---|
| `done: bool` | Property | `done` |
| `id: str` | Property | `id` |
| `text_key: str` | Property | `textKey` |

### PcLocation

**C++-Klasse:** `PcLocation`

| Mitglied | Art | C++ |
|---|---|---|
| `box: int` | Property | `box` |
| `slot: int` | Property | `slot` |

### PcSlotView

**C++-Klasse:** `PcSlotView`

| Mitglied | Art | C++ |
|---|---|---|
| `level: int` | Property | `level` |
| `nickname: str` | Property | `nickname` |
| `slot: int` | Property | `slot` |
| `species_id: str` | Property | `speciesId` |

### PokemonTradeResult

**C++-Klasse:** `PokemonTradeResult`

| Mitglied | Art | C++ |
|---|---|---|
| `first_evolved_into: str or None` | Property | `firstEvolvedInto` |
| `second_evolved_into: str or None` | Property | `secondEvolvedInto` |

### QuestProgress

**C++-Klasse:** `QuestProgress`

| Mitglied | Art | C++ |
|---|---|---|
| `completed: list[CompletedQuest]` | Property | `completed` |
| `empty: bool` | Property | `empty` |
| `started: list[str]` | Property | `started` |

### QuestReward

**C++-Klasse:** `QuestReward`

| Mitglied | Art | C++ |
|---|---|---|
| `items: list[QuestItemReward]` | Property | `items` |
| `money: int` | Property | `money` |
| `not_given: list[QuestItemReward]` | Property | `notGiven` |

### SaveSlotInfo

**C++-Klasse:** `SaveSlotInfo`

| Mitglied | Art | C++ |
|---|---|---|
| `error: str` | Property | `error` |
| `file: Path` | Property | `file` |
| `modified: float` | Property | `modified` |
| `slot: str` | Property | `slot` |
| `summary: SaveSummary` | Property | `summary` |
| `valid: bool` | Property | `valid` |

### SaveSummary

**C++-Klasse:** `SaveSummary`

| Mitglied | Art | C++ |
|---|---|---|
| `badges: int` | Property | `badges` |
| `map_id: str` | Property | `mapId` |
| `money: int` | Property | `money` |
| `party_size: int` | Property | `partySize` |
| `play_time_seconds: int` | Property | `playTimeSeconds` |
| `player_name: str` | Property | `playerName` |
| `pokedex_caught: int` | Property | `pokedexCaught` |
| `version: int` | Property | `version` |

### StatusCounter

| Mitglied | Art |
|---|---|
| `StatusCounter(value: int = 0)` | Konstruktor |
| `value: int` | Property (l/s) |

### StatusTurn

**C++-Klasse:** `StatusTurn`

| Mitglied | Art | C++ |
|---|---|---|
| `StatusTurn(acts: bool = True, cure: bool = False, event: str = '')` | Konstruktor | `StatusTurn` |
| `acts: bool` | Konstante | — |
| `cure: bool` | Konstante | — |
| `event: str` | Konstante | — |

### StepResult

**C++-Klasse:** `StepResult`

| Mitglied | Art | C++ |
|---|---|---|
| `event: TriggeredEvent or None` | Property | `event` |
| `moved: bool` | Property | `moved` |
| `outcome: StepOutcome` | Property | `outcome` |
| `required_move: str` | Property | `requiredMove` |
| `trainer_id: str or None` | Property | `trainerId` |
| `wild: list[Pokemon]` | Property | `wild` |
| `wild_encounter: bool` | Property | `wildEncounter` |

### TriggeredEvent

**C++-Klasse:** `TriggeredEvent`

| Mitglied | Art | C++ |
|---|---|---|
| `id: str` | Property | `id` |
| `text_key: str` | Property | `textKey` |

### ViewActor

**C++-Klasse:** `ViewActor`

| Mitglied | Art | C++ |
|---|---|---|
| `at: Position` | Property | `at` |
| `facing: Direction` | Property | `facing` |
| `id: str` | Property | `id` |

### ViewBuilding

**C++-Klasse:** `ViewBuilding`

| Mitglied | Art | C++ |
|---|---|---|
| `door: Position` | Property | `door` |
| `facade: list[str]` | Property | `facade` |
| `height: int` | Property | `height` |
| `id: str` | Property | `id` |
| `kind: str` | Property | `kind` |
| `name_key: str` | Property | `nameKey` |
| `origin: Position` | Property | `origin` |
| `width: int` | Property | `width` |

### WorldView

**C++-Klasse:** `WorldView`

| Mitglied | Art | C++ |
|---|---|---|
| `buildings: list[ViewBuilding]` | Property | `buildings` |
| `can_enter: bool` | Property | `canEnter` |
| `can_heal: bool` | Property | `canHeal` |
| `can_leave: bool` | Property | `canLeave` |
| `exit: Position` | Property | `exit` |
| `height: int` | Property | `height` |
| `interior: bool` | Property | `interior` |
| `map_id: str` | Property | `mapId` |
| `name_key: str` | Property | `nameKey` |
| `pickups: list[ViewActor]` | Property | `pickups` |
| `player: ViewActor` | Property | `player` |
| `room_kind: str` | Property | `roomKind` |
| `talkers: list[ViewActor]` | Property | `talkers` |
| `tiles: list[str]` | Property | `tiles` |
| `trainers: list[ViewActor]` | Property | `trainers` |
| `width: int` | Property | `width` |

## Enums

Jedes Enum benutzt du als `Enum.MITGLIED`, zum Beispiel `Direction.UP`.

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

## Fehler

Alle leiten von `RuntimeError` ab. `std::out_of_range` aus C++ wird zu `IndexError` und `std::invalid_argument` wird zu `ValueError`.

- `DataError`
- `SaveError`
- `WorldError`

## Funktionen

Freie Funktionen des Moduls `pokelib`.

| Mitglied |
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
