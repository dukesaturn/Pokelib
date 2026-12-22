# 8. セーブとロード

[Italiano](../../../../it/porting/python/guide/08-saving.md) · [English](../../../../en/porting/python/guide/08-saving.md) · [Français](../../../../fr/porting/python/guide/08-saving.md) · [Español](../../../../es/porting/python/guide/08-saving.md) · [Deutsch](../../../../de/porting/python/guide/08-saving.md) · [目次](../00-index.md)

## 要点

| やりたいこと | 使うもの |
|---|---|
| セーブする | `save_service.save_game(state, file)` |
| ロードする | `save_service.load_state(file)` |
| 複数のスロット | `save_slots("saves").list()` |
| 自分のデータ | `state.set_setting("chiave", "valore")` |

- **発動するイベント:** `game_saved`、`game_loaded`
- **変えられるもの:** 書き込み先は `serialize` で。形式は変えられない
- **詳細:** [セーブ](../reference/01-context-data.md)

## セーブは1行、ロードも1行

```python
game.save_service.save(state, "seebu.json")
tsuzuki = game.save_service.load_state("seebu.json")
```

すべてがセーブされます。手持ち、PC、バッグ、お金、バッジ、ポケモン図鑑、そだてや、位置、切られた草むら、ストーリーのフラグ、クエスト、プレイ時間、時計、設定。NPC は不要です。データから再構築されます。**進行中のバトルはセーブされません**。その前か後にセーブしてください。

書き込みはアトミックです。停電しても、古いファイルは無傷で残ります。

セーブに反応したい場合(メッセージ、効果音)は `save_game` を使います。同じファイルに書き込み、`game_saved` イベントを実行します。

```python
game.save_service.save_game(state, "seebu.json")
```

`save` とスロットはイベントを実行しません。ロードすると、`game_loaded` は必ず発動します。

## 複数のスロット

おなじみの「つづきから / はじめから」メニューのために:

```python
slot = game.save_slots("seebu")
slot.save("uno", state)

for info in slot.list():  # 新しい順
    if not info.valid:
        continue  # info.error が理由を教えてくれる
    print(f"{info.slot}: {info.summary.player_name}, バッジ {info.summary.badges}")

yomikomi = slot.load("uno")
slot.remove("uno")
```

`list()` はゲームをロードしません。要約(名前、お金、バッジ、手持ち、捕まえた数、時間、マップ)を読むだけです。スロットの名前は、英字、数字、`_`、`-` の1〜32文字です。

## 自分の設定

`GameState` には、覚えておきたいことのための小さな辞書があります。

```python
state.set_setting("moji_sokudo", "alta")
state.setting("moji_sokudo", "normale")  # 存在しなければ "futsuu"
```

## うまくいかないとき

```python
try:
    geemu = game.save_service.load_state("save.json")
except pokelib.SaveError as error:
    print(error)    # どのフィールドが間違っているかを教えてくれる
```

ファイルは全体が検査されます。改ざんされたセーブや、もう存在しない内容を含むセーブは、途中までロードされることなく拒否されます。ゲームを公開したあとでデータから種族、わざ、どうぐを**削除**するときは注意してください。

以前の形式のバージョン(1から5)のセーブは、今でも読めます。

## ファイルなしで

クラウドや独自の API を持つゲーム機向けには、文字列で扱います。

```python
moji = game.save_service.serialize(state)
tsuzuki = game.save_service.deserialize_state(moji)
```

例: `save_service_example`、`save_slots_example`、`game_state_example`。

次へ: [9. あなたのコンテンツ](09-your-content.md)
