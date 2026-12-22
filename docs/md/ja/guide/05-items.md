# 5. どうぐとバッグ

[Italiano](../../it/guide/05-items.md) · [English](../../en/guide/05-items.md) · [Français](../../fr/guide/05-items.md) · [Español](../../es/guide/05-items.md) · [Deutsch](../../de/guide/05-items.md) · [目次](../00-index.md)

## 要点

| やりたいこと | 使うもの |
|---|---|
| バッグに入れる | `player.bag().add("potion", 3)` |
| 何かに効くか知る | `itemService().canUse(item, pokemon)` |
| 手持ちの1匹に使う | `itemService().useOnParty(player, "potion", 0)` |
| 持たせる | `pokemon.setHeldItem("leftovers")` |

- **発動するイベント:** `item_used`。必要なら `level_up` と `evolution`
- **変えられるもの:** 新しいどうぐは `items/*.json` に
- **詳細:** [`itemService()`](../reference/02-pokemon-trainers.md)

## バッグ

```cpp
player.bag().add("potion", 3);   // 実際に何個入ったかを返す
player.bag().remove("potion");   // 足りなければ false
player.bag().count("potion");
player.bag().has("town_map");   // たいせつなものに便利
```

バッグのメニューには、**ポケット**を1つずつ尋ねます。

```cpp
for (const auto& koumoku : player.bag().pocket(pokelib::ItemCategory::Medicine))
    std::cout << game->localization().text("item." + koumoku.itemId) << " x" << koumoku.quantity
              << '\n';
```

ポケットは `Medicine`、`Ball`、`Machine`(わざマシン)、`HiddenMachine`(ひでんマシン)、`Evolution`、`Battle`、`Berry`、`Key`、`Misc` です。

## どうぐを使う

```cpp
auto& items = game->itemService();
const pokelib::ItemData& kizuguri = game->data().item("potion");

if (items.canUse(kizuguri, pokemon)) {
    const auto kekka = items.useFromBag(player.bag(), "potion", pokemon);
    for (const std::string& bunshou : kekka.messages)
        std::cout << bunshou << '\n';
}
```

- `canUse` は何も変えません。意味のない項目をグレーアウトするのに使います。
- `useFromBag` は、**何かが起きたときだけ**どうぐを消費します。
- メッセージはすでに翻訳されています。
- `kekka.levelUp` と `kekka.evolvedInto` は、アニメーションを見せる必要があるかを教えてくれます。

ゲーム中に手持ちのポケモンに使うなら `useOnParty` が望ましいです。同じことをして、イベント(`item_used`、`level_up`、`evolution`)も実行します。

```cpp
const auto kekka = game->itemService().useOnParty(player, "rare_candy", 0);
```

**わざマシンとひでんマシンは、覚えられるポケモンにだけ:** わざマシンやひでんマシンは、そのポケモンの種族が `machines` にそのわざを挙げているときだけ使えます([あなたのコンテンツ](09-your-content.md#種族)を参照)。先に `pokemon.canLearnByMachine("thunderbolt")` か `itemService().canUse` で調べてください。種族が覚えられない、すでに知っている、空きがなく忘れるわざも選んでいない場合は、`false` が返ります。

わざを選ぶ必要があるどうぐもあります(エーテル、ポイントアップ、すでに4つわざを持つポケモンへのわざマシン)。

```cpp
pokelib::ItemUseContext sentaku;
sentaku.moveSlot = 1;          // どのわざのPPを回復するか
sentaku.replaceMoveSlot = 3;   // どのわざを忘れるか
game->itemService().useFromBag(player.bag(), "ether", pokemon, sentaku);
```

## どうぐにできること

JSON ファイルの中で決めます。コードは要りません。

| 効果 | 例 |
|---|---|
| HPを回復する | キズぐすり |
| 状態異常を治す | どくけし、なんでもなおし |
| ひんしから復活させる | げんきのかけら |
| PPを回復する | エーテル、エリクサー |
| レベルを上げる | ふしぎなアメ |
| 基礎ポイントを与える | プロテイン |
| 最大PPを増やす | ポイントアップ |
| 進化させる | 進化の石 |
| わざを教える | わざマシン(消費される)、ひでんマシン(残る) |
| 捕獲する | ボール(バトル中のみ) |

そのほかのどうぐは別の用途に使われます。[つりざおとむしよけ](10-world.md#つりざおとむしよけ)と、**持たせる**どうぐです。

## 持たせるどうぐ

```cpp
pokemon.setHeldItem("leftovers");   // たべのこし
pokemon.setHeldItem("");            // 外す
```

バトル中は自動で働きます。ちょうどよいときに食べるきのみ、たべのこし、もくたん、こだわりハチマキ、いのちのたま、きあいのハチマキ、がくしゅうそうちなどです。バッグとポケモンの間でどうぐを移すのは、あなたのメニューの仕事です(`remove` のあとに `setHeldItem`)。

購入と売却: [ショップ](11-places-and-people.md#ショップ)。

例: `item_service_example`。

次へ: [6. バトル](06-battles.md)
