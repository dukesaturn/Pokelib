# Python

[Italiano](../../../it/porting/python/01-python.md) · [English](../../../en/porting/python/01-python.md) · [Français](../../../fr/porting/python/01-python.md) · [Español](../../../es/porting/python/01-python.md) · [Deutsch](../../../de/porting/python/01-python.md) · [目次](../../00-index.md)

`porting/Python/` は、Pokélib の**公開 API のすべて**(`include/pokelib/`)を pybind11 で包んでいます。そのため、C++ とまったく同じルール、同じデータ、同じセーブファイルの上で、ゲームを Python で書けます。ガイドがライブラリについて述べていることは、Python でもすべて当てはまります。この章では、名前がどう変わるか、何が違うかだけを説明します。

| ページ | 内容 |
|---|---|
| **Python**(このページ) | ビルド、はじめてのプログラム、名前のルール、オブジェクトの所有、スレッド、エラー、型 |
| [Python のガイドとリファレンス](00-index.md) | C++ のガイドとリファレンスのすべてを Python 向けに書き直したもの。同じ章、同じ説明、Python のコード |
| [API: サービス](03-python-api-services.md) | すべてのサービスとすべてのメンバー。パッケージから生成 |
| [API: モデル](04-python-api-model.md) | `Pokemon`、`Player`、`Bag`、`GameState`、バトルのビュー、値の型 |
| [API: データ、値、enum](05-python-api-data.md) | 種族、わざ、どうぐ、マップ、設定、結果、enum、関数 |
| [サンプルとテスト](06-python-examples.md) | `porting/Python/examples/` のスクリプトと、パッケージの検証方法 |

## ビルド

ライブラリに必要なもの(GCC、CMake、Conan 2、Ninja)に加えて、開発用ヘッダーつきの Python が必要です。`uv` の Python か、システムの Python とその `-devel` パッケージです。Linux 上の Python 3.13 で確認しています。

```bash
cd porting/Python
uv venv -p 3.13 .venv
conan install . -s build_type=Release -s compiler.cppstd=23 --build=missing
cmake --preset conan-release -DPython_EXECUTABLE=$PWD/.venv/bin/python
cmake --build --preset conan-release
ctest --test-dir build/Release --output-on-failure
```

パッケージは `build/Release/python/pokelib` に作られます。その親フォルダを `PYTHONPATH` に追加してください。

```bash
export PYTHONPATH=$PWD/build/Release/python
.venv/bin/python examples/battle_engine_example.py
```

