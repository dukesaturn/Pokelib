# 6. 模型

[← 参考](00-index.md) · [Italiano](../../../../it/porting/python/reference/06-models.md) · [English](../../../../en/porting/python/reference/06-models.md) · [Français](../../../../fr/porting/python/reference/06-models.md) · [Español](../../../../es/porting/python/reference/06-models.md) · [Deutsch](../../../../de/porting/python/reference/06-models.md) · [日本語](../../../../ja/porting/python/reference/06-models.md)

模型是服务交给你的对象。它们不能被替换：由库创建。要添加你自己的信息，可以用标记、`GameState.set_setting`，或者另外维护一张你自己的 map。

**本页内容**

| 条目 | 用途 |
|---|---|
| [Pokemon](#pokemon) | 一只活着的宝可梦 |
| [Trainer, Player, Npc](#trainer-player-npc) | 训练家和玩家 |
| [Bag, PcStorage, DayCare, Pokedex](#bag-pcstorage-daycare-pokedex) | 背包、电脑、培育屋和图鉴 |
| [GameState](#gamestate) | 会被保存的游戏进程 |
| [游戏数据](#游戏数据) | 只读，来自 `data` |
| [世界](#世界) | 位置、方向和地图视图 |
| [战斗](#战斗) | 0 号一方是你，1 号一方是对手 |
| [错误](#错误) | 越界的索引和负的数量会抛出标准异常 |

## Pokemon

一只活着的宝可梦。用 `pokemon_factory` 创建。

| 分组 | 方法 |
|---|---|
| 身份 | `species`、`base_species`、`nature`、`nickname`、`set_nickname`、`gender`、`ability_id`、`shiny`、`owner_id`、`original_trainer_id`、`original_trainer_name`、`original_trainer_number` |
| 成长 | `level`、`max_level`、`experience`、`experience_for_next_level`、`gain_experience` |
| 能力值 | `stats`、`stat`、`ivs`、`evs`、`ev`、`total_evs`、`add_ev` |
| 健康 | `hp`、`max_hp`、`is_fainted`、`take_damage`、`heal`、`revive`、`restore_fully` |
| 状态 | `status`、`can_have_status`、`set_status`、`clear_status` |
| 招式 | `moves`、`knows_move`、`can_learn_by_machine`、`has_free_move_slot`、`learn_move`、`replace_move`、`can_forget_move`、`use_pp`、`restore_pp`、`raise_max_pp`、`relearnable_moves` |
| 等待中的招式 | `pending_moves`、`learn_pending_move`、`discard_pending_move` |
| 道具和亲密度 | `held_item_id`、`set_held_item`、`friendship`、`change_friendship` |
| 蛋 | `is_egg`、`egg_steps`、`step_egg` |
| 进化 | `level_evolution`、`item_evolution`、`friendship_evolution`、`trade_evolution`、`evolve_to` |
| 战斗 | `transform_into`、`override_move`、`assume_form`、`revert_transform`、`is_transformed`、`is_battle_form` |
| 复制 | `snapshot` |

**你能用它做什么：** 概要界面、经验条、「想要学一个招式」、招式回想。

```python
pokemon = player.party_member(0)
pokemon.set_nickname("火焰")
if pokemon.pending_moves:
    pokemon.learn_pending_move(pokemon.pending_moves[0], 0)
```

模型的方法不执行事件。要进化或改变亲密度，请用服务。

## Trainer, Player, Npc

`Trainer` 是基类。

| 通用 | 方法 |
|---|---|
| 身份 | `id`、`gender` |
| 金钱和背包 | `money`、`add_money`、`spend_money`、`bag` |
| 队伍 | `party`、`party_member`、`party_full`、`add_to_party`、`remove_from_party`、`swap_party`、`first_able_index`、`able_count`、`has_able_pokemon`、`heal_all` |

| 仅 `Player` | 方法 |
|---|---|
| 名字、训练家 ID 和收藏 | `name`、`trainer_number`、`set_trainer_number`、`pokedex`、`pc`、`day_care` |
| 接收 | `receive_pokemon`、`deposit_to_pc`、`withdraw_from_pc` |
| 徽章和标记 | `add_badge`、`has_badge`、`badges`、`flags`、`has_flag`、`set_flag`、`clear_flag` |
| 位置 | `location`、`facing`、`front`、`last_center` |
| 服从和电脑 | `obedience_level`、`pc_items`（放进电脑的道具） |
| 世界 | `visited_maps`、`has_visited`、`mark_visited`、`repel_steps`、`tile_changes`、`change_tile` |

| 仅 `Npc` | 方法 |
|---|---|
| 数据 | `name_key`、`trainer_class`、`reward`、`ai_id`、`active_per_side`、`dialogue_key` |

```python
player.swap_party(0, 1)
for badge in player.badges:
    print(badge)
```

模型的 `set_flag` 不检查名字。`story.set` 会检查。

## Bag, PcStorage, DayCare, Pokedex

| 模型 | 方法 |
|---|---|
| `Bag` | `add`、`can_add`、`remove`、`count`、`has`、`empty`、`pocket(fenlei)`、`entries` |
| `PcStorage` | `box_count`、`box_size`、`count`、`count_in_box`、`is_full`、`at`、`deposit`、`deposit_at`、`withdraw` |
| `DayCare` | `pokemon`、`full`、`empty`、`has_egg`、`egg`、`steps` |
| `Pokedex` | `status`、`mark_seen`、`mark_caught`、`seen_count`、`caught_count`、`total_species`、`entries` |

```python
for entry in player.bag.pocket(pokelib.ItemCategory.BALL):
    print(f"{entry.item_id} x{entry.quantity}")
print(f"{player.pokedex.caught_count}/{player.pokedex.total_species}")
```

## GameState

整个游戏进程：它就是被保存的东西。它是一个容器，把玩家、游戏时间、世界时间和你的设置放在一起，所以保存只要一行。用 `new_game` 创建。完整的说明见[库是怎么思考的](../guide/00-concepts.md#gamestate整个游戏进程)。

| 方法 | 作用 |
|---|---|
| `player` | 玩家 |
| `play_time_seconds`、`add_play_time` | 游戏时间 |
| `game_seconds`（可赋值） | 游戏时钟 |
| `setting`、`set_setting`、`clear_setting`、`settings` | 你自己的数据，文本对文本 |

```python
state.set_setting("difficulty", "hard")
difficulty = state.setting("difficulty", "normal")
```

## 游戏数据

只读，来自 `data`。

| 类型 | 包含 |
|---|---|
| `SpeciesData` | 属性、基础能力值、特性、升级招式（`learnset`）、TM/HM 招式（`machine_moves`）、进化、形态、遭遇、蛋 |
| `MoveData` | 属性、类别、威力、命中、PP、优先度、目标、效果 |
| `AbilityData` | 效果 |
| `ItemData` | 分类、价格、效果、携带道具、钓竿、驱虫喷雾 |
| `Nature` | 上升和下降的能力值 |
| `GrowthRate` | 每级的经验值 |
| `TypeChart` | 属性和相克 |
| `TrainerData` | 队伍、背包、奖金、AI、对话、`obedience_level`（用于颁发徽章的人） |
| `ShopData`、`QuestData` | 商品；条件、目标和奖励 |
| `GameConfig`、`BattleConfig`、`WorldConfig`、`NewGameConfig` | 数值规则 |

效果是不同的类，每种一个。用 `isinstance` 可以知道一个招式做什么：

```python
for effect in game.data.move("ember").effects:
    if isinstance(effect, pokelib.InflictStatusEffect):
        print(pokelib.status_id(effect.status), f"{effect.chance_percent}%")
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

```python
view = game.exploration.view(player)

for y in range(view.height):
    for x in range(view.width):
        print(view.tiles[y * view.width + x], end=" ")
```

## 战斗

| 类型 | 包含 |
|---|---|
| `Battle` | 只读的状态：`turn`、`trainer(fang)`、`active(fang, weizhi)`、`stage`、`weather`、`terrain`、`is_trapped`、`log`、`history` |
| `BattleAction` | `fight`、`switch_to`、`use_item`、`throw_ball`、`run`，带 `.from(weizhi)` 和 `.at(fang, weizhi)` |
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
