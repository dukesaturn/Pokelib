# 2. 宝可梦和训练家

[← 参考](00-index.md) · [Italiano](../../it/reference/02-pokemon-trainers.md) · [English](../../en/reference/02-pokemon-trainers.md) · [Français](../../fr/reference/02-pokemon-trainers.md) · [Español](../../es/reference/02-pokemon-trainers.md) · [Deutsch](../../de/reference/02-pokemon-trainers.md) · [日本語](../../ja/reference/02-pokemon-trainers.md)

指南章节：[宝可梦](../guide/03-pokemon.md)、[训练家](../guide/04-trainers.md)、[道具](../guide/05-items.md)。

**本页内容**

| 条目 | 用途 |
|---|---|
| [IPokemonFactory: `pokemonFactory()`](#ipokemonfactory-pokemonfactory) | 创建和重建宝可梦 |
| [ITrainerFactory: `trainerFactory()`](#itrainerfactory-trainerfactory) | 创建玩家和训练家 |
| [IEvolutionService: `evolutions()`](#ievolutionservice-evolutions) | 让宝可梦进化 |
| [IFriendshipService: `friendship()`](#ifriendshipservice-friendship) | 改变亲密度 |
| [IGiftService: `gifts()`](#igiftservice-gifts) | 给玩家一只宝可梦 |
| [IItemService: `itemService()`](#iitemservice-itemservice) | 使用道具 |
| [IPokedexService: `pokedex()`](#ipokedexservice-pokedex) | 记录见过和捕获过的种类 |
| [IObedienceService: `obedience()`](#iobedienceservice-obedience) | 宝可梦服从你的最高等级 |
| [IBreedingService: `breeding()`](#ibreedingservice-breeding) | 培育屋和蛋 |
| [IPokemonTradeService: `pokemonTrade()`](#ipokemontradeservice-pokemontrade) | 训练家之间的交换 |

## IPokemonFactory: `pokemonFactory()`

### 方法

| 方法 | 作用 |
|---|---|
| `create(zhonglei, dengji)` | 一只性格、IV、性别和特性随机的宝可梦 |
| `create(PokemonSpec)` | 一只按你决定的内容创建的宝可梦 |
| `restore(PokemonState)` | 从 `snapshot()` 重建一只宝可梦 |

如果你不指定招式，它会得到到当前等级为止最后学会的那些。

### 声明

```cpp
class IPokemonFactory {
public:
    Pokemon create(const PokemonSpec& spec) const;
    Pokemon restore(const PokemonState& state) const;

    Pokemon create(std::string speciesId, int level) const;
};
```

### 示例

```cpp
PokemonSpec spec;
spec.speciesId = "pikachu";
spec.level = 20;
spec.shiny = true;
spec.moves = std::vector<std::string>{"thunder_shock", "quick_attack"};
Pokemon special = game.pokemonFactory().create(spec);
Pokemon copy = game.pokemonFactory().restore(special.snapshot());
```

### 你能用它做什么

初始宝可梦、IV 固定的传说宝可梦、活动赠送的异色、作为礼物的蛋、一只宝可梦的复制品。

### 替换

不行。最大 IV 和异色概率之类的规则在 `config/game.json` 里。要强制某些内容，请用 `PokemonSpec`。

### 库内部使用者

训练家、野生遭遇、培育屋、存档。包装器不会改变在那些地方创建的宝可梦。

## ITrainerFactory: `trainerFactory()`

### 方法

| 方法 | 作用 |
|---|---|
| `createPlayer(id, mingzi)` | 一个空的玩家，没有 `new_game` 事件 |
| `createNpc(xunlianjiaId)` | JSON 里的训练家，带队伍和背包 |

### 声明

```cpp
class ITrainerFactory {
public:
    Player createPlayer(TrainerId id, std::string name) const;
    Npc createNpc(std::string_view trainerId) const;
};
```

### 示例

```cpp
Player friendPlayer = game.trainerFactory().createPlayer("friend", "Blue");
Npc leader = game.trainerFactory().createNpc("leader_flint");
for (const Pokemon& pokemon : leader.party())
    std::cout << pokemon.species().id << "\n";
```

要开始一局游戏，使用 `game.newGame`。

### 你能用它做什么

用于本地交换和对战的第二个玩家、道馆馆主队伍的预览。

### 替换

不行。队伍在 `trainers/*.json` 里。要改变游戏的开局，修改 `config/newgame.json` 或者替换事件 `new_game`。

### 库内部使用者

`newGame`、地图上的训练家、战斗会话、存档。

## IEvolutionService: `evolutions()`

### 方法

| 方法 | 作用 |
|---|---|
| `pending(player, suoyin)` | 如果有的话，它因等级可以进化成的种类 |
| `evolve(player, suoyin)` | 让它进化 |
| `evolveTo(player, suoyin, zhonglei)` | 由你决定的进化 |

执行事件 `evolution`。

### 声明

```cpp
class IEvolutionService {
public:
    std::optional<std::string> pending(const Player& player, std::size_t partyIndex) const;
    std::optional<std::string> evolve(Player& player, std::size_t partyIndex) const;
    void evolveTo(Player& player, std::size_t partyIndex, std::string_view speciesId) const;
};
```

### 示例

```cpp
if (auto target = game.evolutions().pending(player, 0))
    game.evolutions().evolve(player, 0);
```

注意：事件 `victory`、`wild_victory`、`caught` 和 `fled` 会让准备好的宝可梦自己进化。要向玩家确认，你必须替换它们。

### 你能用它做什么

进化前请求确认，在某个地点的特殊进化。

### 替换

条件在种类的 JSON 里。

### 库内部使用者

战斗结束的事件。

## IFriendshipService: `friendship()`

`change(player, suoyin, delta)` 改变亲密度并返回新值。执行 `friendship_changed`（一个空事件：等你填充或观察）。

### 声明

```cpp
class IFriendshipService {
public:
    int change(Player& player, std::size_t partyIndex, int delta) const;
};
```

### 示例

```cpp
game.friendship().change(player, 0, 10);
```

### 你能用它做什么

按摩、树果、惩罚。

### 替换

自动增加发生在事件 `level_up` 和 `pokemon_fainted` 里：替换它们即可。

### 库内部使用者

`level_up`、`pokemon_fainted`。

## IGiftService: `gifts()`

### 方法

| 方法 | 作用 | 事件 |
|---|---|---|
| `give(player, pokemon)` | 进队伍，队伍满了就进电脑 | `pokemon_received` |
| `chooseStarter(player, pokemon)` | 同上 | 另外还有 `starter_chosen` |

返回 `Party`、`Pc` 或 `None`（没有空位）。

### 声明

```cpp
class IGiftService {
public:
    ReceiveDestination give(Player& player, Pokemon pokemon) const;
    ReceiveDestination chooseStarter(Player& player, Pokemon pokemon) const;
};
```

### 示例

```cpp
auto where = game.gifts().chooseStarter(player, game.pokemonFactory().create("squirtle", 5));
if (where == ReceiveDestination::None)
    std::cout << "没有空位\n";
```

### 替换

宝可梦去哪里不能改。之后发生什么可以：`pokemon_received` 把它记入图鉴，`starter_chosen` 设置标记 `has_starter`。

### 库内部使用者

无。一个包装器就够了。

## IItemService: `itemService()`

### 方法

| 方法 | 作用 |
|---|---|
| `canUse(item, pokemon)` | 说明它是否会有效果 |
| `use(item, pokemon)` | 应用效果，不动背包 |
| `useFromBag(bag, id, pokemon)` | 应用并消耗 |
| `useOnParty(player, id, suoyin)` | 同上，并执行事件 |

`ItemUseContext` 带有 `moveSlot`（用于 PP 回复药）和 `replaceMoveSlot`（用于有四个招式时的 TM）。`ItemUseResult` 说明是否用掉了，并带有翻译好的消息。HM 不会消耗。

### 声明

```cpp
class IItemService {
public:
    bool canUse(const ItemData& item, const Pokemon& target,
                const ItemUseContext& context = {}) const;
    ItemUseResult use(const ItemData& item, Pokemon& target,
                      const ItemUseContext& context = {}) const;
    ItemUseResult useFromBag(Bag& bag, std::string_view itemId, Pokemon& target,
                             const ItemUseContext& context = {}) const;
    ItemUseResult useOnParty(Player& player, std::string_view itemId, std::size_t partyIndex,
                             const ItemUseContext& context = {}) const;
};
```

### 示例

```cpp
ItemUseResult result = game.itemService().useOnParty(player, "potion", 0);
for (const std::string& message : result.messages)
    std::cout << message << "\n";
```

在游戏里请使用 `useOnParty`：只有它会执行 `item_used`、`level_up` 和 `evolution`。

### 你能用它做什么

背包菜单、禁用无用的选项、TM、进化石。

### 替换

服务本身不行。新道具通过在 JSON 里组合现有效果来制作。真正全新的效果需要在库里写 C++。

### 库内部使用者

战斗引擎和战斗菜单。

## IPokedexService: `pokedex()`

记录见过和捕获过的种类。`Pokedex` 模型只会计数；服务知道一个种类应该怎样登记：连同它的基础形态一起登记。

### 方法

| 方法 | 作用 |
|---|---|
| `registerSeen(player, zhonglei)` | 把一个种类标记为见过 |
| `registerCaught(player, zhonglei)` | 把一个种类标记为捕获过（也见过） |
| `seenCount(player)`、`caughtCount(player)` | 有多少个基础种类 |

### 声明

```cpp
class IPokedexService {
public:
    void registerSeen(Player& player, std::string_view speciesId) const;
    void registerCaught(Player& player, std::string_view speciesId) const;
    int seenCount(const Player& player) const;
    int caughtCount(const Player& player) const;
};
```

### 示例

```cpp
std::cout << game.pokedex().caughtCount(player) << " 只已捕获\n";
```

### 你能用它做什么

图鉴界面、成就奖励（例如在 `caught` 的 observer 里）。

### 替换

调用它的事件。

### 库内部使用者

事件 `evolution`、`pokemon_received`、`trade_completed` 和 `egg_hatched`（`registerCaught`）。

## IObedienceService: `obedience()`

保存**宝可梦服从你的最高等级**。从 10（`kBaseObedienceLevel`）开始，随徽章提高。

### 方法

| 方法 | 作用 |
|---|---|
| `level(player)` | 当前等级 |
| `raise(player, dengji)` | 提高它（从不降低），最高到 `maxLevel` |
| `obeys(player, pokemon)` | 如果宝可梦服从则为 `true`：它是你训练的（你是它的原训练家），或者它的等级不超过服从等级 |

这个等级来自 `badge_earned`：颁发徽章的人在他的 JSON 里有 `"obedienceLevel"`（从 1 到 `maxLevel`；`VictoryEvent` 把它作为 `amount` 传递，联盟传递最大值）。**战斗引擎还没有应用不服从**：`obeys` 是给你在自己的 controller 里实现它用的。

### 声明

```cpp
class IObedienceService {
public:
    int level(const Player& player) const;
    void raise(Player& player, int level) const;
    bool obeys(const Player& player, const Pokemon& pokemon) const;
};
```

### 示例

```cpp
if (!game.obedience().obeys(player, pokemon))
    xianshiBuFucong(pokemon);
```

## IBreedingService: `breeding()`

### 方法

| 方法 | 作用 |
|---|---|
| `compatible(a, b)`、`eggChancePercent(a, b)` | 用来告诉玩家这一对合不合适 |
| `deposit(player, suoyin)`、`withdraw(player, weizhi)` | 培育屋 |
| `step(player, bushu)` | 让培育屋推进 |
| `hasEgg(player)`、`collectEgg(player)` | 准备好的蛋 |
| `stepEggs(player, bushu)` | 让队伍里的蛋推进，返回孵化了的那些 |
| `makeEgg(player, a, b)` | 立刻得到一颗蛋 |

执行 `egg_hatched`，它把种类记入图鉴，并把亲密度提高到至少 120。步数会随 `exploration().step` 自己推进。

### 声明

```cpp
class IBreedingService {
public:
    bool compatible(const Pokemon& first, const Pokemon& second) const;
    int eggChancePercent(const Pokemon& first, const Pokemon& second) const;
    Pokemon makeEgg(const Player& player, const Pokemon& first, const Pokemon& second) const;

    bool deposit(Player& player, std::size_t partyIndex) const;
    bool withdraw(Player& player, std::size_t slot) const;
    void step(Player& player, int steps) const;
    bool hasEgg(const Player& player) const;
    bool collectEgg(Player& player) const;

    std::vector<std::size_t> stepEggs(Player& player, int steps) const;
};
```

### 示例

```cpp
game.breeding().deposit(player, 1);
game.breeding().deposit(player, 1);
game.breeding().step(player, 1000);
if (game.breeding().hasEgg(player))
    game.breeding().collectEgg(player);
```

### 替换

概率和步数在 `config/game.json` 里。要改变每一步发生的事，替换 `step_taken`。

### 库内部使用者

`step_taken`。

## IPokemonTradeService: `pokemonTrade()`

`canTrade(a, i, b, j)` 和 `trade(a, i, b, j)`。让通过交换进化的宝可梦进化。为双方各执行一次 `trade_completed`。

### 声明

```cpp
struct PokemonTradeResult {
    std::optional<std::string> firstEvolvedInto;
    std::optional<std::string> secondEvolvedInto;
};

class IPokemonTradeService {
public:
    bool canTrade(const Player& first, std::size_t firstIndex, const Player& second,
                  std::size_t secondIndex) const;
    PokemonTradeResult trade(Player& first, std::size_t firstIndex, Player& second,
                             std::size_t secondIndex) const;
};
```

### 示例

```cpp
Player other = game.trainerFactory().createPlayer("friend", "Blue");
other.receivePokemon(game.pokemonFactory().create("kadabra", 30));
if (game.pokemonTrade().canTrade(player, 0, other, 0))
    game.pokemonTrade().trade(player, 0, other, 0);
```

### 你能用它做什么

和 NPC 交换，或者在两个存档之间交换。

### 替换

不行。

### 库内部使用者

无。一个包装器就够了。
