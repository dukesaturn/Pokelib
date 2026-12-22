# 6. モデル

[← リファレンス](00-index.md) · [Italiano](../../../../it/porting/python/reference/06-models.md) · [English](../../../../en/porting/python/reference/06-models.md) · [Français](../../../../fr/porting/python/reference/06-models.md) · [Español](../../../../es/porting/python/reference/06-models.md) · [Deutsch](../../../../de/porting/python/reference/06-models.md)

モデルは、サービスがあなたに渡すオブジェクトです。置き換えることはできません。ライブラリが作ります。自分の情報を足したいときは、フラグ、`GameState.set_setting`、または別に持っておく自分のマップを使ってください。

**このページの内容**

| 項目 | 用途 |
|---|---|
| [Pokemon](#pokemon) | 生きているポケモン |
| [Trainer, Player, Npc](#trainer-player-npc) | トレーナーとプレイヤー |
| [Bag, PcStorage, DayCare, Pokedex](#bag-pcstorage-daycare-pokedex) | バッグ、PC、そだてや、ポケモン図鑑 |
| [GameState](#gamestate) | セーブされるゲーム |
| [ゲームデータ](#ゲームデータ) | 読み取り専用で、`data` から来る |
| [ワールド](#ワールド) | 位置、方向、マップのビュー |
| [バトル](#バトル) | 側0はあなた、側1は対戦相手 |
| [エラー](#エラー) | 範囲外のインデックスや負の数量は、標準の例外を投げる |

## Pokemon

生きているポケモンです。`pokemon_factory` で作ります。

| グループ | メソッド |
|---|---|
| 識別 | `species`、`base_species`、`nature`、`nickname`、`set_nickname`、`gender`、`ability_id`、`shiny`、`owner_id`、`original_trainer_id`、`original_trainer_name`、`original_trainer_number` |
| 成長 | `level`、`max_level`、`experience`、`experience_for_next_level`、`gain_experience` |
| ステータス | `stats`、`stat`、`ivs`、`evs`、`ev`、`total_evs`、`add_ev` |
| 体力 | `hp`、`max_hp`、`is_fainted`、`take_damage`、`heal`、`revive`、`restore_fully` |
| 状態 | `status`、`can_have_status`、`set_status`、`clear_status` |
| わざ | `moves`、`knows_move`、`can_learn_by_machine`、`has_free_move_slot`、`learn_move`、`replace_move`、`can_forget_move`、`use_pp`、`restore_pp`、`raise_max_pp`、`relearnable_moves` |
| 保留中のわざ | `pending_moves`、`learn_pending_move`、`discard_pending_move` |
| どうぐとなつき度 | `held_item_id`、`set_held_item`、`friendship`、`change_friendship` |
| タマゴ | `is_egg`、`egg_steps`、`step_egg` |
| 進化 | `level_evolution`、`item_evolution`、`friendship_evolution`、`trade_evolution`、`evolve_to` |
| バトル | `transform_into`、`override_move`、`assume_form`、`revert_transform`、`is_transformed`、`is_battle_form` |
| コピー | `snapshot` |

**できること:** サマリー画面、経験値バー、「わざを覚えたがっている」、わざ思い出し。

```python
pokemon = player.party_member(0)
pokemon.set_nickname("Fiamma")
if pokemon.pending_moves:
    pokemon.learn_pending_move(pokemon.pending_moves[0], 0)
```

モデルのメソッドは、イベントを実行しません。進化させたり、なつき度を変えたりするには、サービスを使ってください。

## Trainer, Player, Npc

`Trainer` が基底です。

| 全員 | メソッド |
|---|---|
| 識別 | `id`、`gender` |
| お金とバッグ | `money`、`add_money`、`spend_money`、`bag` |
| 手持ち | `party`、`party_member`、`party_full`、`add_to_party`、`remove_from_party`、`swap_party`、`first_able_index`、`able_count`、`has_able_pokemon`、`heal_all` |

| `Player` のみ | メソッド |
|---|---|
| 名前、トレーナーID、コレクション | `name`、`trainer_number`、`set_trainer_number`、`pokedex`、`pc`、`day_care` |
| 受け取る | `receive_pokemon`、`deposit_to_pc`、`withdraw_from_pc` |
| バッジとフラグ | `add_badge`、`has_badge`、`badges`、`flags`、`has_flag`、`set_flag`、`clear_flag` |
| 位置 | `location`、`facing`、`front`、`last_center` |
| 言うことを聞く度合いとPC | `obedience_level`、`pc_items`(PCに預けたどうぐ) |
| ワールド | `visited_maps`、`has_visited`、`mark_visited`、`repel_steps`、`tile_changes`、`change_tile` |

| `Npc` のみ | メソッド |
|---|---|
| データ | `name_key`、`trainer_class`、`reward`、`ai_id`、`active_per_side`、`dialogue_key` |

```python
player.swap_party(0, 1)
for badge in player.badges:
    print(badge)
```

モデルの `set_flag` は、名前をチェックしません。`story.set` はチェックします。

## Bag, PcStorage, DayCare, Pokedex

| モデル | メソッド |
|---|---|
| `Bag` | `add`、`can_add`、`remove`、`count`、`has`、`empty`、`pocket(カテゴリ)`、`entries` |
| `PcStorage` | `box_count`、`box_size`、`count`、`count_in_box`、`is_full`、`at`、`deposit`、`deposit_at`、`withdraw` |
| `DayCare` | `pokemon`、`full`、`empty`、`has_egg`、`egg`、`steps` |
| `Pokedex` | `status`、`mark_seen`、`mark_caught`、`seen_count`、`caught_count`、`total_species`、`entries` |

```python
for entry in player.bag.pocket(pokelib.ItemCategory.BALL):
    print(f"{entry.item_id} x{entry.quantity}")
print(f"{player.pokedex.caught_count}/{player.pokedex.total_species}")
```

## GameState

ゲーム全体で、セーブされるものです。プレイヤー、プレイ時間、ワールドの時刻、あなたの設定をまとめて持つ入れ物なので、セーブは1行で済みます。`new_game` で作ります。詳しい説明は、[ライブラリの考え方](../guide/00-concepts.md#gamestate-ゲーム全体)を見てください。

| メソッド | 内容 |
|---|---|
| `player` | プレイヤー |
| `play_time_seconds`、`add_play_time` | プレイ時間 |
| `game_seconds`(代入可能) | ゲーム内の時計 |
| `setting`、`set_setting`、`clear_setting`、`settings` | あなたのデータ。テキストからテキストへ |

```python
state.set_setting("difficulty", "hard")
difficulty = state.setting("difficulty", "normal")
```

## ゲームデータ

読み取り専用で、`data` から来ます。

| 型 | 内容 |
|---|---|
| `SpeciesData` | タイプ、種族値、とくせい、レベルで覚えるわざ(`learnset`)、わざマシン/ひでんマシンのわざ(`machine_moves`)、進化、フォルム、遭遇、タマゴ |
| `MoveData` | タイプ、分類、威力、命中、PP、優先度、対象、効果 |
| `AbilityData` | 効果 |
| `ItemData` | 分類、価格、効果、持たせるどうぐ、つりざお、むしよけ |
| `Nature` | 上がるステータスと下がるステータス |
| `GrowthRate` | レベルごとの経験値 |
| `TypeChart` | タイプと相性 |
| `TrainerData` | 手持ち、バッグ、賞金、AI、セリフ、`obedience_level`(バッジを渡す人の場合) |
| `ShopData`、`QuestData` | 品ぞろえ。条件、目標、報酬 |
| `GameConfig`、`BattleConfig`、`WorldConfig`、`NewGameConfig` | 数値のルール |

効果は classi diverse, una per tipo です。`isinstance` で、わざが何をするかを調べられます。

```python
for effect in game.data.move("ember").effects:
    if isinstance(effect, pokelib.InflictStatusEffect):
        print(pokelib.status_id(effect.status), f"{effect.chance_percent}%")
```

## ワールド

| 型 | 内容 |
|---|---|
| `MapData` | マス、建物、出口、トレーナー、イベント、人、どうぐ |
| `TileData` | 種類(`Walkable`、`Blocked`、`Water`、`Air`、`Breakable`)、必要なわざ、遭遇 |
| `BuildingData` | ドア、内部、ショップ、サービス、外観 |
| `Location` | マップ、位置、建物、戻る地点 |
| `WorldView` | シーンを描くのに必要なすべて |
| `TileChange` | いあいぎりやいわくだきで変わったマス |

```python
view = game.exploration.view(player)

for y in range(view.height):
    for x in range(view.width):
        print(view.tiles[y * view.width + x], end=" ")
```

## バトル

| 型 | 内容 |
|---|---|
| `Battle` | 状態(読み取り専用): `turn`、`trainer(側)`、`active(側, 位置)`、`stage`、`weather`、`terrain`、`is_trapped`、`log`、`history` |
| `BattleAction` | `fight`、`switch_to`、`use_item`、`throw_ball`、`run`。`.from(位置)` と `.at(側, 位置)` つき |
| `BattleSetup` | 誰が相手で、どんな条件か |
| `BattleEvent` | キーとパラメータ: `key`、`has`、`number`、`text` |
| `BattleHistory` | 使われたわざ、登場、ひんし |
| `BattleMenu`、`BattlePrompt`、`BattleStep` | セッションが渡すもの |

側0はあなた、側1は対戦相手です。

## エラー

| 型 | いつ |
|---|---|
| `DataError` | JSON が間違っている、未知の id |
| `SaveError` | セーブデータが読めない、または書き込めない |
| `WorldError` | ワールドでは不可能なアクション |

範囲外のインデックスや負の数量は、標準の例外を投げます。
