# API Python : données, valeurs et enums

retour au [guide Python](01-python.md)

<!-- Généré par scripts/build_python_api.py à partir de porting/Python/pokelib/_native.pyi. Ne pas modifier à la main. -->

Les données en lecture seule (espèces, capacités, objets, cartes, configuration), les structures de résultat que les services renvoient, les enums et les fonctions libres.

**Comment lire les tableaux.** Les types sont des types Python ; `X or None` signifie la valeur ou `None`. Les paramètres peuvent se passer par nom avec les noms indiqués. Les membres `propriété` se lisent sans parenthèses ; `propriété (l/é)` peuvent être assignés. Les listes et structures renvoyées par les propriétés sont des copies.

## Structures de données (lecture seule)

### AbilityData

**Classe C++:** `AbilityData`

| Membre | Type | C++ |
|---|---|---|
| `effects: list[TypeImmunityAbility or LowHpBoostAbility or ContactStatusAbility or StatusImmunityAbility or EncounterRateAbility or EntryStatStageAbility or ReflectStatusAbility]` | propriété | `effects` |
| `id: str` | propriété | `id` |

### AddEvEffect

**Classe C++:** `AddEvEffect`

| Membre | Type | C++ |
|---|---|---|
| `amount: int` | propriété | `amount` |
| `limit: int` | propriété | `limit` |
| `stat: Stat` | propriété | `stat` |

### BattleConfig

**Classe C++:** `BattleConfig`

| Membre | Type | C++ |
|---|---|---|
| `active_per_side: int` | propriété | `activePerSide` |
| `ai_heal_below_percent: int` | propriété | `aiHealBelowPercent` |
| `ai_switch_chance_percent: int` | propriété | `aiSwitchChancePercent` |
| `ai_switch_threat_multiplier: float` | propriété | `aiSwitchThreatMultiplier` |
| `bad_poison_damage_denominator: int` | propriété | `badPoisonDamageDenominator` |
| `burn_attack_multiplier: float` | propriété | `burnAttackMultiplier` |
| `burn_damage_denominator: int` | propriété | `burnDamageDenominator` |
| `catch_guaranteed_above: int` | propriété | `catchGuaranteedAbove` |
| `catch_other_status_bonus: float` | propriété | `catchOtherStatusBonus` |
| `catch_roll_range: int` | propriété | `catchRollRange` |
| `catch_shake_denominator: float` | propriété | `catchShakeDenominator` |
| `catch_shake_numerator: float` | propriété | `catchShakeNumerator` |
| `catch_shakes: int` | propriété | `catchShakes` |
| `catch_sleep_freeze_bonus: float` | propriété | `catchSleepFreezeBonus` |
| `confusion_max_turns: int` | propriété | `confusionMaxTurns` |
| `confusion_min_turns: int` | propriété | `confusionMinTurns` |
| `confusion_self_hit_percent: int` | propriété | `confusionSelfHitPercent` |
| `confusion_self_hit_power: int` | propriété | `confusionSelfHitPower` |
| `critical_multiplier: float` | propriété | `criticalMultiplier` |
| `critical_stage_denominators: list[int]` | propriété | `criticalStageDenominators` |
| `custom_statuses: list[str]` | propriété | `customStatuses` |
| `escape_attempt_bonus: int` | propriété | `escapeAttemptBonus` |
| `escape_roll_range: int` | propriété | `escapeRollRange` |
| `escape_speed_factor: int` | propriété | `escapeSpeedFactor` |
| `experience_divisor: int` | propriété | `experienceDivisor` |
| `grounded_except_type: str` | propriété | `groundedExceptType` |
| `infatuation_immobilize_percent: int` | propriété | `infatuationImmobilizePercent` |
| `paralysis_full_paralysis_percent: int` | propriété | `paralysisFullParalysisPercent` |
| `poison_damage_denominator: int` | propriété | `poisonDamageDenominator` |
| `random_damage_max_percent: int` | propriété | `randomDamageMaxPercent` |
| `random_damage_min_percent: int` | propriété | `randomDamageMinPercent` |
| `sleep_max_turns: int` | propriété | `sleepMaxTurns` |
| `sleep_min_turns: int` | propriété | `sleepMinTurns` |
| `spread_damage_multiplier: float` | propriété | `spreadDamageMultiplier` |
| `stab_multiplier: float` | propriété | `stabMultiplier` |
| `stat_stage_limit: int` | propriété | `statStageLimit` |
| `status_immune_types: dict[Status, list[int]]` | propriété | `statusImmuneTypes` |
| `struggle_move: str` | propriété | `struggleMove` |
| `terrains: list[TerrainData]` | propriété | `terrains` |
| `thaw_percent: int` | propriété | `thawPercent` |
| `trainer_experience_percent: int` | propriété | `trainerExperiencePercent` |
| `trap_damage_denominator: int` | propriété | `trapDamageDenominator` |
| `weathers: list[WeatherData]` | propriété | `weathers` |
| `find_status(id: str) -> Status or None` | méthode | `findStatus` |
| `find_terrain(id: str) -> TerrainData or None` | méthode | `findTerrain` |
| `find_weather(id: str) -> WeatherData or None` | méthode | `findWeather` |

### BattleForm

**Classe C++:** `BattleForm`

| Membre | Type | C++ |
|---|---|---|
| `hp_below_percent: int` | propriété | `hpBelowPercent` |
| `item_id: str` | propriété | `itemId` |
| `species_id: str` | propriété | `speciesId` |
| `trigger: FormTrigger` | propriété | `trigger` |
| `weather_id: str` | propriété | `weatherId` |

### BuildingData

**Classe C++:** `BuildingData`

| Membre | Type | C++ |
|---|---|---|
| `door: Position` | propriété | `door` |
| `facade: list[str]` | propriété | `facade` |
| `has_interior: bool` | propriété | `hasInterior` |
| `height: int` | propriété | `height` |
| `id: str` | propriété | `id` |
| `interior_entry: Position` | propriété | `interiorEntry` |
| `interior_map: str` | propriété | `interiorMap` |
| `kind: str` | propriété | `kind` |
| `name_key: str` | propriété | `nameKey` |
| `services: list[BuildingService]` | propriété | `services` |
| `shop_id: str` | propriété | `shopId` |
| `width: int` | propriété | `width` |
| `has_service(service: BuildingService) -> bool` | méthode | `hasService` |

