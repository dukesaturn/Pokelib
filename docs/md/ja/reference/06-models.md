# 6. モデル

[← リファレンス](00-index.md) · [Italiano](../../it/reference/06-models.md) · [English](../../en/reference/06-models.md) · [Français](../../fr/reference/06-models.md) · [Español](../../es/reference/06-models.md) · [Deutsch](../../de/reference/06-models.md)

モデルは、サービスがあなたに渡すオブジェクトです。置き換えることはできません。ライブラリが作ります。自分の情報を足したいときは、フラグ、`GameState::setSetting`、または別に持っておく自分のマップを使ってください。

**このページの内容**

| 項目 | 用途 |
|---|---|
| [Pokemon](#pokemon) | 生きているポケモン |
| [Trainer, Player, Npc](#trainer-player-npc) | トレーナーとプレイヤー |
| [Bag, PcStorage, DayCare, Pokedex](#bag-pcstorage-daycare-pokedex) | バッグ、PC、そだてや、ポケモン図鑑 |
| [GameState](#gamestate) | セーブされるゲーム |
| [ゲームデータ](#ゲームデータ) | 読み取り専用で、`data()` から来る |
| [ワールド](#ワールド) | 位置、方向、マップのビュー |
| [バトル](#バトル) | 側0はあなた、側1は対戦相手 |
| [エラー](#エラー) | 範囲外のインデックスや負の数量は、標準の例外を投げる |

## Pokemon

生きているポケモンです。`pokemonFactory()` で作ります。

| グループ | メソッド |
|---|---|
| 識別 | `species`、`baseSpecies`、`nature`、`nickname`、`setNickname`、`gender`、`abilityId`、`shiny`、`ownerId`、`originalTrainerId`、`originalTrainerName`、`originalTrainerNumber` |
| 成長 | `level`、`maxLevel`、`experience`、`experienceForNextLevel`、`gainExperience` |
| ステータス | `stats`、`stat`、`ivs`、`evs`、`ev`、`totalEvs`、`addEv` |
| 体力 | `hp`、`maxHp`、`isFainted`、`takeDamage`、`heal`、`revive`、`restoreFully` |
| 状態 | `status`、`canHaveStatus`、`setStatus`、`clearStatus` |
| わざ | `moves`、`knowsMove`、`canLearnByMachine`、`hasFreeMoveSlot`、`learnMove`、`replaceMove`、`canForgetMove`、`usePp`、`restorePp`、`raiseMaxPp`、`relearnableMoves` |
| 保留中のわざ | `pendingMoves`、`learnPendingMove`、`discardPendingMove` |
| どうぐとなつき度 | `heldItemId`、`setHeldItem`、`friendship`、`changeFriendship` |
| タマゴ | `isEgg`、`eggSteps`、`stepEgg` |
| 進化 | `levelEvolution`、`itemEvolution`、`friendshipEvolution`、`tradeEvolution`、`evolveTo` |
| バトル | `transformInto`、`overrideMove`、`assumeForm`、`revertTransform`、`isTransformed`、`isBattleForm` |
| コピー | `snapshot` |

**できること:** サマリー画面、経験値バー、「わざを覚えたがっている」、わざ思い出し。

```cpp
Pokemon& pokemon = player.partyMember(0);
pokemon.setNickname("ホノオ");
if (!pokemon.pendingMoves().empty())
    pokemon.learnPendingMove(pokemon.pendingMoves().front(), 0);
```

モデルのメソッドは、イベントを実行しません。進化させたり、なつき度を変えたりするには、サービスを使ってください。

## Trainer, Player, Npc

`Trainer` が基底です。

| 全員 | メソッド |
|---|---|
| 識別 | `id`、`gender`、`setGender` |
| お金とバッグ | `money`、`addMoney`、`spendMoney`、`bag` |
| 手持ち | `party`、`partyMember`、`partyFull`、`addToParty`、`removeFromParty`、`swapParty`、`firstAbleIndex`、`ableCount`、`hasAblePokemon`、`healAll` |

| `Player` のみ | メソッド |
|---|---|
| 名前、トレーナーID、コレクション | `name`、`trainerNumber`、`setTrainerNumber`、`pokedex`、`pc`、`dayCare` |
| 受け取る | `receivePokemon`、`depositToPc`、`withdrawFromPc` |
| バッジとフラグ | `addBadge`、`hasBadge`、`badges`、`flags`、`hasFlag`、`setFlag`、`clearFlag` |
| 位置 | `location`、`setLocation`、`facing`、`setFacing`、`front`、`lastCenter`、`setLastCenter` |
| 言うことを聞く度合いとPC | `obedienceLevel`、`setObedienceLevel`、`pcItems`(PCに預けたどうぐ) |
| ワールド | `visitedMaps`、`hasVisited`、`markVisited`、`repelSteps`、`setRepelSteps`、`tileChanges`、`changeTile` |

| `Npc` のみ | メソッド |
|---|---|
| データ | `nameKey`、`trainerClass`、`reward`、`aiId`、`activePerSide`、`dialogueKey` |

```cpp
player.swapParty(0, 1);
for (const std::string& badge : player.badges())
    std::cout << badge << "\n";
```

モデルの `setFlag` は、名前をチェックしません。`story().set` はチェックします。

## Bag, PcStorage, DayCare, Pokedex

| モデル | メソッド |
|---|---|
| `Bag` | `add`、`canAdd`、`remove`、`count`、`has`、`empty`、`pocket(カテゴリ)`、`entries` |
| `PcStorage` | `boxCount`、`boxSize`、`count`、`countInBox`、`isFull`、`at`、`deposit`、`depositAt`、`withdraw` |
| `DayCare` | `pokemon`、`full`、`empty`、`hasEgg`、`egg`、`steps` |
| `Pokedex` | `status`、`markSeen`、`markCaught`、`seenCount`、`caughtCount`、`totalSpecies`、`entries` |

```cpp
for (const BagEntry& entry : player.bag().pocket(ItemCategory::Ball))
    std::cout << entry.itemId << " x" << entry.quantity << "\n";
std::cout << player.pokedex().caughtCount() << "/" << player.pokedex().totalSpecies() << "\n";
```

## GameState

ゲーム全体で、セーブされるものです。プレイヤー、プレイ時間、ワールドの時刻、あなたの設定をまとめて持つ入れ物なので、セーブは1行で済みます。`newGame` で作ります。詳しい説明は、[ライブラリの考え方](../guide/00-concepts.md#gamestate-ゲーム全体)を見てください。

| メソッド | 内容 |
|---|---|
| `player` | プレイヤー |
| `playTimeSeconds`、`addPlayTime` | プレイ時間 |
| `gameSeconds`、`setGameSeconds` | ゲーム内の時計 |
| `setting`、`setSetting`、`clearSetting`、`settings` | あなたのデータ。テキストからテキストへ |

```cpp
state.setSetting("difficulty", "hard");
std::string difficulty = state.setting("difficulty", "normal");
```

## ゲームデータ

読み取り専用で、`data()` から来ます。

| 型 | 内容 |
|---|---|
| `SpeciesData` | タイプ、種族値、とくせい、レベルで覚えるわざ(`learnset`)、わざマシン/ひでんマシンのわざ(`machineMoves`)、進化、フォルム、遭遇、タマゴ |
| `MoveData` | タイプ、分類、威力、命中、PP、優先度、対象、効果 |
| `AbilityData` | 効果 |
| `ItemData` | 分類、価格、効果、持たせるどうぐ、つりざお、むしよけ |
| `Nature` | 上がるステータスと下がるステータス |
| `GrowthRate` | レベルごとの経験値 |
| `TypeChart` | タイプと相性 |
| `TrainerData` | 手持ち、バッグ、賞金、AI、セリフ、`obedienceLevel`(バッジを渡す人の場合) |
| `ShopData`、`QuestData` | 品ぞろえ。条件、目標、報酬 |
| `GameConfig`、`BattleConfig`、`WorldConfig`、`NewGameConfig` | 数値のルール |

効果は `std::variant` です。`std::get_if` で、わざが何をするかを調べられます。

```cpp
for (const MoveEffect& effect : game.data().move("ember").effects)
    if (const auto* status = std::get_if<InflictStatusEffect>(&effect))
        std::cout << statusId(status->status) << " " << status->chancePercent << "%\n";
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

```cpp
WorldView view = game.exploration().view(player);
for (int y = 0; y < view.height; ++y)
    for (int x = 0; x < view.width; ++x)
        std::cout << view.tiles[static_cast<std::size_t>(y * view.width + x)] << " ";
```

## バトル

| 型 | 内容 |
|---|---|
| `Battle` | 状態(読み取り専用): `turn`、`trainer(側)`、`active(側, 位置)`、`stage`、`weather`、`terrain`、`isTrapped`、`log`、`history` |
| `BattleAction` | `fight`、`switchTo`、`useItem`、`throwBall`、`run`。`.from(位置)` と `.at(側, 位置)` つき |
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
