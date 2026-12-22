# 0. 参考

[← 文档目录](../00-index.md) · [Italiano](../../../../it/porting/python/reference/00-index.md) · [English](../../../../en/porting/python/reference/00-index.md) · [Français](../../../../fr/porting/python/reference/00-index.md) · [Español](../../../../es/porting/python/reference/00-index.md) · [Deutsch](../../../../de/porting/python/reference/00-index.md) · [日本語](../../../../ja/porting/python/reference/00-index.md)

[指南](../00-index.md#指南)讲解怎么构建一个游戏。参考则针对每个部件说明：它暴露什么、你能用它做什么，以及你能不能替换它。

| # | 页面 | 包含 |
|---|---|---|
| 1 | [上下文、数据、文本和存档](01-context-data.md) | `GameContext`、`data`、`localization`、`random`、`save_service`、`save_slots()` |
| 2 | [宝可梦和训练家](02-pokemon-trainers.md) | 工厂、进化、亲密度、赠送、道具、培育屋、交换 |
| 3 | [战斗](03-battle.md) | 引擎、controller、observer、AI、会话 |
| 4 | [世界](04-world.md) | 移动、探索、遭遇、交互、时钟 |
| 5 | [故事和地点](05-story-places.md) | 标记、任务、事件、场景、商店、中心、战败、地图上的训练家 |
| 6 | [模型](06-models.md) | `Pokemon`、`Player`、`Bag`、`GameState`、游戏数据、战斗、世界 |
| 7 | [事件](07-events.md) | 标准事件、战斗事件、场景 |

## 按名字查找

| 名字 | 页面 |
|---|---|
| [`BattleAI`](03-battle.md#battleai) | 3. 战斗 |
| [`BattleAIRegistry`](03-battle.md#battleairegistry-battle_ais) | 3. 战斗 |
| [`BattleController`](03-battle.md#battlecontroller) | 3. 战斗 |
| [`BattleEngine`](03-battle.md#battleengine-battle_engine) | 3. 战斗 |
| [`BattleObserver`](03-battle.md#battleobserver) | 3. 战斗 |
| [`BattleSessionService`](03-battle.md#battlesessionservice-battle_sessions) | 3. 战斗 |
| [`BreedingService`](02-pokemon-trainers.md#breedingservice-breeding) | 2. 宝可梦和训练家 |
| [`CenterService`](05-story-places.md#centerservice-center) | 5. 故事和地点 |
| [`ClockService`](04-world.md#clockservice-clock) | 4. 世界 |
| [`DataRepository`](01-context-data.md#datarepository-data) | 1. 上下文、数据、文本和存档 |
| [`DefeatService`](05-story-places.md#defeatservice-defeat) | 5. 故事和地点 |
| [`DescriptiveEventService`](05-story-places.md#descriptiveeventservice-descriptive_events) | 5. 故事和地点 |
| [`EncounterService`](04-world.md#encounterservice-encounters) | 4. 世界 |
| [`EventService`](05-story-places.md#eventservice-events) | 5. 故事和地点 |
| [`EvolutionService`](02-pokemon-trainers.md#evolutionservice-evolutions) | 2. 宝可梦和训练家 |
| [`ExplorationService`](04-world.md#explorationservice-exploration) | 4. 世界 |
| [`FriendshipService`](02-pokemon-trainers.md#friendshipservice-friendship) | 2. 宝可梦和训练家 |
| [`GameContext`](01-context-data.md#gamecontext) | 1. 上下文、数据、文本和存档 |
| [`GameEvent`](07-events.md#gameevent) | 7. 事件 |
| [`GameState`](06-models.md#gamestate) | 6. 模型 |
| [`GiftService`](02-pokemon-trainers.md#giftservice-gifts) | 2. 宝可梦和训练家 |
| [`LocalizationService`](01-context-data.md#localizationservice-localization) | 1. 上下文、数据、文本和存档 |
| [`InteractionService`](04-world.md#interactionservice-interactions) | 4. 世界 |
| [`ObedienceService`](02-pokemon-trainers.md#obedienceservice-obedience) | 2. 宝可梦和训练家 |
| [`PokedexService`](02-pokemon-trainers.md#pokedexservice-pokedex) | 2. 宝可梦和训练家 |
| [`Pokemon`](06-models.md#pokemon) | 6. 模型 |
| [`PokemonFactory`](02-pokemon-trainers.md#pokemonfactory-pokemon_factory) | 2. 宝可梦和训练家 |
| [`PokemonTradeService`](02-pokemon-trainers.md#pokemontradeservice-pokemon_trade) | 2. 宝可梦和训练家 |
| [`QuestService`](05-story-places.md#questservice-quests) | 5. 故事和地点 |
| [`Random`](01-context-data.md#random-random) | 1. 上下文、数据、文本和存档 |
| [`SaveService`](01-context-data.md#saveservice-save_service) | 1. 上下文、数据、文本和存档 |
| [`SaveSlotService`](01-context-data.md#saveslotservice-save_slots文件夹) | 1. 上下文、数据、文本和存档 |
| [`ShopService`](05-story-places.md#shopservice-shops) | 5. 故事和地点 |
| [`StatusEffect`](03-battle.md#statuseffect) | 3. 战斗 |
| [`StatusRegistry`](03-battle.md#statusregistry-status_effects) | 3. 战斗 |
| [`StoryService`](05-story-places.md#storyservice-story) | 5. 故事和地点 |
| [`ItemService`](02-pokemon-trainers.md#itemservice-item_service) | 2. 宝可梦和训练家 |
| [`TimeOfDayService`](04-world.md#timeofdayservice-time_of_day) | 4. 世界 |
| [`TrainerEncounterService`](05-story-places.md#trainerencounterservice-trainer_encounters) | 5. 故事和地点 |
| [`TrainerFactory`](02-pokemon-trainers.md#trainerfactory-trainer_factory) | 2. 宝可梦和训练家 |
| [`WorldService`](04-world.md#worldservice-world) | 4. 世界 |

## 你能替换什么

Pokélib **没有 DI 容器**。`create_game_context()` 创建服务并把它们彼此连接起来，你无法从外面传入自己的服务。但你可以用下面这些方式改变行为：

| 方式 | 改变什么 | 库会使用你的代码吗？ |
|---|---|---|
| **注入**：把你的对象传给一个方法 | `BattleController`、`BattleObserver`、`BattleFight` | 会 |
| **注册表**：用一个名字注册你的对象 | `BattleAI`、`GameEvent`、`DescriptiveEvent` | 会 |
| **事件**：替换一个动作的规则（购买、治疗、发奖……） | [几乎每个动作](07-events.md) | 会 |
| **数据**：修改 JSON 文件 | 种类、招式、地图、数值规则、文本 | 会 |
| **包装器**：用你自己的类包住一个服务 | 任何服务接口 | 不会，只有你的游戏会 |

### 逐个实体

| 实体 | 可替换？ | 怎么做 |
|---|---|---|
| `BattleController` | 可以 | 传给 `battle_engine.run` 或 `trainer_encounters.challenge` |
| `BattleObserver` | 可以 | 同上 |
| `BattleAI` | 可以，标准的也行 | `battle_ais.add(id, gongchang)` |
| `GameEvent` | 可以，标准的也行 | `events.add` 或 `events.replace` |
| `DescriptiveEvent` | 只能添加 | `descriptive_events.add` |
| `DataRepository` | 不行 | 修改 JSON |
| `LocalizationService` | 不行 | 修改 `locales/` 里的 JSON |
| `Random` | 不行 | 只能固定种子 |
| 其他所有服务 | 不行 | 事件、数据或包装器 |
| 模型（`Pokemon`、`Player`……） | 不行 | 由库创建；用标记和 `settings` 添加你自己的数据 |

很多服务只检查动作是否合法，然后把规则交给一个事件。替换那个事件，是改变一个服务最有力的方式。每张卡片都会指出这一点。

## 启动选项

```python
game = pokelib.create_game_context(
    data_override_directory="my_game/data",
    language="zh",
    random_seed=42,
)
```

| 字段 | 缺省时 |
|---|---|
| `data_override_directory` | 只使用库自带的数据 |
| `language` | `"en"` |
| `random_seed` | 每局游戏都不一样 |

你的文件会**逐个**覆盖自带的文件。你可以只保留你改过的那些。

## 包装器

当你想在某个服务前面加一条自己的规则时，就需要它。写一个接口相同的类，把调用委托给原来的服务：

```python
class KeepMasterBall:
    def __init__(self, inner):
        self.inner = inner

    def __getattr__(self, name):
        return getattr(self.inner, name)

    def can_sell(self, player, item_id, quantity):
        if item_id == "master_ball":
            return pokelib.TradeResult.NOT_SELLABLE

        return self.inner.can_sell(player, item_id, quantity)

    def sell(self, player, item_id, quantity):
        if item_id == "master_ball":
            return pokelib.TradeResult.NOT_SELLABLE

        return self.inner.sell(player, item_id, quantity)
```

你的游戏用包装器代替服务：

```python
shops = KeepMasterBall(game.shops)

shops.sell(player, "master_ball", 1)
```

要知道三件事：

- `game.shops` 返回的仍然是原来的服务。把包装器传给你的类，例如通过构造函数。
- 库里彼此调用的服务会忽略包装器。每张卡片都有一行**库内部使用者**：如果它不是空的，你的代码到达不了那里。
- 在事件内部，`context.game` 是原来的上下文。如果你需要包装器，就把它传给事件的构造函数。

如果你需要库从内部使用你的某个服务，目前只能修改 `src/impl/GameContext.cpp`。
