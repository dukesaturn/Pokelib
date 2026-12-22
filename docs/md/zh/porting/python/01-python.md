# Python

[Italiano](../../../it/porting/python/01-python.md) · [English](../../../en/porting/python/01-python.md) · [Français](../../../fr/porting/python/01-python.md) · [Español](../../../es/porting/python/01-python.md) · [Deutsch](../../../de/porting/python/01-python.md) · [日本語](../../../ja/porting/python/01-python.md) · [目录](../../00-index.md)

`porting/Python/` 用 pybind11 封装了 Pokélib 的**全部公开 API**（`include/pokelib/`），因此可以用 Python 在与 C++ 相同的规则、相同的数据和相同的存档文件之上编写游戏。指南里关于库的一切说法在 Python 里同样成立：本章只说明名字怎么变、什么地方不同。

| 页面 | 包含什么 |
|---|---|
| **Python**（本页） | 构建、第一个程序、命名规则、对象的归属、线程、错误、类型 |
| [Python 指南和参考](00-index.md) | 把 C++ 的全部指南和参考为 Python 重写：同样的章节、同样的说明、Python 代码 |
| [API：服务](03-python-api-services.md) | 每个服务和每个成员，从包中生成 |
| [API：模型](04-python-api-model.md) | `Pokemon`、`Player`、`Bag`、`GameState`、战斗视图和值类型 |
| [API：数据、值和枚举](05-python-api-data.md) | 种类、招式、物品、地图、配置、结果、枚举、函数 |
| [示例和测试](06-python-examples.md) | `porting/Python/examples/` 里的脚本，以及怎样检验这个包 |

## 构建

需要库所需要的东西（GCC、CMake、Conan 2、Ninja），再加上一个带开发头文件的 Python：`uv` 的 Python，或者系统自带的 Python 加上它的 `-devel` 软件包。在 Linux 上用 Python 3.13 试过。

```bash
cd porting/Python
uv venv -p 3.13 .venv
conan install . -s build_type=Release -s compiler.cppstd=23 --build=missing
cmake --preset conan-release -DPython_EXECUTABLE=$PWD/.venv/bin/python
cmake --build --preset conan-release
ctest --test-dir build/Release --output-on-failure
```

包会生成在 `build/Release/python/pokelib`。把它的上级文件夹加到 `PYTHONPATH`：

```bash
export PYTHONPATH=$PWD/build/Release/python
.venv/bin/python examples/battle_engine_example.py
```

