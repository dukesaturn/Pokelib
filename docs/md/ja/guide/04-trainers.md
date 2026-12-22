# 4. トレーナー、PC、ポケモン図鑑、交換、タマゴ

[Italiano](../../it/guide/04-trainers.md) · [English](../../en/guide/04-trainers.md) · [Français](../../fr/guide/04-trainers.md) · [Español](../../es/guide/04-trainers.md) · [Deutsch](../../de/guide/04-trainers.md) · [目次](../00-index.md)

トレーナーは2種類です。`Player`(遊ぶ人)と `Npc`(それ以外)です。どちらも**手持ち、バッグ、お金**を持っています。

```cpp
pokelib::Player watashi = game->trainerFactory().createPlayer("player", "レッド");
pokelib::Npc raibaru = game->trainerFactory().createNpc("rival_blue");   // data/trainers/ から
```

プレイヤーは2つの識別子を持ちます。`id()` はあなたが選ぶテキストのキー(ここでは `"player"`)で、ポケモン(`ownerId`)とセーブに使います。`trainerNumber()` は**トレーナーID**で、10進16桁のランダムな数字です。`Player` が作られたときに生成され、セーブファイル(`trainerNumber`)に書かれるので、ロードのたびに変わることはありません。このフィールドのない古いセーブは新しい番号をもらい、16桁でない値は `SaveError` を投げます。`Npc` には番号がありません。ポケモンは、最初のトレーナーの名前と番号を覚えています。