### BuildingPlacement

**Classe C++:** `BuildingPlacement`

| Membre | Type | C++ |
|---|---|---|
| `building_id: str` | propriété | `buildingId` |
| `conditions: list[str]` | propriété | `conditions` |
| `door: Position` | propriété | `door` |
| `height: int` | propriété | `height` |
| `origin: Position` | propriété | `origin` |
| `width: int` | propriété | `width` |
| `covers(position: Position) -> bool` | méthode | `covers` |

### CallMoveEffect

**Classe C++:** `CallMoveEffect`

| Membre | Type | C++ |
|---|---|---|
| `from_target: bool` | propriété | `fromTarget` |

### CatchEffect

**Classe C++:** `CatchEffect`

| Membre | Type | C++ |
|---|---|---|
| `guaranteed: bool` | propriété | `guaranteed` |
| `multiplier: float` | propriété | `multiplier` |

### ChargeEffect

**Classe C++:** `ChargeEffect`

| Membre | Type | C++ |
|---|---|---|
| `skip_weather: str` | propriété | `skipWeather` |

### ClockConfig

**Classe C++:** `ClockConfig`

| Membre | Type | C++ |
|---|---|---|
| `game_seconds_per_second: int` | propriété | `gameSecondsPerSecond` |
| `start_hour: int` | propriété | `startHour` |

### ContactStatusAbility

**Classe C++:** `ContactStatusAbility`

| Membre | Type | C++ |
|---|---|---|
| `chance_percent: int` | propriété | `chancePercent` |
| `status: Status` | propriété | `status` |

### CopyMoveEffect

**Classe C++:** `CopyMoveEffect`

| Membre | Type | C++ |
|---|---|---|
| `pp: int` | propriété | `pp` |

### CriticalStageEffect

**Classe C++:** `CriticalStageEffect`

| Membre | Type | C++ |
|---|---|---|
| `stage: int` | propriété | `stage` |

### CureStatusEffect

**Classe C++:** `CureStatusEffect`

| Membre | Type | C++ |
|---|---|---|
| `status: Status or None` | propriété | `status` |

### DefeatRule

**Classe C++:** `DefeatRule`

| Membre | Type | C++ |
|---|---|---|
| `building_id: str` | propriété | `buildingId` |
| `money_loss_max: int` | propriété | `moneyLossMax` |
| `money_loss_percent: int` | propriété | `moneyLossPercent` |
| `return_to: DefeatReturn` | propriété | `returnTo` |

### DrainEffect

**Classe C++:** `DrainEffect`

| Membre | Type | C++ |
|---|---|---|
| `percent_of_damage: int` | propriété | `percentOfDamage` |

### EncounterGroupOption

**Classe C++:** `EncounterGroupOption`

| Membre | Type | C++ |
|---|---|---|
| `size: int` | propriété | `size` |
| `weight: int` | propriété | `weight` |

### EncounterRateAbility

**Classe C++:** `EncounterRateAbility`

| Membre | Type | C++ |
|---|---|---|
| `percent: int` | propriété | `percent` |

### EntryStatStageAbility

**Classe C++:** `EntryStatStageAbility`

| Membre | Type | C++ |
|---|---|---|
| `stages: int` | propriété | `stages` |
| `stat: StageStat` | propriété | `stat` |

### EventPlacement

**Classe C++:** `EventPlacement`

| Membre | Type | C++ |
|---|---|---|
| `at: Position` | propriété | `at` |
| `conditions: list[str]` | propriété | `conditions` |
| `event_id: str` | propriété | `eventId` |
| `once: bool` | propriété | `once` |
| `trigger: EventTrigger` | propriété | `trigger` |

### Evolution

**Classe C++:** `Evolution`

| Membre | Type | C++ |
|---|---|---|
| `friendship: int` | propriété | `friendship` |
| `held_item_id: str` | propriété | `heldItemId` |
| `item_id: str` | propriété | `itemId` |
| `level: int` | propriété | `level` |
| `period_id: str` | propriété | `periodId` |
| `target_species_id: str` | propriété | `targetSpeciesId` |
| `trigger: EvolutionTrigger` | propriété | `trigger` |

### EvolveEffect

**Classe C++:** `EvolveEffect`

—

### FixedDamageEffect

**Classe C++:** `FixedDamageEffect`

| Membre | Type | C++ |
|---|---|---|
| `amount: int` | propriété | `amount` |
| `equals_level: bool` | propriété | `equalsLevel` |

### FlinchEffect

**Classe C++:** `FlinchEffect`

| Membre | Type | C++ |
|---|---|---|
| `chance_percent: int` | propriété | `chancePercent` |

### FlyPoint

**Classe C++:** `FlyPoint`

| Membre | Type | C++ |
|---|---|---|
| `map_id: str` | propriété | `mapId` |
| `position: Position` | propriété | `position` |

### FriendshipTier

**Classe C++:** `FriendshipTier`

| Membre | Type | C++ |
|---|---|---|
| `below: int` | propriété | `below` |
| `gain: int` | propriété | `gain` |

### GainLevelsEffect

**Classe C++:** `GainLevelsEffect`

| Membre | Type | C++ |
|---|---|---|
| `levels: int` | propriété | `levels` |

### GameConfig

**Classe C++:** `GameConfig`

