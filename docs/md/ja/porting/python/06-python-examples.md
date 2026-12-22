# Python: サンプルとテスト

[Italiano](../../../it/porting/python/06-python-examples.md) · [English](../../../en/porting/python/06-python-examples.md) · [Français](../../../fr/porting/python/06-python-examples.md) · [Español](../../../es/porting/python/06-python-examples.md) · [Deutsch](../../../de/porting/python/06-python-examples.md) · [Python](01-python.md) · [目次](../../00-index.md)

## サンプル

`porting/Python/examples/` には、C++ ライブラリの `examples/` と対応して、**サービスごとに1つのスクリプト**があります。どれも単独で動き、していることを表示します。

```bash
export PYTHONPATH=$PWD/porting/Python/build/Release/python
porting/Python/.venv/bin/python porting/Python/examples/exploration_example.py
```

どれも、`example_world.create_game()` でサンプルのワールド(`tests/data`: マップ、トレーナー、ショップ、リーグ)を読み込みます。シードは固定なので、実行のたびに出力は同じです。

| スクリプト | サービス | 内容 |
|---|---|---|
| `data_repository_example.py` | `data` | タイプ、せいかく、成長曲線、種族、わざ。不正なデータ(フォルダを引数に渡す) |
| `random_example.py` | `random` | シードつきの生成器と、再現できる系列 |
| `localization_example.py` | `localization` | 言語、プレースホルダーつきのテキスト |
| `pokemon_factory_example.py` | `pokemon_factory` | 種族とレベル、`PokemonSpec`、保存された状態の復元 |
| `item_service_example.py` | `item_service`、`Bag` | バッグから使うキズぐすり、どくけし、進化の石、ふしぎなアメ |
| `trainer_factory_example.py` | `trainer_factory` | プレイヤーと、データからの NPC |
| `battle_engine_example.py` | `battle_engine` | controller と observer を使った、バトル全体 |
| `battle_mechanics_example.py` | `battle_engine` | へんしんと、controller から読むバトルの履歴 |
| `battle_session_example.py` | `battle_sessions` | バトルをフレームごとに問い合わせる |
| `status_effects_example.py` | `status_effects`、`events` | やけどの振る舞いを置き換える。イベントのオブザーバー |
| `save_service_example.py` | `save_service` | プレイヤーのセーブとロード、セーブの要約、壊れたファイル |
| `save_slots_example.py` | `save_slots` | 名前つきのスロット、一覧、削除 |
| `world_service_example.py` | `world` | 歩く、建物、フィールドのわざ、そらをとぶ |
| `time_of_day_example.py` | `time_of_day` | 1日の時間帯 |
| `clock_example.py` | `clock` | ゲーム内の時計を進める |
| `encounter_service_example.py` | `encounters` | 遭遇の表と抽選 |
| `encounter_modifiers_example.py` | `encounters` | 一歩ごとの遭遇。むしよけあり、なし。釣り |
| `shop_service_example.py` | `shops` | 買う、売る、エラーの結果 |
| `center_service_example.py` | `center` | 回復とPC |
| `story_service_example.py` | `story` | フラグと条件 |
| `quest_example.py` | `quests` | ミッションの開始、進行、完了 |
| `interaction_example.py` | `interactions` | 話す、どうぐを拾う |
| `trainer_encounter_example.py` | `trainer_encounters` | 見つかる、トレーナーに挑まれる |
| `event_service_example.py` | `events` | イベントを追加し、置き換え、発動する |
| `descriptive_event_example.py` | `descriptive_events` | 別のシーンを連結するシーン |
| `defeat_example.py` | `defeat` | プレイヤーが負けたときに起こること |
| `game_state_example.py` | `GameState` | プレイ時間、設定、ゲーム内の時計、保存された状態 |
| `trade_example.py` | `pokemon_trade` | 進化を伴う交換と、なつき度による進化 |
| `breeding_example.py` | `breeding` | そだてや、タマゴ、孵化 |
| `collection_example.py` | `Bag`、`item_service` | ステータスとPPのためのどうぐ、繰り返し使えるわざ、色違いのポケモン |
| `exploration_example.py` | `exploration` | ゲームループの呼び出し: step、view、confirm |
| `standard_rules_example.py` | `events`、`evolutions`、`obedience`、`center`、`pokedex` | 標準イベントを置き換え、観察する |

`console.py` には、バトルのサンプルが共有する controller と observer があります。`example_world.py` は、コンテキストを `tests/data` に向けるヘルパーです。

## テスト

```bash
ctest --test-dir porting/Python/build/Release --output-on-failure
```

これは、`porting/Python/tests/` で `python -m unittest discover` を実行します。

| ファイル | 検証すること |
|---|---|
| `test_bindings.py` | すべてのサンプルが動く、オブジェクトの寿命、手持ちのビュー、期限切れのバトルのビュー、例外を投げるコールバック、Python の AI、バトル中のフォルム、へんしんの状態 |
| `test_flow.py` | 値としての `Status`、独自の `StatusEffect`、イベントの内容とオブザーバー、探索、バトルセッション(組み込みのバトル、Python のバトル、失敗するバトル、放棄されたセッション)、プレゼント、進化、なつき度、ポケモン図鑑、言うことを聞く度合い、PC、ミッション、ショップ、セーブ、設定 |
| `test_docs.py` | [Python のガイドとリファレンス](00-index.md)のすべてのコードブロックが有効な Python であること。英語とイタリア語で |

バインディングを追加するときは、サンプル(新しいサービスには必ず1つあります)、テスト、API ページの行を追加してください(`python3 scripts/build_python_stubs.py` を実行し、次に `python3 scripts/build_python_api.py` を実行します)。
