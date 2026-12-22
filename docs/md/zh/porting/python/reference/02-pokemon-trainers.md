# 2. 宝可梦和训练家

[← 参考](00-index.md) · [Italiano](../../../../it/porting/python/reference/02-pokemon-trainers.md) · [English](../../../../en/porting/python/reference/02-pokemon-trainers.md) · [Français](../../../../fr/porting/python/reference/02-pokemon-trainers.md) · [Español](../../../../es/porting/python/reference/02-pokemon-trainers.md) · [Deutsch](../../../../de/porting/python/reference/02-pokemon-trainers.md) · [日本語](../../../../ja/porting/python/reference/02-pokemon-trainers.md)

指南章节：[宝可梦](../guide/03-pokemon.md)、[训练家](../guide/04-trainers.md)、[道具](../guide/05-items.md)。

**本页内容**

| 条目 | 用途 |
|---|---|
| [PokemonFactory: `pokemon_factory`](#pokemonfactory-pokemon_factory) | 创建和重建宝可梦 |
| [TrainerFactory: `trainer_factory`](#trainerfactory-trainer_factory) | 创建玩家和训练家 |
| [EvolutionService: `evolutions`](#evolutionservice-evolutions) | 让宝可梦进化 |
| [FriendshipService: `friendship`](#friendshipservice-friendship) | 改变亲密度 |
| [GiftService: `gifts`](#giftservice-gifts) | 给玩家一只宝可梦 |
| [ItemService: `item_service`](#itemservice-item_service) | 使用道具 |
| [PokedexService: `pokedex`](#pokedexservice-pokedex) | 记录见过和捕获过的种类 |
| [ObedienceService: `obedience`](#obedienceservice-obedience) | 宝可梦服从你的最高等级 |
| [BreedingService: `breeding`](#breedingservice-breeding) | 培育屋和蛋 |
| [PokemonTradeService: `pokemon_trade`](#pokemontradeservice-pokemon_trade) | 训练家之间的交换 |

## PokemonFactory: `pokemon_factory`

### 方法

| 方法 | 作用 |
|---|---|
| `create(zhonglei, dengji)` | 一只性格、IV、性别和特性随机的宝可梦 |
| `create(PokemonSpec)` | 一只按你决定的内容创建的宝可梦 |
| `restore(PokemonState)` | 从 `snapshot()` 重建一只宝可梦 |

如果你不指定招式，它会得到到当前等级为止最后学会的那些。

### 示例

```python
spec = pokelib.PokemonSpec()
spec.species_id = "pikachu"
spec.level = 20
spec.shiny = True
spec.moves = ["thunder_shock", "quick_attack"]
special = game.pokemon_factory.create(spec)
copy = game.pokemon_factory.restore(special.snapshot())
```

### 你能用它做什么

初始宝可梦、IV 固定的传说宝可梦、活动赠送的异色、作为礼物的蛋、一只宝可梦的复制品。

### 替换

不行。最大 IV 和异色概率之类的规则在 `config/game.json` 里。要强制某些内容，请用 `PokemonSpec`。

### 库内部使用者

训练家、野生遭遇、培育屋、存档。包装器不会改变在那些地方创建的宝可梦。

## TrainerFactory: `trainer_factory`

### 方法

| 方法 | 作用 |
|---|---|
| `create_player(id, mingzi)` | 一个空的玩家，没有 `new_game` 事件 |
| `create_npc(xunlianjiaId)` | JSON 里的训练家，带队伍和背包 |

### 示例

```python
friend_player = game.trainer_factory.create_player("friend", "Blue")
leader = game.trainer_factory.create_npc("leader_flint")
for pokemon in leader.party:
    print(pokemon.species.id)
```

要开始一局游戏，使用 `game.new_game`。

### 你能用它做什么

用于本地交换和对战的第二个玩家、道馆馆主队伍的预览。

### 替换

不行。队伍在 `trainers/*.json` 里。要改变游戏的开局，修改 `config/newgame.json` 或者替换事件 `new_game`。

### 库内部使用者

`new_game`、地图上的训练家、战斗会话、存档。

## EvolutionService: `evolutions`

### 方法

| 方法 | 作用 |
|---|---|
| `pending(player, suoyin)` | 如果有的话，它因等级可以进化成的种类 |
| `evolve(player, suoyin)` | 让它进化 |
| `evolve_to(player, suoyin, zhonglei)` | 由你决定的进化 |

执行事件 `evolution`。

### 示例

```python
target = game.evolutions.pending(player, 0)
if target:
    game.evolutions.evolve(player, 0)
```

注意：事件 `victory`、`wild_victory`、`caught` 和 `fled` 会让准备好的宝可梦自己进化。要向玩家确认，你必须替换它们。

### 你能用它做什么

进化前请求确认，在某个地点的特殊进化。

### 替换

条件在种类的 JSON 里。

### 库内部使用者

战斗结束的事件。

## FriendshipService: `friendship`

`change(player, suoyin, delta)` 改变亲密度并返回新值。执行 `friendship_changed`（一个空事件：等你填充或观察）。

### 示例

```python
game.friendship.change(player, 0, 10)
```

### 你能用它做什么

按摩、树果、惩罚。

### 替换

自动增加发生在事件 `level_up` 和 `pokemon_fainted` 里：替换它们即可。

### 库内部使用者

`level_up`、`pokemon_fainted`。

## GiftService: `gifts`

### 方法

| 方法 | 作用 | 事件 |
|---|---|---|
| `give(player, pokemon)` | 进队伍，队伍满了就进电脑 | `pokemon_received` |
| `choose_starter(player, pokemon)` | 同上 | 另外还有 `starter_chosen` |

返回 `Party`、`Pc` 或 `None`（没有空位）。

### 示例

```python
where = game.gifts.choose_starter(player, game.pokemon_factory.create("squirtle", 5))
if where == pokelib.ReceiveDestination.NONE:
    "没有空位\n"
```

### 替换

宝可梦去哪里不能改。之后发生什么可以：`pokemon_received` 把它记入图鉴，`starter_chosen` 设置标记 `has_starter`。

### 库内部使用者

无。一个包装器就够了。

## ItemService: `item_service`

### 方法

| 方法 | 作用 |
|---|---|
| `can_use(item, pokemon)` | 说明它是否会有效果 |
| `use(item, pokemon)` | 应用效果，不动背包 |
| `use_from_bag(bag, id, pokemon)` | 应用并消耗 |
| `use_on_party(player, id, suoyin)` | 同上，并执行事件 |

`ItemUseContext` 带有 `move_slot`（用于 PP 回复药）和 `replace_move_slot`（用于有四个招式时的 TM）。`ItemUseResult` 说明是否用掉了，并带有翻译好的消息。HM 不会消耗。

### 示例

```python
result = game.item_service.use_on_party(player, "potion", 0)
for message in result.messages:
    print(message)
```

在游戏里请使用 `use_on_party`：只有它会执行 `item_used`、`level_up` 和 `evolution`。

### 你能用它做什么

背包菜单、禁用无用的选项、TM、进化石。

### 替换

服务本身不行。新道具通过在 JSON 里组合现有效果来制作。真正全新的效果需要在库里写 C++。

### 库内部使用者

战斗引擎和战斗菜单。

## PokedexService: `pokedex`

记录见过和捕获过的种类。`Pokedex` 模型只会计数；服务知道一个种类应该怎样登记：连同它的基础形态一起登记。

### 方法

| 方法 | 作用 |
|---|---|
| `register_seen(player, zhonglei)` | 把一个种类标记为见过 |
| `register_caught(player, zhonglei)` | 把一个种类标记为捕获过（也见过） |
| `seen_count(player)`、`caught_count(player)` | 有多少个基础种类 |

### 示例

```python
print(f"{game.pokedex.caught_count(player)} 只已捕获\n")
```

### 你能用它做什么

图鉴界面、成就奖励（例如在 `caught` 的 observer 里）。

### 替换

调用它的事件。

### 库内部使用者

事件 `evolution`、`pokemon_received`、`trade_completed` 和 `egg_hatched`（`register_caught`）。

## ObedienceService: `obedience`

保存**宝可梦服从你的最高等级**。从 10（`game.json` 里的 `baseObedienceLevel`）开始，随徽章提高。

### 方法

| 方法 | 作用 |
|---|---|
| `level(player)` | 当前等级 |
| `raise(player, dengji)` | 提高它（从不降低），最高到 `maxLevel` |
| `obeys(player, pokemon)` | 如果宝可梦服从则为 `true`：它是你训练的（你是它的原训练家），或者它的等级不超过服从等级 |

这个等级来自 `badge_earned`：颁发徽章的人在他的 JSON 里有 `"obedienceLevel"`（从 1 到 `maxLevel`；`VictoryEvent` 把它作为 `amount` 传递，联盟传递最大值）。**战斗引擎还没有应用不服从**：`obeys` 是给你在自己的 controller 里实现它用的。

### 示例

```python
if not game.obedience.obeys(player, pokemon):
    xianshiBuFucong(pokemon)
```

## BreedingService: `breeding`

### 方法

| 方法 | 作用 |
|---|---|
| `compatible(a, b)`、`egg_chance_percent(a, b)` | 用来告诉玩家这一对合不合适 |
| `deposit(player, suoyin)`、`withdraw(player, weizhi)` | 培育屋 |
| `step(player, bushu)` | 让培育屋推进 |
| `has_egg(player)`、`collect_egg(player)` | 准备好的蛋 |
| `step_eggs(player, bushu)` | 让队伍里的蛋推进，返回孵化了的那些 |
| `make_egg(player, a, b)` | 立刻得到一颗蛋 |

执行 `egg_hatched`，它把种类记入图鉴，并把亲密度提高到至少 120。步数会随 `exploration.step` 自己推进。

### 示例

```python
game.breeding.deposit(player, 1)
game.breeding.deposit(player, 1)
game.breeding.step(player, 1000)
if game.breeding.has_egg(player):
    game.breeding.collect_egg(player)
```

### 替换

概率和步数在 `config/game.json` 里。要改变每一步发生的事，替换 `step_taken`。

### 库内部使用者

`step_taken`。

## PokemonTradeService: `pokemon_trade`

`can_trade(a, i, b, j)` 和 `trade(a, i, b, j)`。让通过交换进化的宝可梦进化。为双方各执行一次 `trade_completed`。

### 示例

```python
other = game.trainer_factory.create_player("friend", "Blue")
other.receive_pokemon(game.pokemon_factory.create("kadabra", 30))
if game.pokemon_trade.can_trade(player, 0, other, 0):
    game.pokemon_trade.trade(player, 0, other, 0)
```

### 你能用它做什么

和 NPC 交换，或者在两个存档之间交换。

### 替换

不行。

### 库内部使用者

无。一个包装器就够了。
