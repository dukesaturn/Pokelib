# 7. テキスト、言語、乱数

[Italiano](../../../../it/porting/python/guide/07-text-and-random.md) · [English](../../../../en/porting/python/guide/07-text-and-random.md) · [Français](../../../../fr/porting/python/guide/07-text-and-random.md) · [Español](../../../../es/porting/python/guide/07-text-and-random.md) · [Deutsch](../../../../de/porting/python/guide/07-text-and-random.md) · [目次](../00-index.md)

## 要点

| やりたいこと | 使うもの |
|---|---|
| 翻訳されたテキスト | `localization.text("move.ember")` |
| 言語を変える | `localization.set_language("it")` |
| サイコロを振る | `random.next_int(1, 6)` |

- **発動するイベント:** なし
- **変えられるもの:** テキストは `locales/*.json` に。シードは `random_seed` で
- **詳細:** [テキストと乱数](../reference/01-context-data.md)

## 入るのは id、出るのはテキスト

コードの中に、プレイヤー向けの文章はありません。オブジェクトは id(`charmander`、`ember`)を渡し、ローカライズがそれを翻訳します。

```python
loc = game.localization

loc.text("species." + pokemon.species.id)
loc.text("move.thunderbolt")
loc.text("message.item.hp_restored", pokemon="Pikachu", amount="20")

loc.language = "en"    # いつでも切り替えられる
```

言語のメニューには、`loc.languages()` と `loc.language_name("it")` を使います。

## キー

| 何の | キー |
|---|---|
| 種族、わざ、どうぐ | `species.<id>`、`move.<id>`、`item.<id>` |
| 種族の説明、タマゴグループ | `species_description.<id>`、`egg_group.<id>` |
| とくせい | `ability.<id>`、`ability_description.<id>` |
| タイプ、せいかく、ステータス、状態、性別 | `type.<id>`、`nature.<id>`、`stat.<id>`、`status.<id>`、`gender.<id>` |
| バッグのポケット | `category.<id>` |
| マップ、建物、タイル | `map.name.<id>`、`building.name.<id>`、`building_kind.<種類>`、`tile.<id>` |
| 時間帯、天気、フィールド | `time_of_day.<id>`、`weather.<id>`、`terrain.<id>` |
| トレーナー | `trainer.name.<id>`、`trainer_class.<クラス>` |
| クエスト | `quest.name.<id>`、`quest.description.<id>`、`quest.objective.<id>.<目標>` |
| ショップ | `shop.name.<id>` |

同じファイルに**自分のキー**(メニュー、セリフ)を追加して、`text` で読めます。

選んだ言語にキーがなければ英語が使われます。英語にもなければ、キーがそのまま画面に出ます。クラッシュはせず、エラーは目につきます。

## 乱数

偶然に関わることはすべて、1つのサービスを通ります。あなた自身の用途にも使ってください。

```python
ransuu = game.random
ransuu.next_int(1, 6)  # 両端を含む
ransuu.chance(25)  # 4回に1回、真になる
ransuu.next_double()  # 0 から 1 の間
```

同じ `random_seed` で同じ選択をすれば、ゲームはまったく同じように繰り返されます。テスト、リプレイ、バグの再現に重宝します。

例: `localization_example`、`random_example`。

次へ: [8. セーブ](08-saving.md)