| Membre | Type | C++ |
|---|---|---|
| `base_friendship: int` | propriété | `baseFriendship` |
| `base_obedience_level: int` | propriété | `baseObedienceLevel` |
| `day_care_capacity: int` | propriété | `dayCareCapacity` |
| `default_hatch_steps: int` | propriété | `defaultHatchSteps` |
| `egg_check_steps: int` | propriété | `eggCheckSteps` |
| `egg_different_species_percent: int` | propriété | `eggDifferentSpeciesPercent` |
| `egg_inherited_ivs: int` | propriété | `eggInheritedIvs` |
| `egg_same_species_percent: int` | propriété | `eggSameSpeciesPercent` |
| `friendship_on_faint: int` | propriété | `friendshipOnFaint` |
| `friendship_on_hatch: int` | propriété | `friendshipOnHatch` |
| `friendship_on_level_up: list[FriendshipTier]` | propriété | `friendshipOnLevelUp` |
| `friendship_on_level_up_otherwise: int` | propriété | `friendshipOnLevelUpOtherwise` |
| `hall_of_fame_badge: str` | propriété | `hallOfFameBadge` |
| `hall_of_fame_money: int` | propriété | `hallOfFameMoney` |
| `hp_level_bonus: int` | propriété | `hpLevelBonus` |
| `max_ev_per_stat: int` | propriété | `maxEvPerStat` |
| `max_ev_total: int` | propriété | `maxEvTotal` |
| `max_item_stack: int` | propriété | `maxItemStack` |
| `max_iv: int` | propriété | `maxIv` |
| `max_level: int` | propriété | `maxLevel` |
| `max_moves: int` | propriété | `maxMoves` |
| `max_party_size: int` | propriété | `maxPartySize` |
| `nature_decrease_percent: int` | propriété | `natureDecreasePercent` |
| `nature_increase_percent: int` | propriété | `natureIncreasePercent` |
| `pc_box_count: int` | propriété | `pcBoxCount` |
| `pc_box_size: int` | propriété | `pcBoxSize` |
| `shiny_odds: int` | propriété | `shinyOdds` |
| `stat_base_multiplier: int` | propriété | `statBaseMultiplier` |
| `stat_ev_divisor: int` | propriété | `statEvDivisor` |
| `stat_flat_bonus: int` | propriété | `statFlatBonus` |
| `stat_level_divisor: int` | propriété | `statLevelDivisor` |

### HealEffect

**Classe C++:** `HealEffect`

| Membre | Type | C++ |
|---|---|---|
| `percent_of_max_hp: int` | propriété | `percentOfMaxHp` |

### HealHpEffect

**Classe C++:** `HealHpEffect`

| Membre | Type | C++ |
|---|---|---|
| `amount: int` | propriété | `amount` |
| `full: bool` | propriété | `full` |

### HeldItemData

**Classe C++:** `HeldItemData`

| Membre | Type | C++ |
|---|---|---|
| `boost_category: str` | propriété | `boostCategory` |
| `boost_multiplier: float` | propriété | `boostMultiplier` |
| `boost_type: int or None` | propriété | `boostType` |
| `category_multiplier: float` | propriété | `categoryMultiplier` |
| `consume: bool` | propriété | `consume` |
| `contact_damage_percent: int` | propriété | `contactDamagePercent` |
| `damage_multiplier: float` | propriété | `damageMultiplier` |
| `heal_percent_max_hp: int` | propriété | `healPercentMaxHp` |
| `hp_below_percent: int` | propriété | `hpBelowPercent` |
| `recoil_percent: int` | propriété | `recoilPercent` |
| `share_experience_percent: int` | propriété | `shareExperiencePercent` |
| `stage_boost_stages: int` | propriété | `stageBoostStages` |
| `stage_boost_stat: StageStat or None` | propriété | `stageBoostStat` |
| `survive_at_full: bool` | propriété | `surviveAtFull` |
| `trigger: HeldTrigger or None` | propriété | `trigger` |

### InfatuateEffect

**Classe C++:** `InfatuateEffect`

| Membre | Type | C++ |
|---|---|---|
| `chance_percent: int` | propriété | `chancePercent` |

### InflictConfusionEffect

**Classe C++:** `InflictConfusionEffect`

| Membre | Type | C++ |
|---|---|---|
| `chance_percent: int` | propriété | `chancePercent` |
| `target: EffectTarget` | propriété | `target` |

### InflictStatusEffect

**Classe C++:** `InflictStatusEffect`

| Membre | Type | C++ |
|---|---|---|
| `chance_percent: int` | propriété | `chancePercent` |
| `status: Status` | propriété | `status` |
| `target: EffectTarget` | propriété | `target` |

### ItemData

**Classe C++:** `ItemData`

| Membre | Type | C++ |
|---|---|---|
| `category: ItemCategory` | propriété | `category` |
| `effects: list[HealHpEffect or CureStatusEffect or ReviveEffect or RestorePpEffect or GainLevelsEffect or CatchEffect or TeachMoveEffect or EvolveEffect or AddEvEffect or RaisePpEffect]` | propriété | `effects` |
| `held: HeldItemData or None` | propriété | `held` |
| `id: str` | propriété | `id` |
| `max_stack: int` | propriété | `maxStack` |
| `price: int` | propriété | `price` |
| `repel: RepelData or None` | propriété | `repel` |
| `rod: RodData or None` | propriété | `rod` |

### LearnsetEntry

**Classe C++:** `LearnsetEntry`

| Membre | Type | C++ |
|---|---|---|
| `level: int` | propriété | `level` |
| `move_id: str` | propriété | `moveId` |

### LowHpBoostAbility

**Classe C++:** `LowHpBoostAbility`

| Membre | Type | C++ |
|---|---|---|
| `hp_below_percent: int` | propriété | `hpBelowPercent` |
| `move_type: int` | propriété | `moveType` |
| `multiplier: float` | propriété | `multiplier` |

### MapData

**Classe C++:** `MapData`

