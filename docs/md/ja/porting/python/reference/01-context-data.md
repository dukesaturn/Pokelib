# 1. コンテキスト、データ、テキスト、セーブ

[← リファレンス](00-index.md) · [Italiano](../../../../it/porting/python/reference/01-context-data.md) · [English](../../../../en/porting/python/reference/01-context-data.md) · [Français](../../../../fr/porting/python/reference/01-context-data.md) · [Español](../../../../es/porting/python/reference/01-context-data.md) · [Deutsch](../../../../de/porting/python/reference/01-context-data.md)

**このページの内容**

| 項目 | 用途 |
|---|---|
| [GameContext](#gamecontext) | すべてのサービスへの入口 |
| [DataRepository: `data`](#datarepository-data) | JSON の中身を読む |
| [LocalizationService: `localization`](#localizationservice-localization) | 翻訳されたテキストと言語 |
| [Random: `random`](#random-random) | ゲームの乱数 |
| [SaveService: `save_service`](#saveservice-save_service) | ゲームをセーブし、ロードする |
| [SaveSlotService: `save_slots(フォルダ)`](#saveslotservice-save_slotsフォルダ) | 1つのフォルダに複数のセーブ |

## GameContext

入口です。`create_game_context()` で作り、サービスを尋ねます。そこから得たすべてのものよりも長く生きていなければなりません。

### メソッド

| メソッド | 返すもの |
|---|---|
| `new_game(id, 名前)` | `new_game` イベントのあとの、新しい `GameState` |
| `save_slots(フォルダ)` | 新しい `SaveSlotService`(あなたのもの) |
| そのほかすべて | サービスへの参照 |

### 置き換え

できません。インターフェースは公開されていますが、ライブラリは常に自分のコンテキストを使います。

## DataRepository: `data`

JSON の中にあるものをすべて読みます。

### メソッド

| 内容 | 一覧 | 探す(見つからないことがある) | 取る(なければエラー) |
|---|---|---|---|
| せいかく | `natures()` | `find_nature` | `nature` |
| 成長曲線 | `growth_rates()` | `find_growth_rate` | `growth_rate` |
| わざ | `all_moves` | `find_move` | `move` |
| とくせい | `all_abilities()` | `find_ability` | `ability` |
| どうぐ | `all_items()` | `find_item` | `item` |
| 種族 | `all_species()` | `find_species`、`find_species_by_dex` | `species` |
| トレーナー | `all_trainers()` | `find_trainer` | `trainer` |
| 建物 | `all_buildings()` | `find_building` | `building` |
| マップ | `all_maps()` | `find_map` | `map` |
| クエスト | `all_quests()` | `find_quest` | `quest` |
| ショップ | `all_shops()` | `find_shop` | `shop` |

そのほかに、`types`、`new_game_config()`、`world_config()`、`game_config()`、`battle_config()`、`is_known_flag(flag)` があります。

### 例

```python
for species in game.data.all_species():
    print(f"{species.dex_number} {species.id}")

chart = game.data.types
multiplier = chart.effectiveness("water", "fire")

move = game.data.find_move("tackle")
if move:
    print(move.power)
```

### できること

- 種族値とわざを備えた完全なポケモン図鑑。
- どうぐやわざを説明する画面。
- `species.encounters` から、ある種族がどのマップにいるかを知る。
- タイプ相性表。

### 置き換え

できません。データは `data_override_directory` で変えます。形式は、[あなたのコンテンツ](../guide/09-your-content.md)の章にあります。誤った JSON は、起動時に `DataError` を投げます。

### ライブラリ内での利用元

ほとんどすべてのサービス。

## LocalizationService: `localization`

### メソッド

| メソッド | 内容 |
|---|---|
| `text(キー, パラメータ)` | `{名前}` を置き換えた、翻訳済みのテキスト |
| `has(キー)` | キーが存在するか |
| `language()`、`default_language` | 現在の言語と予備の言語 |
| `languages()`、`language_name(id)` | 言語のメニュー用 |
| `set_language(id)` | その場で言語を切り替える |

現在の言語にキーがなければ、英語を使います。英語にもなければ、キーそのものを返します。

### 例

```python
for id in game.localization.languages():
    print(game.localization.language_name(id))

game.localization.set_language("it")
name = game.localization.text("species.pikachu")
```

### できること

言語のメニュー、ライブラリのテキストと同じファイルに入れた自分のテキスト、種族やわざの名前。

### 置き換え

ライブラリの内部ではできません。`locales/` のテキストを変えるか(一部だけでも)、言語を追加します。ただし `describe_battle_event` は任意の `LocalizationService` を受け取るので、そこには自分のものを渡せます。

### ライブラリ内での利用元

`item_service`(メッセージ)、`battle_sessions`(文章とメニュー)。

## Random: `random`

### メソッド

| メソッド | 内容 |
|---|---|
| `next_int(min, max)` | 両端を含む整数 |
| `chance(パーセント)` | その確率で真 |
| `next_double()` | 0 から 1 の間 |

### 例

```python
if game.random.chance(10):
    "レアなイベント!\n"
```

### できること

ゲームのシードを尊重する、あなた独自の乱数イベント。

### 置き換え

できません。`random_seed` を固定すれば、ゲームを再現できます。テストに便利です。

### ライブラリ内での利用元

ポケモンのファクトリー、バトルエンジン、AI、遭遇、そだてや、探索。

## SaveService: `save_service`

### メソッド

| メソッド | 内容 | 実行するイベント |
|---|---|---|
| `save(state, file)` | ゲームを書き込む | なし |
| `save_game(state, file)` | 上と同じ | `game_saved` |
| `load_state(file)` | ゲームを読み直す | `game_loaded` |
| `serialize`、`deserialize_state` | 同じことを文字列で | 読み込み時に `game_loaded` |
| `describe(file)` | ロードせずに `SaveSummary`(要約)を得る | なし |
| `save(player, file)`、`load`、`serialize(player)`、`deserialize` | プレイヤーだけ。時計と設定なし | なし |

エラーは `SaveError` です。

### 例

```python
game.save_service.save_game(state, "save.json")
loaded = game.save_service.load_state("save.json")

text = game.save_service.serialize(state)
summary = game.save_service.describe("save.json")
print(f"{summary.player_name} {summary.badges}")
```

### できること

オートセーブ、クラウドへのセーブ(文字列で)、メインメニューのプレビュー。

### 置き換え

形式は変えられません。ほかの場所(クラウド、データベース、暗号化)に書き込むには、`serialize` と `deserialize_state` を使い、転送は自分で扱ってください。自分のデータには `state.set_setting` を使います。

### ライブラリ内での利用元

`save_slots()`。

## SaveSlotService: `save_slots(フォルダ)`

### メソッド

| メソッド | 内容 |
|---|---|
| `list()` | スロットを新しい順に。壊れたもの(`valid == false`)も含む |
| `save(slot, state)`、`load(slot)` | 書き込みと読み込み |
| `exists(slot)`、`remove(slot)`、`path(slot)`、`directory` | 管理 |

スロットの名前は最大32文字で、英字、数字、`_`、`-` が使えます。スロットの `save` は `game_saved` を実行**しません**。`load` は `game_loaded` を実行します。

### 例

```python
slots = game.save_slots("saves")
slots.save("slot-1", state)

for info in slots.list():
    print(info.slot, "" if info.valid else " (破損)")
```

### 置き換え

はい、簡単にできます。あなたのオブジェクトなので、`serialize` の上に別の `SaveSlotService` の実装を書けます。
