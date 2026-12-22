# 7. 事件

[← 参考](00-index.md) · [Italiano](../../it/reference/07-events.md) · [English](../../en/reference/07-events.md) · [Français](../../fr/reference/07-events.md) · [Español](../../es/reference/07-events.md) · [Deutsch](../../de/reference/07-events.md) · [日本語](../../ja/reference/07-events.md)

有三类事件，彼此不同。

| 类别 | 是什么 | 你编写它是为了 |
|---|---|---|
| `IGameEvent` | 在某个时刻触发的规则 | 改变会发生的事 |
| `BattleEvent` | 来自战斗的一条消息 | 展示战斗 |
| `IDescriptiveEvent` | 世界静止时的场景 | 讲述故事 |

**本页内容**

| 条目 | 用途 |
|---|---|
| [IGameEvent](#igameevent) | 一个动作的规则（你可以替换它） |
| [战斗事件](#战斗事件) | 由 `IBattleObserver` 接收 |
| [场景](#场景) | 见 [IDescriptiveEventService](05-story-places.md#idescriptiveeventservice-descriptiveevents) |

## IGameEvent

它有两个方法：`id()` 和 `run(context)`。`EventContext` 带有 `game`、`player`、`subject`、`index`（队伍中的位置，或 `kNoPartyIndex`）和 `amount`（一个数量）。

每次执行之后，玩家会得到标记 `event:<id>`。

### 标准事件

当你创建上下文时，它们**已经全部注册好了**。用 `replace` 修改；`add` 只用于你自己的 id。

替换一个事件意味着替换它的规则。如果你重写了 `shop_bought` 而不扣钱，那么购买就不花钱，也什么都不会交付。

每个事件的类以它的 id 命名（`shop_bought` 是 `ShopBoughtEvent`），并带有常量 `kId`。用 `pokelib/events/StandardEvents.hpp` 全部包含进来。

#### 游戏进程和战斗

| Id | 什么时候 | `subject` | 默认做什么 |
|---|---|---|---|
| `new_game` | `newGame` | | `newgame.json` 里的队伍、背包、金钱、标记和位置 |
| `defeat` | `defeat().resolve` | | 扣钱、治疗、移动 |
| `victory` | 打败了训练家 | 训练家 id | 进化、标记、徽章 |
| `wild_victory`、`caught`、`fled` | 野生战斗结束 | 种类 | 进化 |
| `trainer_challenged` | 挑战开始 | 训练家 id | 无 |
| `level_up` | 升级（`index`） | 种类 | 亲密度 |
| `level_cap_reached` | 达到最高等级（`index`） | 种类 | 无 |
| `move_learn_requested` | 战斗中有招式在等待 | 种类 | 无 |
| `pokemon_fainted` | 你的一只宝可梦倒下（`index`） | 种类 | 亲密度 -1 |
| `evolution` | 进化之后 | 新种类 | 记入图鉴 |
| `status_applied` | 你的一只宝可梦在战斗中陷入状态（`index`） | 状态 id | 无 |
| `status_cured` | 你的一只宝可梦在战斗中从状态中恢复（`index`） | 状态 id | 无 |
| `badge_earned` | 新徽章（`amount` = 等级） | 徽章 id | **提高服从等级** |

`wild_victory`、`caught` 和 `fled` 在使用 `battleSessions().wild` 或 `exploration().finishWild` 时触发。

#### 世界

| Id | 什么时候 | `subject` | 默认做什么 |
|---|---|---|---|
| `step_taken` | 每一步 | 地图 id | 培育屋和蛋 |
| `map_enter` | 换地图 | 地图 id | 把地图记为已访问 |
| `map_exit` | 换地图 | 地图 id | 无 |
| `building_enter`、`building_exit` | 建筑 | 建筑 id | 让玩家朝上或朝下 |
| `talk` | 对话 | 文本的键 | 无 |
| `item_found` | 捡到物品（`amount`） | 道具 id | **背包**，满了就进电脑 |
| `shiny_found` | 野生异色 | 种类 | 无 |
| `field_move_used` | 用于移动的招式 | 招式 id | 无 |
| `fly_to` | 飞行 | 地图 id | 把玩家移到目的地并让他朝下 |
| `time_of_day_changed` | 时间段改变 | 时间段 id | 无 |

#### 地点、收集和故事

| Id | 什么时候 | `subject` | 默认做什么 |
|---|---|---|---|
| `shop_bought` | `shops().buy`（`amount`） | 道具 id | **付款并交付** |
| `shop_sold` | `shops().sell`（`amount`） | 道具 id | **拿走道具并收款** |
| `center_healed` | `center().heal` | 地图 id | **治疗**并记住中心 |
| `pc_opened` | `center().openPc` | 地图 id | **打开有空位的盒子** |
| `pc_deposit` | `center().deposit`（`index`） | 种类 | **寄存** |
| `pc_withdraw` | `center().withdraw`（`index` 盒子、`amount` 格子） | 种类 | **取出** |
| `quest_started` | `quests().start` | 任务 id | **开始**任务 |
| `quest_completed` | `quests().complete` | 任务 id | **奖励**并结束 |
| `pokemon_received` | `gifts().give` | 种类 | 图鉴 |
| `starter_chosen` | `gifts().chooseStarter` | 种类 | 标记 `has_starter` |
| `trade_completed` | 交换，每位玩家一次 | 收到的种类 | 图鉴 |
| `egg_hatched` | 蛋孵化（`index`） | 种类 | 图鉴、亲密度 120 |
| `item_used` | `useOnParty` | 道具 id | 无 |
| `friendship_changed` | 亲密度（`index`） | 种类 | 无 |
| `story_flag_set` | 新标记 | 标记 | 无 |
| `game_won` | 联盟获胜 | `champion` | 无 |
| `game_saved` | `saveGame` | 地图 id | 无 |
| `game_loaded` | 读取 | | 如果地图不存在，把你带回起点 |
| `heal_party` | 来自地图 | | 治疗队伍 |
| `hall_of_fame` | 来自地图 | | `champion` 徽章、20000、`game_won` |

「无」的事件是为了让你来填充（文本、声音、场景），也可以在不替换它们的情况下[观察](../guide/02-events.md#从游戏中观察事件)它们。

### 声明

```cpp
inline constexpr std::size_t kNoPartyIndex = static_cast<std::size_t>(-1);

struct EventPayload {
    std::string subject;
    std::size_t index = kNoPartyIndex;
    int amount = 0;
};

struct EventContext {
    IGameContext& game;
    Player& player;
    std::string subject;
    std::size_t index = kNoPartyIndex;
    int amount = 0;
};

class IGameEvent {
public:
    std::string id() const;
    void run(EventContext& context);
};
```

### 示例

从零替换：

```cpp
class SoftDefeat final : public IGameEvent {
public:
    std::string id() const override {
        return DefeatEvent::kId;
    }

    void run(EventContext& context) override {
        context.player.healAll();
    }
};
```

```cpp
game.events().replace(std::make_unique<SoftDefeat>());
```

保留基本规则并添加一条：

```cpp
class VictoryWithPrize final : public IGameEvent {
public:
    std::string id() const override {
        return VictoryEvent::kId;
    }

    void run(EventContext& context) override {
        standard_.run(context);
        context.player.bag().add("potion", 1);
    }

private:
    VictoryEvent standard_;
};
```

```cpp
game.events().replace(std::make_unique<VictoryWithPrize>());
```

给一个什么都不做的事件添加内容，只要替换它即可：

```cpp
class MapMusic final : public IGameEvent {
public:
    std::string id() const override {
        return MapEnterEvent::kId;
    }

    void run(EventContext& context) override {
        standard_.run(context);
        std::cout << "音乐：" << context.subject << "\n";
    }

private:
    MapEnterEvent standard_;
};
```

```cpp
game.events().replace(std::make_unique<MapMusic>());
```

每个 id **只有一个事件**。如果你需要两种反应，就把它们放在同一个类里。

### 地图事件

它们是带有你自己 id 的事件，写在地图里：踩上去或按行动键时触发。文本是键 `event.<id>`。`events().missing()` 列出被你忘掉的那些。见[指南](../guide/11-places-and-people.md#编写一个事件)。

### 你能用它做什么

成就、按地图播放音乐、统计、自动存档、你自己的经济规则。

## 战斗事件

由 `IBattleObserver` 接收。`describeBattleEvent(shijian, localization)` 把它们变成句子。

| 时刻 | 键 |
|---|---|
| 开始和结束 | `start_wild`、`start_trainer`、`battle_won`、`battle_lost`、`ran_away`、`cannot_escape`、`money_gained` |
| 场上 | `send_out`、`switch_out`、`fainted`、`form_changed`、`transformed`、`move_copied` |
| 招式 | `move_used`、`missed`、`no_effect`、`no_moves_left`、`charging`、`hit_count`、`one_hit_ko` |
| 伤害 | `damage`、`critical`、`super_effective`、`not_very_effective`、`drained`、`recoil`、`hurt_itself`、`residual_damage` |
| 状态 | `status_inflicted`、`status_failed`、`status_cured`、`asleep`、`woke_up`、`frozen_solid`、`thawed`、`full_paralysis`、`flinched` |
| 临时状态 | `confusion_inflicted`、`confused`、`confusion_ended`、`infatuated`、`in_love`、`immobilized_by_love`、`trapped`、`trap_damage`、`trap_ended` |
| 能力值 | `stat_rose`、`stat_rose_sharply`、`stat_fell`、`stat_fell_sharply`、`stat_cant_go_higher`、`stat_cant_go_lower` |
| 防护 | `protect_up`、`protected`、`protect_failed`、`screen_up`、`screen_ended` |
| 天气和场地 | `weather_started`、`weather_ended`、`weather_damage`、`terrain_started`、`terrain_ended`、`terrain_heal`、`terrain_blocked` |
| 特性和道具 | `ability_activated`、`ability_immune`、`ability_blocked`、`held_item_used`、`held_item_heal`、`held_item_survived`、`held_item_recoil`、`held_item_contact` |
| 背包和捕获 | `item_used`、`foe_item_used`、`hp_restored`、`revived`、`ball_thrown`、`ball_shakes`、`broke_free`、`caught`、`sent_to_pc` |
| 成长 | `exp_gained`、`level_up`、`move_learned`、`wants_to_learn` |

最常见的参数是 `side`、`slot`、`index`、`species`、`nickname`、`hp`、`maxHp`、`move` 和 `amount`。读取之前先用 `has` 检查。

**替换：** 句子在 `locales/` 的 `battle.<键>` 条目里修改。键是固定的。

## 场景

见 [IDescriptiveEventService](05-story-places.md#idescriptiveeventservice-descriptiveevents)。可以添加但不能替换。没有现成的场景。