| Membre | Type | C++ |
|---|---|---|
| `buildings: list[BuildingPlacement]` | propriété | `buildings` |
| `events: list[EventPlacement]` | propriété | `events` |
| `exits: list[MapExit]` | propriété | `exits` |
| `height: int` | propriété | `height` |
| `id: str` | propriété | `id` |
| `name_key: str` | propriété | `nameKey` |
| `pickups: list[PickupPlacement]` | propriété | `pickups` |
| `talkers: list[TalkerPlacement]` | propriété | `talkers` |
| `tiles: list[str]` | propriété | `tiles` |
| `trainers: list[TrainerPlacement]` | propriété | `trainers` |
| `width: int` | propriété | `width` |
| `building_covering(key: Position) -> BuildingPlacement or None` | méthode | `buildingCovering` |
| `building_with_door_at(key: Position) -> BuildingPlacement or None` | méthode | `buildingWithDoorAt` |
| `event_at(key: Position) -> EventPlacement or None` | méthode | `eventAt` |
| `exit_at(key: Position) -> MapExit or None` | méthode | `exitAt` |
| `find_trainer(key: str) -> TrainerPlacement or None` | méthode | `findTrainer` |
| `in_bounds(position: Position) -> bool` | méthode | `inBounds` |
| `pickup_at(key: Position) -> PickupPlacement or None` | méthode | `pickupAt` |
| `talker_at(key: Position) -> TalkerPlacement or None` | méthode | `talkerAt` |
| `tile_id_at(position: Position) -> str` | méthode | `tileIdAt` |
| `trainer_at(key: Position) -> TrainerPlacement or None` | méthode | `trainerAt` |

### MapExit

**Classe C++:** `MapExit`

| Membre | Type | C++ |
|---|---|---|
| `at: Position` | propriété | `at` |
| `conditions: list[str]` | propriété | `conditions` |
| `to: Position` | propriété | `to` |
| `to_map: str` | propriété | `toMap` |

### MoveData

**Classe C++:** `MoveData`

| Membre | Type | C++ |
|---|---|---|
| `accuracy: int` | propriété | `accuracy` |
| `category: MoveCategory` | propriété | `category` |
| `effects: list[InflictStatusEffect or StatStageEffect or DrainEffect or RecoilEffect or HealEffect or MultiHitEffect or CriticalStageEffect or FlinchEffect or RecoilMaxHpEffect or SetWeatherEffect or FixedDamageEffect or OneHitKoEffect or ProtectEffect or InflictConfusionEffect or ChargeEffect or TrapEffect or InfatuateEffect or SwitchOutEffect or ScreenEffect or TransformEffect or CopyMoveEffect or CallMoveEffect or SetTerrainEffect]` | propriété | `effects` |
| `hm: bool` | propriété | `hm` |
| `id: str` | propriété | `id` |
| `never_misses: bool` | propriété | `neverMisses` |
| `power: int` | propriété | `power` |
| `pp: int` | propriété | `pp` |
| `priority: int` | propriété | `priority` |
| `target: MoveTarget` | propriété | `target` |
| `type: int` | propriété | `type` |
| `typeless: bool` | propriété | `typeless` |

### MultiHitEffect

**Classe C++:** `MultiHitEffect`

| Membre | Type | C++ |
|---|---|---|
| `max_hits: int` | propriété | `maxHits` |
| `min_hits: int` | propriété | `minHits` |

### Nature

**Classe C++:** `Nature`

| Membre | Type | C++ |
|---|---|---|
| `decrease: Stat or None` | propriété | `decrease` |
| `id: str` | propriété | `id` |
| `increase: Stat or None` | propriété | `increase` |
| `is_neutral: bool` | propriété | `isNeutral` |
| `modifier_percent(stat: Stat, cfg: GameConfig) -> int` | méthode | `modifierPercent` |

### NewGameConfig

**Classe C++:** `NewGameConfig`

| Membre | Type | C++ |
|---|---|---|
| `bag: list[BagEntry]` | propriété | `bag` |
| `facing: Direction` | propriété | `facing` |
| `flags: list[str]` | propriété | `flags` |
| `money: int` | propriété | `money` |
| `party: list[PokemonSpec]` | propriété | `party` |
| `start: Location or None` | propriété | `start` |

### OneHitKoEffect

**Classe C++:** `OneHitKoEffect`

—

### PickupPlacement

**Classe C++:** `PickupPlacement`

| Membre | Type | C++ |
|---|---|---|
| `at: Position` | propriété | `at` |
| `conditions: list[str]` | propriété | `conditions` |
| `id: str` | propriété | `id` |
| `item_id: str` | propriété | `itemId` |
| `quantity: int` | propriété | `quantity` |

### ProtectEffect

**Classe C++:** `ProtectEffect`

—

### QuestData

**Classe C++:** `QuestData`

| Membre | Type | C++ |
|---|---|---|
| `conditions: list[str]` | propriété | `conditions` |
| `description_key: str` | propriété | `descriptionKey` |
| `id: str` | propriété | `id` |
| `name_key: str` | propriété | `nameKey` |
| `objectives: list[QuestObjective]` | propriété | `objectives` |
| `rewards: QuestRewards` | propriété | `rewards` |

### QuestItemReward

**Classe C++:** `QuestItemReward`

| Membre | Type | C++ |
|---|---|---|
| `QuestItemReward()` | constructeur | `QuestItemReward` |
| `quantity: int` | propriété (l/é) | `quantity` |
| `item_id: str` | constante | — |

### QuestObjective

**Classe C++:** `QuestObjective`

| Membre | Type | C++ |
|---|---|---|
| `conditions: list[str]` | propriété | `conditions` |
| `id: str` | propriété | `id` |
| `text_key: str` | propriété | `textKey` |

### QuestRewards

**Classe C++:** `QuestRewards`

| Membre | Type | C++ |
|---|---|---|
| `flags: list[str]` | propriété | `flags` |
| `items: list[QuestItemReward]` | propriété | `items` |
| `money: int` | propriété | `money` |

### RaisePpEffect

**Classe C++:** `RaisePpEffect`

| Membre | Type | C++ |
|---|---|---|
| `max_ups: int` | propriété | `maxUps` |
| `percent_per_up: int` | propriété | `percentPerUp` |

### RecoilEffect

**Classe C++:** `RecoilEffect`

| Membre | Type | C++ |
|---|---|---|
| `percent_of_damage: int` | propriété | `percentOfDamage` |

### RecoilMaxHpEffect

**Classe C++:** `RecoilMaxHpEffect`

| Membre | Type | C++ |
|---|---|---|
| `percent_of_max_hp: int` | propriété | `percentOfMaxHp` |

### ReflectStatusAbility

