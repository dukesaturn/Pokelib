# 12. ゲームループ

[Italiano](../../../../it/porting/python/guide/12-game-loop.md) · [English](../../../../en/porting/python/guide/12-game-loop.md) · [Français](../../../../fr/porting/python/guide/12-game-loop.md) · [Español](../../../../es/porting/python/guide/12-game-loop.md) · [Deutsch](../../../../de/porting/python/guide/12-game-loop.md) · [目次](../00-index.md)

部品は一通り見ました。いよいよ組み合わせます。ポケモンのゲームは、いつも同じことをします。

```mermaid
flowchart TD
    input["プレイヤーの操作"] --> tipo{"矢印かアクションか"}
    tipo -- 矢印 --> step["exploration().step"]
    tipo -- アクション --> confirm["exploration().confirm"]
    step --> lotta{"トレーナーか野生か"}
    lotta -- はい --> sessione["バトルセッション"]
    lotta -- いいえ --> disegna["exploration().view で描画"]
    confirm --> disegna
    sessione --> disegna
```

## 要点

| やりたいこと | 使うもの |
|---|---|
| 矢印キー | `exploration.step(state, direzione)` |
| アクションボタン | `exploration.confirm(state)` |
| 何を描画するか | `exploration.view(player)` |
| 始める | `new_game("player", "レッド")` |

- **発動するイベント:** ワールド、バトル、場所のもの。開始時に `new_game`
- **変えられるもの:** あらゆるルールを[イベント](02-events.md)で
- **詳細:** [`exploration`](../reference/04-world.md)

## 探索のための2つの呼び出し

`exploration` を使えば、移動、ドア、イベント、トレーナー、野生ポケモンを手で組み合わせる必要はありません。

**矢印が押されたとき:**

```python
step = game.exploration.step(state, pokelib.Direction.UP)

if step.outcome == pokelib.StepOutcome.NEEDS_MOVE:
    ...    # "必要: " + ippo.requiredMove

if step.event:
    game.localization.text(step.event.text_key)    # イベントはすでに実行済み

if step.trainer_id:
    batoru = game.battle_sessions.trainer(state.player, step.trainer_id)
elif step.wild_encounter:
    batoru = game.battle_sessions.wild(state.player, step.wild)
```

(セッションは、バトルが続く間保持しておく必要があります。この例では、あなたのゲームの変数に持たせてください。)

`step` は、ドアに着くと家に入り、入り口から下に出ると外に出て、イベントを実行し、見つかったかを調べ、遭遇を抽選します。トレーナーについては、バトルは始めず、知らせるだけです。

**アクションボタン:**

```python
akushon = game.exploration.confirm(state)

if akushon.outcome == pokelib.ConfirmOutcome.TALK:
    game.localization.text(akushon.text_key)
elif akushon.outcome == pokelib.ConfirmOutcome.PICKUP:
    ...    # akushon.itemId、akushon.quantity
elif akushon.outcome == pokelib.ConfirmOutcome.PICKUP_TO_PC:
    ...    # バッグがいっぱい: PCに入った
elif akushon.outcome == pokelib.ConfirmOutcome.PICKUP_BAG_FULL:
    ...    # どこにも入らない: 地面に残る
elif akushon.outcome == pokelib.ConfirmOutcome.EVENT:
    game.localization.text(akushon.text_key)
else:
    ...    # ドア、または何もなし
```

## 描画のための1つの呼び出し

```python
byuu = game.exploration.view(state.player)
byuu.tiles  # タイルの id。行ごとに: tiles[y * width + x]
byuu.buildings  # 位置、大きさ、ドア、外観
byuu.trainers  # 誰がどこを見ているか(talkers と pickups も)
byuu.player  # 自分の位置
byuu.can_enter  # と canLeave、canHeal: 画面のヒント用
```

建物の内部では `byuu.interior` が真になり、`byuu.room_kind` がどんな部屋かを教えます。ビューは写真です。変化があるたびに、もう一度取得してください。

## 新しいゲーム

`game.new_game("player", namae)` は `new_game` イベントを実行し、それが `config/newgame.json` を読みます。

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

すべて任意です。`map` がなければ、ワールドの開始位置から始まります。

## ゲーム全体を、小さく

```python
import pokelib

KEYS = {
    "w": pokelib.Direction.UP,
    "s": pokelib.Direction.DOWN,
    "a": pokelib.Direction.LEFT,
    "d": pokelib.Direction.RIGHT,
}

game = pokelib.create_game_context()
state = game.new_game("player", "レッド")
state.player.receive_pokemon(game.pokemon_factory.create("charmander", 8))
pairotto = game.battle_ais.create_controller("greedy")

while (key := input("> ")) != "q":
    step = game.exploration.step(state, KEYS.get(key, pokelib.Direction.RIGHT))
    outcome = None

    if step.trainer_id:
        outcome = game.trainer_encounters.challenge(state.player, step.trainer_id, pairotto)
    elif step.wild_encounter:
        setup = game.exploration.wild_battle(state.player, step.wild)
        outcome = game.battle_engine.run(setup, pairotto)
        game.exploration.finish_wild(state.player, outcome, step.wild)

    if outcome is not None:
        game.defeat.resolve(state.player, outcome)

    game.clock.advance(state, 1)
    view = game.exploration.view(state.player)

    print(view.map_id, view.player.at.x, view.player.at.y)

game.save_service.save(state, "save.json")
```

キーボードをあなたの入力に、`pairotto` をあなたのメニューに、出力をあなたのグラフィックに置き換えてください。構造はそのままです。

## 標準ルールを変える

ゲームの始まり方、勝ったとき、負けたときに起こること。これらは[イベント](02-events.md)です。`new_game` を呼ぶ**前**に置き換えてください。

```python
class IiburuDeSutaato(pokelib.GameEvent):
    def id(self):
        return "new_game"

    def run(self, context):
        context.player.add_money(1000)
        context.player.receive_pokemon(context.game.pokemon_factory.create("eevee", 5))


game.events.replace(IiburuDeSutaato())
geemu = game.new_game("player", "レッド")
```

## サンプルゲーム

`game_template/` は raylib による完成した3Dゲームです。`game_template/logic/` が Pokélib を使って見せるべきものを準備し、`game_template/engine/` は描画だけを行います。コピーして使うのによいお手本です。

例: `exploration_example`、`standard_rules_example`、`battle_session_example`。

次へ: [13. データエディタ](13-data-editor.md)
