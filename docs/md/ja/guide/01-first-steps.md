# 1. はじめの一歩

[Italiano](../../it/guide/01-first-steps.md) · [English](../../en/guide/01-first-steps.md) · [Français](../../fr/guide/01-first-steps.md) · [Español](../../es/guide/01-first-steps.md) · [Deutsch](../../de/guide/01-first-steps.md) · [目次](../00-index.md)

## ライブラリがすることと、あなたがすること

| Pokélib が担当 | あなたが担当 |
|---|---|
| ステータス、経験値、進化 | グラフィック、アニメーション、サウンド |
| ターンごとのバトルの全体 | プレイヤーが選ぶメニュー |
| 衝突判定、ドア、野生ポケモンとの遭遇 | カメラと操作 |
| ショップ、クエスト、セーブ | それらをいつ、どう見せるか |

ルールもバトルのループも、あなたが書く必要はありません。あなたが用意するのは2つです。プレイヤーの**決定**と、起きたことの**見せ方**です。

## 1分でわかる考え方

**Pokélib が決め、あなたは尋ねて描く。** あなたのコードは4か所に収まります。

| あなたが書くもの | 用途 | 必須か |
|---|---|---|
| ゲームループ | キー入力を読み、サービスを呼び、描画する | はい([12](12-game-loop.md)) |
| `IBattleController` と `IBattleObserver`、またはセッション | わざを選び、バトルを見せる | はい([6](06-battles.md)) |
| あなたの JSON データ | マップ、街、ショップ、トレーナー、クエスト、最初のポケモン、テキスト | ワールドには必須。`data/` には151種族、わざ、ルールがあるが、ゲームのコンテンツはない([9](09-your-content.md)) |
| あなたのイベント | ゲームのある場面で起こることを変える | いいえ([2](02-events.md)) |

どのアクションも同じ道筋をたどります。

```cpp
if (game->center().canHeal(player))
    game->center().heal(player);
```

できるか**尋ね**、**実行**すると、ライブラリがそのルールを含む[イベント](02-events.md)を実行します。

## 必要なもの

C++23 コンパイラ(GCC 15 で確認。現時点では Linux のみ)、CMake 3.25 以上、Conan 2(`nlohmann_json` を提供)、Ninja。

```bash
conan install . -s build_type=Debug -s compiler.cppstd=23 --build=missing
cmake --preset debug
cmake --build --preset debug
```

## 自分のゲームに組み込む

```cmake
set(POKELIB_BUILD_TESTS OFF)
set(POKELIB_BUILD_EXAMPLES OFF)
set(POKELIB_BUILD_TOOLS OFF)
add_subdirectory(pokelib)

add_executable(mai_geemu main.cpp)
target_link_libraries(mai_geemu PRIVATE pokelib::pokelib)
```

別の方法として、`cmake --install` をしてから `find_package(pokelib 0.1 REQUIRED)` を使います。

## ゲームコンテキスト

すべては1つのオブジェクトから始まります。

```cpp
pokelib::GameOptions options;
options.language = "ja";   // 書かなければ "en"
options.randomSeed = 42;   // 外すと毎回違うゲームになる
auto game = pokelib::createGameContext(options);
```

`game` はすべてへの入口です。**サービス**を尋ねて、それを使います。起動時にデータを読み込んで検査し、ファイルに誤りがあれば `pokelib::DataError` を投げて、どのファイルのどのフィールドかを教えてくれます。

> **覚えておくルール:** `game` から出てきたもの(ポケモン、プレイヤー、バトル)を使っている間は、`game` を生かしておくこと。

## はじめてのプログラム

プレイヤー1人、最初のポケモン1匹、その名前を画面に出します。

```cpp
#include <iostream>
#include "pokelib/Services.hpp"

int main() {
    auto game = pokelib::createGameContext();
    pokelib::GameState state = game->newGame("player", "レッド");

    state.player().receivePokemon(game->pokemonFactory().create("charmander", 5));

    const pokelib::Pokemon& starter = state.player().party()[0];
    std::cout << game->localization().text("species." + starter.species().id) << " Lv. "
              << starter.level() << "  HP " << starter.hp() << "/" << starter.maxHp() << '\n';
}
```

ここには、これから何度も繰り返す3つの動作がもう揃っています。**サービスを尋ねる**、**呼ぶ**、表示する前に**結果を翻訳する**。

`state` はあなたのゲームです。中にはプレイヤー、プレイ時間、ワールドの時計、設定が入っています。セーブするのはこれです。

## サービス

| サービス | 用途 | 章 |
|---|---|---|
| `pokemonFactory()` | ポケモンを作る | [3](03-pokemon.md) |
| `trainerFactory()` | プレイヤーとトレーナーを作る | [4](04-trainers.md) |
| `breeding()`、`pokemonTrade()` | そだてや、タマゴ、交換 | [4](04-trainers.md) |
| `evolutions()`、`friendship()`、`gifts()` | 進化、なつき度、プレゼントされるポケモン | [3](03-pokemon.md)、[4](04-trainers.md) |
| `events()` | [ゲームのルールを変える](02-events.md) | [2](02-events.md) |
| `itemService()` | どうぐを使う | [5](05-items.md) |
| `battleEngine()`、`battleSessions()`、`battleAis()` | バトルと AI | [6](06-battles.md) |
| `localization()`、`random()` | テキストと乱数 | [7](07-text-and-random.md) |
| `saveService()`、`saveSlots(フォルダ)` | セーブ | [8](08-saving.md) |
| `data()` | 種族、わざ、どうぐなどを読む | [9](09-your-content.md) |
| `world()`、`encounters()` | マップと野生ポケモン | [10](10-world.md) |
| `timeOfDay()`、`clock()`、`defeat()` | 時間帯、時計、敗北 | [10](10-world.md) |
| `shops()`、`center()` | ショップ、回復、PC | [11](11-places-and-people.md) |
| `trainerEncounters()`、`interactions()` | トレーナー、人、地面のどうぐ | [11](11-places-and-people.md) |
| `story()`、`quests()`、`events()`、`descriptiveEvents()` | ストーリー | [11](11-places-and-people.md) |
| `exploration()` | 「上を押した」: 全部やってくれる | [12](12-game-loop.md) |

## エラー

| 例外 | いつ |
|---|---|
| `DataError` | データが足りない、または間違っている、未知の id |
| `SaveError` | セーブデータが読めない、または書き込めない |
| `WorldError` | 不可能なことを頼んだ(センターの外で回復するなど) |

失敗しうるアクションのほとんどには、事前に尋ねる問い(`canEnter`、`canUse`、`canBuy`...)があります。メニューの項目を有効にしたり無効にしたりするのに使いましょう。

## 迷ったら

`examples/` には機能ごとに小さな実行可能プログラムがあり、`game_template/` にはコピーして使える完成したゲームがあります。

次へ: [2. イベント](02-events.md)
