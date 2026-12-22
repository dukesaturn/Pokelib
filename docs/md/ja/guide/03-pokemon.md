# 3. ポケモン

[Italiano](../../it/guide/03-pokemon.md) · [English](../../en/guide/03-pokemon.md) · [Français](../../fr/guide/03-pokemon.md) · [Español](../../es/guide/03-pokemon.md) · [Deutsch](../../de/guide/03-pokemon.md) · [目次](../00-index.md)

`Pokemon` は完成したオブジェクトです。ステータス、わざ、経験値、体調を持っています。ファクトリーが作り、そのあとはオブジェクトに直接話しかけます。

## 要点

| やりたいこと | 使うもの |
|---|---|
| ポケモンを作る | `pokemonFactory().create("pikachu", 12)` |
| 細かく指定する | `pokemonFactory().create(spec)` |
| 進化させる | `evolutions().evolve(player, 0)` |
| なつき度を上げる | `friendship().change(player, 0, 5)` |
| 回復する | `pokemon.restoreFully()` |

- **発動するイベント:** `level_up`、`evolution`、`friendship_changed`
- **変えられるもの:** レベルアップと進化の効果は[イベント](02-events.md)で。上限は `game.json` で
- **詳細:** [サービス](../reference/02-pokemon-trainers.md)、[`Pokemon` モデル](../reference/06-models.md)

## 作る

```cpp
auto& factory = game->pokemonFactory();
pokelib::Pokemon futsuu = factory.create("charmander", 5);
```

細かく指定したいとき(伝説のポケモン、プレゼント、ライバルの最初のポケモン)は、`PokemonSpec` に記入します。書かなかったものは、自動で選ばれます。

```cpp
pokelib::PokemonSpec spec;
spec.speciesId = "pikachu";
spec.level = 12;
spec.nickname = "スパーク";
spec.natureId = "jolly";
spec.gender = pokelib::Gender::Female;
spec.shiny = true;
spec.heldItemId = "oran_berry";
spec.moves = std::vector<std::string>{"thunder_shock", "quick_attack"};
pokelib::Pokemon supaaku = game->pokemonFactory().create(spec);
```

`ivs` と `abilityId` も固定できます。`moves` を省くと、そのレベルまでに種族が覚える最後の4つのわざを覚えています。

## 読み取る(画面用)

| 表示したいもの | 呼ぶもの |
|---|---|
| 名前と種族 | `nickname()`、`species().id` |
| レベルと経験値 | `level()`、`experience()`、`experienceForNextLevel()` |
| 体力 | `hp()`、`maxHp()`、`isFainted()`、`status()` |
| ステータス | `stat(pokelib::Stat::Attack)`、`ivs()`、`evs()` |
| 性格など | `nature()`、`gender()`、`abilityId()`、`shiny()` |
| わざ | `moves()`(id、現在のPPと最大PP) |
| そのほか | `heldItemId()`、`friendship()`、`originalTrainerId()` |

これらは **id** であることを忘れないでください。テキストは[ローカライズ](07-text-and-random.md)から得ます。

## 体力と状態

```cpp
pokemon.takeDamage(10);   // 実際に与えたダメージを返す
pokemon.heal(20);
pokemon.setStatus(pokelib::Status::Poison);   // 受けられなければ false
pokemon.restoreFully();                       // HP、状態、PP
```

- ポケモンは一度に1つの状態しか持てません。やけど、こおり、まひ、どく、もうどく、ねむりのどれかです。
- 無効のタイプがあります(ほのおタイプはやけどにならない)。一覧はデータの中にあります。
- HPが0なら、ひんし状態です。`revive(hp)` で復活します。

## 経験値、レベル、新しいわざ

バトル中は経験値が自動で入ります。バトルの外では、あなたが与えます。

```cpp
pokelib::LevelUpResult kekka = pokemon.gainExperience(5000);
for (const std::string& waza : kekka.learnedMoves) {
    /* 告知する: ○○を覚えた */
}
```

4つの枠がすべて埋まっていると、新しいわざは**保留**になります。プレイヤーにどうするか尋ねてください。

```cpp
while (!pokemon.pendingMoves().empty()) {
    const std::string waza = pokemon.pendingMoves().front();
    if (pokemon.canForgetMove(0))
        pokemon.learnPendingMove(waza, 0);   // 1番目の代わりに覚える
    else
        pokemon.discardPendingMove(waza);   // または諦める
}
```

ひでんマシンのわざは忘れられません。そのために `canForgetMove` があります。

**わざ思い出し:** `relearnableMoves()` は、そのポケモンが思い出せるわざを列挙します。あなたのゲームでキャラクターに仕立ててから、`learnMove`(空き枠がある場合)または `replaceMove(枠, わざ)` を使ってください。

## 進化

手持ちのポケモンには `evolutions()` サービスを使います。進化させ、種族をポケモン図鑑に記録し、`evolution` イベントを実行します。

```cpp
auto& shinka = game->evolutions();
if (auto atarashii = shinka.pending(player, 0)) {   // レベルで進化できるか
    // アニメーションを見せ、キャンセルできるようにする
    shinka.evolve(player, 0);
}
shinka.evolveTo(player, 0, "raichu");   // 種族はあなたが決める
```

進化の石には[どうぐ](05-items.md)を使います。ポケモンを手元に持っていれば、ほかのきっかけも尋ねられます。`itemEvolution("fire_stone")` と `friendshipEvolution("night")` です。通信交換による進化は、[交換サービス](04-trainers.md#交換)が適用します。

**注意:** バトルがうまく終わったあと(トレーナー、野生、捕獲、逃走)は、標準イベントが、準備のできたポケモンを自動で進化させます。プレイヤーに確認したいなら、`victory`、`wild_victory`、`caught`、`fled` を置き換えてください([やり方](11-places-and-people.md#標準で用意されているイベント))。

## なつき度

`friendship()` は 0 から 255 までです。レベルが上がるたびに自動で上がり、ポケモンがひんしになると 1 下がり、生まれたばかりのポケモンは少なくとも 120 から始まります。これらは[標準イベント](11-places-and-people.md#標準で用意されているイベント)なので、置き換えられます。

あなた独自の要素(マッサージ、きのみ、散歩)で上げたいときは、サービスを通します。

```cpp
game->friendship().change(player, 0, 5);
```

## ちがう姿

リージョンフォームや別のフォルムは、それ自身のファイルを持つ別の種族にすぎません。バトルの中でだけ現れるフォルム(雨のとき、メガストーンを持つとき、HPが少ないとき)は、[こちら](09-your-content.md#バトル中のフォルム)で説明します。

例: `pokemon_factory_example`、`collection_example`。

次へ: [4. トレーナー](04-trainers.md)
