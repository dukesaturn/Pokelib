# 5. ストーリーと場所

[← リファレンス](00-index.md) · [Italiano](../../../../it/porting/python/reference/05-story-places.md) · [English](../../../../en/porting/python/reference/05-story-places.md) · [Français](../../../../fr/porting/python/reference/05-story-places.md) · [Español](../../../../es/porting/python/reference/05-story-places.md) · [Deutsch](../../../../de/porting/python/reference/05-story-places.md)

ガイドの章: [人、場所、ストーリー](../guide/11-places-and-people.md)。

**このページの内容**

| 項目 | 用途 |
|---|---|
| [StoryService: `story`](#storyservice-story) | ストーリーのフラグ |
| [QuestService: `quests`](#questservice-quests) | ミッションと報酬 |
| [EventService: `events`](#eventservice-events) | イベントを登録し、置き換え、実行する |
| [DescriptiveEventService: `descriptive_events`](#descriptiveeventservice-descriptive_events) | ワールドを止めるシーン |
| [ShopService: `shops`](#shopservice-shops) | 買う、売る |
| [CenterService: `center`](#centerservice-center) | ポケモンセンターとPC |
| [DefeatService: `defeat`](#defeatservice-defeat) | 負けたときに起こること |
| [TrainerEncounterService: `trainer_encounters`](#trainerencounterservice-trainer_encounters) | マップ上のトレーナー |

## StoryService: `story`

### メソッド

| メソッド | 内容 |
|---|---|
| `has`、`set`、`clear` | フラグ1つ |
| `satisfied(player, 条件)` | すべてが真。`!flag` は「まだ〜でない」の意味 |
| `defeated_flag(トレーナーid)` | 勝利のフラグの名前 |

`set` と `clear` は、`config/world.json` に宣言されたフラグしか受け付けません。新しいフラグは、`story_flag_set` を実行します。

### 例

```python
if not game.story.satisfied(player, {"!hall_of_fame"}):
    "あなたはチャンピオンです\n"
```

### できること

通れない道、閉まったドア、変化するセリフ。

### 置き換え

できません。

### ライブラリ内での利用元

ワールド、やりとり、イベント、クエスト、トレーナー。

## QuestService: `quests`

### メソッド

| メソッド | 内容 |
|---|---|
| `status(player, id)` | `Unavailable`、`Available`、`Active`、`Completable`、`Completed` |
| `objectives(player, id)` | 目標と、達成したか |
| `start`、`complete` | 手動で。チェックしてから、イベントを発動する |
| `mark_started`、`grant_rewards` | 純粋なアクション。`quest_started` と `quest_completed` のイベントが使う。クエストを記録し、報酬(お金、どうぐ、フラグ)を渡す |
| `available`、`active`、`completed` | 一覧 |
| `advance(player)` | できることをすべて開始し、完了させる |

`quest_started` と `quest_completed` を実行します。バッグに入りきらない報酬は、`not_given` に入ります。

### 例

```python
progress = game.quests.advance(player)

for quest_id in game.quests.active(player):
    for objective in game.quests.objectives(player, quest_id):
        mark = "[x] " if objective.done else "[ ] "

        print(mark + game.localization.text(objective.text_key))
```

### できること

ミッションの日誌、通知。`advance` を使わなければ、NPC に手動で受けさせることもできます。

### 置き換え

クエストは `quests/*.json` にあります。`complete` は可能かをチェックし、報酬は `quest_completed` イベントが渡します。違う報酬にしたければ、それを置き換えてください。置き換えたうえで標準の報酬を残したければ、`quests.grant_rewards(player, id)` を呼びます。報酬を渡し、フラグ `quest:<id>:completed` を立てます。

### ライブラリ内での利用元

なし。ラッパーで十分です。

## EventService: `events`

### メソッド

| メソッド | 内容 |
|---|---|
| `add(イベント)` | 登録する。id がすでにあればエラー |
| `replace(イベント)` | 登録する、または置き換える |
| `has`、`missing()` | `missing` は、マップが使っているのに登録されていないイベントを列挙する |
| `run(player, id, subject, index)` または `run(player, id, EventPayload)` | 実行する。id が存在しなければエラー |
| `on_step`、`on_interact` | どのマップイベントが発動するか |
| `has_run`、`text_key` | すでに起きたか。テキストのキー |
| `add_observer(関数)`、`remove_observer(ハンドル)` | **すべての**イベントを聞く。空のものも。関数は `EventNotice`(`id`、`subject`、`index`、`amount`)とプレイヤーを受け取り、イベントがその役目を終えた**あと**に呼ばれる。イベントを発動したスレッドで動く |

### 置き換え

**イベントを置き換える:** `replace`。[イベント](07-events.md)を見てください。

```python
for id in game.events.missing():
    print(f"イベントがありません: {id}")
```

### ライブラリ内での利用元

ほとんどすべてのサービス。サービスは置き換えられませんが、個々のイベントは置き換えられます。

## DescriptiveEventService: `descriptive_events`

ワールドを止めるシーンで、2段階で動きます。

### メソッド

| メソッド | 内容 |
|---|---|
| `add(シーン)` | 登録する。置き換えはできない |
| `start(player, id)` | `prepare` を呼ぶ |
| `execute(player)` | `run` のあと `finish` を呼ぶ |
| `then(id)`、`has_next`、`start_next` | シーンの連鎖 |
| `cancel()` | すべてを取り消す |
| `active`、`phase`、`frozen`、`has_run` | 状態 |

### 例

```python
class Opuningu(pokelib.DescriptiveEvent):
    def id(self):
        return "intro"

    def run(self, context):
        context.player.add_money(100)
```

```python
game.descriptive_events.add(Opuningu())
game.descriptive_events.start(player, "intro")
game.descriptive_events.execute(player)
```

`start` と `execute` の間、ワールドは止まっています。シーンをゆっくり見せてください。

### ライブラリ内での利用元

`world`。移動を止めるために。

## ShopService: `shops`

### メソッド

| メソッド | 内容 |
|---|---|
| `shop_here(player)` | いる建物のショップ |
| `sell_price(どうぐ)` | 売値 |
| `can_buy`、`buy`、`can_sell`、`sell` | `TradeResult` を返す |
| `settle_purchase`、`settle_sale` | 純粋なアクション。チェックもイベントもなしで、お金とどうぐを動かす |

`buy` と `sell` はチェックし、お金とどうぐのやりとりは `shop_bought` と `shop_sold` のイベントが行います。それらが `settle_purchase` と `settle_sale` を呼びます。そのため、あなたのイベントは、まさにそれらを呼ぶことで「標準の処理をして、そのあとで別のことをする」ことができます。

### 例

```python
shop = game.shops.shop_here(player)

if shop:
    for entry in shop.stock:
        print(entry.item_id, entry.price)

if game.shops.buy(player, "potion", 3) == pokelib.TradeResult.NOT_ENOUGH_MONEY:
    print("お金が足りません")
```

### 置き換え

品ぞろえと価格は `shops/*.json` に、売値のパーセントは `config/world.json` にあります。やりとりは、`shop_bought` と `shop_sold` を置き換えて変えます。アクションを禁止するには、[ラッパー](00-index.md#ラッパー)を使います。

たとえば、ゲーム内の0日目は半額で、それをフラグに保存する場合:

```python
class Waribiki(pokelib.GameEvent):
    def id(self):
        return "shop_bought"

    def run(self, context):
        shop = context.game.shops.shop_here(context.player)

        if not shop:
            return

        for entry in shop.stock:
            if entry.item_id == context.subject:
                price = entry.price * context.amount

                if context.player.has_flag("sale"):
                    price //= 2

                context.player.spend_money(price)
                context.player.bag.add(context.subject, context.amount)
```

```python
game.events.replace(Waribiki())
player.set_flag("sale")
```

### ライブラリ内での利用元

なし。ラッパーで十分です。

## CenterService: `center`

ほかのサービスと同じく、メソッドには**3つのレベル**があります([説明](../guide/00-concepts.md#3-サービス-2つのレベル))。

### メソッド

| レベル | メソッド | 内容 |
|---|---|---|
| チェック | `can_heal`、`can_use_pc` | そのサービスのある建物にいるかを返す |
| エントリーポイント | `heal`、`open_pc`、`deposit`、`withdraw` | チェックして、**イベントを発動する** |
| 純粋なアクション | `restore`、`store`、`fetch`、`open_storage`、`select_box` | チェックもイベントもなしで動く |
| 読み取り | `current_box`、`box_contents` | 何も変えない |
| どうぐ | `receive_item` | どうぐをバッグかPCに入れる |

| エントリーポイント | イベント | 実行するアクション |
|---|---|---|
| `heal` | `center_healed` | `restore`: 手持ちを回復し、そのセンターを記憶する |
| `open_pc` | `pc_opened` | `open_storage`: 空きのあるボックスを選ぶ(現在のもの、次にその次) |
| `deposit(player, 手持ちのインデックス)` | `pc_deposit` | `store`: ポケモンをボックスに移す |
| `withdraw(player, ボックス, マス)` | `pc_withdraw` | `fetch`: ポケモンをボックスから手持ちに移す |

`receive_item(player, どうぐ, 個数)` は `ItemDestination` を返します。`Bag`(バッグに入った)、`Pc`(バッグがいっぱいだったので、`player.pc_items` の預かりに入った)、`None`(どこにも入らなかった)です。これが `item_found` イベントの行うことです。

PCを描画するには: `box_contents(player, box)` が、埋まっている各マスの `slot`、`species_id`、`nickname`、`level` を持つ `list[PcSlotView]` を返します。`current_box` はどのボックスが開いているかを教え、`select_box` はそれを変えます(存在しなければ `IndexError`)。

### 例

```python
if game.center.can_heal(player):
    game.center.heal(player)
if game.center.can_use_pc(player):
    game.center.open_pc(player)
    box = game.center.current_box(player)
    for slot in game.center.box_contents(player, box):
        print(f"{slot.slot}: {slot.nickname} Lv.{slot.level}")
    game.center.withdraw(player, box, 0)
```

### 置き換え

`heal`、`deposit`、`withdraw` は空きをチェックし、そのあとイベントが働きます。有料の回復には `center_healed` を、PCのルールには `pc_deposit` や `pc_withdraw` を、開いたときに別のボックスを選ぶには `pc_opened` を、どうぐの行き先を変えるには `item_found` を置き換えてください。`pc_withdraw` では、`index` がボックス、`amount` がマスです。どの建物が回復するかは、`buildings/*.json` で決まります。

### ライブラリ内での利用元

探索(`view().can_heal`)と、`item_found` イベント。

## DefeatService: `defeat`

`resolve(player, 結果)` は、負けたときだけ働きます。`handle_defeat(player)` は常に働きます。どちらも `defeat` イベントを実行し、いくら失ったか、どこにいるかを教えます。

### 例

```python
defeat = game.defeat.resolve(player, pokelib.BattleOutcome.LOST)
if defeat:
    print(defeat.money_lost)
```

### 置き換え

割合、上限、行き先は `config/world.json` にあります。ほかのルールにするには、`defeat` イベントを置き換えます。

### ライブラリ内での利用元

なし。ラッパーで十分です。

## TrainerEncounterService: `trainer_encounters`

### メソッド

| メソッド | 内容 |
|---|---|
| `spotter(player)` | 誰に見つかったか |
| `is_active`、`defeated`、`can_challenge` | 状態 |
| `challenge(player, id, controller, observer)` | バトル。`trainer_challenged` と `victory` つき |

### 例

```python
automatic = game.battle_ais.create_controller("greedy")
id = game.trainer_encounters.spotter(player)
if id:
    game.trainer_encounters.challenge(player, id, automatic)
```

### 置き換え

位置、視線、バッジ、フラグは、マップの中にあります。勝利のあとに起こることを変えるには、`victory` を置き換えます。

### ライブラリ内での利用元

探索とバトルセッション。
