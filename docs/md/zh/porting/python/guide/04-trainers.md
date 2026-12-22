# 4. 训练家、电脑、图鉴、交换和蛋

[Italiano](../../../../it/porting/python/guide/04-trainers.md) · [English](../../../../en/porting/python/guide/04-trainers.md) · [Français](../../../../fr/porting/python/guide/04-trainers.md) · [Español](../../../../es/porting/python/guide/04-trainers.md) · [Deutsch](../../../../de/porting/python/guide/04-trainers.md) · [日本語](../../../../ja/porting/python/guide/04-trainers.md) · [目录](../00-index.md)

训练家有两种：`Player`（玩游戏的人）和 `Npc`（其他人）。两者都有**队伍、背包和金钱**。

```python
wo = game.trainer_factory.create_player("player", "红")
duishou = game.trainer_factory.create_npc("rival_blue")  # 来自 data/trainers/
```

玩家有两个标识符。`id` 是你自己选的文本键（这里是 `"player"`）：用于宝可梦（`owner_id`）和存档。`trainer_number` 是**训练家 ID**：16 位随机的十进制数字，在 `Player` 创建时生成，并写入存档文件（`trainer_number`），所以它不会在每次读取时改变。没有这个字段的旧存档会得到一个新的；如果值不是 16 位，会抛出 `SaveError`。`Npc` 没有它；宝可梦会记住它们第一位训练家的名字和号码。

通常你不会这样创建玩家：你用 `game.new_game(...)`，它还会给玩家[初始配置](12-game-loop.md#新游戏)。

## 要点

| 我想要…… | 使用 |
|---|---|
| 给一只宝可梦 | `gifts.give(player, pokemon)` |
| 初始宝可梦 | `gifts.choose_starter(player, pokemon)` |
| 数据里的一个训练家 | `trainer_factory.create_npc("rival_blue")` |
| 交换 | `pokemon_trade.trade(a, 0, b, 0)` |
| 使用培育屋 | `breeding.deposit(player, 0)` |

- **会触发的事件：** `pokemon_received`、`starter_chosen`、`trade_completed`、`egg_hatched`
- **你可以改变：** 之后发生的事，用[事件](02-events.md)；蛋在 `game.json` 里
- **全部细节：** [服务](../reference/02-pokemon-trainers.md)、[模型](../reference/06-models.md)

## 队伍

```python
player.party  # 最多 6 只宝可梦
player.swap_party(0, 1)  # 改变顺序
player.party_member(0).heal(10)  # 修改一只宝可梦
player.able_count  # 有多少只能战斗
player.heal_all()  # 治疗所有
```

## 把一只宝可梦交给玩家

初始宝可梦、捕获、赠礼：调用永远只有一个。

```python
quxiang = player.receive_pokemon(game.pokemon_factory.create("pidgey", 4))
if quxiang == pokelib.ReceiveDestination.PC:
    ...  # 「已被送到电脑」
if quxiang == pokelib.ReceiveDestination.NONE:
    ...  # 没有空位
```

它先装满队伍，再装电脑，并把这个种类记入图鉴。

如果这是游戏中的某个时刻（一份赠礼、初始宝可梦），就走 `gifts`：它做同样的事，并执行事件，这样你就可以作出反应。

```python
game.gifts.give(player, game.pokemon_factory.create("eevee", 10))
# 设置 has_starter
game.gifts.choose_starter(player, game.pokemon_factory.create("squirtle", 5))
```

## 电脑

```python
player.deposit_to_pc(1)  # 如果它会是最后一只能战斗的，就返回 False
player.withdraw_from_pc(0, 0)  # 盒子 0，格子 0
p = player.pc.at(0, 0)
if p:
    ...  # p->get() 是那个格子里的宝可梦
```

电脑里也有道具（`player.pc_items`）。盒子的数量和大小在数据里。如果电脑只应该在中心里工作，就使用[中心服务](11-places-and-people.md#宝可梦中心和电脑)。

## 图鉴

每个种类都是未见过、已见过或已捕获。战斗会自动更新它。

```python
player.pokedex.mark_seen("mew")  # 例如在一段过场动画之后
player.pokedex.caught_count
for tiaomu in player.pokedex.entries():
    ...  # dexNumber, speciesId, status
```

一个种类的资料卡（身高、体重、特性、性别、蛋组、捕获率和描述）直接从数据读取，不需要额外的服务：

```python
species = game.data.species("bulbasaur")

species.height_dm       # 分米：7 = 0.7 米
species.weight_hg       # 百克：69 = 6.9 千克
species.abilities       # id；名字是 ability.<id>
species.male_percent    # 空 = 无性别
species.egg_groups      # id；名字是 egg_group.<id>
species.catch_rate

game.localization.text("species_description." + species.id)
```

## 金钱、徽章和步数

```python
player.add_money(500)
if player.spend_money(200):
    ...  # pagato
player.add_badge("boulder")
player.has_badge("boulder")
```

## NPC 训练家

他们写在数据里。一个 `Npc` 也会告诉你该怎么呈现他：

```python
wenben = game.localization
wenben.text(duishou.name_key)  # 名字
duishou.trainer_class  # 职业，用来选择精灵图
hang = duishou.dialogue_key("intro")
if hang:
    wenben.text(hang)
```

要把他们放到地图上并让他们向你挑战，见[第 11 章](11-places-and-people.md#地图上的训练家)。

## 交换

交换发生在两个玩家之间（两局游戏，或者一个被你构建成 `Player` 的 NPC）。

```python
pengyou = game.trainer_factory.create_player("pengyou", "绿")
pengyou.receive_pokemon(game.pokemon_factory.create("kadabra", 20))

jiaohuan = game.pokemon_trade
if jiaohuan.can_trade(player, 0, pengyou, 0):
    jieguo = jiaohuan.trade(player, 0, pengyou, 0)
    if jieguo.first_evolved_into:
        ...  # player 收到的那只宝可梦进化了
```

宝可梦会记住它的第一位训练家：`original_trainer_id`（文本键）、`original_trainer_name`（名字）和 `original_trainer_number`（16 位的训练家 ID，`Npc` 为空），通过交换触发的进化就发生在这里。把数据从一台机器带到另一台机器（网络、文件）是你的工作。

## 培育屋和蛋

培育屋在哪里由你决定；库负责处理里面发生的事。

```python
peiyuwu = game.breeding
peiyuwu.deposit(player, 0)  # 寄放第一只宝可梦（最多两只）
peiyuwu.deposit(player, 0)
peiyuwu.step(player, 1)  # 让培育屋推进一步
if peiyuwu.has_egg(player):
    peiyuwu.collect_egg(player)

for i in peiyuwu.step_eggs(player, 1):
    ...  # 位置 i 的蛋孵化了
peiyuwu.withdraw(player, 0)
```

- 两只宝可梦如果是一雄一雌，并且有共同的蛋组，就会产蛋（`compatible`）。
- 幼崽是母方的第一阶段进化形态，并继承一些 IV。
- 蛋（`is_egg`）不能战斗，也不能被治疗。
- 概率和所需的步数在 `config/game.json` 里调整。

如果你用 [`exploration.step`](12-game-loop.md) 移动玩家，培育屋和蛋已经会自己推进（事件 `step_taken`）：**不要**再调用 `step` 和 `step_eggs`，否则每一步都会被算两次。

示例：`trainer_factory_example`、`trade_example`、`breeding_example`。

继续：[5. 道具](05-items.md)
