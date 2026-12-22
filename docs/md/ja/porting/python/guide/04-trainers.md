# 4. トレーナー、PC、ポケモン図鑑、交換、タマゴ

[Italiano](../../../../it/porting/python/guide/04-trainers.md) · [English](../../../../en/porting/python/guide/04-trainers.md) · [Français](../../../../fr/porting/python/guide/04-trainers.md) · [Español](../../../../es/porting/python/guide/04-trainers.md) · [Deutsch](../../../../de/porting/python/guide/04-trainers.md) · [目次](../00-index.md)

トレーナーは2種類です。`Player`(遊ぶ人)と `Npc`(それ以外)です。どちらも**手持ち、バッグ、お金**を持っています。

```python
watashi = game.trainer_factory.create_player("player", "レッド")
raibaru = game.trainer_factory.create_npc("rival_blue")  # data/trainers/ から
```

プレイヤーは2つの識別子を持ちます。`id` はあなたが選ぶテキストのキー(ここでは `"player"`)で、ポケモン(`owner_id`)とセーブに使います。`trainer_number` は**トレーナーID**で、10進16桁のランダムな数字です。`Player` が作られたときに生成され、セーブファイル(`trainer_number`)に書かれるので、ロードのたびに変わることはありません。このフィールドのない古いセーブは新しい番号をもらい、16桁でない値は `SaveError` を投げます。`Npc` には番号がありません。ポケモンは、最初のトレーナーの名前と番号を覚えています。

