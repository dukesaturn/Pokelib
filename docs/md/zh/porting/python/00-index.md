# Pokélib Python 文档

[Italiano](../../../it/porting/python/00-index.md) · [English](../../../en/porting/python/00-index.md) · [Français](../../../fr/porting/python/00-index.md) · [Español](../../../es/porting/python/00-index.md) · [Deutsch](../../../de/porting/python/00-index.md) · [日本語](../../../ja/porting/python/00-index.md)

Pokélib 是宝可梦游戏的规则引擎。它知道伤害怎么计算、宝可梦什么时候进化、走进草丛或者战斗失败会发生什么。**它不绘制任何东西，也不读取键盘**：那是你的游戏要做的事。

约定始终只有一条：

```mermaid
flowchart LR
    giocatore["玩家按下一个键"] --> gioco["你的游戏"]
    gioco -- "询问" --> lib["Pokélib"]
    lib -- "用数据回答" --> gioco
    gioco --> schermo["绘制、声音、菜单"]
```

## 指南

各章按一个游戏逐步成形的顺序排列。你可以从头读到尾，也可以直接跳到需要的那一章。

| # | 章节 | 想要……时阅读 |
|---|---|---|
| 0 | [库是怎么思考的](guide/00-concepts.md) | 弄清上下文、数据、模型、服务、事件和 `GameState` |
| 1 | [第一步](guide/01-first-steps.md) | 接入库，了解它怎么用 |
| 2 | [事件：游戏的规则](guide/02-events.md) | 不碰库就改变会发生的事 |
| 3 | [宝可梦](guide/03-pokemon.md) | 创建宝可梦，让它们成长、进化 |
| 4 | [训练家、电脑、图鉴、交换和蛋](guide/04-trainers.md) | 把宝可梦交给某个人 |
| 5 | [道具和背包](guide/05-items.md) | 伤药、球、招式机器、携带道具 |
| 6 | [战斗](guide/06-battles.md) | 让宝可梦战斗 |
| 7 | [文本、语言和随机性](guide/07-text-and-random.md) | 用正确的语言在屏幕上写字 |
| 8 | [保存和读取](guide/08-saving.md) | 不丢失进度 |
| 9 | [你自己的内容](guide/09-your-content.md) | 创造种类、招式、地图和其他一切 |
| 10 | [世界](guide/10-world.md) | 行走、走进房子、遇见野生宝可梦 |
| 11 | [人物、地点和故事](guide/11-places-and-people.md) | 商店、中心、训练家、任务、场景 |
| 12 | [游戏循环](guide/12-game-loop.md) | 把一切组合起来 |
| 13 | [数据编辑器](guide/13-data-editor.md) | 不写 JSON 也能创建内容 |

每一章都以**要点**开头：你需要的调用、会触发的事件，以及你可以改变的东西。如果赶时间，就读第 0、2、12 章。

## 参考

[参考](reference/00-index.md)列出了服务、模型和事件：它们做什么、你能用它们做什么，以及你可以替换什么。

## 「我想要……」

| 我想要…… | 前往 |
|---|---|
| 在发生某件事时作出反应 | [事件](guide/02-events.md) |
| 弄清为什么我的事件没有触发 | [清单](guide/02-events.md#为什么我的事件没有触发) |
| 让玩家选择初始宝可梦 | [事件](guide/11-places-and-people.md#事件) |
| 会给徽章的道馆馆主 | [地图上的训练家](guide/11-places-and-people.md#地图上的训练家) |
| 在某件事发生之前被挡住的道路 | [剧情标记](guide/11-places-and-people.md#剧情标记) |
| 双打战斗 | [每方多只宝可梦](guide/06-battles.md#双打及更多的战斗) |
| 在按帧运行的游戏里战斗 | [战斗会话](guide/06-battles.md#在按帧运行的游戏里战斗) |
| 不同的初始队伍 | [新游戏](guide/12-game-loop.md#新游戏) |
| 改变战败时发生的事 | [事件](guide/02-events.md#你的第一个事件) |
| 完全属于我自己的 AI | [AI](guide/06-battles.md#对手ai) |

## 其他

- [Python：构建、命名以及与 C++ 的区别](01-python.md)
- 由类型 stub 生成的完整 API 表格：[服务](03-python-api-services.md)、[模型](04-python-api-model.md)、[数据和枚举](05-python-api-data.md)
- [示例和测试](06-python-examples.md)
- C++ 版的同一套文档：[目录](../../00-index.md)
