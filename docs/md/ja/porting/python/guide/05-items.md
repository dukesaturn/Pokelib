# 5. どうぐとバッグ

[Italiano](../../../../it/porting/python/guide/05-items.md) · [English](../../../../en/porting/python/guide/05-items.md) · [Français](../../../../fr/porting/python/guide/05-items.md) · [Español](../../../../es/porting/python/guide/05-items.md) · [Deutsch](../../../../de/porting/python/guide/05-items.md) · [目次](../00-index.md)

## 要点

| やりたいこと | 使うもの |
|---|---|
| バッグに入れる | `player.bag.add("potion", 3)` |
| 何かに効くか知る | `item_service.can_use(item, pokemon)` |
| 手持ちの1匹に使う | `item_service.use_on_party(player, "potion", 0)` |
| 持たせる | `pokemon.set_held_item("leftovers")` |

- **発動するイベント:** `item_used`。必要なら `level_up` と `evolution`
- **変えられるもの:** 新しいどうぐは `items/*.json` に
- **詳細:** [`item_service`](../reference/02-pokemon-trainers.md)

## バッグ

```python
player.bag.add("potion", 3)  # 実際に何個入ったかを返す
player.bag.remove("potion")  # 足りなければ False
player.bag.count("potion")
player.bag.has("town_map")  # たいせつなものに便利
```

バッグのメニューには、**ポケット**を1つずつ尋ねます。

```python
for koumoku in player.bag.pocket(pokelib.ItemCategory.MEDICINE):
    name = game.localization.text("item." + koumoku.item_id)

    print(f"{name} x{koumoku.quantity}")
```

ポケットは `Medicine`、`Ball`、`Machine`(わざマシン)、`HiddenMachine`(ひでんマシン)、`Evolution`、`Battle`、`Berry`、`Key`、`Misc` です。

## どうぐを使う

```python
items = game.item_service
kizuguri = game.data.item("potion")

if items.can_use(kizuguri, pokemon):
    kekka = items.use_from_bag(player.bag, "potion", pokemon)
    for bunshou in kekka.messages:
        print(bunshou)
```

- `can_use` は何も変えません。意味のない項目をグレーアウトするのに使います。
- `use_from_bag` は、**何かが起きたときだけ**どうぐを消費します。
- メッセージはすでに翻訳されています。
- `kekka.level_up` と `kekka.evolved_into` は、アニメーションを見せる必要があるかを教えてくれます。

ゲーム中に手持ちのポケモンに使うなら `use_on_party` が望ましいです。同じことをして、イベント(`item_used`、`level_up`、`evolution`)も実行します。

```python
kekka = game.item_service.use_on_party(player, "rare_candy", 0)
```

**わざマシンとひでんマシンは、覚えられるポケモンにだけ:** わざマシンやひでんマシンは、そのポケモンの種族が `machines` にそのわざを挙げているときだけ使えます([あなたのコンテンツ](09-your-content.md#種族)を参照)。先に `pokemon.can_learn_by_machine("thunderbolt")` か `item_service.can_use` で調べてください。種族が覚えられない、すでに知っている、空きがなく忘れるわざも選んでいない場合は、`false` が返ります。

わざを選ぶ必要があるどうぐもあります(エーテル、ポイントアップ、すでに4つわざを持つポケモンへのわざマシン)。

```python
sentaku = pokelib.ItemUseContext()
sentaku.move_slot = 1  # どのわざのPPを回復するか
sentaku.replace_move_slot = 3  # どのわざを忘れるか
game.item_service.use_from_bag(player.bag, "ether", pokemon, sentaku)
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

```python
pokemon.set_held_item("leftovers")  # たべのこし
pokemon.set_held_item("")  # 外す
```

バトル中は自動で働きます。ちょうどよいときに食べるきのみ、たべのこし、もくたん、こだわりハチマキ、いのちのたま、きあいのハチマキ、がくしゅうそうちなどです。バッグとポケモンの間でどうぐを移すのは、あなたのメニューの仕事です(`remove` のあとに `set_held_item`)。

購入と売却: [ショップ](11-places-and-people.md#ショップ)。

例: `item_service_example`。

次へ: [6. バトル](06-battles.md)
