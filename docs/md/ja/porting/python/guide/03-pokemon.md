# 3. ポケモン

[Italiano](../../../../it/porting/python/guide/03-pokemon.md) · [English](../../../../en/porting/python/guide/03-pokemon.md) · [Français](../../../../fr/porting/python/guide/03-pokemon.md) · [Español](../../../../es/porting/python/guide/03-pokemon.md) · [Deutsch](../../../../de/porting/python/guide/03-pokemon.md) · [目次](../00-index.md)

`Pokemon` は完成したオブジェクトです。ステータス、わざ、経験値、体調を持っています。ファクトリーが作り、そのあとはオブジェクトに直接話しかけます。

## 要点

| やりたいこと | 使うもの |
|---|---|
| ポケモンを作る | `pokemon_factory.create("pikachu", 12)` |
| 細かく指定する | `pokemon_factory.create(spec)` |
| 進化させる | `evolutions.evolve(player, 0)` |
| なつき度を上げる | `friendship.change(player, 0, 5)` |
| 回復する | `pokemon.restore_fully()` |

- **発動するイベント:** `level_up`、`evolution`、`friendship_changed`
- **変えられるもの:** レベルアップと進化の効果は[イベント](02-events.md)で。上限は `game.json` で
- **詳細:** [サービス](../reference/02-pokemon-trainers.md)、[`Pokemon` モデル](../reference/06-models.md)

## 作る

```python
factory = game.pokemon_factory
futsuu = factory.create("charmander", 5)
```

細かく指定したいとき(伝説のポケモン、プレゼント、ライバルの最初のポケモン)は、`PokemonSpec` に記入します。書かなかったものは、自動で選ばれます。

```python
spec = pokelib.PokemonSpec()
spec.species_id = "pikachu"
spec.level = 12
spec.nickname = "スパーク"
spec.nature_id = "jolly"
spec.gender = pokelib.Gender.FEMALE
spec.shiny = True
spec.held_item_id = "oran_berry"
spec.moves = ["thunder_shock", "quick_attack"]
supaaku = game.pokemon_factory.create(spec)
```

`ivs` と `ability_id` も固定できます。`moves` を省くと、そのレベルまでに種族が覚える最後の4つのわざを覚えています。

## 読み取る(画面用)

| 表示したいもの | 呼ぶもの |
|---|---|
| 名前と種族 | `nickname`、`species.id` |
| レベルと経験値 | `level`、`experience`、`experience_for_next_level` |
| 体力 | `hp`、`max_hp`、`is_fainted`、`status` |
| ステータス | `stat(pokelib.Stat.ATTACK)`、`ivs`、`evs` |
| 性格など | `nature`、`gender`、`ability_id`、`shiny` |
| わざ | `moves`(id、現在のPPと最大PP) |
| そのほか | `held_item_id`、`friendship`、`original_trainer_id` |

これらは **id** であることを忘れないでください。テキストは[ローカライズ](07-text-and-random.md)から得ます。

## 体力と状態

```python
pokemon.take_damage(10)  # 実際に与えたダメージを返す
pokemon.heal(20)
pokemon.set_status(pokelib.Status.POISON)  # 受けられなければ False
pokemon.restore_fully()  # HP、状態、PP
```

- ポケモンは一度に1つの状態しか持てません。やけど、こおり、まひ、どく、もうどく、ねむりのどれかです。
- 無効のタイプがあります(ほのおタイプはやけどにならない)。一覧はデータの中にあります。
- HPが0なら、ひんし状態です。`revive(hp)` で復活します。

## 経験値、レベル、新しいわざ

バトル中は経験値が自動で入ります。バトルの外では、あなたが与えます。

```python
su = pokemon.gain_experience(5000)
for waza in su.learned_moves:
    ...  # 告知する: ○○を覚えた
```

4つの枠がすべて埋まっていると、新しいわざは**保留**になります。プレイヤーにどうするか尋ねてください。

```python
while pokemon.pending_moves:
    waza = pokemon.pending_moves[0]
    if pokemon.can_forget_move(0):
        pokemon.learn_pending_move(waza, 0)  # 1番目の代わりに覚える
    else:
        pokemon.discard_pending_move(waza)  # または諦める
```

ひでんマシンのわざは忘れられません。そのために `can_forget_move` があります。

**わざ思い出し:** `relearnable_moves()` は、そのポケモンが思い出せるわざを列挙します。あなたのゲームでキャラクターに仕立ててから、`learn_move`(空き枠がある場合)または `replace_move(casella, waza)` を使ってください。

## 進化

手持ちのポケモンには `evolutions` サービスを使います。進化させ、種族をポケモン図鑑に記録し、`evolution` イベントを実行します。

```python
shinka = game.evolutions
atarashii = shinka.pending(player, 0)  # レベルで進化できるか
if atarashii:
    # アニメーションを見せ、キャンセルできるようにする
    shinka.evolve(player, 0)
shinka.evolve_to(player, 0, "raichu")  # 種族はあなたが決める
```

進化の石には[どうぐ](05-items.md)を使います。ポケモンを手元に持っていれば、ほかのきっかけも尋ねられます。`item_evolution("fire_stone")` と `friendship_evolution("night")` です。通信交換による進化は、[交換サービス](04-trainers.md#交換)が適用します。

**注意:** バトルがうまく終わったあと(トレーナー、野生、捕獲、逃走)は、標準イベントが、準備のできたポケモンを自動で進化させます。プレイヤーに確認したいなら、`victory`、`wild_victory`、`caught`、`fled` を置き換えてください([やり方](11-places-and-people.md#標準で用意されているイベント))。

## なつき度

`friendship` は 0 から 255 までです。レベルが上がるたびに自動で上がり、ポケモンがひんしになると 1 下がり、生まれたばかりのポケモンは少なくとも 120 から始まります。これらは[標準イベント](11-places-and-people.md#標準で用意されているイベント)なので、置き換えられます。

あなた独自の要素(マッサージ、きのみ、散歩)で上げたいときは、サービスを通します。

```python
game.friendship.change(player, 0, 5)
```

## ちがう姿

リージョンフォームや別のフォルムは、それ自身のファイルを持つ別の種族にすぎません。バトルの中でだけ現れるフォルム(雨のとき、メガストーンを持つとき、HPが少ないとき)は、[こちら](09-your-content.md#バトル中のフォルム)で説明します。

例: `pokemon_factory_example`、`collection_example`。

次へ: [4. トレーナー](04-trainers.md)
