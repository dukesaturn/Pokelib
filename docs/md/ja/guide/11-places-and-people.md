# 11. 人、場所、ストーリー

[Italiano](../../it/guide/11-places-and-people.md) · [English](../../en/guide/11-places-and-people.md) · [Français](../../fr/guide/11-places-and-people.md) · [Español](../../es/guide/11-places-and-people.md) · [Deutsch](../../de/guide/11-places-and-people.md) · [目次](../00-index.md)

ここで、マップが生き生きと動き出します。すべてはマップと建物に結びつきます。メニューを見せるのはあなたのゲームです。

## 要点

| やりたいこと | 使うもの |
|---|---|
| 買う | `shops().buy(player, "potion", 3)` |
| 回復する | `center().heal(player)` |
| 誰に見つかったか知る | `trainerEncounters().spotter(player)` |
| 出来事を記録する | `story().set(player, "has_starter")` |
| クエストを管理する | `quests().advance(player)` |
| 話す、拾う | `interactions().interact(player)` |

- **発動するイベント:** `shop_bought`、`center_healed`、`pc_deposit`、`trainer_challenged`、`victory`、`badge_earned`、`quest_started`、`quest_completed`、`story_flag_set`
- **変えられるもの:** ルールは[イベント](02-events.md)で。品ぞろえ、トレーナー、クエストはデータで
- **詳細:** [ストーリーと場所](../reference/05-story-places.md)

## ショップ

建物が自分のショップを指し(`"shop": "marlow_mart"`)、ショップが売るものを示します。

```json
{
  "id": "marlow_mart",
  "nameKey": "shop.name.marlow_mart",
  "stock": [
    { "item": "potion" },
    { "item": "ether", "price": 1500 }
  ]
}
```

```cpp
auto& shops = game->shops();
if (auto mise = shops.shopHere(player)) {
    for (const auto& koumoku : mise->get().stock) {
        /* koumoku.itemId、koumoku.price */
    }
    const pokelib::TradeResult kekka = shops.buy(player, "potion", 3);
    shops.sell(player, "potion", 1);
}
```

`buy` と `sell` は `Ok` か、できなかった理由を返します。`NotHere`、`NotInStock`、`NotEnoughMoney`、`BagFull`、`NotSellable`、`NotInBag`、`InvalidQuantity` です。`canBuy`、`canSell`、`sellPrice` はメニューのためのものです。売値は価格の `sellPercent`(50%)です。

## ポケモンセンターとPC

建物はサービスを提供できます。`"services": ["heal", "pc"]`。

```cpp
auto& center = game->center();
if (center.canHeal(player))
    center.heal(player);
if (center.canUsePc(player)) {
    center.deposit(player, 1);       // 手持ちからPCへ
    center.withdraw(player, 0, 0);   // ボックス、マス
}
```

ここで回復した人は、負けたときにこのセンターを覚えています。

### PCを開いてボックスをめくる

PCのメニューのために、モデルを触る必要はありません。サービスに操作が用意されています。

```cpp
center.openPc(player);   // pc_opened イベント: 空きのあるボックスを選ぶ
const std::size_t box = center.currentBox(player);   // どのボックスが開いているか
for (const pokelib::PcSlotView& masu : center.boxContents(player, box))
    std::cout << masu.slot << ": " << masu.nickname << " (" << masu.speciesId
              << ") Lv." << masu.level << '\n';
center.selectBox(player, 2);       // ボックスを切り替える(なければ std::out_of_range)
center.withdraw(player, box, 0);   // マス0を引き取る
```

`openPc` は、現在のボックスに空きがあればそれを選び、なければその次の空きのあるボックスを選びます(先頭に戻りながら探します)。別の基準がよければ、`pc_opened` イベントを置き換えてください。

### PCの中のどうぐ

どうぐを拾ってバッグがいっぱいでも、なくなりはしません。**PCのどうぐ預かり**(`player.pcItems()`。ゲームといっしょにセーブされる `Bag`)に入ります。

```cpp
switch (center.receiveItem(player, "potion", 3)) {
    case pokelib::ItemDestination::Bag:
        break;   // バッグに入った
    case pokelib::ItemDestination::Pc:
        break;   // バッグがいっぱい: PCに入った
    case pokelib::ItemDestination::None:
        break;   // どこにも入らない
}

if (player.pcItems().count("potion") > 0) {
    /* PCのメニューに表示する */
}
```

どうぐをバッグに戻すには、`Bag` のメソッド(`pcItems().remove`、`bag().add`)を使います。

## ストーリーフラグ

フラグは、ゲームといっしょにセーブされる「起きた/起きていない」の記録です。まず `world.json` の `flags` に宣言し、そのあとで次のように使います。

