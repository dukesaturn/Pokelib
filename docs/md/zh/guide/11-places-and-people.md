# 11. 人物、地点和故事

[Italiano](../../it/guide/11-places-and-people.md) · [English](../../en/guide/11-places-and-people.md) · [Français](../../fr/guide/11-places-and-people.md) · [Español](../../es/guide/11-places-and-people.md) · [Deutsch](../../de/guide/11-places-and-people.md) · [日本語](../../ja/guide/11-places-and-people.md) · [目录](../00-index.md)

在这里，地图活了起来。一切都挂接在地图和建筑上；你的游戏负责显示菜单。

## 要点

| 我想要…… | 使用 |
|---|---|
| 购买 | `shops().buy(player, "potion", 3)` |
| 治疗 | `center().heal(player)` |
| 知道谁看到了你 | `trainerEncounters().spotter(player)` |
| 记下一件事 | `story().set(player, "has_starter")` |
| 管理任务 | `quests().advance(player)` |
| 对话和拾取 | `interactions().interact(player)` |

- **会触发的事件：** `shop_bought`、`center_healed`、`pc_deposit`、`trainer_challenged`、`victory`、`badge_earned`、`quest_started`、`quest_completed`、`story_flag_set`
- **你可以改变：** 用[事件](02-events.md)改变规则；商品、训练家和任务在数据里
- **全部细节：** [故事和地点](../reference/05-story-places.md)

## 商店

一栋建筑指明它的商店（`"shop": "marlow_mart"`），商店说明它卖什么：

```json
{
  "id": "marlow_mart",
  "nameKey": "shop.name.marlow_mart",
  "stock": [
    { "item": "potion" },
    { "item": "ether", "price": 1500 }
  ]
}
```

```cpp
auto& shops = game->shops();
if (auto shangdian = shops.shopHere(player)) {
    for (const auto& tiaomu : shangdian->get().stock) {
        /* tiaomu.itemId, tiaomu.price */
    }
    const pokelib::TradeResult jieguo = shops.buy(player, "potion", 3);
    shops.sell(player, "potion", 1);
}
```

`buy` 和 `sell` 返回 `Ok`，或者拒绝的原因：`NotHere`、`NotInStock`、`NotEnoughMoney`、`BagFull`、`NotSellable`、`NotInBag`、`InvalidQuantity`。`canBuy`、`canSell` 和 `sellPrice` 供菜单使用。出售价是价格的 `sellPercent`（50%）。

## 宝可梦中心和电脑

一栋建筑提供一些服务：`"services": ["heal", "pc"]`。

```cpp
auto& center = game->center();
if (center.canHeal(player))
    center.heal(player);
if (center.canUsePc(player)) {
    center.deposit(player, 1);       // 从队伍到电脑
    center.withdraw(player, 0, 0);   // 盒子、格子
}
```

在这里治疗过的人，战败时会记得这个中心。

### 打开电脑并翻阅盒子

做电脑菜单时不需要碰模型：服务已经有这些操作了。

```cpp
center.openPc(player);   // 事件 pc_opened：选择有空位的盒子
const std::size_t box = center.currentBox(player);   // 当前打开的是哪个盒子
for (const pokelib::PcSlotView& geizi : center.boxContents(player, box))
    std::cout << geizi.slot << ": " << geizi.nickname << " (" << geizi.speciesId
              << ") Lv." << geizi.level << '\n';
center.selectBox(player, 2);       // 切换盒子（不存在则 std::out_of_range）
center.withdraw(player, box, 0);   // 取出 0 号格子
```

`openPc` 会选当前的盒子（如果有空位），否则选它之后第一个有空位的盒子（循环回到开头）。如果你想要别的标准，就替换事件 `pc_opened`。

### 电脑里的道具

当你捡起一个道具而背包已满时，它不会丢失：它会进入**电脑的道具仓库**（`player.pcItems()`，一个随游戏进程保存的 `Bag`）。

```cpp
switch (center.receiveItem(player, "potion", 3)) {
    case pokelib::ItemDestination::Bag:
        break;   // 在背包里
    case pokelib::ItemDestination::Pc:
        break;   // 背包满了：在电脑里
    case pokelib::ItemDestination::None:
        break;   // 哪里都放不下
}

if (player.pcItems().count("potion") > 0) {
    /* 在电脑菜单里显示它 */
}
```

要把一个道具放回背包，使用 `Bag` 的方法（`pcItems().remove`、`bag().add`）。

