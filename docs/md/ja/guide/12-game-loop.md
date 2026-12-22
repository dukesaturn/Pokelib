# 12. ゲームループ

[Italiano](../../it/guide/12-game-loop.md) · [English](../../en/guide/12-game-loop.md) · [Français](../../fr/guide/12-game-loop.md) · [Español](../../es/guide/12-game-loop.md) · [Deutsch](../../de/guide/12-game-loop.md) · [目次](../00-index.md)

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
| 矢印キー | `exploration().step(state, houkou)` |
| アクションボタン | `exploration().confirm(state)` |
| 何を描画するか | `exploration().view(player)` |
| 始める | `newGame("player", "レッド")` |

- **発動するイベント:** ワールド、バトル、場所のもの。開始時に `new_game`
- **変えられるもの:** あらゆるルールを[イベント](02-events.md)で
- **詳細:** [`exploration()`](../reference/04-world.md)

## 探索のための2つの呼び出し

`exploration()` を使えば、移動、ドア、イベント、トレーナー、野生ポケモンを手で組み合わせる必要はありません。

**矢印が押されたとき:**

```cpp
const pokelib::StepResult ippo = game->exploration().step(state, pokelib::Direction::Up);
if (ippo.outcome == pokelib::StepOutcome::NeedsMove) {
    /* "必要: " + ippo.requiredMove */
}
if (ippo.event)
    game->localization().text(ippo.event->textKey);   // イベントはすでに実行済み
if (ippo.trainerId) {
    auto batoru = game->battleSessions().trainer(state.player(), *ippo.trainerId);
} else if (ippo.wildEncounter()) {
    auto batoru = game->battleSessions().wild(state.player(), ippo.wild);
}
```

(セッションは、バトルが続く間保持しておく必要があります。この例では、あなたのゲームの変数に持たせてください。)

`step` は、ドアに着くと家に入り、入り口から下に出ると外に出て、イベントを実行し、見つかったかを調べ、遭遇を抽選します。トレーナーについては、バトルは始めず、知らせるだけです。

**アクションボタン:**

```cpp
const pokelib::ConfirmResult akushon = game->exploration().confirm(state);

switch (akushon.outcome) {
    case pokelib::ConfirmOutcome::Talk:
        game->localization().text(akushon.textKey);
        break;
    case pokelib::ConfirmOutcome::Pickup:
        break;   // akushon.itemId、akushon.quantity
    case pokelib::ConfirmOutcome::PickupToPc:
        break;   // バッグがいっぱい: PCに入った
    // どこにも入らない: 地面に残る
    case pokelib::ConfirmOutcome::PickupBagFull:
        break;
    case pokelib::ConfirmOutcome::Event:
        game->localization().text(akushon.textKey);
        break;
    default:
        break;   // ドア、または何もなし
}
```

## 描画のための1つの呼び出し

```cpp
const pokelib::WorldView byuu = game->exploration().view(state.player());
byuu.tiles;       // タイルの id。行ごとに: tiles[y * width + x]
byuu.buildings;   // 位置、大きさ、ドア、外観
byuu.trainers;    // 誰がどこを見ているか(talkers と pickups も)
byuu.player;      // 自分の位置
byuu.canEnter;    // と canLeave、canHeal: 画面のヒント用
```

建物の内部では `byuu.interior` が真になり、`byuu.roomKind` がどんな部屋かを教えます。ビューは写真です。変化があるたびに、もう一度取得してください。

## 新しいゲーム

`game->newGame("player", namae)` は `new_game` イベントを実行し、それが `config/newgame.json` を読みます。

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

```cpp
#include <iostream>
#include "pokelib/Services.hpp"
using namespace pokelib;

int main() {
    auto game = createGameContext();
    GameState state = game->newGame("player", "レッド");
    state.player().receivePokemon(game->pokemonFactory().create("charmander", 8));
    auto pairotto = createAiController(game->battleAis().create("greedy"));

    for (char kii; std::cin >> kii && kii != 'q';) {
        const Direction dir = kii == 'w'   ? Direction::Up
                              : kii == 's' ? Direction::Down
                              : kii == 'a' ? Direction::Left
                                           : Direction::Right;
        StepResult ippo = game->exploration().step(state, dir);
        std::optional<BattleOutcome> kekka;
        if (ippo.trainerId) {
            kekka =
                game->trainerEncounters().challenge(state.player(), *ippo.trainerId, *pairotto);
        } else if (ippo.wildEncounter()) {
            kekka = game->battleEngine().run(
                game->exploration().wildBattle(state.player(), ippo.wild), *pairotto);
            game->exploration().finishWild(state.player(), *kekka, ippo.wild);
        }
        if (kekka)
            game->defeat().resolve(state.player(), *kekka);

        game->clock().advance(state, 1);
        const WorldView byuu = game->exploration().view(state.player());
        std::cout << byuu.mapId << ' ' << byuu.player.at.x << ',' << byuu.player.at.y
                  << '\n';
    }
    game->saveService().save(state, "seebu.json");
}
```

キーボードをあなたの入力に、`pairotto` をあなたのメニューに、出力をあなたのグラフィックに置き換えてください。構造はそのままです。

## 標準ルールを変える

ゲームの始まり方、勝ったとき、負けたときに起こること。これらは[イベント](02-events.md)です。`newGame` を呼ぶ**前**に置き換えてください。

```cpp
#include "pokelib/events/StandardEvents.hpp"

class IiburuDeSutaato final : public pokelib::IGameEvent {
public:
    std::string id() const override {
        return pokelib::NewGameEvent::kId;
    }

    void run(pokelib::EventContext& c) override {
        c.player.addMoney(1000);
        c.player.receivePokemon(c.game.pokemonFactory().create("eevee", 5));
    }
};

game->events().replace(std::make_unique<IiburuDeSutaato>());
pokelib::GameState geemu = game->newGame("player", "レッド");
```

## サンプルゲーム

`game_template/` は raylib による完成した3Dゲームです。`game_template/logic/` が Pokélib を使って見せるべきものを準備し、`game_template/engine/` は描画だけを行います。コピーして使うのによいお手本です。

例: `exploration_example`、`standard_rules_example`、`battle_session_example`。

次へ: [13. データエディタ](13-data-editor.md)