普通、プレイヤーはこうして作りません。`game->newGame(...)` を使えば、[初期装備](12-game-loop.md#新しいゲーム)も与えられます。

## 要点

| やりたいこと | 使うもの |
|---|---|
| ポケモンを渡す | `gifts().give(player, pokemon)` |
| 最初のポケモン | `gifts().chooseStarter(player, pokemon)` |
| データからトレーナーを作る | `trainerFactory().createNpc("rival_blue")` |
| 交換する | `pokemonTrade().trade(a, 0, b, 0)` |
| そだてやを使う | `breeding().deposit(player, 0)` |

- **発動するイベント:** `pokemon_received`、`starter_chosen`、`trade_completed`、`egg_hatched`
- **変えられるもの:** そのあとに起こることは[イベント](02-events.md)で。タマゴは `game.json` で
- **詳細:** [サービス](../reference/02-pokemon-trainers.md)、[モデル](../reference/06-models.md)

## 手持ち

```cpp
player.party();                   // 最大6匹のポケモン
player.swapParty(0, 1);           // 順番を入れ替える
player.partyMember(0).heal(10);   // ポケモンを変更する
player.ableCount();               // 戦えるのは何匹か
player.healAll();                 // 全員を回復する
```

## プレイヤーにポケモンを渡す

最初のポケモン、捕獲、プレゼント。呼び出しはいつも1つです。

```cpp
const auto basho = player.receivePokemon(game->pokemonFactory().create("pidgey", 4));
if (basho == pokelib::ReceiveDestination::Pc) {
    /* 「PCに送られました」 */
}
if (basho == pokelib::ReceiveDestination::None) {
    /* 空きがない */
}
```

手持ちを埋め、次にPCを埋め、種族をポケモン図鑑に記録します。

ゲームの場面(プレゼント、最初のポケモン)なら `gifts()` を通してください。同じことをしてイベントも実行するので、反応できます。

```cpp
game->gifts().give(player, game->pokemonFactory().create("eevee", 10));
// has_starter を立てる
game->gifts().chooseStarter(player, game->pokemonFactory().create("squirtle", 5));
```

## PC

```cpp
player.depositToPc(1);               // 戦える最後の1匹になるなら false
player.withdrawFromPc(0, 0);         // ボックス0、マス0
if (auto p = player.pc().at(0, 0)) {
    /* p->get() がそのマスのポケモン */
}
```

PCにはどうぐも入っています(`player.pcItems()`)。ボックスの数と大きさはデータの中にあります。PCをポケモンセンターでしか使えないようにしたいなら、[センターサービス](11-places-and-people.md#ポケモンセンターとpc)を使ってください。

## ポケモン図鑑

どの種族も、見ていない、見た、捕まえたのどれかです。バトルが自動で更新します。

```cpp
player.pokedex().markSeen("mew");   // たとえばムービーのあとに
player.pokedex().caughtCount();
for (const auto& koumoku : player.pokedex().entries()) {
    /* dexNumber, speciesId, status */
}
```

種族のページ(高さ、重さ、とくせい、性別、タマゴグループ、捕獲率、説明)は、追加のサービスなしにデータから読めます。

```cpp
const auto& shuzoku = context.data().species("bulbasaur");
shuzoku.heightDm;      // デシメートル: 7 = 0.7 m
shuzoku.weightHg;      // ヘクトグラム: 69 = 6.9 kg
shuzoku.abilities;     // id。名前は ability.<id>
shuzoku.malePercent;   // 空 = 性別なし
shuzoku.eggGroups;     // id。名前は egg_group.<id>
shuzoku.catchRate;
context.localization().text("species_description." + shuzoku.id);
```

## お金、バッジ、歩数

```cpp
player.addMoney(500);
if (player.spendMoney(200)) {
    /* 支払い済み */
}
player.addBadge("boulder");
player.hasBadge("boulder");
```

## NPC のトレーナー

データの中に書かれています。`Npc` は、どう見せるかも教えてくれます。

```cpp
auto& tekisuto = game->localization();
tekisuto.text(rival.nameKey());   // 名前
rival.trainerClass();             // クラス。スプライトを選ぶのに使う
if (auto gyou = rival.dialogueKey("intro"))
    tekisuto.text(*gyou);
```

マップに置いて勝負を挑まれるようにする方法は、[第11章](11-places-and-people.md#マップ上のトレーナー)を見てください。

## 交換

交換は2人のプレイヤー(2つのゲーム、または `Player` として作ったあなたのNPC)の間で行われます。

```cpp
pokelib::Player tomodachi = game->trainerFactory().createPlayer("tomodachi", "グリーン");
tomodachi.receivePokemon(game->pokemonFactory().create("kadabra", 20));

auto& koukan = game->pokemonTrade();
if (koukan.canTrade(player, 0, tomodachi, 0)) {
    const auto kekka = koukan.trade(player, 0, tomodachi, 0);
    if (kekka.firstEvolvedInto) {
        /* player が受け取ったポケモンが進化した */
    }
}
```

ポケモンは最初のトレーナーを覚えています。`originalTrainerId()`(テキストのキー)、`originalTrainerName()`(名前)、`originalTrainerNumber()`(16桁のトレーナーID。`Npc` では空)で、通信交換による進化はここで起こります。データをマシンからマシンへ運ぶこと(ネットワーク、ファイル)は、あなたの仕事です。

## そだてやとタマゴ

そだてやをどこに置くかはあなたが決め、中で起こることはライブラリが管理します。

```cpp
auto& azukeya = game->breeding();
azukeya.deposit(player, 0);   // 1匹目のポケモンを預ける(最大2匹)
azukeya.deposit(player, 0);
azukeya.step(player, 1);   // そだてやを一歩分進める
if (azukeya.hasEgg(player))
    azukeya.collectEgg(player);

for (std::size_t i : azukeya.stepEggs(player, 1)) {
    /* i 番目のタマゴがかえった */
}
azukeya.withdraw(player, 0);
```

- 2匹のポケモンは、オスとメスで、共通のタマゴグループがあれば(`compatible`)タマゴを作ります。
- 生まれる子は母親の進化前の姿で、個体値の一部を受け継ぎます。
- タマゴ(`isEgg()`)は戦わず、回復もしません。
- 確率と必要な歩数は `config/game.json` で調整します。

[`exploration().step`](12-game-loop.md)でプレイヤーを動かしているなら、そだてやとタマゴはすでに自動で進んでいます(`step_taken` イベント)。`step` と `stepEggs` は**呼ばないでください**。一歩を二重に数えてしまいます。

例: `trainer_factory_example`、`trade_example`、`breeding_example`。

次へ: [5. どうぐ](05-items.md)
