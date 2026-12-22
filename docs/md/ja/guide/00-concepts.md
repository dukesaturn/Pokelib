# 0. ライブラリの考え方

[Italiano](../../it/guide/00-concepts.md) · [English](../../en/guide/00-concepts.md) · [Français](../../fr/guide/00-concepts.md) · [Español](../../es/guide/00-concepts.md) · [Deutsch](../../de/guide/00-concepts.md) · [目次](../00-index.md) · [はじめの一歩](01-first-steps.md)

この章は特定の関数の使い方を教えるものではありません。**ライブラリがどう作られているか**、どんな部品があって、それらがどう会話するかを説明します。一度読んでおけば、ほかの章はどれも当たり前に思えるはずです。逆に、ここを飛ばしてしまい、「このデータはどこにあるの?」「このルールは誰が実行しているの?」と迷ったときは、答えはこの章にあります。

あえて長く書いてあります。各節は単独で読めます。

## 1ページでわかる全体像

Pokélib は**5種類のもの**でできています。ほかのものはすべて、そのどれかの特殊なケースです。

| 種類 | 例 | 役割 | 誰が作るか |
|---|---|---|---|
| **コンテキスト** | `IGameContext` | 唯一の入口。ほかのものはすべてここから手に入れる | あなた。`createGameContext()` で |
| **データ** | `IDataRepository`、JSON ファイル | *起こりうる世界*を記述する。どんな種族、わざ、マップがあるか | ライブラリ。`data/` を読んで |
| **モデル** | `Pokemon`、`Player`、`Bag`、`PcStorage`、`Pokedex`、`GameState` | *ゲームの現実の世界*を記述する。このポケモン、このバッグ | サービス(ときにはあなた) |
| **サービス** | `IShopService`、`ICenterService`、`IBattleEngine`... | **ものごとのやり方を知っている**。可否を調べ、純粋なアクションを持つ | コンテキスト |
| **イベント** | `IGameEvent` と標準の46クラス | 何かが起きたとき、サービスを呼んで**何が起こるかを決める** | ライブラリ(置き換えた場合はあなた) |

```mermaid
flowchart TD
    tu["あなたのゲーム"] -->|"呼び出す"| ctx["IGameContext"]
    ctx --> srv["サービス<br/>(チェック + アクション)"]
    srv -->|"読む"| dati["JSON データ<br/>(読み取り専用)"]
    srv -->|"変更する"| mod["モデル<br/>(Player, Pokemon, GameState...)"]
    srv -->|"発動する"| ev["イベント<br/>(ルール)"]
    ev -->|"アクションを呼ぶ"| srv
    ev -.->|"通知する"| oss["オブザーバー<br/>(あなたのゲーム)"]
```

覚えておきたいのは、この一文です。

> **サービスはロジックを公開する。イベントは、そのときが来たらロジックを実行する。**

この章の残りは、この一文を掘り下げたものです。

## 1. データとゲームは別の世界

これは最も大事で、最も忘れられやすい区別です。

- **データ**は、JSON ファイルに書かれたすべてです。「ヒトカゲという種族があり、基礎ステータスはこれで、レベル7で ひのこ を覚える」。どのプレイヤーでも同じで、プレイ中に変わらず、`game->data()` で読み、**セーブされません**(すでにゲームのファイルの中にあるからです)。
- **ゲーム**(プレイ中のデータ)は、*このプレイヤー*に属するすべてです。「レベル12で ホノオ という名前のヒトカゲを持っていて、キズぐすりを3個持っていて、フリントに勝った」。一歩ごとに変わり、`newGame` で作られ、**セーブされます**。

```cpp
// データ: いつも同じ
const pokelib::SpeciesData& shuzoku = game->data().species("charmander");
// ゲーム: これは「あなたの」ヒトカゲ
pokelib::Pokemon honoo = game->pokemonFactory().create("charmander", 12);
```

実際に何が変わるか:

