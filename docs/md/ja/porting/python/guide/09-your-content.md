# 9. あなたのコンテンツ

[Italiano](../../../../it/porting/python/guide/09-your-content.md) · [English](../../../../en/porting/python/guide/09-your-content.md) · [Français](../../../../fr/porting/python/guide/09-your-content.md) · [Español](../../../../es/porting/python/guide/09-your-content.md) · [Deutsch](../../../../de/porting/python/guide/09-your-content.md) · [目次](../00-index.md)

種族、わざ、マップ、クエスト。これらはすべて JSON ファイルです(コードなのは[イベント](11-places-and-people.md#イベント)だけです)。**新しいゲームの大部分は、新しい `data/` フォルダです。** テキストよりフォームがよければ、[エディタ](13-data-editor.md)を使ってください。

> **標準データに入っているもの。** `data/` フォルダは出発点となる土台です。151種族、すべてのわざ(293個)、とくせい、どうぐ、タイプ、せいかく、成長曲線、ルールがあります。**ゲームのコンテンツは一切ありません**。クエスト、トレーナー、ショップ、建物、遭遇、最初のポケモンはなく、空のマップ `start` が1つだけあります(読み込みには開始マップが必要だからです)。マップ、街、ショップ、最初のポケモンは、手作業またはエディタで自分で作ります。このガイドの例のうち `route_1`、フリント、ポケモンリーグ、`marlow` に言及するものは、`tests/data/` にあるテスト用のワールドから来ています(実行可能なサンプルでも使われています)。

## 要点

| やりたいこと | 使うもの |
|---|---|
| 自分のデータを使う | `create_game_context(data_override_directory="mai_geemu/data")` |
| 種族を読む | `data.species("pikachu")` |
| エラーなしで探す | `data.find_move("ember")` |

- **発動するイベント:** なし
- **変えられるもの:** `data/` の中にあるものすべて
- **詳細:** [`data`](../reference/01-context-data.md)、[ゲームデータ](../reference/06-models.md)

## はじめ方

1. `data/` を `mai_geemu/data/` にコピーします。
2. ライブラリにそれを使うよう伝えます。

```python
game = pokelib.create_game_context(data_override_directory="mai_geemu/data")
```

サンプルデータはライブラリに埋め込まれていて、あなたのフォルダが**ファイル単位で上書き**します。変えたもの、追加したものだけを残せば十分です。

```
data/
  config/     全般のルール、タイプ、ワールド、新しいゲーム
  species/    abilities/   moves/   items/
  trainers/   shops/       maps/    buildings/
  quests/     locales/
```

id は小文字とアンダースコアです(`thunder_stone`)。ステータスの名前は `hp`、`attack`、`defense`、`spAttack`、`spDefense`、`speed` です。

## ゲームからデータを読む

```python
deeta = game.data
for shuzoku in deeta.all_species():
    ...  # あなたのポケモン図鑑の画面
waza = deeta.move("ember")  # 存在しなければ DataError
# または先に尋ねる
s = deeta.find_species("mew")
if s:
    s
```

どうぐ、とくせい、トレーナー、マップ、建物、ショップ、クエスト、せいかく、タイプでも同じように動きます。

## 種族

```json
{
  "id": "pikachu",
  "dex": 25,
  "types": ["electric"],
  "malePercent": 50,
  "abilities": ["static"],
  "baseStats": {
    "hp": 35,
    "attack": 55,
    "defense": 40,
    "spAttack": 50,
    "spDefense": 50,
    "speed": 90
  },
  "growthRate": "medium_fast",
  "baseExperience": 112,
  "catchRate": 190,
  "evYield": { "speed": 2 },
  "learnset": [
    { "level": 1, "move": "thunder_shock" }
  ],
  "machines": ["thunderbolt", "flash"],
  "evolutions": [
    { "to": "raichu", "item": "thunder_stone" }
  ],
  "encounters": [
    {
      "map": "route_1",
      "kind": "grass",
      "minLevel": 3,
      "maxLevel": 5,
      "weight": 5,
      "timeOfDay": ["dawn", "day"]
    }
  ]
}
```

- タイプは1つか2つです。性別のない種族には、`malePercent` の代わりに `"genderless": true` を書きます。
- 任意項目: `hiddenAbilities`、`heightDm`、`weightHg`、`eggGroups`(なければタマゴは生まれません)、`hatchSteps`。
- `encounters` は[どこにいるか](10-world.md#野生ポケモン)を表します。`timeOfDay` がなければ、いつでも有効です。
- `learnset` は、**レベルアップで**覚えるわざです。
- `machines` は、**わざマシンまたはひでんマシン**で覚えるわざです。わざの id の一覧です。任意で、なければその種族は、マシンでわざを覚えられません。どのわざも存在し、それを教えるわざマシンかひでんマシンが少なくとも1つ必要で、重複は許されません。種族が挙げていないわざの、わざマシンをポケモンに使うことはできません(`item_service.can_use` は `false` を返します)。
- この2つのリストは、わざと分けてあります。わざは、`learnset` になくてもわざマシンで覚えられるし、その逆もありえます。ポケモンにマシンでわざを覚えられるか尋ねるには、`pokemon.can_learn_by_machine("thunderbolt")` を使います。

進化のきっかけは1つだけです。

| きっかけ | JSON |
|---|---|
| レベル | `"level": 16` |
| どうぐ | `"item": "fire_stone"` |
| なつき度 | `"friendship": 220`。任意で `"period": "night"` |
| 交換 | `"trade": true`。任意で `"heldItem"` |

### バトル中のフォルム

```json
"battleForms": [
  {
    "species": "castform_sunny",
    "trigger": "weather",
    "weather": "sun"
  }
]
```

`trigger` は `weather`、`heldItem`(`item` つき。メガシンカのように)、`hpBelow`(`percent` つき)のどれかです。フォルムは `"formOf": "castform"` を持つ独立した種族で、ポケモン図鑑の番号は同じです。バトルが終わると元に戻ります。

## わざ

```json
{
  "id": "ember",
  "type": "fire",
  "category": "special",
  "power": 40,
  "accuracy": 100,
  "pp": 25,
  "priority": 0,
  "effects": [
    {
      "type": "inflictStatus",
      "status": "burn",
      "chance": 10
    }
  ]
}
```

`category` は `physical`、`special`、`status` のどれかです。`accuracy` が 0 なら、外れません。`target` は `selected`(通常)、`self`、`allOpponents`、`allOthers` のどれかです。`"hm": true` にすると、ひでんマシンのわざになります。`"typeless": true` はタイプを無視します。

新しいわざは、**効果を組み合わせて**作ります。

| 効果 | フィールド | 内容 |
|---|---|---|
| `inflictStatus` | `status`、`chance`、`target` | 状態異常にする |
| `statStage` | `stat`、`stages`、`chance`、`target` | 能力を上げる、または下げる |
| `inflictConfusion` | `chance`、`target` | こんらんさせる |
| `infatuate` | `chance` | メロメロにする |
| `flinch` | `chance` | ひるませる |
| `multiHit` | `min`、`max` | 複数回当たる |
| `criticalStage` | `stage` | 急所に当たりやすくする |
| `fixedDamage` | `amount` または `level: true` | 固定ダメージ |
| `ohko` | | 一撃必殺 |
| `drain` | `percent` | ダメージの一部を回復する |
| `recoil` | `percent` | ダメージに応じた反動 |
| `recoilMaxHp` | `percent` | 最大HPに応じた反動 |
| `heal` | `percent` | 自分を回復する |
| `protect` | | 身を守る(`priority` 4、`target` は `self`) |
| `screen` | `category`、`turns`、`multiplier` | リフレクター、ひかりのかべ |
| `charge` | `skipWeather` | 1ターンのため |
| `trap` | `minTurns`、`maxTurns` | 逃げられなくする |
| `switchOut` | | 攻撃のあと、ポケモンを交代する |
| `setWeather` | `weather` | 天気を変える |
| `setTerrain` | `terrain` | フィールドを変える |
| `transform` | | 相手のコピーになる |
| `copyMove` | `pp` | 相手が最後に使ったわざを、その場で覚える |
| `callMove` | `source`: `target` または `anyone` | 最後に使われたわざを繰り返す |

効果の中の `target` は、`target` か `self` です。`chance` を省略すると 100 になります。

まだ存在しない振る舞いには、C++ ライブラリの新しいハンドラ(`src/impl/battle/MoveEffects.cpp`)が必要です。Python モジュールは、わざの効果を追加できません。そのあとは、どのわざも JSON からそれを使えます。

## とくせい

```json
{
  "id": "static",
  "effects": [
    {
      "type": "contactStatus",
      "status": "paralysis",
      "chance": 30
    }
  ]
}
```

| 効果 | フィールド | 例 |
|---|---|---|
| `typeImmunity` | `moveType` | ふゆう |
| `lowHpBoost` | `moveType`、`hpBelowPercent`、`multiplier` | もうか |
| `contactStatus` | `status`、`chance` | せいでんき |
| `statusImmunity` | `statuses` | めんえき |
| `entryStatStage` | `stat`、`stages` | いかく |
| `reflectStatus` | | シンクロ |
| `encounterRate` | `percent` | あくしゅう(50)、はっこう(200) |

`effects` は空でもかまいません。すべての言語に `ability.<id>` と `ability_description.<id>` が必要です。

## どうぐ

```json
{
  "id": "potion",
  "category": "medicine",
  "price": 200,
  "effects": [
    { "type": "healHp", "amount": 20 }
  ]
}
```

`category`: `medicine`、`ball`、`machine`、`hiddenMachine`、`evolution`、`battle`、`berry`、`key`、`misc`。`price` が 0 なら、売れません。`maxStack` は任意です。

効果: `healHp`(`amount` または `full: true`)、`cureStatus`(`status`。なければすべて)、`revive`(`percent`)、`restorePp`(`amount`、`allMoves`)、`gainLevels`(`levels`)、`addEv`(`stat`、`amount`、`limit`)、`raisePp`(`percent`、`maxUps`)、`evolve`、`teachMove`(`move`)、`catch`(`multiplier` または `guaranteed`)。

つりざおとむしよけは、キーがもう1つ付いたどうぐです。

```json
"rod": { "encounter": "fishing_old", "biteChance": 60 }
"repel": { "steps": 100 }
```

**持たせる**どうぐには、`held` オブジェクトがあります。

| `held` | 内容 |
|---|---|
| `{ "trigger": "hpBelow", "percent": 50, "consume": true }` | HPが減ったとき、自分の `effects` を使う |
| `{ "trigger": "status", "consume": true }` | 状態異常になったとき、自分の `effects` を使う |
| `{ "trigger": "hpBelow", "percent": 25, "consume": true, "stageBoost": { "stat": "attack", "stages": 1 } }` | 能力を高める |
| `{ "trigger": "endOfTurn", "healPercent": 6 }` | ターン終了時に回復する |
| `{ "boost": { "type": "fire", "multiplier": 1.2 } }` | あるタイプを強化する |
| `{ "categoryBoost": { "category": "physical", "multiplier": 1.5 } }` | 物理わざまたは特殊わざを強化する |
| `{ "damageMultiplier": 1.3, "recoilPercent": 10 }` | ダメージが増えるが、反動がある |
| `{ "contactDamagePercent": 17 }` | 触れた相手にダメージを与える |
| `{ "surviveAtFull": true }` | HPが満タンなら、1回の攻撃に耐える |
| `{ "shareExperience": 50 }` | 戦わなくても経験値が入る |

## トレーナー

```json
{
  "id": "rival_blue",
  "nameKey": "trainer.name.rival_blue",
  "class": "rival",
  "gender": "male",
  "ai": "smart",
  "reward": 800,
  "party": [
    {
      "species": "pidgeotto",
      "level": 17,
      "nature": "jolly",
      "nickname": "ツバサ"
    }
  ],
  "bag": { "potion": 2 },
  "dialogue": {
    "intro": "trainer.dialogue.rival_blue.intro"
  }
}
```

手持ちの各メンバーは、`species`、`level`、`nature`、`ivs`、`nickname`、`moves`、`ability`、`gender`、`heldItem` を受け付けます。`activePerSide: 2` にすると、そのトレーナーとのバトルはダブルバトルになります。ジムリーダーやチャンピオンには、`"obedienceLevel": 20` もあります。プレイヤーがそのバッジを手に入れたとき、ポケモンが言うことを聞くレベルです(1から `maxLevel` まで)。

## マップ、建物、ショップ、クエスト

使う場所で説明します。[マップと建物](10-world.md)、[ショップ](11-places-and-people.md#ショップ)、[クエスト](11-places-and-people.md#クエスト)、[新しいゲーム](12-game-loop.md#新しいゲーム)。

## config フォルダ

| ファイル | 中身 |
|---|---|
| `types.json` | タイプと相性: `"fire": { "grass": 2, "water": 0.5 }`。ないものは 1、0 は無効 |
| `natures.json` | `{ "id": "adamant", "increase": "attack", "decrease": "spAttack" }` |
| `growth_rates.json` | 各レベルに必要な合計経験値 |
| `game.json` | 手持ち、わざ、ボックス、スタック、個体値、努力値、初期のなつき度、`maxLevel`、`shinyOdds`、タマゴ |
| `battle.json` | ダメージ、急所、状態、捕獲、AI、ダブルバトル、天気、フィールド、状態異常への耐性 |
| `world.json` | タイル、時間帯、フラグ、そらをとぶ地点、敗北、時計、売値 |
| `newgame.json` | プレイヤーが何を持って始めるか |

`shinyOdds` の初期値は 0 です(色違いなし)。色違いを出したければ 4096 にします。

### game.json

すべて任意です。

| フィールド | デフォルト | 決めるもの |
|---|---|---|
| `maxPartySize`、`maxMoves` | 6、4 | 手持ちの数と、ポケモン1匹あたりのわざの数 |
| `maxItemStack` | 99 | バッグに入る同じどうぐの数 |
| `pcBoxCount`、`pcBoxSize` | 8、30 | PCのボックス |
| `maxLevel` | 100 | 最大レベル |
| `maxIv`、`maxEvPerStat`、`maxEvTotal` | 31、252、510 | 個体値と努力値 |
| `natureIncreasePercent`、`natureDecreasePercent` | 110、90 | せいかくの効き方 |
| `baseFriendship` | 70 | 初期のなつき度 |
| `shinyOdds` | 0 | N匹に1匹が色違い |
| `defaultHatchSteps` | 1280 | タマゴがかえる歩数(種族が指定していない場合) |
| `eggCheckSteps` | 256 | そだてやが何歩ごとにタマゴを作ろうとするか |
| `eggSameSpeciesPercent`、`eggDifferentSpeciesPercent` | 70、50 | タマゴができる確率 |
| `eggInheritedIvs` | 3 | 親から受け継ぐ個体値 |
| `friendshipOnLevelUp` | `[{below:100,gain:5},{below:200,gain:4}]` | レベルアップで得られるなつき度: 現在のなつき度より `below` が大きい最初の区間が有効 |
| `friendshipOnLevelUpOtherwise` | 3 | どの区間にも当てはまらないときに得られるなつき度 |
| `friendshipOnFaint`、`friendshipOnHatch` | -1、120 | ひんしになったときのなつき度。かえったばかりのポケモンの最低なつき度 |
| `hallOfFameMoney`、`hallOfFameBadge` | 20000、`champion` | 殿堂入りの賞金とバッジ |
| `dayCareCapacity` | 2 | そだてやが預かるポケモンの数 |
| `baseObedienceLevel` | 10 | ゲーム開始時の、言うことを聞くレベル |
| `statBaseMultiplier`、`statEvDivisor`、`statLevelDivisor` | 2、4、100 | ステータスの計算式: `(係数·種族値 + 個体値 + 努力値/除数)·レベル/レベルの除数` |
| `hpLevelBonus`、`statFlatBonus` | 10、5 | HP(にレベルを足したもの)とそのほかのステータスのボーナス |

### battle.json

| フィールド | 決めるもの |
|---|---|
| `stabMultiplier`、`criticalMultiplier`、`criticalStageDenominators` | タイプ一致ボーナスと急所 |
| `randomDamageMinPercent`、`randomDamageMaxPercent` | ダメージの乱数幅 |
| `statStageLimit`、`burnAttackMultiplier` | 能力ランクの上限、やけどのペナルティ |
| `paralysisFullParalysisPercent`、`thawPercent`、`sleepMinTurns`、`sleepMaxTurns` | まひ、こおり、ねむり |
| `burnDamageDenominator`、`poisonDamageDenominator`、`badPoisonDamageDenominator`、`trapDamageDenominator` | ターン終了時のダメージ: 最大HPをこの数で割る |
| `confusionMinTurns`、`confusionMaxTurns`、`confusionSelfHitPercent`、`confusionSelfHitPower` | こんらん |
| `infatuationImmobilizePercent` | メロメロ |
| `catchSleepFreezeBonus`、`catchOtherStatusBonus` | 捕獲: 状態異常によるボーナス |
| `catchShakes`、`catchGuaranteedAbove`、`catchShakeNumerator`、`catchShakeDenominator`、`catchRollRange` | 捕獲の計算式: 必要な揺れの回数、確実に捕まる値、各揺れの確率の定数 |
| `escapeSpeedFactor`、`escapeAttemptBonus`、`escapeRollRange` | 逃走の計算式 |
| `experienceDivisor`、`trainerExperiencePercent` | 経験値: `基礎経験値·レベル/除数`、トレーナー戦でのパーセント(150 = ×1.5) |
| `customStatuses` | 新しい状態の id。振る舞いはコードで書く([説明](06-battles.md#状態異常)) |
| `aiSwitchThreatMultiplier`、`aiSwitchChancePercent`、`aiHealBelowPercent` | `smart` の振る舞い |
| `activePerSide`、`spreadDamageMultiplier` | ダブルバトル |
| `struggleMove` | PPが尽きたときに使うわざ |
| `weathers` | id ごとに: `turns`、`damageMultipliers`、`residualDenominator`、`immuneTypes` |
| `terrains` | id ごとに: `turns`、`damageMultipliers`、`healDenominator`、`blockedStatuses` |
| `groundedExceptType` | 地面に触れず、フィールドを無視するタイプ |
| `statusImmunities` | 各状態異常にならないタイプ |

## 言語

```json
{
  "name": "日本語",
  "texts": {
    "move": { "ember": "ひのこ" }
  }
}
```

入れ子はキー `move.ember` になります。プレースホルダーは `{名前}` と書きます。新しい言語には、`locales/<コード>.json` を追加します。英語は予備の言語です。

## チェックリスト

| 追加するもの | 忘れずに |
|---|---|
| 種族 | `species.<id>`、`species_description.<id>`、新しいタマゴグループごとに `egg_group.<id>` |
| わざ | `move.<id>` |
| とくせい | 名前、説明、そしてどれかの種族に割り当てること |
| どうぐ | `item.<id>` |
| トレーナー | 名前、クラス、セリフ、そしてマップに置くこと |
| マップまたは建物 | 名前、そして出口でつなぐこと |

何か矛盾があると(存在しないわざ、建物の外にあるドアなど)、起動がファイルと問題を示して失敗します。

例: `data_repository_example`。

次へ: [10. ワールド](10-world.md)
