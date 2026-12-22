# core

[Italiano](../../it/core/00-index.md) · [English](../../en/core/00-index.md) · [Français](../../fr/core/00-index.md) · [Español](../../es/core/00-index.md) · [Deutsch](../../de/core/00-index.md) · [日本語](../../ja/core/00-index.md) · [目录](../00-index.md)

`core` 是 Pokélib 之下的底层基础：目标 `pokelib_core`，命名空间 `pokelib::core`，头文件位于 `core/include/pokelib/core/`。它对宝可梦一无所知，也永远不依赖 `pokelib`。

**游戏不使用它。** `core` 的头文件不在游戏的 include 路径里，Pokélib 的任何公开头文件也不会提到它们。如果你觉得在游戏代码里需要 `core` 中的某样东西，那是 Pokélib 缺少一个应用层的功能：把它加到 `pokelib` 里。这一部分是写给在库本身上工作的人的。

| 部分 | 作用 | 页面 |
|---|---|---|
| `IJsonService`、`IJsonNode`、`JsonValue` | 把 JSON 读成有类型的树，把值的树写成 JSON；隐藏 `nlohmann_json` | [JSON](01-json.md) |
| `IResourceProvider` | 按相对路径从内存、磁盘或分层中读取数据文件 | [资源提供者](03-resources.md) |
| `Registry`、`TurnOrder`、`applyBounded` | 战斗引擎使用的、只有头文件的通用构件 | [原语](02-primitives.md) |

## 规则

- 一切都用 `pokelib/core/CoreServices.hpp` 里的工厂函数创建。
- 唯一包含 `nlohmann/json.hpp` 的地方是 `core/src/NlohmannJsonService.cpp`。
- 内嵌数据（`data/**/*.json`）在构建时由 `cmake/embed_data.cmake` 变成字节，并编译进 `pokelib_core`。
- 每个部分在 `tests/core/` 里都有一个测试，在 `examples/core/` 里都有一个 example。
- 对于每个新类，要判断它属于 `core`（技术性的，不了解游戏）还是应用层（游戏概念）。拿不准时，它属于应用层。

关于 `pokelib` 如何使用 `core`，见[架构](../01-architecture.md)。