**Classe C++:** `ReflectStatusAbility`

—

### RepelData

**Classe C++:** `RepelData`

| Membre | Type | C++ |
|---|---|---|
| `steps: int` | propriété | `steps` |

### RestorePpEffect

**Classe C++:** `RestorePpEffect`

| Membre | Type | C++ |
|---|---|---|
| `all_moves: bool` | propriété | `allMoves` |
| `amount: int` | propriété | `amount` |

### ReviveEffect

**Classe C++:** `ReviveEffect`

| Membre | Type | C++ |
|---|---|---|
| `percent_of_max_hp: int` | propriété | `percentOfMaxHp` |

### RodData

**Classe C++:** `RodData`

| Membre | Type | C++ |
|---|---|---|
| `bite_chance: int` | propriété | `biteChance` |
| `encounter_kind: str` | propriété | `encounterKind` |

### ScreenEffect

**Classe C++:** `ScreenEffect`

| Membre | Type | C++ |
|---|---|---|
| `category: MoveCategory` | propriété | `category` |
| `multiplier: float` | propriété | `multiplier` |
| `turns: int` | propriété | `turns` |

### SetTerrainEffect

**Classe C++:** `SetTerrainEffect`

| Membre | Type | C++ |
|---|---|---|
| `terrain_id: str` | propriété | `terrainId` |

### SetWeatherEffect

**Classe C++:** `SetWeatherEffect`

| Membre | Type | C++ |
|---|---|---|
| `weather_id: str` | propriété | `weatherId` |

### ShopData

**Classe C++:** `ShopData`

| Membre | Type | C++ |
|---|---|---|
| `id: str` | propriété | `id` |
| `name_key: str` | propriété | `nameKey` |
| `stock: list[ShopEntry]` | propriété | `stock` |

### ShopEntry

**Classe C++:** `ShopEntry`

| Membre | Type | C++ |
|---|---|---|
| `item_id: str` | propriété | `itemId` |
| `price: int` | propriété | `price` |

### SpeciesData

**Classe C++:** `SpeciesData`

| Membre | Type | C++ |
|---|---|---|
| `abilities: list[str]` | propriété | `abilities` |
| `base_experience: int` | propriété | `baseExperience` |
| `base_stats: Annotated[list[int], 'FixedSize(6)']` | propriété | `baseStats` |
| `battle_forms: list[BattleForm]` | propriété | `battleForms` |
| `catch_rate: int` | propriété | `catchRate` |
| `dex_number: int` | propriété | `dexNumber` |
| `egg_groups: list[str]` | propriété | `eggGroups` |
| `encounters: list[SpeciesEncounter]` | propriété | `encounters` |
| `ev_yield: Annotated[list[int], 'FixedSize(6)']` | propriété | `evYield` |
| `evolutions: list[Evolution]` | propriété | `evolutions` |
| `form_of: str` | propriété | `formOf` |
| `growth_rate_id: str` | propriété | `growthRateId` |
| `hatch_steps: int` | propriété | `hatchSteps` |
| `height_dm: int` | propriété | `heightDm` |
| `hidden_abilities: list[str]` | propriété | `hiddenAbilities` |
| `id: str` | propriété | `id` |
| `learnset: list[LearnsetEntry]` | propriété | `learnset` |
| `machine_moves: list[str]` | propriété | `machineMoves` |
| `male_percent: float or None` | propriété | `malePercent` |
| `types: list[int]` | propriété | `types` |
| `weight_hg: int` | propriété | `weightHg` |

### SpeciesEncounter

**Classe C++:** `SpeciesEncounter`

| Membre | Type | C++ |
|---|---|---|
| `kind: str` | propriété | `kind` |
| `map_id: str` | propriété | `mapId` |
| `max_level: int` | propriété | `maxLevel` |
| `min_level: int` | propriété | `minLevel` |
| `periods: list[str]` | propriété | `periods` |
| `weight: int` | propriété | `weight` |

### StandardEvent

| Membre | Type |
|---|---|
| `StandardEvent(id: str)` | constructeur |
| `id() -> str` | méthode |
| `run(context: EventContext) -> None` | méthode |

### StatStageEffect

**Classe C++:** `StatStageEffect`

| Membre | Type | C++ |
|---|---|---|
| `chance_percent: int` | propriété | `chancePercent` |
| `stages: int` | propriété | `stages` |
| `stat: StageStat` | propriété | `stat` |
| `target: EffectTarget` | propriété | `target` |

### Status

**Classe C++:** `Status`

| Membre | Type | C++ |
|---|---|---|
| `Status()` | constructeur | `Status` |
| `Status(id: str)` | constructeur | `Status` |
| `id: str` | propriété | `id` |
| `is_none: bool` | propriété | `isNone` |
| `BAD_POISON: Status` | constante | — |
| `BURN: Status` | constante | — |
| `FREEZE: Status` | constante | — |
| `NONE: Status` | constante | — |
| `PARALYSIS: Status` | constante | — |
| `POISON: Status` | constante | — |
| `SLEEP: Status` | constante | — |

### StatusImmunityAbility

**Classe C++:** `StatusImmunityAbility`

| Membre | Type | C++ |
|---|---|---|
| `statuses: list[Status]` | propriété | `statuses` |

### SwitchOutEffect

**Classe C++:** `SwitchOutEffect`

—

### TalkerPlacement

**Classe C++:** `TalkerPlacement`

| Membre | Type | C++ |
|---|---|---|
| `at: Position` | propriété | `at` |
| `conditions: list[str]` | propriété | `conditions` |
| `id: str` | propriété | `id` |
| `sets_flags: list[str]` | propriété | `setsFlags` |
| `text_key: str` | propriété | `textKey` |

### TeachMoveEffect

**Classe C++:** `TeachMoveEffect`

| Membre | Type | C++ |
|---|---|---|
| `move_id: str` | propriété | `moveId` |

### TerrainData

**Classe C++:** `TerrainData`