```cpp
game->story().set(player, "has_starter");
game->story().has(player, "has_starter");
game->story().clear(player, "has_starter");
```

フラグの力はデータの中にあります。`requires` は、条件が満たされるまで、ドア、出口、トレーナー、イベント、クエストを閉じておきます。`!` は「まだ〜でない」という意味です。

```json
{
  "building": "marlow_hall",
  "x": 22,
  "y": 3,
  "requires": ["beat_flint"]
}
{
  "x": 0,
  "y": 15,
  "toMap": "route_1",
  "toX": 46,
  "toY": 8,
  "requires": ["has_starter", "!met_rival"]
}
```

ライブラリが自動で作るフラグもあり、どの `requires` でも使えます。`defeated:<トレーナー>`、`event:<イベント>`、`descriptive:<シーン>`。

## 人と地面のどうぐ

マップファイルの中に:

```json
"talkers": [
  {
    "id": "hiker",
    "text": "talk.route_1.hiker",
    "x": 4,
    "y": 8,
    "setsFlags": []
  }
],
"pickups": [
  {
    "id": "potion_1",
    "item": "potion",
    "quantity": 1,
    "x": 2,
    "y": 2
  }
]
```

プレイヤーが「アクション」ボタンを押したとき:

```cpp
const auto mitsuketa = game->interactions().interact(player);

switch (mitsuketa.kind) {
    case pokelib::InteractionKind::Talk:
        game->localization().text(mitsuketa.textKey);
        break;
    case pokelib::InteractionKind::Pickup:
        break;   // すでにバッグの中
    case pokelib::InteractionKind::PickupToPc:
        break;   // バッグがいっぱい: PCに入った
    case pokelib::InteractionKind::PickupBagFull:
        break;   // バッグがいっぱいで、そのまま残る
    case pokelib::InteractionKind::Event:
        game->events().run(player, mitsuketa.eventId);
        break;
    case pokelib::InteractionKind::Nothing:
        break;
}
```

## マップ上のトレーナー

```json
"trainers": [
  {
    "trainer": "leader_flint",
    "x": 8,
    "y": 3,
    "facing": "down",
    "sight": 6,
    "setsFlags": ["beat_flint"],
    "badge": "boulder"
  }
]
```

トレーナーは、前方 `sight` マスまでを見ます。壁やほかの障害物は視線をさえぎります。

```cpp
auto& shoubu = game->trainerEncounters();
if (auto id = shoubu.spotter(player)) {   // 誰かに見つかった
    const auto kekka = shoubu.challenge(player, *id, controller, observer);
    game->defeat().resolve(player, kekka);
}
```

