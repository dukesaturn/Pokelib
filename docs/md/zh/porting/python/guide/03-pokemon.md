# 3. 宝可梦

[Italiano](../../../../it/porting/python/guide/03-pokemon.md) · [English](../../../../en/porting/python/guide/03-pokemon.md) · [Français](../../../../fr/porting/python/guide/03-pokemon.md) · [Español](../../../../es/porting/python/guide/03-pokemon.md) · [Deutsch](../../../../de/porting/python/guide/03-pokemon.md) · [日本語](../../../../ja/porting/python/guide/03-pokemon.md) · [目录](../00-index.md)

`Pokemon` 是一个完整的对象：它有能力值、招式、经验值和健康状态。由工厂创建它，之后你直接和它对话。

## 要点

| 我想要…… | 使用 |
|---|---|
| 创建一只宝可梦 | `pokemon_factory.create("pikachu", 12)` |
| 决定它的细节 | `pokemon_factory.create(spec)` |
| 让它进化 | `evolutions.evolve(player, 0)` |
| 提高亲密度 | `friendship.change(player, 0, 5)` |
| 治疗它 | `pokemon.restore_fully()` |

- **会触发的事件：** `level_up`、`evolution`、`friendship_changed`
- **你可以改变：** 用[事件](02-events.md)改变升级和进化的效果；上限在 `game.json` 里
- **全部细节：** [服务](../reference/02-pokemon-trainers.md)、[`Pokemon` 模型](../reference/06-models.md)

## 创建一只

```python
factory = game.pokemon_factory
putong = factory.create("charmander", 5)
```

如果你想决定细节（一只传说宝可梦、一份赠礼、对手的初始宝可梦），就填写一个 `PokemonSpec`。你没写的一切，都会替你选好。

```python
spec = pokelib.PokemonSpec()
spec.species_id = "pikachu"
spec.level = 12
spec.nickname = "火花"
spec.nature_id = "jolly"
spec.gender = pokelib.Gender.FEMALE
spec.shiny = True
spec.held_item_id = "oran_berry"
spec.moves = ["thunder_shock", "quick_attack"]
huohua = game.pokemon_factory.create(spec)
```

你也可以固定 `ivs` 和 `ability_id`。如果没有 `moves`，它就会掌握该种类到那个等级为止学会的最后四个招式。

## 读取它（用于界面）

| 你想显示 | 调用 |
|---|---|
| 名字和种类 | `nickname`、`species.id` |
| 等级和经验值 | `level`、`experience`、`experience_for_next_level` |
| 健康 | `hp`、`max_hp`、`is_fainted`、`status` |
| 能力值 | `stat(pokelib.Stat.ATTACK)`、`ivs`、`evs` |
| 性格 | `nature`、`gender`、`ability_id`、`shiny` |
| 招式 | `moves`（id、当前 PP 和最大 PP） |
| 其余 | `held_item_id`、`friendship`、`original_trainer_id` |

记住，这些都是 **id**：文本要从[本地化](07-text-and-random.md)得到。

## 健康和状态

```python
pokemon.take_damage(10)  # 返回实际造成的伤害
pokemon.heal(20)
pokemon.set_status(pokelib.Status.POISON)  # 如果它不能获得这个状态就返回 False
pokemon.restore_fully()  # HP、状态和 PP
```

- 一只宝可梦同一时间只有一种状态：灼伤、冰冻、麻痹、中毒、剧毒或睡眠。
- 有些属性是免疫的（火属性不会被灼伤）。清单在数据里。
- HP 为 0 时它就失去战斗能力；`revive(hp)` 让它复活。

## 经验值、等级和新招式

战斗中，经验值会自动到来。在战斗之外，由你来给：

```python
jieguo = pokemon.gain_experience(5000)
for zhaoshi in jieguo.learned_moves:
    ...  # 宣布：学会了……
```

如果四个格子都满了，新招式会**等待**：问问玩家该怎么办。

```python
while pokemon.pending_moves:
    zhaoshi = pokemon.pending_moves[0]
    if pokemon.can_forget_move(0):
        pokemon.learn_pending_move(zhaoshi, 0)  # 取代第一个
    else:
        pokemon.discard_pending_move(zhaoshi)  # 或者放弃
```

HM 招式不能被遗忘：`can_forget_move` 就是为此而存在的。

**招式回想：** `relearnable_moves()` 列出这只宝可梦可以重新学回的招式。你可以在游戏里把它做成一个角色，然后使用 `learn_move`（有空格子）或 `replace_move(geizi, zhaoshi)`。

## 进化

对队伍里的宝可梦，使用 `evolutions` 服务：它让宝可梦进化，把这个种类记入图鉴，并执行事件 `evolution`。

```python
jinhua = game.evolutions
xin = jinhua.pending(player, 0)  # 它能因为等级而进化吗？
if xin:
    # 显示动画，允许取消
    jinhua.evolve(player, 0)
jinhua.evolve_to(player, 0, "raichu")  # 种类由你决定
```

对于进化石，使用[道具](05-items.md)。手里拿着宝可梦时，你也可以询问其他的触发条件：`item_evolution("fire_stone")` 和 `friendship_evolution("night")`。通过交换进行的进化由[交换服务](04-trainers.md#交换)来应用。

**注意：** 一场顺利结束的战斗之后（训练家、野生、捕获、逃跑），标准事件会让准备好的宝可梦自己进化。如果你想向玩家确认，就替换 `victory`、`wild_victory`、`caught` 和 `fled`（[怎么做](11-places-and-people.md#现成的事件)）。

## 亲密度

`friendship` 的范围是 0 到 255。每升一级它自己会上升，宝可梦倒下时下降 1，刚出生的宝可梦至少从 120 开始。这些都是[标准事件](11-places-and-people.md#现成的事件)：你可以替换它们。

要用你自己的东西（按摩、树果、散步）来提高它，就走服务：

```python
game.friendship.change(player, 0, 5)
```

## 不同的形态

地区形态或者其他形态，仅仅是另一个带有自己文件的种类。只在战斗中出现的形态（下雨时、带着超级石、HP 很低时）在[这里](09-your-content.md#战斗中的形态)讲解。

示例：`pokemon_factory_example`、`collection_example`。

继续：[4. 训练家](04-trainers.md)
