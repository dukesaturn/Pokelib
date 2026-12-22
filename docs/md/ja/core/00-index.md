# core

[Italiano](../../it/core/00-index.md) · [English](../../en/core/00-index.md) · [Français](../../fr/core/00-index.md) · [Español](../../es/core/00-index.md) · [Deutsch](../../de/core/00-index.md) · [目次](../00-index.md)

`core` は、Pokélib の下にある低レベルの土台です。ターゲットは `pokelib_core`、名前空間は `pokelib::core`、ヘッダーは `core/include/pokelib/core/` にあります。ポケモンについては何も知らず、`pokelib` に依存することも決してありません。

**ゲームはこれを使いません。** `core` のヘッダーはゲームのインクルードパスに入っておらず、Pokélib の公開ヘッダーのどれもこれらの名前を挙げません。ゲームのコードで `core` の何かが必要だと感じたら、それは Pokélib にアプリケーションレベルの関数が足りないということです。`pokelib` の側に追加してください。このセクションは、ライブラリそのものに手を入れる人のためのものです。

| 部品 | 役割 | ページ |
|---|---|---|
| `IJsonService`、`IJsonNode`、`JsonValue` | JSON を型付きのツリーに読み込み、値のツリーから JSON を書き出す。`nlohmann_json` を隠す | [JSON](01-json.md) |
| `IResourceProvider` | データファイルを、相対パスで、メモリ、ディスク、または層から読む | [リソースプロバイダ](03-resources.md) |
| `Registry`、`TurnOrder`、`applyBounded` | バトルエンジンが使う、汎用でヘッダーのみの部品 | [プリミティブ](02-primitives.md) |

## ルール

- すべては、`pokelib/core/CoreServices.hpp` のファクトリー関数で作ります。
- `nlohmann/json.hpp` をインクルードする唯一の場所は、`core/src/NlohmannJsonService.cpp` です。
- 埋め込みデータ(`data/**/*.json`)は、`cmake/embed_data.cmake` によってビルド時にバイト列になり、`pokelib_core` にコンパイルされます。
- どの部品にも、`tests/core/` にテストが、`examples/core/` にサンプルがあります。
- 新しいクラスを作るたびに、それが `core`(技術的で、ゲームの知識を持たない)なのか、アプリケーション(ゲームの概念)なのかを決めます。迷ったら、アプリケーションのレベルに属します。

`pokelib` が `core` をどう使うかは、[アーキテクチャ](../01-architecture.md)を見てください。