勝つと、`challenge` が勝利を記録し、フラグを立て、バッジを渡します。ジム攻略の完了です。バッジは `badge_earned` を発動させ、それがプレイヤーの**言うことを聞くレベル**も上げます。値はジムリーダーの JSON の `"obedienceLevel"` です(たとえばフリントなら 20)。話しかけて勝負を挑むには、`canChallenge(player, id)` を使います。フレーム単位のゲームでは、[`battleSessions().trainer`](06-battles.md#フレーム単位のゲームでのバトル)を使います。

### ジムとポケモンリーグ

`tests/data/` のテスト用ワールド(ゲームのコンテンツがない `data/` ではありません)には、完全なコースがあります。すべて JSON で、コピーして変更できます。

| 場所 | 内容 |
|---|---|
| マーロウ | フリント(いわ、`boulder`)とヴェラ(エスパー、`mind`) |
| ポートシティ | マリーナ(みず、`cascade`)とボルト(でんき、`spark`) |
| シンダーバーグ | ブレイス(ほのお、`flame`)とヴェノム(どく、`toxin`) |
| ヴェルダリア | フローラ(くさ、`leaf`)とガスト(ひこう、`feather`)、そして**ポケモンリーグ** |

ジムは、内部のマップを持つ建物で、そのジムリーダーが `setsFlags`(`beat_<名前>`)と `badge` つきで配置されています。上のフリントのとおりです。バッジの名前は `badge.<id>` のテキストです。

リーグは、8つの `beat_*` フラグを必要とする建物です(`verdant` での配置にある `requires`)。中の `league_inside` は、5つの部屋でできた縦長の部屋です。四天王の4人(`elite_nyx`、`elite_brann`、`elite_selene`、`elite_ignis`)と、チャンピオンの `champion_aurelio` がいます。それぞれの部屋は、中にいるトレーナーのフラグを必要とする `exits` で閉じられているので、どの勝負も避けて通れません。

```json
"exits": [
  {
    "x": 8,
    "y": 20,
    "toMap": "league_inside",
    "toX": 8,
    "toY": 19,
    "requires": ["beat_nyx"]
  }
]
```

チャンピオンに勝つと `league_champion` が立ち、最後の広間が開きます。そこでは、歩くと発動するイベントが `hall_of_fame`(`champion` バッジ、20000円、フラグ `hall_of_fame`)を実行します。このイベントを置き換えれば、自分だけの式典になります。

## イベント

イベントは「何かが起きること」です。マップに置きます。

```json
"events": [
  {
    "event": "choose_starter",
    "x": 5,
    "y": 6,
    "trigger": "step",
    "requires": ["!has_starter"]
  },
  {
    "event": "notice_board",
    "x": 9,
    "y": 2,
    "trigger": "interact",
    "once": false
  }
]
```

`step` は上を歩くと作動し、`interact` は前に立ってアクションを押すと作動します。`once`(通常は真)は、1回だけ起こるようにします。

### イベントを書く

イベントは小さなクラスで、id と `run` を持ちます。

```cpp
class SutaataaSentaku final : public pokelib::IGameEvent {
public:
    std::string id() const override {
        return "choose_starter";
    }

    void run(pokelib::EventContext& c) override {
        c.player.receivePokemon(c.game.pokemonFactory().create("charmander", 5));
        c.game.story().set(c.player, "has_starter");
    }
};

game->events().add(std::make_unique<SutaataaSentaku>());   // 起動時に1回だけ
```

`run` の中では、ゲーム全体(`c.game`)とプレイヤー(`c.player`)が使えます。イベントの書き方、置き換え方、組み合わせ方は、[第2章](02-events.md)で説明しています。

```cpp
auto& ibento = game->events();
if (auto id = ibento.onStep(player))
    ibento.run(player, *id);
if (auto id = ibento.onInteract(player))
    ibento.run(player, *id);
for (const std::string& id : ibento.missing()) {
    /* マップが使っているが、あなたがまだ書いていない */
}
```

表示する文章は、キー `event.<id>` で、`ibento.textKey(id)` で得られます。

### 標準で用意されているイベント

自分のものに加えて、勝利、購入、回復、歩数などのための標準の46個があります。一覧は[第2章](02-events.md#どんな場面があるか)にあります。

## クエスト

```json
{
  "id": "first_steps",
  "nameKey": "quest.name.first_steps",
  "objectives": [
    {
      "id": "get_starter",
      "requires": ["has_starter"]
    },
    {
      "id": "beat_flint",
      "requires": ["beat_flint"]
    }
  ],
  "rewards": {
    "money": 500,
    "items": [
      { "item": "potion", "quantity": 3 }
    ]
  }
}
```

目標はフラグです。手で何かを更新する必要はありません。クエストの `requires` が、いつ受けられるかを決めます。

```cpp
auto& quests = game->quests();
quests.start(player, "first_steps");
for (const auto& t : quests.objectives(player, "first_steps")) {
    /* t.textKey、t.done */
}
if (quests.status(player, "first_steps") == pokelib::QuestStatus::Completable)
    quests.complete(player, "first_steps");   // 報酬を渡す
```

`available`、`active`、`completed` は、日誌を埋めます。`advance(player)` は、できることをすべて自動で開始し、完了させ、何が起きたかを教えてくれます。

## ワールドを止めるシーン

オープニング、殿堂入り、ムービーのためには、`IDescriptiveEvent` を使います。有効な間、プレイヤーは動かず、**コードをいつ動かすかはあなたが決めます**(たとえばフェードアウトのあとに)。

```cpp
class Opuningu final : public pokelib::IDescriptiveEvent {
public:
    std::string id() const override {
        return "intro";
    }

    // 続きのシーン
    void prepare(pokelib::DescriptiveContext& c) override {
        c.events.then("saisho_no_purezento");
    }

    void run(pokelib::DescriptiveContext&) override { /* あなたのシーン */ }
};

auto& shiin = game->descriptiveEvents();
shiin.add(std::make_unique<Opuningu>());
shiin.start(player, "intro");   // prepare(): ワールドが止まる
shiin.execute(player);          // run() と finish()
if (shiin.hasNext())
    shiin.startNext(player);
```

キューに入れたイベント(`saisho_no_purezento`)も、`add` で追加する必要があります。`frozen()` は操作を止めるべきかを、`hasRun` はそのシーンがすでに行われたかを教えてくれ、`cancel()` はすべてを取り消します。

例: `shop_service_example`、`center_service_example`、`story_service_example`、`interaction_example`、`trainer_encounter_example`、`event_service_example`、`quest_example`、`descriptive_event_example`。

次へ: [12. ゲームループ](12-game-loop.md)