- 種族を追加するには JSON を1つ書くだけです。再コンパイルも、セーブデータに手を加えることも要りません。
- セーブデータにはヒトカゲのステータスは入っておらず、「この個体値を持つレベル12のヒトカゲ」だけが入っています。そのため、ゲームを公開したあとでデータから種族を**削除**すると、その種族を含む古いセーブデータは拒否されます([セーブとロード](08-saving.md)を参照)。
- ゲームのモデルはすべて、データへの参照を保持しています。そのためコンテキストは、自分が作り出した `Pokemon`、`Player`、`GameState` のどれよりも**長く生きている**必要があります。実際には、プログラムの最初にコンテキストを作り、最後に破棄します。

## 2. `IGameContext`: 入口

```cpp
#include "pokelib/Services.hpp"

auto game = pokelib::createGameContext();
```

`createGameContext()` は、次の3つを一度に行います。

1. データを探します(ライブラリに埋め込まれたもの、またはあなた自身の上書き用フォルダ。[あなたのコンテンツ](09-your-content.md)を参照)。
2. それらを**すべて読み込んで検証します**。ファイルに誤りがあると(存在しないわざ、負のレベルなど)、ファイル名とフィールドを示す `DataError` で即座に作成が失敗します。動作中のゲームが、中途半端に有効なデータに出会うことはありません。
3. すべてのサービスを組み立て、標準の46個のイベントを登録します。

オプションを渡すこともできます。

```cpp
pokelib::GameOptions opushon;
opushon.language = "ja";      // テキストの言語
opushon.randomSeed = 12345;   // 再現可能な乱数(テストに便利)
// あなたの JSON。標準のものより優先される
opushon.dataOverrideDirectory = "mai_geemu/data";
auto game = pokelib::createGameContext(opushon);
```

`IGameContext` は**アクセサの一覧**にすぎません。`data()`、`localization()`、`random()`、`pokemonFactory()`、`itemService()`、`trainerFactory()`、`battleEngine()`、`battleSessions()`、`clock()`、`world()`、`exploration()`、`events()`、`shops()`、`center()`、`quests()`、`saveService()`、`pokedex()`、`obedience()`、`friendship()`、`evolutions()`、`gifts()` などです。ルールは含まれていません。ルールはサービスとイベントの中にあります。

なぜ具象クラスではなく抽象インターフェースなのでしょうか。偽のコンテキストを使って自分のテストを書けるようにするためと、ライブラリがあなたのコードに気づかれずに実装を変えられるようにするためです。同じ理由で、**ライブラリの中のサービスを置き換えることはできません**。`createGameContext` が自分でサービスを作るからです。置き換えられるのは**イベント**で、ルールを変える場所としてはこちらが正解です([イベント](02-events.md)を参照)。

## 3. サービス: 2つのレベル

どのサービス(`IShopService`、`ICenterService`、`IFriendshipService`...)も、**2つのレベル**のメソッドを持つ抽象クラスです。

| レベル | 何をするか | 例 | イベントは発動するか |
|---|---|---|---|
| **チェック** | 何も変えずに「できる?」に答える | `shops().canBuy(...)`、`center().canHeal(...)`、`center().canUsePc(...)` | いいえ |
| **純粋なアクション** | チェックも通知もせず、モデルを変える | `shops().settlePurchase(...)`、`center().restore(...)`、`center().fetch(...)` | いいえ |
| **エントリーポイント** | チェックしてから**イベントを発動する** | `shops().buy(...)`、`center().heal(...)`、`center().withdraw(...)` | **はい** |

通常、あなたのゲームが呼ぶのはエントリーポイントです。いつも同じ3ステップで動きます。

```mermaid
flowchart LR
    a["buy(player, 'potion', 3)"] --> b{"canBuy?"}
    b -- いいえ --> c["理由を示す結果を返す<br/>何も起こらない"]
    b -- はい --> d["イベント<br/>shop_bought を発動"]
    d --> e["イベントが<br/>shops().settlePurchase を呼ぶ"]
    e --> f["お金とバッグが変わる"]
```