| Membre | Type | C++ |
|---|---|---|
| `blocked_statuses: list[Status]` | propriété | `blockedStatuses` |
| `damage_multipliers: dict[int, float]` | propriété | `damageMultipliers` |
| `heal_denominator: int` | propriété | `healDenominator` |
| `id: str` | propriété | `id` |
| `turns: int` | propriété | `turns` |

### TileData

**Classe C++:** `TileData`

| Membre | Type | C++ |
|---|---|---|
| `becomes: str` | propriété | `becomes` |
| `break_with: str` | propriété | `breakWith` |
| `encounter: str` | propriété | `encounter` |
| `encounter_chance: int` | propriété | `encounterChance` |
| `id: str` | propriété | `id` |
| `kind: TileKind` | propriété | `kind` |
| `requires_move: str` | propriété | `requiresMove` |
| `symbol: str` | propriété | `symbol` |

### TimePeriod

**Classe C++:** `TimePeriod`

| Membre | Type | C++ |
|---|---|---|
| `end_hour: int` | propriété | — |
| `id: str` | propriété | `id` |
| `start_hour: int` | propriété | `startHour` |
| `contains(hour: int) -> bool` | méthode | `contains` |

### TrainerData

**Classe C++:** `TrainerData`

| Membre | Type | C++ |
|---|---|---|
| `active_per_side: int or None` | propriété | `activePerSide` |
| `ai_id: str` | propriété | `aiId` |
| `bag: list[BagEntry]` | propriété | `bag` |
| `dialogue: dict[str, str]` | propriété | `dialogue` |
| `gender: Gender` | propriété | `gender` |
| `id: str` | propriété | `id` |
| `name_key: str` | propriété | `nameKey` |
| `obedience_level: int` | propriété | `obedienceLevel` |
| `party: list[PokemonSpec]` | propriété | `party` |
| `reward: int` | propriété | `reward` |
| `trainer_class: str` | propriété | `trainerClass` |

### TrainerPlacement

**Classe C++:** `TrainerPlacement`

| Membre | Type | C++ |
|---|---|---|
| `at: Position` | propriété | `at` |
| `badge: str` | propriété | `badge` |
| `conditions: list[str]` | propriété | `conditions` |
| `facing: Direction` | propriété | `facing` |
| `sets_flags: list[str]` | propriété | `setsFlags` |
| `sight: int` | propriété | `sight` |
| `trainer_id: str` | propriété | `trainerId` |

### TransformEffect

**Classe C++:** `TransformEffect`

—

### TrapEffect

**Classe C++:** `TrapEffect`

| Membre | Type | C++ |
|---|---|---|
| `max_turns: int` | propriété | `maxTurns` |
| `min_turns: int` | propriété | `minTurns` |

### TypeImmunityAbility

**Classe C++:** `TypeImmunityAbility`

| Membre | Type | C++ |
|---|---|---|
| `move_type: int` | propriété | `moveType` |

### WeatherData

**Classe C++:** `WeatherData`

| Membre | Type | C++ |
|---|---|---|
| `damage_multipliers: dict[int, float]` | propriété | `damageMultipliers` |
| `id: str` | propriété | `id` |
| `immune_types: list[int]` | propriété | `immuneTypes` |
| `residual_denominator: int` | propriété | `residualDenominator` |
| `turns: int` | propriété | `turns` |

### WorldConfig

**Classe C++:** `WorldConfig`

| Membre | Type | C++ |
|---|---|---|
| `building_kinds: list[str]` | propriété | `buildingKinds` |
| `clock: ClockConfig` | propriété | `clock` |
| `defeat: DefeatRule` | propriété | `defeat` |
| `encounter_groups: dict[str, list[EncounterGroupOption]]` | propriété | `encounterGroups` |
| `flags: list[str]` | propriété | `flags` |
| `fly_points: list[FlyPoint]` | propriété | `flyPoints` |
| `sell_percent: int` | propriété | `sellPercent` |
| `start_map: str` | propriété | `startMap` |
| `start_position: Position` | propriété | `startPosition` |
| `tiles: list[TileData]` | propriété | `tiles` |
| `time_of_day: list[TimePeriod]` | propriété | `timeOfDay` |
| `find_fly_point(id: str) -> FlyPoint or None` | méthode | `findFlyPoint` |
| `find_period(id: str) -> TimePeriod or None` | méthode | `findPeriod` |
| `find_tile(id: str) -> TileData or None` | méthode | `findTile` |

## Résultats et vues

### BattleChange

**Classe C++:** `BattleChange`

| Membre | Type | C++ |
|---|---|---|
| `fighter: BattleFighter` | propriété | `fighter` |
| `kind: BattleChangeKind` | propriété | `kind` |
| `type_id: str` | propriété | `typeId` |

### BattleFighter

**Classe C++:** `BattleFighter`

| Membre | Type | C++ |
|---|---|---|
| `fainted: bool` | propriété | `fainted` |
| `hp: int` | propriété | `hp` |
| `level: int` | propriété | `level` |
| `max_hp: int` | propriété | `maxHp` |
| `name: str` | propriété | `name` |
| `side: int` | propriété | `side` |
| `slot: int` | propriété | `slot` |
| `species: str` | propriété | `species` |
| `status: str` | propriété | `status` |

### BattleFinished

**Classe C++:** `BattleFinished`

| Membre | Type | C++ |
|---|---|---|
| `error: str` | propriété | `error` |
| `outcome: BattleOutcome` | propriété | `outcome` |

### BattleItemOption

**Classe C++:** `BattleItemOption`

| Membre | Type | C++ |
|---|---|---|
| `ball: bool` | propriété | `ball` |
| `count: int` | propriété | `count` |
| `id: str` | propriété | `id` |
| `name: str` | propriété | `name` |
| `targets: list[BattleMemberOption]` | propriété | `targets` |

### BattleMemberOption

**Classe C++:** `BattleMemberOption`

| Membre | Type | C++ |
|---|---|---|
| `detail: str` | propriété | `detail` |
| `index: int` | propriété | `index` |
| `label: str` | propriété | `label` |

### BattleMenu

**Classe C++:** `BattleMenu`