普通、プレイヤーはこうして作りません。`game.new_game(...)` を使えば、[初期装備](12-game-loop.md#新しいゲーム)も与えられます。

## 要点

| やりたいこと | 使うもの |
|---|---|
| ポケモンを渡す | `gifts.give(player, pokemon)` |
| 最初のポケモン | `gifts.choose_starter(player, pokemon)` |
| データからトレーナーを作る | `trainer_factory.create_npc("rival_blue")` |
| 交換する | `pokemon_trade.trade(a, 0, b, 0)` |
| そだてやを使う | `breeding.deposit(player, 0)` |

- **発動するイベント:** `pokemon_received`、`starter_chosen`、`trade_completed`、`egg_hatched`
- **変えられるもの:** そのあとに起こることは[イベント](02-events.md)で。タマゴは `game.json` で
- **詳細:** [サービス](../reference/02-pokemon-trainers.md)、[モデル](../reference/06-models.md)

## 手持ち

```python
player.party  # 最大6匹のポケモン
player.swap_party(0, 1)  # 順番を入れ替える
player.party_member(0).heal(10)  # ポケモンを変更する
player.able_count  # 戦えるのは何匹か
player.heal_all()  # 全員を回復する
```

## プレイヤーにポケモンを渡す

最初のポケモン、捕獲、プレゼント。呼び出しはいつも1つです。

```python
basho = player.receive_pokemon(game.pokemon_factory.create("pidgey", 4))
if basho == pokelib.ReceiveDestination.PC:
    ...  # 「PCに送られました」
if basho == pokelib.ReceiveDestination.NONE:
    ...  # 空きがない
```

手持ちを埋め、次にPCを埋め、種族をポケモン図鑑に記録します。

ゲームの場面(プレゼント、最初のポケモン)なら `gifts` を通してください。同じことをしてイベントも実行するので、反応できます。

```python
game.gifts.give(player, game.pokemon_factory.create("eevee", 10))
# has_starter を立てる
game.gifts.choose_starter(player, game.pokemon_factory.create("squirtle", 5))
```

## PC

```python
player.deposit_to_pc(1)  # 戦える最後の1匹になるなら False
player.withdraw_from_pc(0, 0)  # ボックス0、マス0
p = player.pc.at(0, 0)
if p:
    ...  # p->get() がそのマスのポケモン
```

PCにはどうぐも入っています(`player.pc_items`)。ボックスの数と大きさはデータの中にあります。PCをポケモンセンターでしか使えないようにしたいなら、[センターサービス](11-places-and-people.md#ポケモンセンターとpc)を使ってください。

## ポケモン図鑑

どの種族も、見ていない、見た、捕まえたのどれかです。バトルが自動で更新します。

```python
player.pokedex.mark_seen("mew")  # たとえばムービーのあとに
player.pokedex.caught_count
for koumoku in player.pokedex.entries():
    ...  # dexNumber, speciesId, status
```

種族のページ(高さ、重さ、とくせい、性別、タマゴグループ、捕獲率、説明)は、追加のサービスなしにデータから読めます。

```python
species = game.data.species("bulbasaur")

species.height_dm       # デシメートル: 7 = 0.7 m
species.weight_hg       # ヘクトグラム: 69 = 6.9 kg
species.abilities       # id。名前は ability.<id>
species.male_percent    # 空 = 性別なし
species.egg_groups      # id。名前は egg_group.<id>
species.catch_rate

game.localization.text("species_description." + species.id)
```

## お金、バッジ、歩数

```python
player.add_money(500)
if player.spend_money(200):
    ...  # 支払い済み
player.add_badge("boulder")
player.has_badge("boulder")
```

## NPC のトレーナー

データの中に書かれています。`Npc` は、どう見せるかも教えてくれます。

```python
tekisuto = game.localization
tekisuto.text(raibaru.name_key)  # 名前
raibaru.trainer_class  # クラス。スプライトを選ぶのに使う
gyou = raibaru.dialogue_key("intro")
if gyou:
    tekisuto.text(gyou)
```

マップに置いて勝負を挑まれるようにする方法は、[第11章](11-places-and-people.md#マップ上のトレーナー)を見てください。

## 交換

交換は2人のプレイヤー(2つのゲーム、または `Player` として作ったあなたのNPC)の間で行われます。

```python
tomodachi = game.trainer_factory.create_player("tomodachi", "グリーン")
tomodachi.receive_pokemon(game.pokemon_factory.create("kadabra", 20))

koukan = game.pokemon_trade
if koukan.can_trade(player, 0, tomodachi, 0):
    kekka = koukan.trade(player, 0, tomodachi, 0)
    if kekka.first_evolved_into:
        ...  # player が受け取ったポケモンが進化した
```

ポケモンは最初のトレーナーを覚えています。`original_trainer_id`(テキストのキー)、`original_trainer_name`(名前)、`original_trainer_number`(16桁のトレーナーID。`Npc` では空)で、通信交換による進化はここで起こります。データをマシンからマシンへ運ぶこと(ネットワーク、ファイル)は、あなたの仕事です。

## そだてやとタマゴ

そだてやをどこに置くかはあなたが決め、中で起こることはライブラリが管理します。

```python
azukeya = game.breeding
azukeya.deposit(player, 0)  # 1匹目のポケモンを預ける(最大2匹)
azukeya.deposit(player, 0)
azukeya.step(player, 1)  # そだてやを一歩分進める
if azukeya.has_egg(player):
    azukeya.collect_egg(player)

for i in azukeya.step_eggs(player, 1):
    ...  # i 番目のタマゴがかえった
azukeya.withdraw(player, 0)
```

- 2匹のポケモンは、オスとメスで、共通のタマゴグループがあれば(`compatible`)タマゴを作ります。
- 生まれる子は母親の進化前の姿で、個体値の一部を受け継ぎます。
- タマゴ(`is_egg`)は戦わず、回復もしません。
- 確率と必要な歩数は `config/game.json` で調整します。

[`exploration.step`](12-game-loop.md)でプレイヤーを動かしているなら、そだてやとタマゴはすでに自動で進んでいます(`step_taken` イベント)。`step` と `step_eggs` は**呼ばないでください**。一歩を二重に数えてしまいます。

例: `trainer_factory_example`、`trade_example`、`breeding_example`。

次へ: [5. どうぐ](05-items.md)
