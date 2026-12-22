# 9. 你自己的内容

[Italiano](../../../../it/porting/python/guide/09-your-content.md) · [English](../../../../en/porting/python/guide/09-your-content.md) · [Français](../../../../fr/porting/python/guide/09-your-content.md) · [Español](../../../../es/porting/python/guide/09-your-content.md) · [Deutsch](../../../../de/porting/python/guide/09-your-content.md) · [日本語](../../../../ja/porting/python/guide/09-your-content.md) · [目录](../00-index.md)

种类、招式、地图、任务：它们全都是 JSON 文件（只有[事件](11-places-and-people.md#事件)是代码）。**一个新游戏，很大程度上就是一个新的 `data/` 文件夹。** 如果你更喜欢表单而不是文本，请使用[编辑器](13-data-editor.md)。

> **自带数据里有什么。** `data/` 文件夹是起步的基础：151 个种类、全部招式（293 个）、特性、道具、属性、性格、成长曲线和规则。**里面没有任何游戏内容**：没有任务、训练家、商店、建筑、遭遇，也没有初始宝可梦，只有一张空的地图 `start`（加载时需要一张起始地图）。地图、城镇、商店和初始宝可梦由你来创建，手写或者用编辑器都行。本指南里提到 `route_1`、弗林特、联盟或者 `marlow` 的例子，来自 `tests/data/` 里的试验世界（可运行的示例也用它）。

## 要点

| 我想要…… | 使用 |
|---|---|
| 使用你自己的数据 | `create_game_context(data_override_directory="wode_youxi/data")` |
| 读取一个种类 | `data.species("pikachu")` |
| 查找时不报错 | `data.find_move("ember")` |

- **会触发的事件：** 无
- **你可以改变：** `data/` 里的一切
- **全部细节：** [`data`](../reference/01-context-data.md)、[游戏数据](../reference/06-models.md)

## 怎么开始

1. 把 `data/` 复制到 `wode_youxi/data/`。
2. 告诉库使用它：

```python
game = pokelib.create_game_context(data_override_directory="wode_youxi/data")
```

示例数据内嵌在库里；你的文件夹会**逐个文件地覆盖**它们。你只需要保留你修改或添加的东西。

```
data/
  config/     通用规则、属性、世界、新游戏
  species/    abilities/   moves/   items/
  trainers/   shops/       maps/    buildings/
  quests/     locales/
```

id 是小写加下划线（`thunder_stone`）。能力值叫做 `hp`、`attack`、`defense`、`spAttack`、`spDefense`、`speed`。

## 从游戏中读取数据

```python
shuju = game.data
for zhonglei in shuju.all_species():
    ...  # 你的图鉴界面
zhaoshi = shuju.move("ember")  # 如果不存在就是 DataError
# 或者先问一下
s = shuju.find_species("mew")
if s:
    s
```

对于道具、特性、训练家、地图、建筑、商店、任务、性格和属性，用法都一样。

## 种类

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

- 一到两个属性。没有性别的用 `"genderless": true` 代替 `malePercent`。
- 可选的：`hiddenAbilities`、`heightDm`、`weightHg`、`eggGroups`（没有它就没有蛋）、`hatchSteps`。
- `encounters` 说明[在哪里能找到它](10-world.md#野生宝可梦)；没有 `timeOfDay` 就表示任何时候都行。
- `learnset` 是**升级时**学会的招式。
- `machines` 是用 **TM 或 HM** 学会的招式：招式 id 的清单。它是可选的：没有它，这个种类就不能通过机器学会任何招式。每个招式都必须存在，并且至少有一个 TM 或 HM 教它，不能重复。如果某只宝可梦的种类没有列出这个招式，TM 就不能用在它身上（`item_service.can_use` 会回答 `false`）。
- 这两个清单是故意分开的：一个招式可以能通过 TM 学会而不出现在 `learnset` 里，反之亦然。要问一只宝可梦能不能通过机器学会某个招式，请用 `pokemon.can_learn_by_machine("thunderbolt")`。

一次进化只有一个触发条件：

| 触发条件 | JSON |
|---|---|
| 等级 | `"level": 16` |
| 道具 | `"item": "fire_stone"` |
| 亲密度 | `"friendship": 220`，可以再加 `"period": "night"` |
| 交换 | `"trade": true`，可以再加 `"heldItem"` |

### 战斗中的形态

```json
"battleForms": [
  {
    "species": "castform_sunny",
    "trigger": "weather",
    "weather": "sun"
  }
]
```

`trigger` 可以是 `weather`、`heldItem`（带 `item`，像超级进化那样）或者 `hpBelow`（带 `percent`）。这个形态本身是一个独立的种类，带有 `"formOf": "castform"` 和同样的图鉴编号。战斗结束时它就消失。

## 招式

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

`category` 是 `physical`、`special` 或 `status`。`accuracy` 为 0 表示永远不会打不中。`target` 是 `selected`（普通）、`self`、`allOpponents` 或 `allOthers`。`"hm": true` 让它成为一个 HM 招式。`"typeless": true` 会忽略属性。

一个新招式是通过**组合效果**来构建的：

| 效果 | 字段 | 做什么 |
|---|---|---|
| `inflictStatus` | `status`、`chance`、`target` | 给予一种状态 |
| `statStage` | `stat`、`stages`、`chance`、`target` | 提高或降低一项能力 |
| `inflictConfusion` | `chance`、`target` | 使混乱 |
| `infatuate` | `chance` | 使着迷 |
| `flinch` | `chance` | 使畏缩 |
| `multiHit` | `min`、`max` | 打多次 |
| `criticalStage` | `stage` | 更容易会心一击 |
| `fixedDamage` | `amount` 或 `level: true` | 固定伤害 |
| `ohko` | | 一击必杀 |
| `drain` | `percent` | 回复一部分造成的伤害 |
| `recoil` | `percent` | 按伤害的反作用力 |
| `recoilMaxHp` | `percent` | 按最大 HP 的反作用力 |
| `heal` | `percent` | 治疗自己 |
| `protect` | | 保护自己（`priority` 为 4，`target` 为 `self`） |
| `screen` | `category`、`turns`、`multiplier` | 反射壁、光墙 |
| `charge` | `skipWeather` | 蓄力一个回合 |
| `trap` | `minTurns`、`maxTurns` | 困住 |
| `switchOut` | | 打中之后更换宝可梦 |
| `setWeather` | `weather` | 改变天气 |
| `setTerrain` | `terrain` | 改变场地 |
| `transform` | | 变成目标的复制品 |
| `copyMove` | `pp` | 当场学会目标的最后一个招式 |
| `callMove` | `source`：`target` 或 `anyone` | 重复使用最后用过的招式 |

效果内部的 `target` 是 `target` 或 `self`。省略 `chance` 就是 100。

一个还不存在的行为，需要在 C++ 库里新增一个处理器（`src/impl/battle/MoveEffects.cpp`）；Python 模块无法添加招式效果。之后任何招式都可以通过 JSON 使用它。

## 特性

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

| 效果 | 字段 | 例子 |
|---|---|---|
| `typeImmunity` | `moveType` | 飘浮 |
| `lowHpBoost` | `moveType`、`hpBelowPercent`、`multiplier` | 猛火 |
| `contactStatus` | `status`、`chance` | 静电 |
| `statusImmunity` | `statuses` | 免疫 |
| `entryStatStage` | `stat`、`stages` | 威吓 |
| `reflectStatus` | | 同步 |
| `encounterRate` | `percent` | 恶臭（50）、发光（200） |

`effects` 可以是空的。每种语言里都需要 `ability.<id>` 和 `ability_description.<id>`。

## 道具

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

`category`：`medicine`、`ball`、`machine`、`hiddenMachine`、`evolution`、`battle`、`berry`、`key`、`misc`。`price` 为 0 = 不出售。`maxStack` 是可选的。

效果：`healHp`（`amount` 或 `full: true`）、`cureStatus`（`status`，什么都不写就是所有状态）、`revive`（`percent`）、`restorePp`（`amount`、`allMoves`）、`gainLevels`（`levels`）、`addEv`（`stat`、`amount`、`limit`）、`raisePp`（`percent`、`maxUps`）、`evolve`、`teachMove`（`move`）、`catch`（`multiplier` 或 `guaranteed`）。

钓竿和驱虫喷雾是多了一个键的道具：

```json
"rod": { "encounter": "fishing_old", "biteChance": 60 }
"repel": { "steps": 100 }
```

一个**携带**的道具有一个 `held` 对象：

| `held` | 做什么 |
|---|---|
| `{ "trigger": "hpBelow", "percent": 50, "consume": true }` | HP 下降时使用它的 `effects` |
| `{ "trigger": "status", "consume": true }` | 陷入某种状态时使用它的 `effects` |
| `{ "trigger": "hpBelow", "percent": 25, "consume": true, "stageBoost": { "stat": "attack", "stages": 1 } }` | 提升一项能力 |
| `{ "trigger": "endOfTurn", "healPercent": 6 }` | 回合结束时治疗 |
| `{ "boost": { "type": "fire", "multiplier": 1.2 } }` | 强化一种属性 |
| `{ "categoryBoost": { "category": "physical", "multiplier": 1.5 } }` | 强化物理或特殊招式 |
| `{ "damageMultiplier": 1.3, "recoilPercent": 10 }` | 伤害更高，但有反作用力 |
| `{ "contactDamagePercent": 17 }` | 伤害碰到它的人 |
| `{ "surviveAtFull": true }` | HP 全满时能撑住一击 |
| `{ "shareExperience": 50 }` | 即使没有战斗也能获得经验值 |

## 训练家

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
      "nickname": "羽翼"
    }
  ],
  "bag": { "potion": 2 },
  "dialogue": {
    "intro": "trainer.dialogue.rival_blue.intro"
  }
}
```

队伍的每个成员都接受 `species`、`level`、`nature`、`ivs`、`nickname`、`moves`、`ability`、`gender`、`heldItem`。`activePerSide: 2` 让他的战斗成为双打。道馆馆主或冠军还有 `"obedienceLevel": 20`：当玩家获得他的徽章时，宝可梦服从到这个等级为止（从 1 到 `maxLevel`）。

## 地图、建筑、商店、任务

它们在使用的地方讲解：[地图和建筑](10-world.md)、[商店](11-places-and-people.md#商店)、[任务](11-places-and-people.md#任务)、[新游戏](12-game-loop.md#新游戏)。

## config 文件夹

| 文件 | 包含 |
|---|---|
| `types.json` | 属性和相克关系：`"fire": { "grass": 2, "water": 0.5 }`；缺少的就是 1，0 表示免疫 |
| `natures.json` | `{ "id": "adamant", "increase": "attack", "decrease": "spAttack" }` |
| `growth_rates.json` | 每个等级所需的总经验值 |
| `game.json` | 队伍、招式、盒子、叠数、IV、EV、初始亲密度、`maxLevel`、`shinyOdds`、蛋 |
| `battle.json` | 伤害、会心一击、状态、捕获、AI、双打战斗、天气、场地、状态免疫 |
| `world.json` | tile、一天中的时间、标记、飞行点、战败、时钟、出售价格 |
| `newgame.json` | 玩家以什么开始 |

`shinyOdds` 默认是 0（没有异色）：把它设成 4096 就有了。

### game.json

它们全都是可选的。

| 字段 | 默认 | 调节什么 |
|---|---|---|
| `maxPartySize`、`maxMoves` | 6、4 | 队伍，以及每只宝可梦的招式 |
| `maxItemStack` | 99 | 背包里相同的道具最多有多少个 |
| `pcBoxCount`、`pcBoxSize` | 8、30 | 电脑的盒子 |
| `maxLevel` | 100 | 最高等级 |
| `maxIv`、`maxEvPerStat`、`maxEvTotal` | 31、252、510 | IV 和 EV |
| `natureIncreasePercent`、`natureDecreasePercent` | 110、90 | 性格的影响程度 |
| `baseFriendship` | 70 | 初始亲密度 |
| `shinyOdds` | 0 | 每 N 只出一只异色 |
| `defaultHatchSteps` | 1280 | 一颗蛋需要的步数，如果种类没有指定 |
| `eggCheckSteps` | 256 | 培育屋每隔多少步尝试产一次蛋 |
| `eggSameSpeciesPercent`、`eggDifferentSpeciesPercent` | 70、50 | 产蛋的概率 |
| `eggInheritedIvs` | 3 | 从父母继承的 IV |
| `friendshipOnLevelUp` | `[{below:100,gain:5},{below:200,gain:4}]` | 升级时获得的亲密度：采用第一个 `below` 高于当前亲密度的档位 |
| `friendshipOnLevelUpOtherwise` | 3 | 没有任何档位适用时获得的亲密度 |
| `friendshipOnFaint`、`friendshipOnHatch` | -1、120 | 宝可梦倒下时的亲密度；刚孵化的宝可梦的最低亲密度 |
| `hallOfFameMoney`、`hallOfFameBadge` | 20000、`champion` | 名人堂的奖金和徽章 |
| `dayCareCapacity` | 2 | 培育屋能容纳多少只宝可梦 |
| `baseObedienceLevel` | 10 | 游戏开始时的服从等级 |
| `statBaseMultiplier`、`statEvDivisor`、`statLevelDivisor` | 2、4、100 | 能力值公式：`(倍数·base + IV + EV/EV 除数)·等级/等级除数` |
| `hpLevelBonus`、`statFlatBonus` | 10、5 | HP 的加成（再加上等级）和其他能力值的加成 |

### battle.json

| 字段 | 调节什么 |
|---|---|
| `stabMultiplier`、`criticalMultiplier`、`criticalStageDenominators` | 属性一致加成和会心一击 |
| `randomDamageMinPercent`、`randomDamageMaxPercent` | 伤害的随机波动 |
| `statStageLimit`、`burnAttackMultiplier` | 能力提升的上限、灼伤的惩罚 |
| `paralysisFullParalysisPercent`、`thawPercent`、`sleepMinTurns`、`sleepMaxTurns` | 麻痹、冰冻、睡眠 |
| `burnDamageDenominator`、`poisonDamageDenominator`、`badPoisonDamageDenominator`、`trapDamageDenominator` | 回合结束的伤害：最大 HP 除以这个数 |
| `confusionMinTurns`、`confusionMaxTurns`、`confusionSelfHitPercent`、`confusionSelfHitPower` | 混乱 |
| `infatuationImmobilizePercent` | 着迷 |
| `catchSleepFreezeBonus`、`catchOtherStatusBonus` | 捕获：状态的加成 |
| `catchShakes`、`catchGuaranteedAbove`、`catchShakeNumerator`、`catchShakeDenominator`、`catchRollRange` | 捕获公式：需要的摇晃次数、超过它就必定成功的值，以及每次摇晃概率的常数 |
| `escapeSpeedFactor`、`escapeAttemptBonus`、`escapeRollRange` | 逃跑公式 |
| `experienceDivisor`、`trainerExperiencePercent` | 经验值：`baseExp·等级/除数`，以及对战训练家时的百分比（150 = ×1.5） |
| `customStatuses` | 新状态的 id，它们的行为由你用代码编写（[说明](06-battles.md#异常状态)） |
| `aiSwitchThreatMultiplier`、`aiSwitchChancePercent`、`aiHealBelowPercent` | `smart` 的行为 |
| `activePerSide`、`spreadDamageMultiplier` | 双打战斗 |
| `struggleMove` | PP 用完时使用的招式 |
| `weathers` | 按 id：`turns`、`damageMultipliers`、`residualDenominator`、`immuneTypes` |
| `terrains` | 按 id：`turns`、`damageMultipliers`、`healDenominator`、`blockedStatuses` |
| `groundedExceptType` | 不接触地面、忽略场地的那个属性 |
| `statusImmunities` | 哪些属性不会陷入每种状态 |

## 语言

```json
{
  "name": "简体中文",
  "texts": {
    "move": { "ember": "火花" }
  }
}
```

嵌套结构会变成键 `move.ember`；占位符写成 `{name}`。要添加新语言，就添加 `locales/<代码>.json`。英语是后备语言。

## 检查清单

| 如果你添加…… | 记得…… |
|---|---|
| 一个种类 | `species.<id>`、`species_description.<id>`，以及每个新蛋组的 `egg_group.<id>` |
| 一个招式 | `move.<id>` |
| 一个特性 | 名字、描述，并把它分配给一个种类 |
| 一个道具 | `item.<id>` |
| 一个训练家 | 名字、职业、台词，并把他放到一张地图上 |
| 一张地图或一栋建筑 | 名字，并用一个出口把它连起来 |

如果有什么不一致（一个不存在的招式、一扇在建筑之外的门），启动就会失败，并指出文件和问题。

示例：`data_repository_example`。

继续：[10. 世界](10-world.md)