## 剧情标记

标记是一个随游戏进程保存的「发生过 是/否」。先在 `world.json` 的 `flags` 里声明，然后：

```cpp
game->story().set(player, "has_starter");
game->story().has(player, "has_starter");
game->story().clear(player, "has_starter");
```

它们的威力在数据里：`requires` 会把门、出口、训练家、事件和任务关上，直到条件成立。`!` 的意思是「还没有」。

```json
{
  "building": "marlow_hall",
  "x": 22,
  "y": 3,
  "requires": ["beat_flint"]
}
{
  "x": 0,
  "y": 15,
  "toMap": "route_1",
  "toX": 46,
  "toY": 8,
  "requires": ["has_starter", "!met_rival"]
}
```

库会自己创建一些标记，可以在任何 `requires` 里使用：`defeated:<训练家>`、`event:<事件>`、`descriptive:<场景>`。

## 地上的人物和物品

在地图文件里：

```json
"talkers": [
  {
    "id": "hiker",
    "text": "talk.route_1.hiker",
    "x": 4,
    "y": 8,
    "setsFlags": []
  }
],
"pickups": [
  {
    "id": "potion_1",
    "item": "potion",
    "quantity": 1,
    "x": 2,
    "y": 2
  }
]
```

当玩家按下「行动」键时：

```cpp
const auto faxian = game->interactions().interact(player);

switch (faxian.kind) {
    case pokelib::InteractionKind::Talk:
        game->localization().text(faxian.textKey);
        break;
    case pokelib::InteractionKind::Pickup:
        break;   // 已经在背包里了
    case pokelib::InteractionKind::PickupToPc:
        break;   // 背包满了：进了电脑
    case pokelib::InteractionKind::PickupBagFull:
        break;   // 背包满了，它留在原地
    case pokelib::InteractionKind::Event:
        game->events().run(player, faxian.eventId);
        break;
    case pokelib::InteractionKind::Nothing:
        break;
}
```

## 地图上的训练家

```json
"trainers": [
  {
    "trainer": "leader_flint",
    "x": 8,
    "y": 3,
    "facing": "down",
    "sight": 6,
    "setsFlags": ["beat_flint"],
    "badge": "boulder"
  }
]
```

训练家向前看，最远 `sight` 格；墙和其他障碍物会挡住视线。

```cpp
auto& tiaozhan = game->trainerEncounters();
if (auto id = tiaozhan.spotter(player)) {   // 有人看到你了
    const auto jieguo = tiaozhan.challenge(player, *id, controller, observer);
    game->defeat().resolve(player, jieguo);
}
```

