# 12. 游戏循环

[Italiano](../../it/guide/12-game-loop.md) · [English](../../en/guide/12-game-loop.md) · [Français](../../fr/guide/12-game-loop.md) · [Español](../../es/guide/12-game-loop.md) · [Deutsch](../../de/guide/12-game-loop.md) · [日本語](../../ja/guide/12-game-loop.md) · [目录](../00-index.md)

部件你都见过了。现在我们把它们组合起来。一款宝可梦游戏总是做同样的事：

```mermaid
flowchart TD
    input["玩家的指令"] --> tipo{"方向键还是行动键？"}
    tipo -- 方向键 --> step["exploration().step"]
    tipo -- 行动键 --> confirm["exploration().confirm"]
    step --> lotta{"训练家还是野生？"}
    lotta -- 是 --> sessione["战斗会话"]
    lotta -- 否 --> disegna["exploration().view 然后绘制"]
    confirm --> disegna
    sessione --> disegna
```

## 要点

| 我想要…… | 使用 |
|---|---|
| 一次方向键 | `exploration().step(state, fangxiang)` |
| 行动键 | `exploration().confirm(state)` |
| 要绘制什么 | `exploration().view(player)` |
| 开始 | `newGame("player", "红")` |

- **会触发的事件：** 世界、战斗和地点的事件；开始时是 `new_game`
- **你可以改变：** 用[事件](02-events.md)改变每一条规则
- **全部细节：** [`exploration()`](../reference/04-world.md)

## 探索的两个调用

有了 `exploration()`，你不必手动组合移动、门、事件、训练家和野生宝可梦。

**按下方向键：**

```cpp
const pokelib::StepResult bu = game->exploration().step(state, pokelib::Direction::Up);
if (bu.outcome == pokelib::StepOutcome::NeedsMove) {
    /* "需要 " + bu.requiredMove */
}
if (bu.event)
    game->localization().text(bu.event->textKey);   // 事件已经执行过了
if (bu.trainerId) {
    auto zhandou = game->battleSessions().trainer(state.player(), *bu.trainerId);
} else if (bu.wildEncounter()) {
    auto zhandou = game->battleSessions().wild(state.player(), bu.wild);
}
```

（会话要在战斗持续期间一直保留：在这个例子里，请把它放进你游戏的一个变量中。）

`step` 在你走到门上时进入房子，在你从入口向下走时出去，执行事件，检查是否有人看到了你，并掷出遭遇。对训练家，它不会开始战斗：只是告诉你。

**行动键：**

```cpp
const pokelib::ConfirmResult xingdong = game->exploration().confirm(state);

switch (xingdong.outcome) {
    case pokelib::ConfirmOutcome::Talk:
        game->localization().text(xingdong.textKey);
        break;
    case pokelib::ConfirmOutcome::Pickup:
        break;   // xingdong.itemId, xingdong.quantity
    case pokelib::ConfirmOutcome::PickupToPc:
        break;   // 背包满了：进了电脑
    // 哪里都放不下：留在地上
    case pokelib::ConfirmOutcome::PickupBagFull:
        break;
    case pokelib::ConfirmOutcome::Event:
        game->localization().text(xingdong.textKey);
        break;
    default:
        break;   // 门，或者什么都没有
}
```

## 一个用于绘制的调用

```cpp
const pokelib::WorldView shiye = game->exploration().view(state.player());
shiye.tiles;       // tile 的 id，一行接一行：tiles[y * width + x]
shiye.buildings;   // 位置、大小、门、外观
shiye.trainers;    // 是谁、朝哪看（还有 talkers 和 pickups）
shiye.player;      // 你在哪里
shiye.canEnter;    // 以及 canLeave、canHeal：用于屏幕提示
```

在室内时，`shiye.interior` 为 true，`shiye.roomKind` 说明这是什么房间。视图是一张快照：每次变化之后重新请求。

## 新游戏

`game->newGame("player", mingzi)` 执行事件 `new_game`，它读取 `config/newgame.json`：

```json
{
  "party": [
    { "species": "charmander", "level": 5 }
  ],
  "bag": { "potion": 5, "poke_ball": 10 },
  "money": 3000,
  "flags": ["has_starter"],
  "map": "dawnbrook",
  "x": 16,
  "y": 12,
  "facing": "down"
}
```

全部都是可选的。没有 `map` 时，从世界的初始位置开始。

## 一个完整的小游戏

```cpp
#include <iostream>
#include "pokelib/Services.hpp"
using namespace pokelib;

int main() {
    auto game = createGameContext();
    GameState state = game->newGame("player", "红");
    state.player().receivePokemon(game->pokemonFactory().create("charmander", 8));
    auto zidong = createAiController(game->battleAis().create("greedy"));

    for (char anjian; std::cin >> anjian && anjian != 'q';) {
        const Direction dir = anjian == 'w'   ? Direction::Up
                              : anjian == 's' ? Direction::Down
                              : anjian == 'a' ? Direction::Left
                                              : Direction::Right;
        StepResult bu = game->exploration().step(state, dir);
        std::optional<BattleOutcome> jieguo;
        if (bu.trainerId) {
            jieguo =
                game->trainerEncounters().challenge(state.player(), *bu.trainerId, *zidong);
        } else if (bu.wildEncounter()) {
            jieguo = game->battleEngine().run(
                game->exploration().wildBattle(state.player(), bu.wild), *zidong);
            game->exploration().finishWild(state.player(), *jieguo, bu.wild);
        }
        if (jieguo)
            game->defeat().resolve(state.player(), *jieguo);

        game->clock().advance(state, 1);
        const WorldView shiye = game->exploration().view(state.player());
        std::cout << shiye.mapId << ' ' << shiye.player.at.x << ',' << shiye.player.at.y
                  << '\n';
    }
    game->saveService().save(state, "cundang.json");
}
```

把键盘换成你的输入，把 `zidong` 换成你的菜单，把打印换成你的图形：结构仍然是这样。

## 改变标准规则

游戏怎么开始、胜利或失败时发生什么：它们是[事件](02-events.md)。在调用 `newGame` **之前**替换它们。

```cpp
#include "pokelib/events/StandardEvents.hpp"

class YiBuKaiJu final : public pokelib::IGameEvent {
public:
    std::string id() const override {
        return pokelib::NewGameEvent::kId;
    }

    void run(pokelib::EventContext& c) override {
        c.player.addMoney(1000);
        c.player.receivePokemon(c.game.pokemonFactory().create("eevee", 5));
    }
};

game->events().replace(std::make_unique<YiBuKaiJu>());
pokelib::GameState youxi = game->newGame("player", "红");
```

## 示例游戏

`game_template/` 是一个基于 raylib 的完整 3D 游戏：`game_template/logic/` 使用 Pokélib 并准备要展示的内容，`game_template/engine/` 只负责绘制。它是一个很好的可供复制的范例。

示例：`exploration_example`、`standard_rules_example`、`battle_session_example`。

继续：[13. 数据编辑器](13-data-editor.md)
