# 6. 模型

[← 参考](00-index.md) · [Italiano](../../it/reference/06-models.md) · [English](../../en/reference/06-models.md) · [Français](../../fr/reference/06-models.md) · [Español](../../es/reference/06-models.md) · [Deutsch](../../de/reference/06-models.md) · [日本語](../../ja/reference/06-models.md)

模型是服务交给你的对象。它们不能被替换：由库创建。要添加你自己的信息，可以用标记、`GameState::setSetting`，或者另外维护一张你自己的 map。

**本页内容**

| 条目 | 用途 |
|---|---|
| [Pokemon](#pokemon) | 一只活着的宝可梦 |
| [Trainer, Player, Npc](#trainer-player-npc) | 训练家和玩家 |
| [Bag, PcStorage, DayCare, Pokedex](#bag-pcstorage-daycare-pokedex) | 背包、电脑、培育屋和图鉴 |
| [GameState](#gamestate) | 会被保存的游戏进程 |
| [游戏数据](#游戏数据) | 只读，来自 `data()` |
| [世界](#世界) | 位置、方向和地图视图 |
| [战斗](#战斗) | 0 号一方是你，1 号一方是对手 |
| [错误](#错误) | 越界的索引和负的数量会抛出标准异常 |

## Pokemon

一只活着的宝可梦。用 `pokemonFactory()` 创建。

| 分组 | 方法 |
|---|---|
| 身份 | `species`、`baseSpecies`、`nature`、`nickname`、`setNickname`、`gender`、`abilityId`、`shiny`、`ownerId`、`originalTrainerId`、`originalTrainerName`、`originalTrainerNumber` |
| 成长 | `level`、`maxLevel`、`experience`、`experienceForNextLevel`、`gainExperience` |
| 能力值 | `stats`、`stat`、`ivs`、`evs`、`ev`、`totalEvs`、`addEv` |
| 健康 | `hp`、`maxHp`、`isFainted`、`takeDamage`、`heal`、`revive`、`restoreFully` |
| 状态 | `status`、`canHaveStatus`、`setStatus`、`clearStatus` |
| 招式 | `moves`、`knowsMove`、`canLearnByMachine`、`hasFreeMoveSlot`、`learnMove`、`replaceMove`、`canForgetMove`、`usePp`、`restorePp`、`raiseMaxPp`、`relearnableMoves` |
| 等待中的招式 | `pendingMoves`、`learnPendingMove`、`discardPendingMove` |
| 道具和亲密度 | `heldItemId`、`setHeldItem`、`friendship`、`changeFriendship` |
| 蛋 | `isEgg`、`eggSteps`、`stepEgg` |
| 进化 | `levelEvolution`、`itemEvolution`、`friendshipEvolution`、`tradeEvolution`、`evolveTo` |
| 战斗 | `transformInto`、`overrideMove`、`assumeForm`、`revertTransform`、`isTransformed`、`isBattleForm` |
| 复制 | `snapshot` |

**你能用它做什么：** 概要界面、经验条、「想要学一个招式」、招式回想。

```cpp
Pokemon& pokemon = player.partyMember(0);
pokemon.setNickname("火焰");
if (!pokemon.pendingMoves().empty())
    pokemon.learnPendingMove(pokemon.pendingMoves().front(), 0);
```

模型的方法不执行事件。要进化或改变亲密度，请用服务。

## Trainer, Player, Npc

`Trainer` 是基类。

| 通用 | 方法 |
|---|---|
| 身份 | `id`、`gender`、`setGender` |
| 金钱和背包 | `money`、`addMoney`、`spendMoney`、`bag` |
| 队伍 | `party`、`partyMember`、`partyFull`、`addToParty`、`removeFromParty`、`swapParty`、`firstAbleIndex`、`ableCount`、`hasAblePokemon`、`healAll` |

| 仅 `Player` | 方法 |
|---|---|
| 名字、训练家 ID 和收藏 | `name`、`trainerNumber`、`setTrainerNumber`、`pokedex`、`pc`、`dayCare` |
| 接收 | `receivePokemon`、`depositToPc`、`withdrawFromPc` |
| 徽章和标记 | `addBadge`、`hasBadge`、`badges`、`flags`、`hasFlag`、`setFlag`、`clearFlag` |
| 位置 | `location`、`setLocation`、`facing`、`setFacing`、`front`、`lastCenter`、`setLastCenter` |
| 服从和电脑 | `obedienceLevel`、`setObedienceLevel`、`pcItems`（放进电脑的道具） |
| 世界 | `visitedMaps`、`hasVisited`、`markVisited`、`repelSteps`、`setRepelSteps`、`tileChanges`、`changeTile` |

| 仅 `Npc` | 方法 |
|---|---|
| 数据 | `nameKey`、`trainerClass`、`reward`、`aiId`、`activePerSide`、`dialogueKey` |

```cpp
player.swapParty(0, 1);
for (const std::string& badge : player.badges())
    std::cout << badge << "\n";
```

模型的 `setFlag` 不检查名字。`story().set` 会检查。

## Bag, PcStorage, DayCare, Pokedex

| 模型 | 方法 |
|---|---|
| `Bag` | `add`、`canAdd`、`remove`、`count`、`has`、`empty`、`pocket(fenlei)`、`entries` |
| `PcStorage` | `boxCount`、`boxSize`、`count`、`countInBox`、`isFull`、`at`、`deposit`、`depositAt`、`withdraw` |
| `DayCare` | `pokemon`、`full`、`empty`、`hasEgg`、`egg`、`steps` |
| `Pokedex` | `status`、`markSeen`、`markCaught`、`seenCount`、`caughtCount`、`totalSpecies`、`entries` |

```cpp
for (const BagEntry& entry : player.bag().pocket(ItemCategory::Ball))
    std::cout << entry.itemId << " x" << entry.quantity << "\n";
std::cout << player.pokedex().caughtCount() << "/" << player.pokedex().totalSpecies() << "\n";
```

## GameState

整个游戏进程：它就是被保存的东西。它是一个容器，把玩家、游戏时间、世界时间和你的设置放在一起，所以保存只要一行。用 `newGame` 创建。完整的说明见[库是怎么思考的](../guide/00-concepts.md#gamestate整个游戏进程)。

| 方法 | 作用 |
|---|---|
| `player` | 玩家 |
| `playTimeSeconds`、`addPlayTime` | 游戏时间 |
| `gameSeconds`、`setGameSeconds` | 游戏时钟 |
| `setting`、`setSetting`、`clearSetting`、`settings` | 你自己的数据，文本对文本 |

```cpp
state.setSetting("difficulty", "hard");
std::string difficulty = state.setting("difficulty", "normal");
```

## 游戏数据

只读，来自 `data()`。

| 类型 | 包含 |
|---|---|
| `SpeciesData` | 属性、基础能力值、特性、升级招式（`learnset`）、TM/HM 招式（`machineMoves`）、进化、形态、遭遇、蛋 |
| `MoveData` | 属性、类别、威力、命中、PP、优先度、目标、效果 |
| `AbilityData` | 效果 |
| `ItemData` | 分类、价格、效果、携带道具、钓竿、驱虫喷雾 |
| `Nature` | 上升和下降的能力值 |
| `GrowthRate` | 每级的经验值 |
| `TypeChart` | 属性和相克 |
| `TrainerData` | 队伍、背包、奖金、AI、对话、`obedienceLevel`（用于颁发徽章的人） |
| `ShopData`、`QuestData` | 商品；条件、目标和奖励 |
| `GameConfig`、`BattleConfig`、`WorldConfig`、`NewGameConfig` | 数值规则 |

效果是 `std::variant`。用 `std::get_if` 可以知道一个招式做什么：

```cpp
for (const MoveEffect& effect : game.data().move("ember").effects)
    if (const auto* status = std::get_if<InflictStatusEffect>(&effect))
        std::cout << statusId(status->status) << " " << status->chancePercent << "%\n";
```

## 世界

| 类型 | 包含 |
|---|---|
| `MapData` | 格子、建筑、出口、训练家、事件、人物、物品 |
| `TileData` | 种类（`Walkable`、`Blocked`、`Water`、`Air`、`Breakable`）、所需招式、遭遇 |
| `BuildingData` | 门、室内、商店、服务、外观 |
| `Location` | 地图、位置、建筑、返回点 |
| `WorldView` | 绘制场景所需的一切 |
| `TileChange` | 被居合斩或碎岩改变的一个格子 |

```cpp
WorldView view = game.exploration().view(player);
for (int y = 0; y < view.height; ++y)
    for (int x = 0; x < view.width; ++x)
        std::cout << view.tiles[static_cast<std::size_t>(y * view.width + x)] << " ";
```

## 战斗

| 类型 | 包含 |
|---|---|
| `Battle` | 只读的状态：`turn`、`trainer(fang)`、`active(fang, weizhi)`、`stage`、`weather`、`terrain`、`isTrapped`、`log`、`history` |
| `BattleAction` | `fight`、`switchTo`、`useItem`、`throwBall`、`run`，带 `.from(weizhi)` 和 `.at(fang, weizhi)` |
| `BattleSetup` | 对手是谁、条件如何 |
| `BattleEvent` | 键和参数：`key`、`has`、`number`、`text` |
| `BattleHistory` | 使用过的招式、登场、倒下 |
| `BattleMenu`、`BattlePrompt`、`BattleStep` | 会话给出的东西 |

0 号一方是你，1 号一方是对手。

## 错误

| 类型 | 什么时候 |
|---|---|
| `DataError` | JSON 有错、未知的 id |
| `SaveError` | 存档无法读取或无法写入 |
| `WorldError` | 世界里无法执行的动作 |

越界的索引和负的数量会抛出标准异常。