如果你赢了，`challenge` 会记录胜利、设置标记并颁发徽章：道馆就完成了。徽章会触发 `badge_earned`，它还会提高玩家的**服从等级**：数值是道馆馆主 JSON 里的 `"obedienceLevel"`（例如弗林特是 20）。要通过对话向某人挑战，使用 `canChallenge(player, id)`。在按帧运行的游戏里使用 [`battleSessions().trainer`](06-battles.md#在按帧运行的游戏里战斗)。

### 道馆和宝可梦联盟

`tests/data/` 里的试验世界（不是 `data/`，后者没有游戏内容）有一套完整的巡回赛，全部是 JSON，你可以复制和修改：

| 地点 | 内容 |
|---|---|
| 马洛 | 弗林特（岩石，`boulder`）和薇拉（超能力，`mind`） |
| 港口镇 | 玛丽娜（水，`cascade`）和伏特（电，`spark`） |
| 灰烬镇 | 余烬（火，`flame`）和毒液（毒，`toxin`） |
| 翠绿镇 | 弗洛拉（草，`leaf`）和疾风（飞行，`feather`），以及**宝可梦联盟** |

道馆是一栋带室内地图的建筑，它的道馆馆主放置时带有 `setsFlags`（`beat_<名字>`）和 `badge`，就像上面的弗林特。徽章的名字是 `badge.<id>` 下的文本。

联盟是一栋要求八个 `beat_*` 标记的建筑（在 `verdant` 中它的放置上写 `requires`）。里面的 `league_inside` 是一个由五个房间组成的狭长房间：四天王的四位成员（`elite_nyx`、`elite_brann`、`elite_selene`、`elite_ignis`）和冠军 `champion_aurelio`。每个房间都由要求里面那位训练家标记的 `exits` 封住，所以没法避开任何一场对决：

```json
"exits": [
  {
    "x": 8,
    "y": 20,
    "toMap": "league_inside",
    "toX": 8,
    "toY": 19,
    "requires": ["beat_nyx"]
  }
]
```

打败冠军会设置 `league_champion` 并打开最后一个大厅，踩到那里的事件会执行 `hall_of_fame`（`champion` 徽章、20000 金钱、标记 `hall_of_fame`）。替换这个事件就能做你自己的仪式。

## 事件

事件是「发生了某件事」。把它放在地图上：

```json
"events": [
  {
    "event": "choose_starter",
    "x": 5,
    "y": 6,
    "trigger": "step",
    "requires": ["!has_starter"]
  },
  {
    "event": "notice_board",
    "x": 9,
    "y": 2,
    "trigger": "interact",
    "once": false
  }
]
```

`step` 在踩上去时触发，`interact` 在面对它按行动键时触发。`once`（通常为 true）让它只发生一次。

### 编写一个事件

事件是一个小类：一个 id 和一个 `run`。

```cpp
class XuanZeChuShou final : public pokelib::IGameEvent {
public:
    std::string id() const override {
        return "choose_starter";
    }

    void run(pokelib::EventContext& c) override {
        c.player.receivePokemon(c.game.pokemonFactory().create("charmander", 5));
        c.game.story().set(c.player, "has_starter");
    }
};

game->events().add(std::make_unique<XuanZeChuShou>());   // 只需一次，在启动时
```

在 `run` 里你拥有整个游戏（`c.game`）和玩家（`c.player`）。事件怎么编写、替换和组合，在[第 2 章](02-events.md)里讲解。

```cpp
auto& shijian = game->events();
if (auto id = shijian.onStep(player))
    shijian.run(player, *id);
if (auto id = shijian.onInteract(player))
    shijian.run(player, *id);
for (const std::string& id : shijian.missing()) {
    /* 地图用到了它，但你还没写 */
}
```

要显示的那句话是键 `event.<id>`，用 `shijian.textKey(id)` 得到。

### 现成的事件

除了你自己的事件之外，还有 46 个标准事件，用于胜利、购买、治疗、步数等等：清单在[第 2 章](02-events.md#有哪些时刻)。

## 任务

```json
{
  "id": "first_steps",
  "nameKey": "quest.name.first_steps",
  "objectives": [
    {
      "id": "get_starter",
      "requires": ["has_starter"]
    },
    {
      "id": "beat_flint",
      "requires": ["beat_flint"]
    }
  ],
  "rewards": {
    "money": 500,
    "items": [
      { "item": "potion", "quantity": 3 }
    ]
  }
}
```

目标就是标记：你不需要手动更新任何东西。任务上的 `requires` 决定它什么时候可接。

```cpp
auto& quests = game->quests();
quests.start(player, "first_steps");
for (const auto& t : quests.objectives(player, "first_steps")) {
    /* t.textKey, t.done */
}
if (quests.status(player, "first_steps") == pokelib::QuestStatus::Completable)
    quests.complete(player, "first_steps");   // 发放奖励
```

`available`、`active` 和 `completed` 用来填充任务日志。`advance(player)` 会自己开始并完成它能做的一切，并告诉你发生了什么。

## 让世界停下来的场景

用于开场、名人堂、过场动画：一个 `IDescriptiveEvent`。只要它处于活动状态，玩家就不能移动，并且**由你决定什么时候运行代码**（例如在淡入淡出之后）。

```cpp
class KaiChang final : public pokelib::IDescriptiveEvent {
public:
    std::string id() const override {
        return "intro";
    }

    // 后续
    void prepare(pokelib::DescriptiveContext& c) override {
        c.events.then("diyi_liwu");
    }

    void run(pokelib::DescriptiveContext&) override { /* 你的场景 */ }
};

auto& changjing = game->descriptiveEvents();
changjing.add(std::make_unique<KaiChang>());
changjing.start(player, "intro");   // prepare()：世界静止
changjing.execute(player);          // run() 和 finish()
if (changjing.hasNext())
    changjing.startNext(player);
```

排队的事件（`diyi_liwu`）也要用 `add` 添加。`frozen()` 告诉你是否要锁住操作，`hasRun` 告诉你这个场景是否已经发生过，`cancel()` 取消一切。

示例：`shop_service_example`、`center_service_example`、`story_service_example`、`interaction_example`、`trainer_encounter_example`、`event_service_example`、`quest_example`、`descriptive_event_example`。

继续：[12. 游戏循环](12-game-loop.md)