すべてをこなす関数を1つ用意せず、なぜこんなに構造化するのでしょうか。理由は3つあります。

1. **チェックを書き直さずにルールを変えられる。** 買い物で10%値引きしたいとします。`shop_bought` イベントを置き換えればよく、チェック(「お金は足りる?」)はライブラリのものがそのまま残ります。
2. **アクションを再利用できる。** あなたのイベントが `settlePurchase` を呼んで標準の処理をさせ、そのあとで何か(効果音、統計)を足せます。
3. **観察できる。** 重要なことはすべてイベントを通るので、あなたのゲームは1か所で聞いているだけですべてに気づけます(第6節)。

反対に、純粋なアクションやモデルのメソッド(`player.depositToPc(...)`、`pokemon.evolveTo(...)`)を直接呼ぶと、**イベントは発動しません**。こっそり何かをしたいときには便利ですが、「なぜ自分のイベントが発動しないのか」の原因として最も多いのもこれです。一覧は[こちら](02-events.md#なぜ自分のイベントが発動しないのか)です。

### サービスの種類

| サービス | アクセサ | 担当 |
|---|---|---|
| データ | `data()` | 種族、わざ、どうぐ、マップ、トレーナーの読み取り |
| テキスト | `localization()` | キーを選んだ言語に翻訳する |
| 乱数 | `random()` | 乱数の唯一の出どころ(シードで再現可能) |
| ファクトリー | `pokemonFactory()`、`trainerFactory()` | ポケモン、プレイヤー、対戦相手を作る |
| どうぐ | `itemService()` | ポケモンにどうぐを使う |
| バトル | `battleEngine()`、`battleSessions()`、`battleAis()`、`statusEffects()` | バトルを進める(ブロック単位またはフレーム単位)。状態異常の働き |
| ワールド | `world()`、`exploration()`、`encounters()`、`interactions()` | 移動、ドア、遭遇、話す、拾う |
| 時間 | `clock()`、`timeOfDay()` | ワールドの時刻と時間帯 |
| 場所と人 | `shops()`、`center()`、`quests()`、`trainerEncounters()` | ショップ、センターとPC、クエスト、勝負 |
| ポケモン関連 | `evolutions()`、`friendship()`、`breeding()`、`pokemonTrade()`、`gifts()`、`pokedex()`、`obedience()` | 進化、なつき度、タマゴ、交換、プレゼント、ポケモン図鑑、言うことを聞く度合い |
| ストーリー | `story()`、`events()`、`descriptiveEvents()` | フラグ、イベント、シーン |
| 敗北とセーブ | `defeat()`、`saveService()`、`saveSlots(...)` | 負けたときの処理、ファイルへの書き込み |

## 4. モデル: ゲームのオブジェクト

モデルは**データと少しの振る舞いを持つオブジェクト**で、複雑なゲームルールは持ちません。`Pokemon` は自分のステータスを計算したり、わざを覚えたりできますが、*いつ*進化するかは知りません。それを決めるのは `evolutions()` です。

```mermaid
flowchart TD
    gs["GameState<br/>ゲーム全体"] --> pl["Player<br/>プレイヤー"]
    gs --> tempo["プレイ時間<br/>ワールドの時刻"]
    gs --> imp["あなたの設定"]
    pl --> party["手持ち: Pokemon (最大6匹)"]
    pl --> bag["Bag: バッグ"]
    pl --> pc["PcStorage: ボックス"]
    pl --> pci["pcItems: PCのどうぐ"]
    pl --> dex["Pokedex"]
    pl --> dc["DayCare: そだてや"]
    pl --> misc["お金、バッジ、フラグ、<br/>位置、言うことを聞く度合い..."]
```

### `Player` と `Trainer`

`Trainer` は基底クラスで、id、お金、バッグ、手持ちを持ちます。`Player` は主人公にだけ必要なものを加えます。名前、PC、ポケモン図鑑、そだてや、バッジ、ストーリーのフラグ、マップ上の位置、訪れたマップ、最後に寄ったポケモンセンター、むしよけスプレー、変更されたタイル(切られた草むら)、言うことを聞く度合いのレベル、PC内のどうぐです。対戦相手(`Npc`)は、`Trainer` に JSON から読んだデータを加えたものです。

プレイヤーには **id**(`player.id()`)もあり、`newGame` に渡した文字列がそれです。これでポケモンの元のトレーナーが誰か(`pokemon.originalTrainerId()`)を判別します。交換や、言うことを聞く度合いで重要になります。

### バッグ、PC、PC内のどうぐ

どうぐの置き場所は**2つ**あります。

| 場所 | 何か | 上限 | 入れ方 |
|---|---|---|---|
| `player.bag()` | 毎日使うバッグ | データで決まる1スタックあたりの最大数(`maxStack`) | `bag().add`、`bag().canAdd` |
| `player.pcItems()` | PCのどうぐ預かり | スタックごとに同じ上限 | バッグがいっぱいのとき `center().receiveItem` |

地面のどうぐを拾うと、`item_found` イベントが `center().receiveItem` を呼び、どこに入ったか(`ItemDestination::Bag`、`Pc`、`None`)を返します。まずバッグに入り、入らなければPCに入ります。どこにも入らなければ、どうぐは**マップに残ります**。

一方、**ポケモン**は手持ち(最大 `maxPartySize`)に入り、そのあとPCのボックスに入ります。`center().boxContents(player, box)` は描画できる状態のビューを返し、`center().currentBox`、`selectBox`、`openStorage` はどのボックスが開いているかを管理します。PCを開く(`pc_opened`)と、空きのあるボックスが選ばれます。

### `GameState`: ゲーム全体

`GameState` は**セーブしてロードするもの**です。「いま、このゲーム」を定義するすべてをまとめた入れ物です。

| 含むもの | 使い方 | 備考 |
|---|---|---|
| **プレイヤー** | `state.player()` | 手持ち、バッグ、PC、お金、バッジ、フラグ、位置、ポケモン図鑑... |
| **プレイ時間** | `state.playTimeSeconds()` | 実時間の秒数。増やすのは `clock().advance` |
| **ワールドの時刻** | `state.gameSeconds()` | ゲーム開始からのゲーム内の秒数。ここから日、時、分、時間帯を求める |
| **あなたの設定** | `state.setSetting`、`state.setting`、`state.clearSetting` | テキスト → テキストの小さな辞書。ほかのものと一緒にセーブされる |

すでに `Player` があるのに、なぜこれが存在するのでしょうか。ゲームを記述するにはプレイヤーだけでは**足りない**からです。プレイ時間とワールドの時刻はキャラクターではなくワールドに属し、設定(テキストの速さ、難易度、言語)はどちらにも属しません。すべてを1つのオブジェクトにまとめれば、**セーブは1行**で済み、一部を保存し忘れることもありません。

作り方:

```cpp
pokelib::GameState state = game->newGame("player", "レッド");
```

`newGame` は `Player` を作り、`new_game` イベントを実行し(`config/newgame.json` から手持ち、バッグ、お金、初期位置を与える)、それを `GameState` で包みます。テストを書いているのでなければ、手で組み立てないでください。

何が必要になるか:

| 呼ぶもの | 必要なもの |
|---|---|
| `exploration().step`、`confirm` | `GameState&`(時計が進んだり歩数が数えられたりするため) |
| `clock().advance`、`skipMinutes`、`setTime`、`day`、`hour`、`period` | `GameState&` |
| `saveService().saveGame`、`loadState`、`serialize`、`deserializeState` | `GameState` |
| `shops()`、`center()`、`quests()`、`battleEngine()`、`evolutions()`... | `Player&` だけ。`state.player()` で得られる |

実用上のルールは、**関数がワールドの時間やセーブを必要とするなら `GameState`、そうでなければ `Player` を欲しがる**、です。

時計はこう動きます。フレームごと、または一歩ごとに `clock().advance(state, jissaiByou)` を呼びます。するとプレイ時間が増え、ワールドの時刻が進みます(速さは `world.json` の `gameSecondsPerSecond`)。時間帯(あけがた、昼、夕方、夜)が変わると `time_of_day_changed` イベントが発動します。

```cpp
game->clock().advance(state, 1);   // 1秒経過した
std::cout << game->clock().hour(state) << ':' << game->clock().minute(state) << '\n';
std::cout << game->clock().period(state).id << '\n';   // "dawn", "day", "evening", "night"
state.setSetting("moji_sokudo", "hayai");              // あなたのデータ。自動でセーブされる
```

設定は**テキストだけ**です。数値が必要なら自分で変換してください。キーを空にすることはできません。

### モデルはイベントを実行しない

混乱のもとなので繰り返します。モデルのメソッド(`addMoney`、`receivePokemon`、`evolveTo`、`setFlag`...)は、名前のとおりのことを**それだけ**行います。イベントもルールのチェックもありません。ルールも適用したいなら、サービスを通してください。例:

| 直接呼ぶと | 起こること | サービスを通すと | さらに起こること |
|---|---|---|---|
| `player.receivePokemon(p)` | ポケモンが手持ちに入る | `gifts().give(player, pokemon)` | `pokemon_received` イベント、ポケモン図鑑 |
| `pokemon.evolveTo("charmeleon")` | 種族が変わる | `evolutions().evolve(player, i)` | `evolution` イベント、ポケモン図鑑 |
| `player.setFlag("x")` | フラグが立つ | `story().set(player, "x")` | `story_flag_set` イベント |

## 5. イベント: ルールの居場所

**イベント**は、id と `run` メソッドを持つクラスです。たとえば敗北、勝利、買い物、回復、マップへの出入りがイベントです。

```cpp
class IGameEvent {
public:
    virtual std::string id() const = 0;
    virtual void run(EventContext& context) = 0;
};
```

`EventContext` には必要なものがすべて入っています。`game`(サービスを呼ぶためのコンテキスト)、`player`、そして*何が*起きたかを示す3つの情報です。

| フィールド | 中身 | 例 |
|---|---|---|
| `subject` | イベントの主役(テキスト) | 買ったどうぐ、マップ、種族の id |
| `index` | 位置。たいていは手持ちの中(不要なら `kNoPartyIndex`) | どのポケモンがレベルアップしたか |
| `amount` | 数値 | どうぐの個数、言うことを聞く度合いのレベル、PCのマス |

ライブラリは**標準イベントを46個**登録します。すべて `include/pokelib/events/` にある C++ のクラスです(本体は `src/events/` のフォルダにあります)。2つのグループに分かれます。

- **標準のルールがあるもの**(31個): ポケモンのゲームがするとおりのことをします。`shop_bought` は支払って渡す。`defeat` はお金を減らし、回復し、センターに連れ戻す。`item_found` はどうぐをバッグに入れ、いっぱいならPCに入れる。`badge_earned` は言うことを聞く度合いのレベルを上げる。`pc_opened` は空きのあるボックスを開く。
- **空のもの**(15個): あなたに埋めてもらうために存在します。`talk`、`shiny_found`、`map_exit`、`game_saved`... これらにはポケモンの「標準ルール」がないので、初期状態では**何もしません**が、登録されていて観察できます。

標準イベントは**モデルを直接触らず、サービスのアクションを呼びます**。たとえば `ShopBoughtEvent` は1行で、`shops().settlePurchase(...)` です。これがあるから、基本のルールを残したまま何かを*足す*イベントも、すべてを*置き換える*イベントも書けるのです。

置き換えの完全な例は、[2. イベント](02-events.md)の章を見てください。

### 状態異常はイベントではなくサービス

どく、やけど、ねむりなどは、ターンの途中で**問いに答える**必要のある振る舞いを持ちます。「動ける?」「すばやさはいくつ?」「ターン終了時にHPをいくつ失う?」。イベントは何も返さないので、ここではルールは id で登録される `IStatusEffect` クラスの中にあり、`game->statusEffects()` で得られます。標準の6つ(`BurnStatusEffect`、`FreezeStatusEffect`、`ParalysisStatusEffect`、`PoisonStatusEffect`、`BadPoisonStatusEffect`、`SleepStatusEffect`)は `include/pokelib/status/` にあり、`replace` で置き換えたり、新しいものを追加したりできます。数値(ダメージの割合、確率、継続ターン)は JSON に残ります。`status_applied` と `status_cured` イベントは**観察**のためだけのものです。自分用のものの書き方は、[バトル](06-battles.md#状態異常)の章で説明します。

## 6. 観察する: あなたのゲームがすべてに気づく方法

あなたのゲームは反応する必要があります。洞窟に入ったら音楽を変える、バッジを手に入れたらメッセージを出す、ポケモンがレベルアップしたら効果音を鳴らす。そのためにイベントを置き換える必要はありません。**購読する**だけです。

```cpp
const int toroku = game->events().addObserver(
    [&](const pokelib::EventNotice& tsuuchi, const pokelib::Player& pureiyaa) {
        if (tsuuchi.id == "map_enter")
            ongakuKirikae(tsuuchi.subject);
        if (tsuuchi.id == "badge_earned")
            badgeHyouji(tsuuchi.subject);
        if (tsuuchi.id == "level_up")
            oto("reberu");
    });

game->events().removeObserver(toroku);
```

`EventNotice` は `id`、`subject`、`index`、`amount` を持ちます。イベントと同じデータです。あなたの関数は、イベントがロジックを実行した**あとで**呼ばれるので、モデルはすでに更新されています。

知っておくことが3つあります。

1. **すべての**イベントに有効で、15個の空のイベントも含みます。空のイベントが存在する理由はこれです。何もしませんが、知らせてくれます。
2. オブザーバーは結果を**変えません**。見るだけです。何が起こるかを変えたいなら、イベントを置き換えてください。
3. 関数は**イベントを発動したスレッドで**動きます。`battleSessions()` を使うとバトルは専用のスレッドで動き、バトルのイベント(`level_up`、`pokemon_fainted`、`victory`...)はそこから届きます。そのため、フレーム単位のゲームでは、**オブザーバーの中で描画しないでください**。メッセージをキューに入れ、メインループで空にします。

## 7. 一歩がゲームになるまで

具体例で部品をつなげてみましょう。プレイヤーが上キーを押し、草むらのタイルに乗ります。

```mermaid
sequenceDiagram
    participant G as あなたのゲーム
    participant E as exploration()
    participant W as world()
    participant V as events()
    participant B as breeding()
    G->>E: step(state, Up)
    E->>W: move(player, Up)
    W-->>E: プレイヤーが移動した
    E->>V: "step_taken" を実行
    V->>B: そだてやとタマゴが進む
    E->>E: 自分を見つけたトレーナーを調べる
    E->>E: 野生の遭遇を抽選する
    E-->>G: StepResult { wild: [...] }
    G->>G: バトルを開始する
```

誰が何をするのか:

- **`exploration().step`** は*調整役*です。自分のルールは持たず、移動、イベント、トレーナー、遭遇を順番に並べます。
- **`world().move`** はサービスです。タイルが通れるかを知っていて(なみのりが必要なら `NeedsMove` を返す)、誰にも通知しません。
- **`step_taken`** はイベントです。「一歩ごとにそだてやとタマゴが進む」というルールを持ち、`breeding()` を呼んで実行します。
- **あなたのゲーム**は、結果をどうするかを決めます。描画する、バトルを始める、メッセージを出す。

起こることはすべて同じ形です。ルールがどこにあるか探すときは、自問してください。*これはチェック(サービス)か、アクション(サービス)か、それともいつ行うかの判断(イベント)か。*

## 8. バトル: ブロック単位かフレーム単位か

バトルの進め方は2通りあります。

| 方式 | やり方 | 使う場面 |
|---|---|---|
| **ブロック単位** | `battleEngine().run(batoru, kontororaa)`: バトルが終わったら戻る | テキストゲーム、テスト、コマンドラインツール |
| **フレーム単位** | `battleSessions().trainer(...)` または `.wild(...)`: バトルは内部のスレッドで動き、あなたはそれを聞く | 止まってはいけないグラフィックのゲーム |

どちらの場合も、わざの選択は `IBattleController` が行います。AI(`createAiController`)でも、メニューを読むあなた自身のクラスでも、テスト用の偽コントローラーでもかまいません。バトルが終わると、結果(`BattleOutcome`)は、負けたなら `defeat().resolve` に渡され、`victory`、`wild_victory`、`caught`、`fled` イベントが報酬、進化、バッジを与えます。詳しくは[6. バトル](06-battles.md)の章を見てください。

## 9. 裏側のデータ

念のため、JSON ファイルに何が起こるかを説明します。

1. ビルドのたびに、CMake がすべての `data/**/*.json` を読み、**実行ファイルに埋め込みます**。フォルダを配布する必要はありません。
2. `data/` は**土台**です。種族、わざ、とくせい、どうぐ、タイプ、ルール、テキストを含みます。読み込みに必要な空のマップ `start` を除き、ゲームのコンテンツ(マップ、ショップ、クエスト、トレーナー、最初のポケモン)は含みません。それらはあなたが上書き用フォルダに追加します。見本にできる完全なワールドは `tests/data/` にあります。
3. 実行時に上書き用フォルダを指定していると、ライブラリはまずそこを探し、次に埋め込みデータを探します。そのため**1つのファイルだけ**(1つの種族、1つのマップ)を置き換え、残りはすべて引き継げます。
4. `IDataRepository` は JSON を読み、**検証し**、型付きのオブジェクトに変換します。

検証はわざと厳しくしてあります。すべての参照が存在しなければならず(わざを挙げた種族、トレーナーを挙げたマップ、アイテムを売るショップ)、すべての数値は範囲内でなければなりません。エラーは必ず**ファイルとフィールド**を示します。コンテンツのガイドからの例: 種族が `"machines": ["thunderbolt"]` を持てるのは、`thunderbolt` を教えるわざマシンまたはひでんマシンが存在するときだけです。

テキストはコンテンツの JSON には入っていません。名前やセリフはすべて**キー**(`species.name.charmander`)で、`localization()` が言語に応じて翻訳します。そのため、新しい言語はファイルを1つ増やすだけで、コードの変更は要りません。

## 10. エラーと黄金律

| 状況 | 起こること |
|---|---|
| データファイルが間違っている | コンテキスト作成時に、ファイルとフィールドつきで `DataError` |
| セーブデータが間違っている、または改ざんされている | `SaveError`。**途中までロードされることはない** |
| モデルに不可能な引数を渡す(`level` が -1、手持ちの範囲外のインデックス) | `std::invalid_argument` または `std::out_of_range` |
| サービスがアクションを実行できない(お金が足りない、手持ちがいっぱい) | メソッドが理由を示す結果(`TradeResult`、`false`...)を返す。**例外は投げない**。ゲームでは普通の状況だから |

黄金律:

1. ルールを効かせたいときは、モデルではなく**サービスを通す**。
2. サービスを置き換えようとせず、**ルールはイベントで変える**。
3. **あなたのコンテキストは、それが作ったすべてのものより長く生きる。**
4. **ゲームに触れるスレッドは一度に1つだけ。** ライブラリは複数のスレッドから同時に呼ばれることを想定していません。唯一の例外は `battleSessions()` のバトルで、専用のスレッドで動きますが、結果をいつ読めるかを教えてくれます。
5. **コードにテキストを書かない**。すべての文字列は `localization()` を通す。
6. **探す場所を知っておく**。「Xのとき何が起こるか」→[イベント](02-events.md)の章。「Yはどう作られているか」→[リファレンス](../reference/00-index.md)。「コンテンツをどう作るか」→[あなたのコンテンツ](09-your-content.md)。

次へ: [1. はじめの一歩](01-first-steps.md)