包文件夹里有 `_native.*.so`（绑定）、`__init__.py`（用来继承的类）、`_native.pyi` 和 `py.typed`（类型，见[类型和自动补全](#类型和自动补全)）。

## 一个小程序

```python
import pokelib


class FirstMove(pokelib.BattleController):
    def choose_action(self, battle):
        return pokelib.BattleAction.fight(0)

    def choose_switch(self, battle):
        return battle.first_able_index(0)


class Printer(pokelib.BattleObserver):
    def __init__(self, text):
        self.text = text

    def on_event(self, event):
        print(pokelib.describe_battle_event(event, self.text))


game = pokelib.create_game_context()
state = game.new_game("player", "Red")
state.player.receive_pokemon(game.pokemon_factory.create("charmander", 8))

wild = game.pokemon_factory.create("pidgey", 5)
setup = pokelib.BattleSetup.against_wild(state.player, wild)
game.battle_engine.run(setup, FirstMove(), Printer(game.localization))

game.save_service.save(state, "save.json")
```

`create_game_context()` 只接受带名字的参数：`data_override_directory`（你的内容，见[第 9 章](../../guide/09-your-content.md)）、`language` 和 `random_seed`。

## 命名规则

对应关系是机械的，所以你可以读一章 C++，然后不查任何表就写出那一行 Python。

| C++ | Python |
|---|---|
| `createGameContext(options)` | `create_game_context(data_override_directory=..., language=..., random_seed=...)` |
| `game->pokemonFactory()` | `game.pokemon_factory`：每个服务都是一个只读属性 |
| `takeDamage`、`maxHp()`、`isFainted()` | `take_damage`、`max_hp`、`is_fainted`：方法用 `snake_case`，没有参数的 getter 是**属性** |
| `setNickname(mingzi)` | `set_nickname(mingzi)`；某些对象上还有可写属性（`player.location = location`） |
| `Status::BadPoison`、`Direction::Up` | `Status.BAD_POISON`、`Direction.UP`：枚举成员用 `大写加下划线` |
| `OptionalRef<const T>`、`std::optional<T>` | 那个值，或者 `None` |
| `std::vector<T>`、`std::map<K, V>` | `list`、`dict`（副本） |
| `std::filesystem::path` | `str` 或 `pathlib.Path` |
| `raise(player, level)`（`raise` 是 Python 的保留字） | `raise_level(player, level)` |
| `TimePeriod::from`、`to`（`from` 是保留字） | `start_hour`、`end_hour` |
| `IBattleController`、`IBattleObserver`、`IBattleAI` | 继承 `BattleController`、`BattleObserver`、`BattleAI` |
| `IGameEvent`、`IDescriptiveEvent`、`IStatusEffect` | 继承 `GameEvent`、`DescriptiveEvent`、`StatusEffect` |
| `createAiController(game->battleAis().create(id))` | `game.battle_ais.create_controller(id)` |
| `BattleSetup::againstWild(p, w).withWeather(id)` | `BattleSetup.against_wild(p, w, weather=id)` |
| `EventPayload{subject, index, amount}` | `events.run` 的参数 `subject=`、`index=`、`amount=`；缺少时 `index` 为 `None` |
| `DataError`、`SaveError`、`WorldError` | 同名异常，全部派生自 `RuntimeError` |
| `std::out_of_range`、`std::invalid_argument` | `IndexError`、`ValueError` |

每个服务在 API 章节里都有自己的小节，列出它的成员以及每个成员封装的 C++ 方法名，这样就可以在[参考](../../reference/00-index.md)里查找。

## 暴露了什么

`IGameContext` 的所有服务：`data`、`localization`、`random`、`pokemon_factory`、`item_service`、`trainer_factory`、`battle_ais`、`battle_engine`、`battle_sessions`、`time_of_day`、`clock`、`defeat`、`pokemon_trade`、`breeding`、`evolutions`、`gifts`、`friendship`、`pokedex`、`obedience`、`status_effects`、`world`、`encounters`、`story`、`events`、`descriptive_events`、`interactions`、`exploration`、`quests`、`shops`、`center`、`trainer_encounters`、`save_service`，再加上 `new_game` 和 `save_slots`。

凡是 C++ 允许的地方，你都可以从 Python **替换或添加**行为：游戏事件（`events.add`、`events.replace`）、描述性事件、战斗的 controller 和 observer、对手 AI（`battle_ais.add`），以及状态行为（`status_effects.add`、`status_effects.replace`）。事件的 observer 也可以用（`events.add_observer`）。见 [Python 版战斗章节](guide/06-battles.md)。

没有暴露的：`core/`（库的私有基础）和 C++ 的实现类（`src/`）。服务不能整个换成一个 Python 对象；请替换使用它们的事件和状态。

## 和 C++ 有什么不同

- **副本。** 把一只宝可梦交给队伍、电脑或培育屋，保存的是它的一个*副本*。之后改你的变量，不会改变保存的那个。
- **队伍格子是活的视图。** `player.party[i]` 是**格子** `i` 的视图：它修改队伍，在交换或移除之后，显示该格子里现在的内容（如果为空则 `IndexError`）。要留住一只宝可梦，请用 `.copy()`。
- **从服务里出来的宝可梦是副本**：战斗、电脑、培育屋、`encounters.roll`、`exploration.step` 里的那些。读取它们；不要指望修改会保留。要留下一只，就把它交给玩家。
- **`battle` 视图会过期。** 传给 controller 或 AI 的 `battle` 只在那次调用期间有效。之后再使用会抛出 `RuntimeError`。
- **列表和结构体是副本。** 属性返回的东西（`player.badges`、`map.trainers`、`player.location`）是一个副本：用玩家的方法修改玩家，或者给属性赋值（`player.location = location`）。
- **生命周期替你管理。** 每个对象都让它来自的上下文保持存活，所以 `species = create_game_context().data.species("pikachu")` 是安全的。
- **重载。** C++ 有较短重载的地方，Python 有一个可选参数：`onInteract(player)` 和 `onInteract(player, direction)` 变成 `on_interact(player, direction=None)`。当两个重载接收不同东西时，两个都保留：`encounters.on_step(player, hour)` 和 `encounters.on_step(state)`。

## 错误

C++ 异常会变成同名的 Python 异常：`pokelib.DataError`、`pokelib.SaveError`、`pokelib.WorldError`，全部派生自 `RuntimeError`。`std::out_of_range` 是 `IndexError`，`std::invalid_argument` 是 `ValueError`。

**在你的某个 callback 里面**抛出的异常（controller、AI、事件、observer、状态）会穿过 C++ 代码，到达启动这项工作的那一行：`game.battle_engine.run(...)` 会抛出你的 `KeyError`。战斗会话则把它放在 `BattleFinished.error` 里返回，因为会话运行在自己的线程上。

## 线程

`game.battle_sessions` 让每场战斗运行在**后台线程**上（和 C++ 一样）。Python 包在引擎工作时释放 GIL，每次调用你的代码时重新获取它，所以：

- 你的 callback（事件、AI、observer）可能运行在那个线程上：在那里碰其他 Python 状态时要小心；
- 会话结束之前，不要读取或修改会话里的 `Player`：战斗拥有它；
- 丢弃会话对象会停止战斗，而不再等待决定。

`battle_engine.run` 和 `trainer_encounters.challenge` 在你的线程上同步运行。库的其余部分都是单线程的：同一时间只从一个线程调用它。

## 类型和自动补全

包里带有 `_native.pyi` 和一个 `py.typed` 标记，所以编辑器和 `mypy` 认识每个类、属性和签名。stub 由编译好的模块生成：

```bash
python3 scripts/build_python_stubs.py
```

同一个 stub 也为本文档的 API 页面提供内容（`python3 scripts/build_python_api.py`）。修改绑定之后两个都运行，然后用 `python3 scripts/build_docs.py` 重新生成 HTML。

类型存根由 `pybind11-stubgen` 生成，需要在包的环境中安装一次：

```bash
uv pip install --python porting/Python/.venv/bin/python pybind11-stubgen
```

在 Windows 上，解释器是 `porting\Python\.venv\Scripts\python.exe`：把它同时传给 `uv pip install --python` 和变量 `PYTHON`，并用 `py` 代替 `python3`。

## 限制

- Python 包需要能加载到数据：没有 `data_override_directory` 时，你只有库的基础数据（规则、宝可梦、招式），没有任何地图和训练家。示例使用内容更丰富的试验世界 `tests/data`。
- 服务不能整体替换，只能替换上面列出的事件、状态、AI 和 controller。
- `Battle` 对象是一个只读快照；只有引擎会修改战斗。
