# 8. セーブとロード

[Italiano](../../it/guide/08-saving.md) · [English](../../en/guide/08-saving.md) · [Français](../../fr/guide/08-saving.md) · [Español](../../es/guide/08-saving.md) · [Deutsch](../../de/guide/08-saving.md) · [目次](../00-index.md)

## 要点

| やりたいこと | 使うもの |
|---|---|
| セーブする | `saveService().saveGame(state, file)` |
| ロードする | `saveService().loadState(file)` |
| 複数のスロット | `saveSlots("saves")->list()` |
| 自分のデータ | `state.setSetting("キー", "値")` |

- **発動するイベント:** `game_saved`、`game_loaded`
- **変えられるもの:** 書き込み先は `serialize` で。形式は変えられない
- **詳細:** [セーブ](../reference/01-context-data.md)

## セーブは1行、ロードも1行

```cpp
game->saveService().save(state, "seebu.json");
pokelib::GameState tsuzuki = game->saveService().loadState("seebu.json");
```

すべてがセーブされます。手持ち、PC、バッグ、お金、バッジ、ポケモン図鑑、そだてや、位置、切られた草むら、ストーリーのフラグ、クエスト、プレイ時間、時計、設定。NPC は不要です。データから再構築されます。**進行中のバトルはセーブされません**。その前か後にセーブしてください。

書き込みはアトミックです。停電しても、古いファイルは無傷で残ります。

セーブに反応したい場合(メッセージ、効果音)は `saveGame` を使います。同じファイルに書き込み、`game_saved` イベントを実行します。

```cpp
game->saveService().saveGame(state, "seebu.json");
```

`save` とスロットはイベントを実行しません。ロードすると、`game_loaded` は必ず発動します。

## 複数のスロット

おなじみの「つづきから / はじめから」メニューのために:

```cpp
auto surotto = game->saveSlots("seebu");
surotto->save("ichi", state);

for (const pokelib::SaveSlotInfo& info : surotto->list()) {   // 新しい順
    if (!info.valid)
        continue;   // info.error が理由を教えてくれる
    std::cout << info.slot << ": " << info.summary.playerName << ", バッジ "
              << info.summary.badges << '\n';
}

pokelib::GameState yomikomi = surotto->load("ichi");
surotto->remove("ichi");
```

`list()` はゲームをロードしません。要約(名前、お金、バッジ、手持ち、捕まえた数、時間、マップ)を読むだけです。スロットの名前は、英字、数字、`_`、`-` の1〜32文字です。

## 自分の設定

`GameState` には、覚えておきたいことのための小さな辞書があります。

```cpp
state.setSetting("moji_sokudo", "hayai");
state.setting("moji_sokudo", "futsuu");   // 存在しなければ "futsuu"
```

## うまくいかないとき

```cpp
try {
    auto geemu = game->saveService().loadState("seebu.json");
} catch (const pokelib::SaveError& eraa) {
    std::cerr << eraa.what() << '\n';   // どのフィールドが間違っているかを教えてくれる
}
```

ファイルは全体が検査されます。改ざんされたセーブや、もう存在しない内容を含むセーブは、途中までロードされることなく拒否されます。ゲームを公開したあとでデータから種族、わざ、どうぐを**削除**するときは注意してください。

以前の形式のバージョン(1から5)のセーブは、今でも読めます。

## ファイルなしで

クラウドや独自の API を持つゲーム機向けには、文字列で扱います。

```cpp
const std::string moji = game->saveService().serialize(state);
auto tsuzuki = game->saveService().deserializeState(moji);
```

例: `save_service_example`、`save_slots_example`、`game_state_example`。

次へ: [9. あなたのコンテンツ](09-your-content.md)