パッケージのフォルダには、`_native.*.so`(バインディング)、`__init__.py`(拡張するクラス)、`_native.pyi` と `py.typed`(型。[型](#型とオートコンプリート)を参照)があります。

## 小さなプログラム

```python
import pokelib


class SaishoNoWaza(pokelib.BattleController):
    def choose_action(self, battle):
        return pokelib.BattleAction.fight(0)

    def choose_switch(self, battle):
        return battle.first_able_index(0)


class Hyouji(pokelib.BattleObserver):
    def __init__(self, text):
        self.text = text

    def on_event(self, event):
        print(pokelib.describe_battle_event(event, self.text))


game = pokelib.create_game_context()
state = game.new_game("player", "レッド")
state.player.receive_pokemon(game.pokemon_factory.create("charmander", 8))

wild = game.pokemon_factory.create("pidgey", 5)
setup = pokelib.BattleSetup.against_wild(state.player, wild)
game.battle_engine.run(setup, SaishoNoWaza(), Hyouji(game.localization))

game.save_service.save(state, "seebu.json")
```

`create_game_context()` は、名前つきの引数だけを受け付けます。`data_override_directory`(あなたのコンテンツ。[第9章](../../guide/09-your-content.md)を参照)、`language`、`random_seed` です。

## 名前のルール

対応は機械的なので、C++ の章を読んで、表を見ずに Python の1行を書けます。

| C++ | Python |
|---|---|
| `createGameContext(options)` | `create_game_context(data_override_directory=..., language=..., random_seed=...)` |
| `game->pokemonFactory()` | `game.pokemon_factory`: すべてのサービスは読み取り専用のプロパティ |
| `takeDamage`、`maxHp()`、`isFainted()` | `take_damage`、`max_hp`、`is_fainted`: メソッドは `snake_case` で、引数のない getter は**プロパティ** |
| `setNickname(名前)` | `set_nickname(名前)`。オブジェクトによっては、書き込み可能なプロパティも(`player.location = location`) |
| `Status::BadPoison`、`Direction::Up` | `Status.BAD_POISON`、`Direction.UP`: enum のメンバーは `大文字_とアンダースコア` |
| `OptionalRef<const T>`、`std::optional<T>` | 値、または `None` |
| `std::vector<T>`、`std::map<K, V>` | `list`、`dict`(コピー) |
| `std::filesystem::path` | `str` または `pathlib.Path` |
| `raise(player, level)`(`raise` は Python の予約語) | `raise_level(player, level)` |
| `TimePeriod::from`、`to`(`from` は予約語) | `start_hour`、`end_hour` |
| `IBattleController`、`IBattleObserver`、`IBattleAI` | `BattleController`、`BattleObserver`、`BattleAI` を継承する |
| `IGameEvent`、`IDescriptiveEvent`、`IStatusEffect` | `GameEvent`、`DescriptiveEvent`、`StatusEffect` を継承する |
| `createAiController(game->battleAis().create(id))` | `game.battle_ais.create_controller(id)` |
| `BattleSetup::againstWild(p, w).withWeather(id)` | `BattleSetup.against_wild(p, w, weather=id)` |
| `EventPayload{subject, index, amount}` | `events.run` の引数 `subject=`、`index=`、`amount=`。`index` がなければ `None` |
| `DataError`、`SaveError`、`WorldError` | 同じ名前の例外。すべて `RuntimeError` から派生 |
| `std::out_of_range`、`std::invalid_argument` | `IndexError`、`ValueError` |

各サービスには、API の章に専用のセクションがあり、そのメンバーと、それぞれが包んでいる C++ のメソッド名が載っています。そのため、[リファレンス](../../reference/00-index.md)で調べられます。

## 公開されているもの

`IGameContext` のすべてのサービス: `data`、`localization`、`random`、`pokemon_factory`、`item_service`、`trainer_factory`、`battle_ais`、`battle_engine`、`battle_sessions`、`time_of_day`、`clock`、`defeat`、`pokemon_trade`、`breeding`、`evolutions`、`gifts`、`friendship`、`pokedex`、`obedience`、`status_effects`、`world`、`encounters`、`story`、`events`、`descriptive_events`、`interactions`、`exploration`、`quests`、`shops`、`center`、`trainer_encounters`、`save_service`、そして `new_game` と `save_slots`。

C++ が許すところでは、Python から振る舞いを**置き換えたり、追加したり**できます。ゲームイベント(`events.add`、`events.replace`)、descriptive イベント、バトルの controller と observer、対戦相手の AI(`battle_ais.add`)、状態異常の振る舞い(`status_effects.add`、`status_effects.replace`)です。イベントのオブザーバー(`events.add_observer`)も動きます。[Python でのバトルの章](guide/06-battles.md)を見てください。

公開されていないもの: `core/`(ライブラリの非公開の土台)と、C++ の実装クラス(`src/`)。サービスを丸ごと Python のオブジェクトに置き換えることはできません。それらを使うイベントや状態を置き換えてください。

## C++ との違い

- **コピー。** ポケモンを手持ち、PC、そだてやに渡すと、*コピー*が保存されます。あとで自分の変数を変えても、保存されたものは変わりません。
- **手持ちのスロットは生きたビュー。** `player.party[i]` は**スロット** `i` のビューです。手持ちを変更し、交換や削除のあとは、そのスロットにあるものを映します(空なら `IndexError`)。ポケモンを手元に残したければ `.copy()` を使います。
- **サービスから出てくるポケモンはコピー**: バトル、PC、そだてや、`encounters.roll`、`exploration.step` のもの。読むだけにしてください。変更が残るとは期待しないでください。1匹を保持したければ、プレイヤーに渡します。
- **`battle` のビューは期限切れになる。** controller や AI に渡される `battle` は、その呼び出しの間だけ有効です。あとで使うと `RuntimeError` になります。
- **リストと構造体はコピー。** プロパティが返すもの(`player.badges`、`map.trainers`、`player.location`)はコピーです。プレイヤーを変えるには、そのメソッドを使うか、プロパティに代入します(`player.location = location`)。
- **寿命は任せられる。** どのオブジェクトも、自分の元になったコンテキストを生かしておくので、`species = create_game_context().data.species("pikachu")` は安全です。
- **オーバーロード。** C++ に短いオーバーロードがあるところでは、Python では省略可能な引数になります。`onInteract(player)` と `onInteract(player, direction)` は `on_interact(player, direction=None)` になります。2つのオーバーロードが別のものを受け取るところでは、両方が残ります。`encounters.on_step(player, hour)` と `encounters.on_step(state)` です。

## エラー

C++ の例外は、同じ名前の Python の例外になります。`pokelib.DataError`、`pokelib.SaveError`、`pokelib.WorldError` で、すべて `RuntimeError` から派生します。`std::out_of_range` は `IndexError`、`std::invalid_argument` は `ValueError` です。

**あなたのコールバックの中**(controller、AI、イベント、オブザーバー、状態)で投げられた例外は、C++ のコードを突き抜けて、その処理を始めた行に届きます。`game.battle_engine.run(...)` は、あなたの `KeyError` を投げます。バトルセッションの場合は、独自のスレッドで動くので、代わりに `BattleFinished.error` で報告されます。

## スレッド

`game.battle_sessions` は、バトルごとに**バックグラウンドのスレッド**で動かします(C++ と同じです)。Python のパッケージは、エンジンが動いている間 GIL を解放し、あなたのコードを呼ぶたびに取り直します。したがって:

- あなたのコールバック(イベント、AI、オブザーバー)は、そのスレッドで動くことがあります。そこから、ほかの Python の状態に不用意に触れないでください。
- セッションの中にある `Player` は、バトルが終わるまで読んだり変更したりしないでください。バトルがそれを所有しています。
- セッションのオブジェクトを手放すと、決定を待たずにバトルが止まります。

`battle_engine.run` と `trainer_encounters.challenge` は、あなたのスレッドで同期的に動きます。ライブラリのほかの部分はシングルスレッドです。一度に1つのスレッドから呼んでください。

## 型とオートコンプリート

パッケージには `_native.pyi` と `py.typed` のマーカーが含まれているので、エディタと `mypy` はすべてのクラス、プロパティ、シグネチャを知っています。スタブは、コンパイル済みのモジュールから生成します。

```bash
python3 scripts/build_python_stubs.py
```

同じスタブが、このドキュメントの API ページ(`python3 scripts/build_python_api.py`)の元になっています。バインディングを変えたあとは両方を実行し、そのあと `python3 scripts/build_docs.py` で HTML を作り直してください。

スタブは `pybind11-stubgen` で生成します。パッケージの環境に一度だけインストールします。

```bash
uv pip install --python porting/Python/.venv/bin/python pybind11-stubgen
```

Windows ではインタープリタは `porting\Python\.venv\Scripts\python.exe` です。`uv pip install --python` と変数 `PYTHON` の両方に指定し、`python3` の代わりに `py` を使います。

## 制限

- Python のパッケージは、データが読み込めることを前提にします。`data_override_directory` がなければ、ライブラリの基本データ(ルール、ポケモン、わざ)だけで、マップもトレーナーもありません。サンプルは、最も豊富なテスト用ワールドである `tests/data` を使っています。
- サービスは丸ごとは置き換えられません。上に挙げたイベント、状態、AI、controller だけです。
- `Battle` オブジェクトは読み取り専用のスナップショットです。バトルを変更するのはエンジンだけです。
