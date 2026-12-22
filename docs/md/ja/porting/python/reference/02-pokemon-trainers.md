# 2. ポケモンとトレーナー

[← リファレンス](00-index.md) · [Italiano](../../../../it/porting/python/reference/02-pokemon-trainers.md) · [English](../../../../en/porting/python/reference/02-pokemon-trainers.md) · [Français](../../../../fr/porting/python/reference/02-pokemon-trainers.md) · [Español](../../../../es/porting/python/reference/02-pokemon-trainers.md) · [Deutsch](../../../../de/porting/python/reference/02-pokemon-trainers.md)

ガイドの章: [ポケモン](../guide/03-pokemon.md)、[トレーナー](../guide/04-trainers.md)、[どうぐ](../guide/05-items.md)。

**このページの内容**

| 項目 | 用途 |
|---|---|
| [PokemonFactory: `pokemon_factory`](#pokemonfactory-pokemon_factory) | ポケモンを作り、復元する |
| [TrainerFactory: `trainer_factory`](#trainerfactory-trainer_factory) | プレイヤーとトレーナーを作る |
| [EvolutionService: `evolutions`](#evolutionservice-evolutions) | 進化させる |
| [FriendshipService: `friendship`](#friendshipservice-friendship) | なつき度を変える |
| [GiftService: `gifts`](#giftservice-gifts) | プレイヤーにポケモンを渡す |
| [ItemService: `item_service`](#itemservice-item_service) | どうぐを使う |
| [PokedexService: `pokedex`](#pokedexservice-pokedex) | 見た種族と捕まえた種族を記録する |
| [ObedienceService: `obedience`](#obedienceservice-obedience) | 言うことを聞くレベル |
| [BreedingService: `breeding`](#breedingservice-breeding) | そだてやとタマゴ |
| [PokemonTradeService: `pokemon_trade`](#pokemontradeservice-pokemon_trade) | トレーナー間の交換 |

## PokemonFactory: `pokemon_factory`

### メソッド

| メソッド | 内容 |
|---|---|
| `create(種族, レベル)` | せいかく、個体値、性別、とくせいがランダムなポケモン |
| `create(PokemonSpec)` | あなたが決めた内容のポケモン |
| `restore(PokemonState)` | `snapshot()` からポケモンを復元する |

わざを指定しなければ、そのレベルで最後に覚えたわざを持ちます。

### 例

```python
spec = pokelib.PokemonSpec()
spec.species_id = "pikachu"
spec.level = 20
spec.shiny = True
spec.moves = ["thunder_shock", "quick_attack"]
special = game.pokemon_factory.create(spec)
copy = game.pokemon_factory.restore(special.snapshot())
```

### できること

最初のポケモン、個体値を固定した伝説のポケモン、イベントの色違い、プレゼントのタマゴ、ポケモンのコピー。

### 置き換え

できません。個体値の最大値や色違いの確率のようなルールは、`config/game.json` にあります。何かを強制したいなら `PokemonSpec` を使います。

### ライブラリ内での利用元

トレーナー、野生の遭遇、そだてや、セーブ。ラッパーは、そこで作られるポケモンを変えません。

## TrainerFactory: `trainer_factory`

### メソッド

| メソッド | 内容 |
|---|---|
| `create_player(id, 名前)` | `new_game` イベントなしの、空のプレイヤー |
| `create_npc(トレーナーid)` | JSON にあるトレーナー。手持ちとバッグつき |

### 例

```python
friend_player = game.trainer_factory.create_player("friend", "Blue")
leader = game.trainer_factory.create_npc("leader_flint")
for pokemon in leader.party:
    print(pokemon.species.id)
```

ゲームを始めるには `game.new_game` を使います。

### できること

交換やローカルバトルのための2人目のプレイヤー、ジムリーダーの手持ちのプレビュー。

### 置き換え

できません。手持ちは `trainers/*.json` にあります。ゲームの始まりを変えるには、`config/newgame.json` を変えるか、`new_game` イベントを置き換えます。

### ライブラリ内での利用元

`new_game`、マップ上のトレーナー、バトルセッション、セーブ。

## EvolutionService: `evolutions`

### メソッド

| メソッド | 内容 |
|---|---|
| `pending(player, インデックス)` | レベルで進化できる先の種族(あれば) |
| `evolve(player, インデックス)` | 進化させる |
| `evolve_to(player, インデックス, 種族)` | あなたが決める進化 |

`evolution` イベントを実行します。

### 例

```python
target = game.evolutions.pending(player, 0)
if target:
    game.evolutions.evolve(player, 0)
```

注意: `victory`、`wild_victory`、`caught`、`fled` のイベントは、準備のできたポケモンを自動で進化させます。確認を取りたいなら、それらを置き換える必要があります。

### できること

進化の前に確認を取る、ある場所での特別な進化。

### 置き換え

条件は、種族の JSON にあります。

### ライブラリ内での利用元

バトル終了時のイベント。

## FriendshipService: `friendship`

`change(player, インデックス, delta)` は、なつき度を変えて、新しい値を返します。`friendship_changed`(空のイベント。埋めるか、観察するためのもの)を実行します。

### 例

```python
game.friendship.change(player, 0, 10)
```

### できること

マッサージ、きのみ、ペナルティ。

### 置き換え

自動で上がるのは、`level_up` と `pokemon_fainted` のイベントの中です。それらを置き換えてください。

### ライブラリ内での利用元

`level_up`、`pokemon_fainted`。

## GiftService: `gifts`

### メソッド

| メソッド | 内容 | イベント |
|---|---|---|
| `give(player, pokemon)` | 手持ちに。いっぱいならPCに | `pokemon_received` |
| `choose_starter(player, pokemon)` | 上と同じ | `starter_chosen` も |

`Party`、`Pc`、`None`(空きなし)のどれかを返します。

### 例

```python
where = game.gifts.choose_starter(player, game.pokemon_factory.create("squirtle", 5))
if where == pokelib.ReceiveDestination.NONE:
    "空きがありません\n"
```

### 置き換え

ポケモンの行き先は変えられません。そのあとに起こることは変えられます。`pokemon_received` はポケモン図鑑に記録し、`starter_chosen` はフラグ `has_starter` を立てます。

### ライブラリ内での利用元

なし。ラッパーで十分です。

## ItemService: `item_service`

### メソッド

| メソッド | 内容 |
|---|---|
| `can_use(item, pokemon)` | 効果があるかを返す |
| `use(item, pokemon)` | バッグに触れずに適用する |
| `use_from_bag(bag, id, pokemon)` | 適用して消費する |
| `use_on_party(player, id, インデックス)` | 上と同じで、イベントも実行する |

`ItemUseContext` は、`move_slot`(エーテル用)と `replace_move_slot`(わざが4つあるポケモンへのわざマシン用)を持ちます。`ItemUseResult` は、使われたかどうかを、翻訳済みのメッセージつきで返します。ひでんマシンは消費されません。

### 例

```python
result = game.item_service.use_on_party(player, "potion", 0)
for message in result.messages:
    print(message)
```

ゲームの中では `use_on_party` を使ってください。`item_used`、`level_up`、`evolution` を実行するのは、これだけです。

### できること

バッグのメニュー、意味のない項目を無効にする、わざマシン、進化の石。

### 置き換え

サービスは置き換えられません。新しいどうぐは、既存の効果を組み合わせて JSON で作ります。本当に新しい効果には、ライブラリの C++ が必要です。

### ライブラリ内での利用元

バトルエンジンとバトルのメニュー。

## PokedexService: `pokedex`

見た種族と捕まえた種族を記録します。`Pokedex` モデルは数えることしかできません。種族をどう記録するかは、このサービスが知っていて、その基本のフォルムといっしょに記録します。

### メソッド

| メソッド | 内容 |
|---|---|
| `register_seen(player, 種族)` | 種族を「見た」とする |
| `register_caught(player, 種族)` | 種族を「捕まえた」(と「見た」)とする |
| `seen_count(player)`、`caught_count(player)` | 基本種族の数 |

### 例

```python
print(f"{game.pokedex.caught_count(player)} 匹捕まえた\n")
```

### できること

ポケモン図鑑の画面、目標の報酬(たとえば `caught` のオブザーバーの中で)。

### 置き換え

それを呼ぶイベントを置き換えます。

### ライブラリ内での利用元

`evolution`、`pokemon_received`、`trade_completed`、`egg_hatched` のイベント(`register_caught`)。

## ObedienceService: `obedience`

**ポケモンが言うことを聞くレベル**を保持します。10(`baseObedienceLevel` in `game.json`)から始まり、バッジとともに上がります。

### メソッド

| メソッド | 内容 |
|---|---|
| `level(player)` | 現在のレベル |
| `raise(player, レベル)` | `maxLevel` まで上げる(下げることはない) |
| `obeys(player, pokemon)` | ポケモンが言うことを聞くなら `true`。あなたが育てた(元のトレーナーが自分)か、そのレベルが言うことを聞くレベル以下の場合 |

レベルは `badge_earned` から来ます。バッジを渡す人は、JSON に `"obedienceLevel"`(1から `maxLevel` まで)を持ちます。`VictoryEvent` はそれを `amount` として渡し、ポケモンリーグは最大値を渡します。**バトルエンジンは、まだ言うことを聞かない動作を適用しません**。そのために、あなたの controller の中で `obeys` を使ってください。

### 例

```python
if not game.obedience.obeys(player, pokemon):
    fufukujuu_hyouji(pokemon)
```

## BreedingService: `breeding`

### メソッド

| メソッド | 内容 |
|---|---|
| `compatible(a, b)`、`egg_chance_percent(a, b)` | 組み合わせが合うかをプレイヤーに知らせる |
| `deposit(player, インデックス)`、`withdraw(player, 位置)` | そだてや |
| `step(player, 歩数)` | そだてやを進める |
| `has_egg(player)`、`collect_egg(player)` | 準備のできたタマゴ |
| `step_eggs(player, 歩数)` | 手持ちのタマゴを進め、かえったものを返す |
| `make_egg(player, a, b)` | 今すぐタマゴを作る |

`egg_hatched` を実行し、これは種族をポケモン図鑑に記録して、なつき度を少なくとも120にします。歩数は、`exploration.step` ですでに自動で進みます。

### 例

```python
game.breeding.deposit(player, 1)
game.breeding.deposit(player, 1)
game.breeding.step(player, 1000)
if game.breeding.has_egg(player):
    game.breeding.collect_egg(player)
```

### 置き換え

確率と歩数は `config/game.json` にあります。一歩ごとに起こることを変えるには、`step_taken` を置き換えます。

### ライブラリ内での利用元

`step_taken`。

## PokemonTradeService: `pokemon_trade`

`can_trade(a, i, b, j)` と `trade(a, i, b, j)`。通信交換で進化するポケモンを進化させます。両方に対して `trade_completed` を実行します。

### 例

```python
other = game.trainer_factory.create_player("friend", "Blue")
other.receive_pokemon(game.pokemon_factory.create("kadabra", 30))
if game.pokemon_trade.can_trade(player, 0, other, 0):
    game.pokemon_trade.trade(player, 0, other, 0)
```

### できること

NPC との交換、または2つのセーブの間の交換。

### 置き換え

できません。

### ライブラリ内での利用元

なし。ラッパーで十分です。
