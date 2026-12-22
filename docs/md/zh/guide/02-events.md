# 2. 事件：游戏的规则

[目录](../00-index.md) · [事件参考](../reference/07-events.md) · [Italiano](../../it/guide/02-events.md) · [English](../../en/guide/02-events.md) · [Français](../../fr/guide/02-events.md) · [Español](../../es/guide/02-events.md) · [Deutsch](../../de/guide/02-events.md) · [日本語](../../ja/guide/02-events.md)

事件是一个小类，它说明**在某个时刻会发生什么**：当你获胜、当你购买、当你进入一张地图。库已经注册了 46 个现成的事件。你可以替换它们、扩展它们，或者在旁边放上你自己的事件。

这是不碰库就让游戏变成你自己的游戏的主要方式。

## 它是怎么工作的

```mermaid
flowchart LR
    tu["你的游戏：shops().buy"] --> servizio["服务检查是否可以"]
    servizio --> evento["事件 shop_bought"]
    evento --> effetto["金钱和道具发生变动"]
```

服务负责检查。事件负责行动。如果你改变了事件，就改变了规则。

## 你的第一个事件

三步：写这个类，在启动时注册它，然后让它触发。

```cpp
#include "pokelib/events/StandardEvents.hpp"

class WenHeShiBai final : public pokelib::IGameEvent {
public:
    std::string id() const override {
        return pokelib::DefeatEvent::kId;
    }

    void run(pokelib::EventContext& c) override {
        c.player.healAll();
    }
};
```

```cpp
game->events().replace(std::make_unique<WenHeShiBai>());
```

从现在起，战败不再损失金钱，也不会把你送走。

| 方法 | 什么时候用 |
|---|---|
| `replace` | 用于已经存在的 id（所有标准事件） |
| `add` | 用于你自己的新 id。如果已经存在就报错 |
| `run(player, id, zhuti)` | 手动触发它。如果 id 不存在就报错 |

请在 **`createGameContext` 之后立刻**注册你的事件，要在 `newGame` 和读取游戏进程之前。

## `run` 里收到什么

| 字段 | 是什么 |
|---|---|
| `c.game` | 所有服务 |
| `c.player` | 玩家 |
| `c.subject` | 说的是什么：种类、道具、地图、训练家 |
| `c.index` | 需要时，是在队伍中的位置 |
| `c.amount` | 一个数量，例如你买了多少个 |

## 在保留基本规则的同时添加内容

`replace` 会扔掉自带的规则。要保留它，就在你的事件里调用它：

```cpp
class DituYinyue final : public pokelib::IGameEvent {
public:
    std::string id() const override {
        return pokelib::MapEnterEvent::kId;
    }

    void run(pokelib::EventContext& c) override {
        base_.run(c);
        std::cout << "音乐：" << c.subject << '\n';
    }

private:
    pokelib::MapEnterEvent base_;
};
```

```cpp
game->events().replace(std::make_unique<DituYinyue>());
```

每个 id **只有一个事件**。如果你想要两种反应，就把它们放在同一个类里。

## 给你的事件它所需要的东西

你的事件是你自己的对象：把你的音频系统、菜单，或者任何你想要的东西，通过构造函数传给它。

```cpp
struct Shengyin {
    void bofang(const std::string& mingzi) {
        std::cout << "声音 " << mingzi << '\n';
    }
};

class HuizhangHaojiao final : public pokelib::IGameEvent {
public:
    explicit HuizhangHaojiao(Shengyin& shengyin) : shengyin_(shengyin) {}

    std::string id() const override {
        return pokelib::BadgeEarnedEvent::kId;
    }

    void run(pokelib::EventContext& c) override {
        base_.run(c);
        shengyin_.bofang("huizhang_" + c.subject);
    }

private:
    Shengyin& shengyin_;
    pokelib::BadgeEarnedEvent base_;
};
```

```cpp
Shengyin shengyin;
game->events().replace(std::make_unique<HuizhangHaojiao>(shengyin));
```

`shengyin` 的寿命必须和 `game` 一样长。

## 有哪些时刻

id `shop_bought` 对应类 `pokelib::ShopBoughtEvent`，带有常量 `kId`。所有事件都是这样。

### 包含规则的事件

如果你替换了它们，**那件事就得由你来做**。

