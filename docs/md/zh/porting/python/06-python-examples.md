# Python：示例和测试

[Italiano](../../../it/porting/python/06-python-examples.md) · [English](../../../en/porting/python/06-python-examples.md) · [Français](../../../fr/porting/python/06-python-examples.md) · [Español](../../../es/porting/python/06-python-examples.md) · [Deutsch](../../../de/porting/python/06-python-examples.md) · [日本語](../../../ja/porting/python/06-python-examples.md) · [Python](01-python.md) · [目录](../../00-index.md)

## 示例

`porting/Python/examples/` 里**每个服务都有一个脚本**，和 C++ 库的 `examples/` 平行。每个都能单独运行，并打印它做的事：

```bash
export PYTHONPATH=$PWD/porting/Python/build/Release/python
porting/Python/.venv/bin/python porting/Python/examples/exploration_example.py
```

它们全都用 `example_world.create_game()` 加载示例世界（`tests/data`：地图、训练家、一家商店、一个联盟），所以每次运行的输出都一样：种子是固定的。

| 脚本 | 服务 | 展示什么 |
|---|---|---|
| `data_repository_example.py` | `data` | 属性、性格、成长曲线、种类和招式；无效数据（把一个文件夹作为参数传入） |
| `random_example.py` | `random` | 带种子的生成器和可重复的序列 |
| `localization_example.py` | `localization` | 语言、带占位符的文本 |
| `pokemon_factory_example.py` | `pokemon_factory` | 种类和等级、`PokemonSpec`、恢复一个保存的状态 |
| `item_service_example.py` | `item_service`、`Bag` | 从背包使用伤药、解毒药、一块进化石和一颗神奇糖果 |
| `trainer_factory_example.py` | `trainer_factory` | 玩家和一个来自数据的 NPC |
| `battle_engine_example.py` | `battle_engine` | 带 controller 和 observer 的一整场战斗 |
| `battle_mechanics_example.py` | `battle_engine` | 变身，以及由 controller 读取的战斗历史 |
| `battle_session_example.py` | `battle_sessions` | 逐帧询问一场战斗 |
| `status_effects_example.py` | `status_effects`、`events` | 替换灼伤的行为；一个事件 observer |
| `save_service_example.py` | `save_service` | 保存和读取玩家、存档摘要、损坏的文件 |
| `save_slots_example.py` | `save_slots` | 带名字的存档位、清单、删除 |
| `world_service_example.py` | `world` | 行走、建筑、场地招式、飞行 |
| `time_of_day_example.py` | `time_of_day` | 一天中的时段 |
| `clock_example.py` | `clock` | 推进游戏时钟 |
| `encounter_service_example.py` | `encounters` | 遭遇表和掷骰 |
| `encounter_modifiers_example.py` | `encounters` | 每一步的遭遇，带和不带驱虫喷雾；钓鱼 |
| `shop_service_example.py` | `shops` | 购买、出售和错误结果 |
| `center_service_example.py` | `center` | 治疗和电脑 |
| `story_service_example.py` | `story` | 标记和条件 |
| `quest_example.py` | `quests` | 开始、推进和完成任务 |
| `interaction_example.py` | `interactions` | 对话和拾取物品 |
| `trainer_encounter_example.py` | `trainer_encounters` | 被发现并向训练家挑战 |
| `event_service_example.py` | `events` | 添加和替换事件、触发它们 |
| `descriptive_event_example.py` | `descriptive_events` | 一个串联另一个场景的场景 |
| `defeat_example.py` | `defeat` | 玩家输了会发生什么 |
| `game_state_example.py` | `GameState` | 游戏时间、设置、游戏时钟和一个保存的状态 |
| `trade_example.py` | `pokemon_trade` | 一次带进化的交换，以及因亲密度进化 |
| `breeding_example.py` | `breeding` | 培育屋、蛋、孵化 |
| `collection_example.py` | `Bag`、`item_service` | 针对能力值和 PP 的物品、可重复的招式、一只异色宝可梦 |
| `exploration_example.py` | `exploration` | 游戏循环的调用：step、view、confirm |
| `standard_rules_example.py` | `events`、`evolutions`、`obedience`、`center`、`pokedex` | 替换标准事件并观察它们 |

`console.py` 包含战斗示例共用的 controller 和 observer；`example_world.py` 是把上下文指向 `tests/data` 的辅助文件。

## 测试

```bash
ctest --test-dir porting/Python/build/Release --output-on-failure
```

在 `porting/Python/tests/` 上运行 `python -m unittest discover`：

| 文件 | 检查什么 |
|---|---|
| `test_bindings.py` | 每个示例都能运行、对象的生命周期、队伍视图、过期的战斗视图、抛出异常的 callback、一个 Python AI、战斗形态、变身状态 |
| `test_flow.py` | 作为值的 `Status`、一个自定义的 `StatusEffect`、事件内容和 observer、探索、战斗会话（内置战斗、Python 战斗、失败的战斗、被丢弃的会话）、赠送、进化、亲密度、图鉴、服从、电脑、任务、商店、存档、配置 |
| `test_docs.py` | [Python 指南和参考](00-index.md)里的每个代码块都是有效的 Python，英语版和意大利语版都是如此 |

当你添加一个绑定时，要添加示例（新服务总是有一个）、一个测试以及 API 页面里的那一行（先运行 `python3 scripts/build_python_stubs.py`，再运行 `python3 scripts/build_python_api.py`）。