| Membre | Type | C++ |
|---|---|---|
| `bench: list[BattleMemberOption]` | propriété | `bench` |
| `can_run: bool` | propriété | `canRun` |
| `can_switch: bool` | propriété | `canSwitch` |
| `forced_switch: bool` | propriété | `forcedSwitch` |
| `items: list[BattleItemOption]` | propriété | `items` |
| `moves: list[BattleMoveOption]` | propriété | `moves` |
| `slot: int` | propriété | `slot` |

### BattleMoveOption

**Classe C++:** `BattleMoveOption`

| Membre | Type | C++ |
|---|---|---|
| `index: int` | propriété | `index` |
| `max_pp: int` | propriété | `maxPp` |
| `name: str` | propriété | `name` |
| `needs_target: bool` | propriété | `needsTarget` |
| `pp: int` | propriété | `pp` |
| `type_id: str` | propriété | `typeId` |
| `type_name: str` | propriété | `typeName` |

### BattlePrompt

**Classe C++:** `BattlePrompt`

| Membre | Type | C++ |
|---|---|---|
| `fighters: list[BattleFighter]` | propriété | `fighters` |
| `menu: BattleMenu` | propriété | `menu` |

### BattleStep

**Classe C++:** `BattleStep`

| Membre | Type | C++ |
|---|---|---|
| `change: BattleChange or None` | propriété | `change` |
| `message: str` | propriété | `message` |

### CompletedQuest

**Classe C++:** `CompletedQuest`

| Membre | Type | C++ |
|---|---|---|
| `id: str` | propriété | `id` |
| `reward: QuestReward` | propriété | `reward` |

### ConfirmResult

**Classe C++:** `ConfirmResult`

| Membre | Type | C++ |
|---|---|---|
| `event: TriggeredEvent or None` | propriété | `event` |
| `item_id: str` | propriété | `itemId` |
| `outcome: ConfirmOutcome` | propriété | `outcome` |
| `quantity: int` | propriété | `quantity` |
| `text_key: str` | propriété | `textKey` |

### DefeatResult

**Classe C++:** `DefeatResult`

| Membre | Type | C++ |
|---|---|---|
| `at_last_center: bool` | propriété | `atLastCenter` |
| `destination: Location` | propriété | `destination` |
| `money_lost: int` | propriété | `moneyLost` |

### DescriptiveContext

**Classe C++:** `DescriptiveContext`

| Membre | Type | C++ |
|---|---|---|
| `events: DescriptiveEventService` | propriété | `events` |
| `game: GameContext` | propriété | `game` |
| `player: Player` | propriété | `player` |

### DexEntry

**Classe C++:** `DexEntry`

| Membre | Type | C++ |
|---|---|---|
| `dex_number: int` | propriété | `dexNumber` |
| `species_id: str` | propriété | `speciesId` |
| `status: DexStatus` | propriété | `status` |

### EncounterEntry

**Classe C++:** `EncounterEntry`

| Membre | Type | C++ |
|---|---|---|
| `max_level: int` | propriété | `maxLevel` |
| `min_level: int` | propriété | `minLevel` |
| `species_id: str` | propriété | `speciesId` |
| `weight: int` | propriété | `weight` |

### EventContext

**Classe C++:** `EventContext`

| Membre | Type | C++ |
|---|---|---|
| `amount: int` | propriété | `amount` |
| `game: GameContext` | propriété | `game` |
| `index: int or None` | propriété | `index` |
| `player: Player` | propriété | `player` |
| `subject: str` | propriété | `subject` |

### EventNotice

**Classe C++:** `EventNotice`

| Membre | Type | C++ |
|---|---|---|
| `amount: int` | propriété | `amount` |
| `id: str` | propriété | `id` |
| `index: int or None` | propriété | `index` |
| `subject: str` | propriété | `subject` |

### HistoryEntry

**Classe C++:** `HistoryEntry`

| Membre | Type | C++ |
|---|---|---|
| `kind: HistoryKind` | propriété | `kind` |
| `move_id: str` | propriété | `moveId` |
| `side: int` | propriété | `side` |
| `slot: int` | propriété | `slot` |
| `target_uid: int` | propriété | `targetUid` |
| `turn: int` | propriété | `turn` |
| `uid: int` | propriété | `uid` |

### InteractionResult

**Classe C++:** `InteractionResult`

| Membre | Type | C++ |
|---|---|---|
| `event_id: str` | propriété | `eventId` |
| `id: str` | propriété | `id` |
| `item_id: str` | propriété | `itemId` |
| `kind: InteractionKind` | propriété | `kind` |
| `quantity: int` | propriété | `quantity` |
| `text_key: str` | propriété | `textKey` |

### ItemUseContext

**Classe C++:** `ItemUseContext`

| Membre | Type | C++ |
|---|---|---|
| `ItemUseContext(move_slot: int or None = None, replace_move_slot: int or None = None)` | constructeur | `ItemUseContext` |
| `move_slot: int or None` | propriété (l/é) | `moveSlot` |
| `replace_move_slot: int or None` | propriété (l/é) | `replaceMoveSlot` |

### ItemUseResult

**Classe C++:** `ItemUseResult`

| Membre | Type | C++ |
|---|---|---|
| `evolved_into: str or None` | propriété | `evolvedInto` |
| `level_up: LevelUpResult or None` | propriété | `levelUp` |
| `messages: list[str]` | propriété | `messages` |
| `used: bool` | propriété | `used` |

### MoveCheck

**Classe C++:** `MoveCheck`

| Membre | Type | C++ |
|---|---|---|
| `allowed: bool` | propriété | `allowed` |
| `outcome: MoveOutcome` | propriété | `outcome` |
| `required_move: str` | propriété | `requiredMove` |
| `used_move: str` | propriété | `usedMove` |

### NativeBattleAI

| Membre | Type |
|---|---|
| `choose_action(battle: Battle, side: int, slot: int) -> BattleAction` | méthode |
| `choose_switch(battle: Battle, side: int) -> int` | méthode |

### NativeBattleController

| Membre | Type |
|---|---|
| `choose_action(battle: Battle) -> BattleAction` | méthode |
| `choose_switch(battle: Battle) -> int` | méthode |

