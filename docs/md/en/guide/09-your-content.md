# 9. Your content

[Italiano](../../it/guide/09-your-content.md) · [Index](../00-index.md)

Species, moves, maps, quests: they are all JSON files (only the [events](11-places-and-people.md#events) are code). **A new game is largely a new `data/` folder.** If you prefer forms to text, use the [editor](13-data-editor.md).

> **What is in the standard data.** The `data/` folder is the base to start from: the 151 species, all the moves (293), the abilities, the items, the types, the natures, the curves and the rules. **There is no game content**: no quests, trainers, shops, buildings, encounters or starters, and a single empty map `start` (loading wants a starting map). Maps, towns, shops and starters are yours to create, by hand or with the editor. The examples in this guide that mention `route_1`, Flint, the League or `marlow` come from the test world in `tests/data/` (also used by the runnable examples).

## In short

| I want to... | I use |
|---|---|
| use my own data | `options.dataOverrideDirectory = "my_game/data"` |
| read a species | `data().species("pikachu")` |
| search without errors | `data().findMove("ember")` |

- **Events that fire:** none
- **You can change:** everything that lives in `data/`
- **All the details:** [`data()`](../reference/01-context-data.md), [game data](../reference/06-models.md)

## How to start

1. Copy `data/` to `my_game/data/`.
2. Tell the library to use it:

```cpp
pokelib::GameOptions options;
options.dataOverrideDirectory = "my_game/data";
auto game = pokelib::createGameContext(options);
```

The sample data is embedded in the library; your folder **overrides it file by file**. You only need to keep what you change or add.

```
data/
  config/     general rules, types, world, new game
  species/    abilities/   moves/   items/
  trainers/   shops/       maps/    buildings/
  quests/     locales/
```

Ids are lowercase with underscores (`thunder_stone`). The stats are called `hp`, `attack`, `defense`, `spAttack`, `spDefense`, `speed`.

## Reading the data from the game

```cpp
auto& data = game->data();
for (const auto& species : data.allSpecies()) {
    /* your Pokédex screen */
}
const pokelib::MoveData& move = data.move("ember");   // DataError if it does not exist
// or ask first
if (auto s = data.findSpecies("mew")) {
    s->get();
}
```

It works the same way for items, abilities, trainers, maps, buildings, shops, quests, natures and types.

## Species

```json
{
  "id": "pikachu",
  "dex": 25,
  "types": ["electric"],
  "malePercent": 50,
  "abilities": ["static"],
  "baseStats": {
    "hp": 35,
    "attack": 55,
    "defense": 40,
    "spAttack": 50,
    "spDefense": 50,
    "speed": 90
  },
  "growthRate": "medium_fast",
  "baseExperience": 112,
  "catchRate": 190,
  "evYield": { "speed": 2 },
  "learnset": [
    { "level": 1, "move": "thunder_shock" }
  ],
  "machines": ["thunderbolt", "flash"],
  "evolutions": [
    { "to": "raichu", "item": "thunder_stone" }
  ],
  "encounters": [
    {
      "map": "route_1",
      "kind": "grass",
      "minLevel": 3,
      "maxLevel": 5,
      "weight": 5,
      "timeOfDay": ["dawn", "day"]
    }
  ]
}
```

- One or two types. `"genderless": true` instead of `malePercent` for those with no gender.
- Optional: `hiddenAbilities`, `heightDm`, `weightHg`, `eggGroups` (without them, no eggs), `hatchSteps`.
- `encounters` says [where to find it](10-world.md#wild-pokémon); without `timeOfDay` it is valid at any time.
- `learnset` is the moves learned **by leveling up**.
- `machines` are the moves learned with a **TM or an HM**: the list of the move ids. Optional: without it, the species cannot learn any move from a machine. Every move must exist and there must be at least one TM or HM that teaches it, and they cannot be repeated. A TM on a Pokémon whose species does not list it cannot be used (`itemService().canUse` answers `false`).
- The two lists are separate on purpose: a move can be learnable by TM without appearing in the `learnset`, and vice versa. To ask a Pokémon whether it can learn a move from a machine use `pokemon.canLearnByMachine("thunderbolt")`.

An evolution has a single trigger:

| Trigger | JSON |
|---|---|
| level | `"level": 16` |
| item | `"item": "fire_stone"` |
| friendship | `"friendship": 220`, with optional `"period": "night"` |
| trade | `"trade": true`, with optional `"heldItem"` |

### Battle forms

```json
"battleForms": [
  {
    "species": "castform_sunny",
    "trigger": "weather",
    "weather": "sun"
  }
]
```

`trigger` can be `weather`, `heldItem` (with `item`, like a mega evolution) or `hpBelow` (with `percent`). The form is a species of its own with `"formOf": "castform"` and the same Pokédex number. It disappears at the end of the battle.

## Moves

```json
{
  "id": "ember",
  "type": "fire",
  "category": "special",
  "power": 40,
  "accuracy": 100,
  "pp": 25,
  "priority": 0,
  "effects": [
    {
      "type": "inflictStatus",
      "status": "burn",
      "chance": 10
    }
  ]
}
```

`category` is `physical`, `special` or `status`. `accuracy` 0 means it never misses. `target` is `selected` (normal), `self`, `allOpponents` or `allOthers`. `"hm": true` makes it an HM move. `"typeless": true` ignores types.

A new move is built by **combining effects**:

| Effect | Fields | What it does |
|---|---|---|
| `inflictStatus` | `status`, `chance`, `target` | inflicts a status |
| `statStage` | `stat`, `stages`, `chance`, `target` | raises or lowers a stat |
| `inflictConfusion` | `chance`, `target` | confuses |
| `infatuate` | `chance` | infatuates |
| `flinch` | `chance` | makes it flinch |
| `multiHit` | `min`, `max` | hits several times |
| `criticalStage` | `stage` | more critical hits |
| `fixedDamage` | `amount` or `level: true` | fixed damage |
| `ohko` | | one-hit KO |
| `drain` | `percent` | recovers part of the damage |
| `recoil` | `percent` | recoil on the damage |
| `recoilMaxHp` | `percent` | recoil on the maximum HP |
| `heal` | `percent` | heals itself |
| `protect` | | protects itself (with `priority` 4, `target` `self`) |
| `screen` | `category`, `turns`, `multiplier` | Reflect, Light Screen |
| `charge` | `skipWeather` | one turn of charging |
| `trap` | `minTurns`, `maxTurns` | traps |
| `switchOut` | | after the hit, switches Pokémon |
| `setWeather` | `weather` | changes the weather |
| `setTerrain` | `terrain` | changes the terrain |
| `transform` | | becomes a copy of the target |
| `copyMove` | `pp` | learns the target's last move on the spot |
| `callMove` | `source`: `target` or `anyone` | repeats the last move used |

`target` inside an effect is `target` or `self`. An omitted `chance` is 100.

A behavior that does not exist yet needs a new handler in C++ (`src/impl/battle/MoveEffects.cpp`); after that, any move can use it from JSON.

## Abilities

```json
{
  "id": "static",
  "effects": [
    {
      "type": "contactStatus",
      "status": "paralysis",
      "chance": 30
    }
  ]
}
```

| Effect | Fields | Example |
|---|---|---|
| `typeImmunity` | `moveType` | Levitate |
| `lowHpBoost` | `moveType`, `hpBelowPercent`, `multiplier` | Blaze |
| `contactStatus` | `status`, `chance` | Static |
| `statusImmunity` | `statuses` | Immunity |
| `entryStatStage` | `stat`, `stages` | Intimidate |
| `reflectStatus` | | Synchronize |
| `encounterRate` | `percent` | Stench (50), Illuminate (200) |

`effects` can be empty. `ability.<id>` and `ability_description.<id>` are needed in every language.

## Items

```json
{
  "id": "potion",
  "category": "medicine",
  "price": 200,
  "effects": [
    { "type": "healHp", "amount": 20 }
  ]
}
```

`category`: `medicine`, `ball`, `machine`, `hiddenMachine`, `evolution`, `battle`, `berry`, `key`, `misc`. `price` 0 = it cannot be sold. `maxStack` is optional.

Effects: `healHp` (`amount` or `full: true`), `cureStatus` (`status`, or nothing for all), `revive` (`percent`), `restorePp` (`amount`, `allMoves`), `gainLevels` (`levels`), `addEv` (`stat`, `amount`, `limit`), `raisePp` (`percent`, `maxUps`), `evolve`, `teachMove` (`move`), `catch` (`multiplier` or `guaranteed`).

Rods and repels are items with one more key:

```json
"rod": { "encounter": "fishing_old", "biteChance": 60 }
"repel": { "steps": 100 }
```

A **held** item has a `held` object:

| `held` | What it does |
|---|---|
| `{ "trigger": "hpBelow", "percent": 50, "consume": true }` | uses its `effects` when HP drops |
| `{ "trigger": "status", "consume": true }` | uses its `effects` when a status arrives |
| `{ "trigger": "hpBelow", "percent": 25, "consume": true, "stageBoost": { "stat": "attack", "stages": 1 } }` | boosts a stat |
| `{ "trigger": "endOfTurn", "healPercent": 6 }` | heals at the end of the turn |
| `{ "boost": { "type": "fire", "multiplier": 1.2 } }` | boosts a type |
| `{ "categoryBoost": { "category": "physical", "multiplier": 1.5 } }` | boosts physical or special moves |
| `{ "damageMultiplier": 1.3, "recoilPercent": 10 }` | more damage, but recoil |
| `{ "contactDamagePercent": 17 }` | hurts whoever touches it |
| `{ "surviveAtFull": true }` | survives one hit from full HP |
| `{ "shareExperience": 50 }` | experience even without fighting |

## Trainers

```json
{
  "id": "rival_blue",
  "nameKey": "trainer.name.rival_blue",
  "class": "rival",
  "gender": "male",
  "ai": "smart",
  "reward": 800,
  "party": [
    {
      "species": "pidgeotto",
      "level": 17,
      "nature": "jolly",
      "nickname": "Wing"
    }
  ],
  "bag": { "potion": 2 },
  "dialogue": {
    "intro": "trainer.dialogue.rival_blue.intro"
  }
}
```

Every party member accepts `species`, `level`, `nature`, `ivs`, `nickname`, `moves`, `ability`, `gender`, `heldItem`. `activePerSide: 2` makes their battle a double. A gym leader or the champion also has `"obedienceLevel": 20`: the level up to which Pokémon obey when the player gets their badge (from 1 to `maxLevel`).

## Maps, buildings, shops, quests

They are explained where they are used: [maps and buildings](10-world.md), [shops](11-places-and-people.md#shops), [quests](11-places-and-people.md#quests), [new game](12-game-loop.md#the-new-game).

## The config folder

| File | Contains |
|---|---|
| `types.json` | the types and their effectiveness: `"fire": { "grass": 2, "water": 0.5 }`; what is missing is 1, 0 is immunity |
| `natures.json` | `{ "id": "adamant", "increase": "attack", "decrease": "spAttack" }` |
| `growth_rates.json` | the total experience required for each level |
| `game.json` | party, moves, boxes, stacks, IVs, EVs, starting friendship, `maxLevel`, `shinyOdds`, eggs |
| `battle.json` | damage, criticals, statuses, catching, AI, double battles, weather, terrains, status immunities |
| `world.json` | tiles, times of day, flags, fly points, defeat, clock, selling price |
| `newgame.json` | what the player starts with |

`shinyOdds` is 0 by default (no shinies): set it to 4096 to have them.

### game.json

All of them are optional.

| Field | Default | What it controls |
|---|---|---|
| `maxPartySize`, `maxMoves` | 6, 4 | party and moves per Pokémon |
| `maxItemStack` | 99 | how many equal items in the bag |
| `pcBoxCount`, `pcBoxSize` | 8, 30 | PC boxes |
| `maxLevel` | 100 | maximum level |
| `maxIv`, `maxEvPerStat`, `maxEvTotal` | 31, 252, 510 | IVs and EVs |
| `natureIncreasePercent`, `natureDecreasePercent` | 110, 90 | weight of the nature |
| `baseFriendship` | 70 | starting friendship |
| `shinyOdds` | 0 | one shiny every N |
| `defaultHatchSteps` | 1280 | steps for an egg, if the species does not say |
| `eggCheckSteps` | 256 | how many steps between the day care's attempts to make an egg |
| `eggSameSpeciesPercent`, `eggDifferentSpeciesPercent` | 70, 50 | egg chances |
| `eggInheritedIvs` | 3 | IVs inherited from the parents |
| `friendshipOnLevelUp` | `[{below:100,gain:5},{below:200,gain:4}]` | friendship gained on leveling up: the first tier whose `below` is above the current friendship applies |
| `friendshipOnLevelUpOtherwise` | 3 | friendship gained if no tier applies |
| `friendshipOnFaint`, `friendshipOnHatch` | -1, 120 | friendship when it faints; minimum friendship of a newly hatched Pokémon |
| `hallOfFameMoney`, `hallOfFameBadge` | 20000, `champion` | prize and badge of the Hall of Fame |
| `dayCareCapacity` | 2 | how many Pokémon the day care holds |
| `baseObedienceLevel` | 10 | obedience level at the start of the game |
| `statBaseMultiplier`, `statEvDivisor`, `statLevelDivisor` | 2, 4, 100 | stat formula: `(multiplier·base + IV + EV/divisor)·level/level divisor` |
| `hpLevelBonus`, `statFlatBonus` | 10, 5 | bonus for HP (plus the level) and for the other stats |

### battle.json

| Fields | What they control |
|---|---|
| `stabMultiplier`, `criticalMultiplier`, `criticalStageDenominators` | type bonus and critical hits |
| `randomDamageMinPercent`, `randomDamageMaxPercent` | random variation of the damage |
| `statStageLimit`, `burnAttackMultiplier` | limit of the boosts, burn penalty |
| `paralysisFullParalysisPercent`, `thawPercent`, `sleepMinTurns`, `sleepMaxTurns` | paralysis, freezing, sleep |
| `burnDamageDenominator`, `poisonDamageDenominator`, `badPoisonDamageDenominator`, `trapDamageDenominator` | end-of-turn damage: maximum HP divided by the number |
| `confusionMinTurns`, `confusionMaxTurns`, `confusionSelfHitPercent`, `confusionSelfHitPower` | confusion |
| `infatuationImmobilizePercent` | infatuation |
| `catchSleepFreezeBonus`, `catchOtherStatusBonus` | catching: status bonuses |
| `catchShakes`, `catchGuaranteedAbove`, `catchShakeNumerator`, `catchShakeDenominator`, `catchRollRange` | catch formula: shakes needed, the value above which it is certain and the constants of the probability of each shake |
| `escapeSpeedFactor`, `escapeAttemptBonus`, `escapeRollRange` | escape formula |
| `experienceDivisor`, `trainerExperiencePercent` | experience: `baseExp·level/divisor`, and percent against a trainer (150 = ×1.5) |
| `customStatuses` | ids of new statuses, whose behavior you write in code ([explanation](06-battles.md#status-conditions)) |
| `aiSwitchThreatMultiplier`, `aiSwitchChancePercent`, `aiHealBelowPercent` | behavior of `smart` |
| `activePerSide`, `spreadDamageMultiplier` | double battles |
| `struggleMove` | the move used when PP run out |
| `weathers` | per id: `turns`, `damageMultipliers`, `residualDenominator`, `immuneTypes` |
| `terrains` | per id: `turns`, `damageMultipliers`, `healDenominator`, `blockedStatuses` |
| `groundedExceptType` | the type that does not touch the ground and ignores terrains |
| `statusImmunities` | which types do not get each status |

## Languages

```json
{
  "name": "English",
  "texts": {
    "move": { "ember": "Ember" }
  }
}
```

The nesting becomes the key `move.ember`; placeholders are written `{name}`. For a new language add `locales/<code>.json`. English is the fallback language.

## Checklist

| You add... | Remember to... |
|---|---|
| a species | `species.<id>`, `species_description.<id>` and an `egg_group.<id>` for each new egg group |
| a move | `move.<id>` |
| an ability | name, description, and assign it to a species |
| an item | `item.<id>` |
| a trainer | name, class, lines, and put it on a map |
| a map or a building | name, and connect it with an exit |

If something is inconsistent (a move that does not exist, a door outside the building), startup fails naming the file and the problem.

Example: `data_repository_example`.

Next: [10. The world](10-world.md)
