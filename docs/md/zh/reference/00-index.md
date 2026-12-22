# 0. 参考

[← 文档目录](../00-index.md) · [Italiano](../../it/reference/00-index.md) · [English](../../en/reference/00-index.md) · [Français](../../fr/reference/00-index.md) · [Español](../../es/reference/00-index.md) · [Deutsch](../../de/reference/00-index.md) · [日本語](../../ja/reference/00-index.md)

[指南](../00-index.md#指南)讲解怎么构建一个游戏。参考则针对每个部件说明：它暴露什么、你能用它做什么，以及你能不能替换它。

| # | 页面 | 包含 |
|---|---|---|
| 1 | [上下文、数据、文本和存档](01-context-data.md) | `IGameContext`、`data()`、`localization()`、`random()`、`saveService()`、`saveSlots()` |
| 2 | [宝可梦和训练家](02-pokemon-trainers.md) | 工厂、进化、亲密度、赠送、道具、培育屋、交换 |
| 3 | [战斗](03-battle.md) | 引擎、controller、observer、AI、会话 |
| 4 | [世界](04-world.md) | 移动、探索、遭遇、交互、时钟 |
| 5 | [故事和地点](05-story-places.md) | 标记、任务、事件、场景、商店、中心、战败、地图上的训练家 |
| 6 | [模型](06-models.md) | `Pokemon`、`Player`、`Bag`、`GameState`、游戏数据、战斗、世界 |
| 7 | [事件](07-events.md) | 标准事件、战斗事件、场景 |

## 按名字查找

| 名字 | 页面 |
|---|---|
| [`IBattleAI`](03-battle.md#ibattleai) | 3. 战斗 |
| [`IBattleAIRegistry`](03-battle.md#ibattleairegistry-battleais) | 3. 战斗 |
| [`IBattleController`](03-battle.md#ibattlecontroller) | 3. 战斗 |
| [`IBattleEngine`](03-battle.md#ibattleengine-battleengine) | 3. 战斗 |
| [`IBattleObserver`](03-battle.md#ibattleobserver) | 3. 战斗 |
| [`IBattleSessionService`](03-battle.md#ibattlesessionservice-battlesessions) | 3. 战斗 |
| [`IBreedingService`](02-pokemon-trainers.md#ibreedingservice-breeding) | 2. 宝可梦和训练家 |
| [`ICenterService`](05-story-places.md#icenterservice-center) | 5. 故事和地点 |
| [`IClockService`](04-world.md#iclockservice-clock) | 4. 世界 |
| [`IDataRepository`](01-context-data.md#idatarepository-data) | 1. 上下文、数据、文本和存档 |
| [`IDefeatService`](05-story-places.md#idefeatservice-defeat) | 5. 故事和地点 |
| [`IDescriptiveEventService`](05-story-places.md#idescriptiveeventservice-descriptiveevents) | 5. 故事和地点 |
| [`IEncounterService`](04-world.md#iencounterservice-encounters) | 4. 世界 |
| [`IEventService`](05-story-places.md#ieventservice-events) | 5. 故事和地点 |
| [`IEvolutionService`](02-pokemon-trainers.md#ievolutionservice-evolutions) | 2. 宝可梦和训练家 |
| [`IExplorationService`](04-world.md#iexplorationservice-exploration) | 4. 世界 |
| [`IFriendshipService`](02-pokemon-trainers.md#ifriendshipservice-friendship) | 2. 宝可梦和训练家 |
| [`IGameContext`](01-context-data.md#igamecontext) | 1. 上下文、数据、文本和存档 |
| [`IGameEvent`](07-events.md#igameevent) | 7. 事件 |
| [`GameState`](06-models.md#gamestate) | 6. 模型 |
| [`IGiftService`](02-pokemon-trainers.md#igiftservice-gifts) | 2. 宝可梦和训练家 |
| [`ILocalizationService`](01-context-data.md#ilocalizationservice-localization) | 1. 上下文、数据、文本和存档 |
| [`IInteractionService`](04-world.md#iinteractionservice-interactions) | 4. 世界 |
| [`IObedienceService`](02-pokemon-trainers.md#iobedienceservice-obedience) | 2. 宝可梦和训练家 |
| [`IPokedexService`](02-pokemon-trainers.md#ipokedexservice-pokedex) | 2. 宝可梦和训练家 |
| [`Pokemon`](06-models.md#pokemon) | 6. 模型 |
| [`IPokemonFactory`](02-pokemon-trainers.md#ipokemonfactory-pokemonfactory) | 2. 宝可梦和训练家 |
| [`IPokemonTradeService`](02-pokemon-trainers.md#ipokemontradeservice-pokemontrade) | 2. 宝可梦和训练家 |
| [`IQuestService`](05-story-places.md#iquestservice-quests) | 5. 故事和地点 |
| [`IRandom`](01-context-data.md#irandom-random) | 1. 上下文、数据、文本和存档 |
| [`ISaveService`](01-context-data.md#isaveservice-saveservice) | 1. 上下文、数据、文本和存档 |
| [`ISaveSlotService`](01-context-data.md#isaveslotservice-saveslots文件夹) | 1. 上下文、数据、文本和存档 |
| [`IShopService`](05-story-places.md#ishopservice-shops) | 5. 故事和地点 |
| [`IStatusEffect`](03-battle.md#istatuseffect) | 3. 战斗 |
| [`IStatusRegistry`](03-battle.md#istatusregistry-statuseffects) | 3. 战斗 |
| [`IStoryService`](05-story-places.md#istoryservice-story) | 5. 故事和地点 |
| [`IItemService`](02-pokemon-trainers.md#iitemservice-itemservice) | 2. 宝可梦和训练家 |
| [`ITimeOfDayService`](04-world.md#itimeofdayservice-timeofday) | 4. 世界 |
| [`ITrainerEncounterService`](05-story-places.md#itrainerencounterservice-trainerencounters) | 5. 故事和地点 |
| [`ITrainerFactory`](02-pokemon-trainers.md#itrainerfactory-trainerfactory) | 2. 宝可梦和训练家 |
| [`IWorldService`](04-world.md#iworldservice-world) | 4. 世界 |

## 你能替换什么

Pokélib **没有 DI 容器**。`createGameContext()` 创建服务并把它们彼此连接起来，你无法从外面传入自己的服务。但你可以用下面这些方式改变行为：

| 方式 | 改变什么 | 库会使用你的代码吗？ |
|---|---|---|
| **注入**：把你的对象传给一个方法 | `IBattleController`、`IBattleObserver`、`BattleFight` | 会 |
| **注册表**：用一个名字注册你的对象 | `IBattleAI`、`IGameEvent`、`IDescriptiveEvent` | 会 |
| **事件**：替换一个动作的规则（购买、治疗、发奖……） | [几乎每个动作](07-events.md) | 会 |
| **数据**：修改 JSON 文件 | 种类、招式、地图、数值规则、文本 | 会 |
| **包装器**：用你自己的类包住一个服务 | 任何服务接口 | 不会，只有你的游戏会 |

### 逐个实体

| 实体 | 可替换？ | 怎么做 |
|---|---|---|
| `IBattleController` | 可以 | 传给 `battleEngine().run` 或 `trainerEncounters().challenge` |
| `IBattleObserver` | 可以 | 同上 |
| `IBattleAI` | 可以，标准的也行 | `battleAis().add(id, gongchang)` |
| `IGameEvent` | 可以，标准的也行 | `events().add` 或 `events().replace` |
| `IDescriptiveEvent` | 只能添加 | `descriptiveEvents().add` |
| `IDataRepository` | 不行 | 修改 JSON |
| `ILocalizationService` | 不行 | 修改 `locales/` 里的 JSON |
| `IRandom` | 不行 | 只能固定种子 |
| 其他所有服务 | 不行 | 事件、数据或包装器 |
| 模型（`Pokemon`、`Player`……） | 不行 | 由库创建；用标记和 `settings` 添加你自己的数据 |

很多服务只检查动作是否合法，然后把规则交给一个事件。替换那个事件，是改变一个服务最有力的方式。每张卡片都会指出这一点。

## 启动选项

```cpp
GameOptions options;
options.dataOverrideDirectory = "my_game/data";
options.language = "it";
options.randomSeed = 42;
auto game = createGameContext(options);
```

| 字段 | 缺省时 |
|---|---|
| `dataOverrideDirectory` | 只使用库自带的数据 |
| `language` | `"en"` |
| `randomSeed` | 每局游戏都不一样 |

你的文件会**逐个**覆盖自带的文件。你可以只保留你改过的那些。

## 包装器

当你想在某个服务前面加一条自己的规则时，就需要它。写一个接口相同的类，把调用委托给原来的服务：

```cpp
class KeepMasterBall final : public IShopService {
public:
    explicit KeepMasterBall(IShopService& inner) : inner_(inner) {}

    OptionalRef<const ShopData> shopHere(const Player& player) const override {
        return inner_.shopHere(player);
    }

    int sellPrice(std::string_view itemId) const override {
        return inner_.sellPrice(itemId);
    }

    TradeResult canBuy(const Player& player, std::string_view itemId,
                       int quantity) const override {
        return inner_.canBuy(player, itemId, quantity);
    }

    TradeResult buy(Player& player, std::string_view itemId, int quantity) const override {
        return inner_.buy(player, itemId, quantity);
    }

    TradeResult canSell(const Player& player, std::string_view itemId,
                        int quantity) const override {
        return itemId == "master_ball" ? TradeResult::NotSellable
                                       : inner_.canSell(player, itemId, quantity);
    }

    TradeResult sell(Player& player, std::string_view itemId, int quantity) const override {
        return itemId == "master_ball" ? TradeResult::NotSellable
                                       : inner_.sell(player, itemId, quantity);
    }

private:
    IShopService& inner_;
};
```

你的游戏用包装器代替服务：

```cpp
KeepMasterBall shops(game.shops());
shops.sell(player, "master_ball", 1);
```

要知道三件事：

- `game.shops()` 返回的仍然是原来的服务。把包装器传给你的类，例如通过构造函数。
- 库里彼此调用的服务会忽略包装器。每张卡片都有一行**库内部使用者**：如果它不是空的，你的代码到达不了那里。
- 在事件内部，`context.game` 是原来的上下文。如果你需要包装器，就把它传给事件的构造函数。

如果你需要库从内部使用你的某个服务，目前只能修改 `src/impl/GameContext.cpp`。