### NativeBattleObserver

| Membre | Type |
|---|---|
| `on_event(event: BattleEvent) -> None` | méthode |

### ObjectiveState

**Classe C++:** `ObjectiveState`

| Membre | Type | C++ |
|---|---|---|
| `done: bool` | propriété | `done` |
| `id: str` | propriété | `id` |
| `text_key: str` | propriété | `textKey` |

### PcLocation

**Classe C++:** `PcLocation`

| Membre | Type | C++ |
|---|---|---|
| `box: int` | propriété | `box` |
| `slot: int` | propriété | `slot` |

### PcSlotView

**Classe C++:** `PcSlotView`

| Membre | Type | C++ |
|---|---|---|
| `level: int` | propriété | `level` |
| `nickname: str` | propriété | `nickname` |
| `slot: int` | propriété | `slot` |
| `species_id: str` | propriété | `speciesId` |

### PokemonTradeResult

**Classe C++:** `PokemonTradeResult`

| Membre | Type | C++ |
|---|---|---|
| `first_evolved_into: str or None` | propriété | `firstEvolvedInto` |
| `second_evolved_into: str or None` | propriété | `secondEvolvedInto` |

### QuestProgress

**Classe C++:** `QuestProgress`

| Membre | Type | C++ |
|---|---|---|
| `completed: list[CompletedQuest]` | propriété | `completed` |
| `empty: bool` | propriété | `empty` |
| `started: list[str]` | propriété | `started` |

### QuestReward

**Classe C++:** `QuestReward`

| Membre | Type | C++ |
|---|---|---|
| `items: list[QuestItemReward]` | propriété | `items` |
| `money: int` | propriété | `money` |
| `not_given: list[QuestItemReward]` | propriété | `notGiven` |

### SaveSlotInfo

**Classe C++:** `SaveSlotInfo`

| Membre | Type | C++ |
|---|---|---|
| `error: str` | propriété | `error` |
| `file: Path` | propriété | `file` |
| `modified: float` | propriété | `modified` |
| `slot: str` | propriété | `slot` |
| `summary: SaveSummary` | propriété | `summary` |
| `valid: bool` | propriété | `valid` |

### SaveSummary

**Classe C++:** `SaveSummary`

| Membre | Type | C++ |
|---|---|---|
| `badges: int` | propriété | `badges` |
| `map_id: str` | propriété | `mapId` |
| `money: int` | propriété | `money` |
| `party_size: int` | propriété | `partySize` |
| `play_time_seconds: int` | propriété | `playTimeSeconds` |
| `player_name: str` | propriété | `playerName` |
| `pokedex_caught: int` | propriété | `pokedexCaught` |
| `version: int` | propriété | `version` |

### StatusCounter

| Membre | Type |
|---|---|
| `StatusCounter(value: int = 0)` | constructeur |
| `value: int` | propriété (l/é) |

### StatusTurn

**Classe C++:** `StatusTurn`

| Membre | Type | C++ |
|---|---|---|
| `StatusTurn(acts: bool = True, cure: bool = False, event: str = '')` | constructeur | `StatusTurn` |
| `acts: bool` | constante | — |
| `cure: bool` | constante | — |
| `event: str` | constante | — |

### StepResult

**Classe C++:** `StepResult`

| Membre | Type | C++ |
|---|---|---|
| `event: TriggeredEvent or None` | propriété | `event` |
| `moved: bool` | propriété | `moved` |
| `outcome: StepOutcome` | propriété | `outcome` |
| `required_move: str` | propriété | `requiredMove` |
| `trainer_id: str or None` | propriété | `trainerId` |
| `wild: list[Pokemon]` | propriété | `wild` |
| `wild_encounter: bool` | propriété | `wildEncounter` |

### TriggeredEvent

**Classe C++:** `TriggeredEvent`

| Membre | Type | C++ |
|---|---|---|
| `id: str` | propriété | `id` |
| `text_key: str` | propriété | `textKey` |

### ViewActor

**Classe C++:** `ViewActor`

| Membre | Type | C++ |
|---|---|---|
| `at: Position` | propriété | `at` |
| `facing: Direction` | propriété | `facing` |
| `id: str` | propriété | `id` |

### ViewBuilding

**Classe C++:** `ViewBuilding`

| Membre | Type | C++ |
|---|---|---|
| `door: Position` | propriété | `door` |
| `facade: list[str]` | propriété | `facade` |
| `height: int` | propriété | `height` |
| `id: str` | propriété | `id` |
| `kind: str` | propriété | `kind` |
| `name_key: str` | propriété | `nameKey` |
| `origin: Position` | propriété | `origin` |
| `width: int` | propriété | `width` |

### WorldView

**Classe C++:** `WorldView`

| Membre | Type | C++ |
|---|---|---|
| `buildings: list[ViewBuilding]` | propriété | `buildings` |
| `can_enter: bool` | propriété | `canEnter` |
| `can_heal: bool` | propriété | `canHeal` |
| `can_leave: bool` | propriété | `canLeave` |
| `exit: Position` | propriété | `exit` |
| `height: int` | propriété | `height` |
| `interior: bool` | propriété | `interior` |
| `map_id: str` | propriété | `mapId` |
| `name_key: str` | propriété | `nameKey` |
| `pickups: list[ViewActor]` | propriété | `pickups` |
| `player: ViewActor` | propriété | `player` |
| `room_kind: str` | propriété | `roomKind` |
| `talkers: list[ViewActor]` | propriété | `talkers` |
| `tiles: list[str]` | propriété | `tiles` |
| `trainers: list[ViewActor]` | propriété | `trainers` |
| `width: int` | propriété | `width` |

## Enums

Chaque enum s'utilise comme `Enum.MEMBRE`, par exemple `Direction.UP`.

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

## Erreurs

Elles dérivent toutes de `RuntimeError`. `std::out_of_range` de C++ devient `IndexError` et `std::invalid_argument` devient `ValueError`.

- `DataError`
- `SaveError`
- `WorldError`

## Fonctions

Fonctions libres du module `pokelib`.

| Membre |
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
