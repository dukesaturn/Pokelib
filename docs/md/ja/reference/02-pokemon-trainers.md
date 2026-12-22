# 2. ポケモンとトレーナー

[← リファレンス](00-index.md) · [Italiano](../../it/reference/02-pokemon-trainers.md) · [English](../../en/reference/02-pokemon-trainers.md) · [Français](../../fr/reference/02-pokemon-trainers.md) · [Español](../../es/reference/02-pokemon-trainers.md) · [Deutsch](../../de/reference/02-pokemon-trainers.md)

ガイドの章: [ポケモン](../guide/03-pokemon.md)、[トレーナー](../guide/04-trainers.md)、[どうぐ](../guide/05-items.md)。

**このページの内容**

| 項目 | 用途 |
|---|---|
| [IPokemonFactory: `pokemonFactory()`](#ipokemonfactory-pokemonfactory) | ポケモンを作り、復元する |
| [ITrainerFactory: `trainerFactory()`](#itrainerfactory-trainerfactory) | プレイヤーとトレーナーを作る |
| [IEvolutionService: `evolutions()`](#ievolutionservice-evolutions) | 進化させる |
| [IFriendshipService: `friendship()`](#ifriendshipservice-friendship) | なつき度を変える |
| [IGiftService: `gifts()`](#igiftservice-gifts) | プレイヤーにポケモンを渡す |
| [IItemService: `itemService()`](#iitemservice-itemservice) | どうぐを使う |
| [IPokedexService: `pokedex()`](#ipokedexservice-pokedex) | 見た種族と捕まえた種族を記録する |
| [IObedienceService: `obedience()`](#iobedienceservice-obedience) | 言うことを聞くレベル |
| [IBreedingService: `breeding()`](#ibreedingservice-breeding) | そだてやとタマゴ |
| [IPokemonTradeService: `pokemonTrade()`](#ipokemontradeservice-pokemontrade) | トレーナー間の交換 |

## IPokemonFactory: `pokemonFactory()`

### メソッド

| メソッド | 内容 |
|---|---|
| `create(種族, レベル)` | せいかく、個体値、性別、とくせいがランダムなポケモン |
| `create(PokemonSpec)` | あなたが決めた内容のポケモン |
| `restore(PokemonState)` | `snapshot()` からポケモンを復元する |

わざを指定しなければ、そのレベルで最後に覚えたわざを持ちます。

### 宣言

```cpp
class IPokemonFactory {
public:
    Pokemon create(const PokemonSpec& spec) const;
    Pokemon restore(const PokemonState& state) const;

    Pokemon create(std::string speciesId, int level) const;
};
```

### 例

```cpp
PokemonSpec spec;
spec.speciesId = "pikachu";
spec.level = 20;
spec.shiny = true;
spec.moves = std::vector<std::string>{"thunder_shock", "quick_attack"};
Pokemon special = game.pokemonFactory().create(spec);
Pokemon copy = game.pokemonFactory().restore(special.snapshot());
```

### できること

最初のポケモン、個体値を固定した伝説のポケモン、イベントの色違い、プレゼントのタマゴ、ポケモンのコピー。

### 置き換え

できません。個体値の最大値や色違いの確率のようなルールは、`config/game.json` にあります。何かを強制したいなら `PokemonSpec` を使います。

### ライブラリ内での利用元

トレーナー、野生の遭遇、そだてや、セーブ。ラッパーは、そこで作られるポケモンを変えません。

## ITrainerFactory: `trainerFactory()`

### メソッド

| メソッド | 内容 |
|---|---|
| `createPlayer(id, 名前)` | `new_game` イベントなしの、空のプレイヤー |
| `createNpc(トレーナーid)` | JSON にあるトレーナー。手持ちとバッグつき |

### 宣言

```cpp
class ITrainerFactory {
public:
    Player createPlayer(TrainerId id, std::string name) const;
    Npc createNpc(std::string_view trainerId) const;
};
```

### 例

```cpp
Player friendPlayer = game.trainerFactory().createPlayer("friend", "Blue");
Npc leader = game.trainerFactory().createNpc("leader_flint");
for (const Pokemon& pokemon : leader.party())
    std::cout << pokemon.species().id << "\n";
```

ゲームを始めるには `game.newGame` を使います。

### できること

交換やローカルバトルのための2人目のプレイヤー、ジムリーダーの手持ちのプレビュー。

### 置き換え

できません。手持ちは `trainers/*.json` にあります。ゲームの始まりを変えるには、`config/newgame.json` を変えるか、`new_game` イベントを置き換えます。

### ライブラリ内での利用元

`newGame`、マップ上のトレーナー、バトルセッション、セーブ。

## IEvolutionService: `evolutions()`

### メソッド

| メソッド | 内容 |
|---|---|
| `pending(player, インデックス)` | レベルで進化できる先の種族(あれば) |
| `evolve(player, インデックス)` | 進化させる |
| `evolveTo(player, インデックス, 種族)` | あなたが決める進化 |

`evolution` イベントを実行します。

### 宣言

```cpp
class IEvolutionService {
public:
    std::optional<std::string> pending(const Player& player, std::size_t partyIndex) const;
    std::optional<std::string> evolve(Player& player, std::size_t partyIndex) const;
    void evolveTo(Player& player, std::size_t partyIndex, std::string_view speciesId) const;
};
```

### 例

```cpp
if (auto target = game.evolutions().pending(player, 0))
    game.evolutions().evolve(player, 0);
```

注意: `victory`、`wild_victory`、`caught`、`fled` のイベントは、準備のできたポケモンを自動で進化させます。確認を取りたいなら、それらを置き換える必要があります。

### できること

進化の前に確認を取る、ある場所での特別な進化。

### 置き換え

条件は、種族の JSON にあります。

### ライブラリ内での利用元

バトル終了時のイベント。

## IFriendshipService: `friendship()`

`change(player, インデックス, delta)` は、なつき度を変えて、新しい値を返します。`friendship_changed`(空のイベント。埋めるか、観察するためのもの)を実行します。

### 宣言

```cpp
class IFriendshipService {
public:
    int change(Player& player, std::size_t partyIndex, int delta) const;
};
```

### 例

```cpp
game.friendship().change(player, 0, 10);
```

### できること

マッサージ、きのみ、ペナルティ。

### 置き換え

自動で上がるのは、`level_up` と `pokemon_fainted` のイベントの中です。それらを置き換えてください。

### ライブラリ内での利用元

`level_up`、`pokemon_fainted`。

## IGiftService: `gifts()`

### メソッド

| メソッド | 内容 | イベント |
|---|---|---|
| `give(player, pokemon)` | 手持ちに。いっぱいならPCに | `pokemon_received` |
| `chooseStarter(player, pokemon)` | 上と同じ | `starter_chosen` も |

`Party`、`Pc`、`None`(空きなし)のどれかを返します。

### 宣言

```cpp
class IGiftService {
public:
    ReceiveDestination give(Player& player, Pokemon pokemon) const;
    ReceiveDestination chooseStarter(Player& player, Pokemon pokemon) const;
};
```

### 例

```cpp
auto where = game.gifts().chooseStarter(player, game.pokemonFactory().create("squirtle", 5));
if (where == ReceiveDestination::None)
    std::cout << "空きがありません\n";
```

### 置き換え

ポケモンの行き先は変えられません。そのあとに起こることは変えられます。`pokemon_received` はポケモン図鑑に記録し、`starter_chosen` はフラグ `has_starter` を立てます。

### ライブラリ内での利用元

なし。ラッパーで十分です。

## IItemService: `itemService()`

### メソッド

| メソッド | 内容 |
|---|---|
| `canUse(item, pokemon)` | 効果があるかを返す |
| `use(item, pokemon)` | バッグに触れずに適用する |
| `useFromBag(bag, id, pokemon)` | 適用して消費する |
| `useOnParty(player, id, インデックス)` | 上と同じで、イベントも実行する |

`ItemUseContext` は、`moveSlot`(エーテル用)と `replaceMoveSlot`(わざが4つあるポケモンへのわざマシン用)を持ちます。`ItemUseResult` は、使われたかどうかを、翻訳済みのメッセージつきで返します。ひでんマシンは消費されません。

### 宣言

```cpp
class IItemService {
public:
    bool canUse(const ItemData& item, const Pokemon& target,
                const ItemUseContext& context = {}) const;
    ItemUseResult use(const ItemData& item, Pokemon& target,
                      const ItemUseContext& context = {}) const;
    ItemUseResult useFromBag(Bag& bag, std::string_view itemId, Pokemon& target,
                             const ItemUseContext& context = {}) const;
    ItemUseResult useOnParty(Player& player, std::string_view itemId, std::size_t partyIndex,
                             const ItemUseContext& context = {}) const;
};
```

### 例

```cpp
ItemUseResult result = game.itemService().useOnParty(player, "potion", 0);
for (const std::string& message : result.messages)
    std::cout << message << "\n";
```

ゲームの中では `useOnParty` を使ってください。`item_used`、`level_up`、`evolution` を実行するのは、これだけです。

### できること

バッグのメニュー、意味のない項目を無効にする、わざマシン、進化の石。

### 置き換え

サービスは置き換えられません。新しいどうぐは、既存の効果を組み合わせて JSON で作ります。本当に新しい効果には、ライブラリの C++ が必要です。

### ライブラリ内での利用元

バトルエンジンとバトルのメニュー。

## IPokedexService: `pokedex()`

見た種族と捕まえた種族を記録します。`Pokedex` モデルは数えることしかできません。種族をどう記録するかは、このサービスが知っていて、その基本のフォルムといっしょに記録します。

### メソッド

| メソッド | 内容 |
|---|---|
| `registerSeen(player, 種族)` | 種族を「見た」とする |
| `registerCaught(player, 種族)` | 種族を「捕まえた」(と「見た」)とする |
| `seenCount(player)`、`caughtCount(player)` | 基本種族の数 |

### 宣言

```cpp
class IPokedexService {
public:
    void registerSeen(Player& player, std::string_view speciesId) const;
    void registerCaught(Player& player, std::string_view speciesId) const;
    int seenCount(const Player& player) const;
    int caughtCount(const Player& player) const;
};
```

### 例

```cpp
std::cout << game.pokedex().caughtCount(player) << " 匹捕まえた\n";
```

### できること

ポケモン図鑑の画面、目標の報酬(たとえば `caught` のオブザーバーの中で)。

### 置き換え

それを呼ぶイベントを置き換えます。

### ライブラリ内での利用元

`evolution`、`pokemon_received`、`trade_completed`、`egg_hatched` のイベント(`registerCaught`)。

## IObedienceService: `obedience()`

**ポケモンが言うことを聞くレベル**を保持します。10(`kBaseObedienceLevel`)から始まり、バッジとともに上がります。

### メソッド

| メソッド | 内容 |
|---|---|
| `level(player)` | 現在のレベル |
| `raise(player, レベル)` | `maxLevel` まで上げる(下げることはない) |
| `obeys(player, pokemon)` | ポケモンが言うことを聞くなら `true`。あなたが育てた(元のトレーナーが自分)か、そのレベルが言うことを聞くレベル以下の場合 |

レベルは `badge_earned` から来ます。バッジを渡す人は、JSON に `"obedienceLevel"`(1から `maxLevel` まで)を持ちます。`VictoryEvent` はそれを `amount` として渡し、ポケモンリーグは最大値を渡します。**バトルエンジンは、まだ言うことを聞かない動作を適用しません**。そのために、あなたの controller の中で `obeys` を使ってください。

### 宣言

```cpp
class IObedienceService {
public:
    int level(const Player& player) const;
    void raise(Player& player, int level) const;
    bool obeys(const Player& player, const Pokemon& pokemon) const;
};
```

### 例

```cpp
if (!game.obedience().obeys(player, pokemon))
    fufukujuuHyouji(pokemon);
```

## IBreedingService: `breeding()`

### メソッド

| メソッド | 内容 |
|---|---|
| `compatible(a, b)`、`eggChancePercent(a, b)` | 組み合わせが合うかをプレイヤーに知らせる |
| `deposit(player, インデックス)`、`withdraw(player, 位置)` | そだてや |
| `step(player, 歩数)` | そだてやを進める |
| `hasEgg(player)`、`collectEgg(player)` | 準備のできたタマゴ |
| `stepEggs(player, 歩数)` | 手持ちのタマゴを進め、かえったものを返す |
| `makeEgg(player, a, b)` | 今すぐタマゴを作る |

`egg_hatched` を実行し、これは種族をポケモン図鑑に記録して、なつき度を少なくとも120にします。歩数は、`exploration().step` ですでに自動で進みます。

### 宣言

```cpp
class IBreedingService {
public:
    bool compatible(const Pokemon& first, const Pokemon& second) const;
    int eggChancePercent(const Pokemon& first, const Pokemon& second) const;
    Pokemon makeEgg(const Player& player, const Pokemon& first, const Pokemon& second) const;

    bool deposit(Player& player, std::size_t partyIndex) const;
    bool withdraw(Player& player, std::size_t slot) const;
    void step(Player& player, int steps) const;
    bool hasEgg(const Player& player) const;
    bool collectEgg(Player& player) const;

    std::vector<std::size_t> stepEggs(Player& player, int steps) const;
};
```

### 例

```cpp
game.breeding().deposit(player, 1);
game.breeding().deposit(player, 1);
game.breeding().step(player, 1000);
if (game.breeding().hasEgg(player))
    game.breeding().collectEgg(player);
```

### 置き換え

確率と歩数は `config/game.json` にあります。一歩ごとに起こることを変えるには、`step_taken` を置き換えます。

### ライブラリ内での利用元

`step_taken`。

## IPokemonTradeService: `pokemonTrade()`

`canTrade(a, i, b, j)` と `trade(a, i, b, j)`。通信交換で進化するポケモンを進化させます。両方に対して `trade_completed` を実行します。

### 宣言

```cpp
struct PokemonTradeResult {
    std::optional<std::string> firstEvolvedInto;
    std::optional<std::string> secondEvolvedInto;
};

class IPokemonTradeService {
public:
    bool canTrade(const Player& first, std::size_t firstIndex, const Player& second,
                  std::size_t secondIndex) const;
    PokemonTradeResult trade(Player& first, std::size_t firstIndex, Player& second,
                             std::size_t secondIndex) const;
};
```

### 例

```cpp
Player other = game.trainerFactory().createPlayer("friend", "Blue");
other.receivePokemon(game.pokemonFactory().create("kadabra", 30));
if (game.pokemonTrade().canTrade(player, 0, other, 0))
    game.pokemonTrade().trade(player, 0, other, 0);
```

### できること

NPC との交換、または2つのセーブの間の交換。

### 置き換え

できません。

### ライブラリ内での利用元

なし。ラッパーで十分です。
