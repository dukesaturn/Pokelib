# Pokélib ドキュメント

[Italiano](../it/00-index.md) · [English](../en/00-index.md) · [Français](../fr/00-index.md) · [Español](../es/00-index.md) · [Deutsch](../de/00-index.md)

Pokélib は、ポケモンのゲームのルールエンジンです。ダメージの計算方法、ポケモンが進化するタイミング、草むらを歩いたりバトルに負けたりしたときに何が起こるかを知っています。**何も描画せず、キーボードも読みません**。それはあなたのゲームの仕事です。

取り決めは、いつも同じです。

```mermaid
flowchart LR
    giocatore["プレイヤーがキーを押す"] --> gioco["あなたのゲーム"]
    gioco -- "尋ねる" --> lib["Pokélib"]
    lib -- "データで答える" --> gioco
    gioco --> schermo["描画、サウンド、メニュー"]
```

## ガイド

章は、ゲームが形になっていく順に並んでいます。通して読んでも、必要な章に飛んでもかまいません。

| # | 章 | こんなときに読む |
|---|---|---|
| 0 | [ライブラリの考え方](guide/00-concepts.md) | コンテキスト、データ、モデル、サービス、イベント、`GameState` を理解したい |
| 1 | [はじめの一歩](guide/01-first-steps.md) | ライブラリをつないで、使い方を知りたい |
| 2 | [イベント: ゲームのルール](guide/02-events.md) | ライブラリに触れずに、起こることを変えたい |
| 3 | [ポケモン](guide/03-pokemon.md) | ポケモンを作り、育て、進化させたい |
| 4 | [トレーナー、PC、ポケモン図鑑、交換、タマゴ](guide/04-trainers.md) | 誰かにポケモンを持たせたい |
| 5 | [どうぐとバッグ](guide/05-items.md) | キズぐすり、ボール、わざマシン、持たせるどうぐ |
| 6 | [バトル](guide/06-battles.md) | 戦わせたい |
| 7 | [テキスト、言語、乱数](guide/07-text-and-random.md) | 正しい言語で画面に文字を出したい |
| 8 | [セーブとロード](guide/08-saving.md) | 進行状況を失いたくない |
| 9 | [あなたのコンテンツ](guide/09-your-content.md) | 種族、わざ、マップ、そのほかすべてを作りたい |
| 10 | [ワールド](guide/10-world.md) | 歩く、家に入る、野生ポケモンを見つける |
| 11 | [人、場所、ストーリー](guide/11-places-and-people.md) | ショップ、センター、トレーナー、クエスト、シーン |
| 12 | [ゲームループ](guide/12-game-loop.md) | すべてを組み合わせたい |
| 13 | [データエディタ](guide/13-data-editor.md) | JSON を書かずにコンテンツを作りたい |

各章は**要点**から始まります。必要な呼び出し、発動するイベント、変えられるものです。急いでいるなら、0、2、12 を読んでください。

## リファレンス

[リファレンス](reference/00-index.md)は、サービス、モデル、イベントを一覧にしています。何をするか、何ができるか、何を置き換えられるか。

## 「やりたいこと」

| やりたいこと | 行き先 |
|---|---|
| 何かが起きたときに反応したい | [イベント](guide/02-events.md) |
| イベントが発動しない理由を知りたい | [一覧](guide/02-events.md#なぜ自分のイベントが発動しないのか) |
| 最初のポケモンを選ばせたい | [イベント](guide/11-places-and-people.md#イベント) |
| バッジを渡すジムリーダー | [マップ上のトレーナー](guide/11-places-and-people.md#マップ上のトレーナー) |
| 何かが起きるまで通れない道 | [ストーリーフラグ](guide/11-places-and-people.md#ストーリーフラグ) |
| ダブルバトル | [1つの側に複数のポケモン](guide/06-battles.md#ダブルバトルとそれ以上) |
| フレーム単位のゲームの中でのバトル | [バトルセッション](guide/06-battles.md#フレーム単位のゲームでのバトル) |
| 違う最初の手持ち | [新しいゲーム](guide/12-game-loop.md#新しいゲーム) |
| 負けたときに起こることを変えたい | [イベント](guide/02-events.md#はじめてのイベント) |
| 自分だけの AI | [AI](guide/06-battles.md#対戦相手のai) |

## そのほか

- Python から Pokélib を使う: [概要](porting/python/01-python.md)、[ガイドとリファレンス](porting/python/00-index.md)、API([サービス](porting/python/03-python-api-services.md)、[モデル](porting/python/04-python-api-model.md)、[データと enum](porting/python/05-python-api-data.md))、[サンプルとテスト](porting/python/06-python-examples.md)
- ライブラリそのものに手を入れる人へ: [アーキテクチャ](01-architecture.md)、[core](core/00-index.md)
