# 12. 游戏循环

[Italiano](../../../../it/porting/python/guide/12-game-loop.md) · [English](../../../../en/porting/python/guide/12-game-loop.md) · [Français](../../../../fr/porting/python/guide/12-game-loop.md) · [Español](../../../../es/porting/python/guide/12-game-loop.md) · [Deutsch](../../../../de/porting/python/guide/12-game-loop.md) · [日本語](../../../../ja/porting/python/guide/12-game-loop.md) · [目录](../00-index.md)

部件你都见过了。现在我们把它们组合起来。一款宝可梦游戏总是做同样的事：

```mermaid
flowchart TD
    input["玩家的指令"] --> tipo{"方向键还是行动键？"}
    tipo -- 方向键 --> step["exploration.step"]
    tipo -- 行动键 --> confirm["exploration.confirm"]
    step --> lotta{"训练家还是野生？"}
    lotta -- 是 --> sessione["战斗会话"]
    lotta -- 否 --> disegna["exploration.view 然后绘制"]
    confirm --> disegna
    sessione --> disegna
```

## 要点

| 我想要…… | 使用 |
|---|---|
| 一次方向键 | `exploration.step(state, fangxiang)` |
| 行动键 | `exploration.confirm(state)` |
| 要绘制什么 | `exploration.view(player)` |
| 开始 | `new_game("player", "红")` |

- **会触发的事件：** 世界、战斗和地点的事件；开始时是 `new_game`
- **你可以改变：** 用[事件](02-events.md)改变每一条规则
- **全部细节：** [`exploration`](../reference/04-world.md)

## 探索的两个调用

有了 `exploration`，你不必手动组合移动、门、事件、训练家和野生宝可梦。

**按下方向键：**

```python
step = game.exploration.step(state, pokelib.Direction.UP)

if step.outcome == pokelib.StepOutcome.NEEDS_MOVE:
    ...    # "需要 " + bu.required_move

if step.event:
    game.localization.text(step.event.text_key)    # 事件已经执行过了

if step.trainer_id:
    zhandou = game.battle_sessions.trainer(state.player, step.trainer_id)
elif step.wild_encounter:
    zhandou = game.battle_sessions.wild(state.player, step.wild)
```

（会话要在战斗持续期间一直保留：在这个例子里，请把它放进你游戏的一个变量中。）

`step` 在你走到门上时进入房子，在你从入口向下走时出去，执行事件，检查是否有人看到了你，并掷出遭遇。对训练家，它不会开始战斗：只是告诉你。

**行动键：**

```python
xingdong = game.exploration.confirm(state)

if xingdong.outcome == pokelib.ConfirmOutcome.TALK:
    game.localization.text(xingdong.text_key)
elif xingdong.outcome == pokelib.ConfirmOutcome.PICKUP:
    ...    # xingdong.itemId, xingdong.quantity
elif xingdong.outcome == pokelib.ConfirmOutcome.PICKUP_TO_PC:
    ...    # 背包满了：进了电脑
elif xingdong.outcome == pokelib.ConfirmOutcome.PICKUP_BAG_FULL:
    ...    # 哪里都放不下：留在地上
elif xingdong.outcome == pokelib.ConfirmOutcome.EVENT:
    game.localization.text(xingdong.text_key)
else:
    ...    # 门，或者什么都没有
```

## 一个用于绘制的调用

```python
shiye = game.exploration.view(state.player)
shiye.tiles  # tile 的 id，一行接一行：tiles[y * width + x]
shiye.buildings  # 位置、大小、门、外观
shiye.trainers  # 是谁、朝哪看（还有 talkers 和 pickups）
shiye.player  # 你在哪里
shiye.can_enter  # 以及 canLeave、canHeal：用于屏幕提示
```

在室内时，`shiye.interior` 为 true，`shiye.room_kind` 说明这是什么房间。视图是一张快照：每次变化之后重新请求。

## 新游戏

`game.new_game("player", mingzi)` 执行事件 `new_game`，它读取 `config/newgame.json`：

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

```python
import pokelib

KEYS = {
    "w": pokelib.Direction.UP,
    "s": pokelib.Direction.DOWN,
    "a": pokelib.Direction.LEFT,
    "d": pokelib.Direction.RIGHT,
}

game = pokelib.create_game_context()
state = game.new_game("player", "红")
state.player.receive_pokemon(game.pokemon_factory.create("charmander", 8))
zidong = game.battle_ais.create_controller("greedy")

while (key := input("> ")) != "q":
    step = game.exploration.step(state, KEYS.get(key, pokelib.Direction.RIGHT))
    outcome = None

    if step.trainer_id:
        outcome = game.trainer_encounters.challenge(state.player, step.trainer_id, zidong)
    elif step.wild_encounter:
        setup = game.exploration.wild_battle(state.player, step.wild)
        outcome = game.battle_engine.run(setup, zidong)
        game.exploration.finish_wild(state.player, outcome, step.wild)

    if outcome is not None:
        game.defeat.resolve(state.player, outcome)

    game.clock.advance(state, 1)
    view = game.exploration.view(state.player)

    print(view.map_id, view.player.at.x, view.player.at.y)

game.save_service.save(state, "save.json")
```

把键盘换成你的输入，把 `zidong` 换成你的菜单，把打印换成你的图形：结构仍然是这样。

## 改变标准规则

游戏怎么开始、胜利或失败时发生什么：它们是[事件](02-events.md)。在调用 `new_game` **之前**替换它们。

```python
class YiBuKaiJu(pokelib.GameEvent):
    def id(self):
        return "new_game"

    def run(self, context):
        context.player.add_money(1000)
        context.player.receive_pokemon(context.game.pokemon_factory.create("eevee", 5))


game.events.replace(YiBuKaiJu())
youxi = game.new_game("player", "红")
```

## 示例游戏

`game_template/` 是一个基于 raylib 的完整 3D 游戏：`game_template/logic/` 使用 Pokélib 并准备要展示的内容，`game_template/engine/` 只负责绘制。它是一个很好的可供复制的范例。

示例：`exploration_example`、`standard_rules_example`、`battle_session_example`。

继续：[13. 数据编辑器](13-data-editor.md)
