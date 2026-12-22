# 8. 保存和读取

[Italiano](../../it/guide/08-saving.md) · [English](../../en/guide/08-saving.md) · [Français](../../fr/guide/08-saving.md) · [Español](../../es/guide/08-saving.md) · [Deutsch](../../de/guide/08-saving.md) · [日本語](../../ja/guide/08-saving.md) · [目录](../00-index.md)

## 要点

| 我想要…… | 使用 |
|---|---|
| 保存 | `saveService().saveGame(state, file)` |
| 读取 | `saveService().loadState(file)` |
| 多个存档位 | `saveSlots("saves")->list()` |
| 你自己的数据 | `state.setSetting("jian", "zhi")` |

- **会触发的事件：** `game_saved`、`game_loaded`
- **你可以改变：** 用 `serialize` 改变写到哪里；格式不能改
- **全部细节：** [存档](../reference/01-context-data.md)

## 一行保存，一行读取

```cpp
game->saveService().save(state, "cundang.json");
pokelib::GameState jixu = game->saveService().loadState("cundang.json");
```

所有东西都会保存：队伍、电脑、背包、金钱、徽章、图鉴、培育屋、位置、被砍掉的灌木、剧情标记、任务、游戏时间、时钟和设置。NPC 不需要：它们由数据重建。**正在进行的战斗不会保存**：在它之前或之后保存。

写入是原子的：如果断电，旧文件依然完整。

如果你想对保存作出反应（一条消息、一个声音），使用 `saveGame`：它写同样的文件，并执行事件 `game_saved`。

```cpp
game->saveService().saveGame(state, "cundang.json");
```

`save` 和存档位不会执行这个事件。读取时总是会触发 `game_loaded`。

## 多个存档位

对于经典的「继续 / 新游戏」菜单：

```cpp
auto slot = game->saveSlots("cundang");
slot->save("yi", state);

for (const pokelib::SaveSlotInfo& info : slot->list()) {   // 从最新的开始
    if (!info.valid)
        continue;   // info.error 说明原因
    std::cout << info.slot << ": " << info.summary.playerName << "，徽章 "
              << info.summary.badges << '\n';
}

pokelib::GameState yijiazai = slot->load("yi");
slot->remove("yi");
```

`list()` 不会加载游戏：它只读取摘要（名字、金钱、徽章、队伍、已捕获数、时间、地图）。存档位的名字是 1 到 32 个字母、数字、`_` 或 `-`。

## 你自己的设置

`GameState` 有一个小字典，放你想记住的东西：

```cpp
state.setSetting("wenzi_sudu", "gao");
state.setting("wenzi_sudu", "putong");   // 如果不存在就是 "putong"
```

## 当出了问题

```cpp
try {
    auto youxi = game->saveService().loadState("cundang.json");
} catch (const pokelib::SaveError& cuowu) {
    std::cerr << cuowu.what() << '\n';   // 说明哪个字段有错
}
```

文件会被完整检查：一个被篡改的存档，或者包含已不存在内容的存档，会被拒绝，而不是加载一半。如果你在发布游戏之后从数据里**删掉**种类、招式或道具，要特别小心。

旧版本格式（1 到 5）的存档依然可以读取。

## 不用文件

对于云端或者有自己 API 的主机，请用字符串来处理：

```cpp
const std::string wenben = game->saveService().serialize(state);
auto jixu = game->saveService().deserializeState(wenben);
```

示例：`save_service_example`、`save_slots_example`、`game_state_example`。

继续：[9. 你自己的内容](09-your-content.md)