| Id | 触发时机 | 自带的规则 |
|---|---|---|
| `new_game` | `newGame` | `newgame.json` 里的初始配置 |
| `defeat` | `defeat().resolve` | 扣钱、治疗、把你送回去 |
| `victory` | 你打败了一个训练家 | 进化、标记、徽章 |
| `wild_victory`、`caught`、`fled` | 一场野生战斗结束 | 进化 |
| `level_up` | 升了一级 | 亲密度增加 |
| `pokemon_fainted` | 你的一只宝可梦倒下 | 亲密度 -1 |
| `evolution` | 一次进化 | 图鉴 |
| `step_taken` | 走了一步 | 培育屋和蛋 |
| `egg_hatched` | 一颗蛋孵化 | 图鉴、亲密度 120 |
| `shop_bought`、`shop_sold` | `shops().buy`、`sell` | 金钱和道具发生变动 |
| `center_healed` | `center().heal` | 治疗，并记住这个中心 |
| `pc_deposit`、`pc_withdraw` | `center().deposit`、`withdraw` | 移动宝可梦 |
| `quest_started`、`quest_completed` | `quests()` | 开始、发放奖励并结束 |
| `pokemon_received`、`trade_completed` | 赠送和交换 | 图鉴 |
| `starter_chosen` | `gifts().chooseStarter` | 标记 `has_starter` |
| `map_enter` | 你到达一张地图 | 已访问的地图，对飞行有用 |
| `building_enter`、`building_exit`、`fly_to` | 建筑和飞行 | 让玩家转向；`fly_to` 还会把他移到目的地 |
| `game_loaded` | 你读取了一局游戏 | 如果地图已经不存在，就回到起点 |
| `item_found` | 你从地上捡起一个道具 | 放进背包，背包满了就放进电脑 |
| `badge_earned` | 新的徽章 | 提高服从等级（等级来自道馆馆主） |
| `pc_opened` | `center().openPc` | 打开有空位的那个盒子的电脑 |
| `heal_party`、`hall_of_fame` | 你把它们放在某张地图上 | 治疗；联盟的奖励 |

### 等着你来填充的事件

自带的情况下它们什么都不做。它们是留给文本、声音、场景和目标的位置，并且可以被[观察](#从游戏中观察事件)。

| Id | 触发时机 |
|---|---|
| `map_exit` | 你离开一张地图 |
| `talk` | 你和某人说话 |
| `status_applied`、`status_cured` | 你的一只宝可梦在战斗中获得或失去一种状态（`subject` 是状态的 id） |
| `shiny_found` | 出现了异色宝可梦 |
| `trainer_challenged` | 一场挑战开始 |
| `game_won` | 联盟获胜 |
| `level_cap_reached`、`move_learn_requested` | 达到最高等级、有招式在等待学习 |
| `friendship_changed`、`item_used` | 亲密度、使用了道具 |
| `field_move_used` | 冲浪之类 |
| `time_of_day_changed` | 时间段改变 |
| `story_flag_set`、`game_saved` | 新的标记、存档 |

## 从游戏中观察事件

空的事件也可以被观察：游戏订阅之后，会在**每个**事件**之后**收到一条通知，不管是哪个事件，带有 id、`subject`、`index` 和 `amount`。

```cpp
const int handle = game->events().addObserver(
    [](const pokelib::EventNotice& notice, const pokelib::Player& player) {
        if (notice.id == "badge_earned")
            xianshiHuizhang(notice.subject);
        if (notice.id == "map_enter")
            qieHuanYinyue(notice.subject);
    });
```

`removeObserver(handle)` 把它取消。这个函数运行在触发事件的线程上：用 `battleSessions()` 时，战斗中的事件来自战斗线程，所以要把消息放进队列，而不是在那里绘制。

## 为什么我的事件没有触发

事件是从**服务**触发的。如果你调用模型或者更底层，就绕过了它们。

| 如果你调用 | 不会触发 | 改为调用 |
|---|---|---|
| `pokemon.evolveTo` | `evolution` | `evolutions().evolve` |
| `pokemon.changeFriendship` | `friendship_changed` | `friendship().change` |
| `player.receivePokemon` | `pokemon_received` | `gifts().give` |
| `player.depositToPc` | `pc_deposit` | `center().deposit` |
| `player.setFlag` | `story_flag_set` | `story().set` |
| `world().move` | `step_taken`、`map_enter` | `exploration().step` |
| `itemService().useFromBag` | `item_used` | `itemService().useOnParty` |
| 对野生宝可梦用 `battleEngine().run` | `wild_victory`、`caught`、`fled` | 再加上 `exploration().finishWild` |
| `saveService().save` | `game_saved` | `saveService().saveGame` |

用 `battleSessions()` 时，战斗运行在另一个线程上，战斗期间触发的事件也是如此。

## 地图上的事件

它们是带有你自己 id 的事件，写在地图的文件里：一块牌子、一次剧情遭遇、初始宝可梦。见[人物、地点和故事](11-places-and-people.md#事件)。

## 另外两种「事件」

| 名称 | 是什么 | 在哪里 |
|---|---|---|
| `BattleEvent` | 战斗的一条消息（「使用了火花」），要展示出来 | [战斗](06-battles.md#显示事件) |
| `IDescriptiveEvent` | 世界静止时的一个场景（开场、仪式） | [场景](11-places-and-people.md#让世界停下来的场景) |

## 改变其他东西

事件覆盖的是规则。至于其他一切：

| 我想改变 | 怎么做 |
|---|---|
| 数字、种类、地图、文本 | [JSON 数据](09-your-content.md) |
| 战斗中的选择 | 你自己的 `IBattleController` |
| 对手的 AI | `battleAis().add`，见[这里](06-battles.md#对手ai) |
| 一个动作什么时候被允许 | 你自己的一个[包装服务的类](../reference/00-index.md#包装器) |

服务不能在库内部被替换：`createGameContext` 自己创建它们。

继续：[3. 宝可梦](03-pokemon.md)
