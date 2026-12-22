# 架构

[Italiano](../it/01-architecture.md) · [English](../en/01-architecture.md) · [Français](../fr/01-architecture.md) · [Español](../es/01-architecture.md) · [Deutsch](../de/01-architecture.md) · [日本語](../ja/01-architecture.md) · [目录](00-index.md)

如果你在写游戏，就不需要这一页：请从[指南](guide/01-first-steps.md)开始。这一页讲的是库本身是怎么构建的。

## 目标

- **由数据驱动：** 游戏内容是 JSON，不是代码。如果使用覆盖文件夹，添加一个种类、一个招式或一份翻译都不需要重新编译。
- **可替换的部件：** 每个服务都是一个抽象接口。默认实现可以更换（例如换一个随机数生成器，或者以后换一个战斗 AI）。
- **隐藏的基础设施：** JSON 库（`nlohmann_json`）、文件提供者和内嵌数据都是内部的。建立在 Pokélib 之上的游戏永远不会碰到它们。

## 两个层级：`core` 和 `pokelib`

代码分为两个层级，各有自己的 CMake 目标。

| | `core`（`pokelib_core`） | `pokelib`（应用层） |
|---|---|---|
| 用途 | 技术基础设施 | 真正的游戏：宝可梦、道具、背包、训练家和战斗 |
| 谁使用 | Pokélib 内部，以及它自己的测试和 example | **你**，用来编写游戏 |
| 命名空间 | `pokelib::core` | `pokelib` |
| 头文件 | `core/include/pokelib/core/` | `include/pokelib/` |
| 包含 | `IJsonService`（读写）、`IResourceProvider`（内嵌、目录、分层）、内嵌的 JSON 数据、通用原语（`Registry`、`TurnOrder`、`applyBounded`） | `IGameContext`、`IDataRepository`、`ILocalizationService`、`IRandom`、`IPokemonFactory`、`IItemService`、`ITrainerFactory`、`IBattleEngine`、`IBattleAIRegistry`、`IWorldService`、`ITimeOfDayService`、`IClockService`、`IDefeatService`、`IEncounterService`、`IStoryService`、`IEventService`、`IDescriptiveEventService`、`IInteractionService`、`IQuestService`、`IShopService`、`ICenterService`、`ITrainerEncounterService`、`ISaveService`、`Pokemon`、`Bag`、`Trainer`、`Player`、`GameState`、`Npc`、`PcStorage`、`Pokedex` 和数据模型 |

规则：

- 游戏只链接 `pokelib::pokelib`，并且只包含 `pokelib/Services.hpp`（以及它所返回的接口和模型头文件）。`core` 的头文件**不**在游戏的 include 路径里，Pokélib 的任何公开头文件也不会提到它们。
- `core` 永远不依赖 `pokelib`。依赖只有一个方向：`pokelib` → `core`。
- 如果你在游戏代码里需要 `core` 中的某样东西，说明 Pokélib 缺少一个应用层功能：把它加到 Pokélib 里。

```mermaid
flowchart TD
    app["你的游戏 / UI"]

    subgraph pokelib["Pokélib（应用层：你使用的部分）"]
        ctx["IGameContext<br/>createGameContext()"]
        data["IDataRepository"]
        loc["ILocalizationService"]
        rnd["IRandom"]
        fac["IPokemonFactory"]
        item["IItemService"]
        trn["ITrainerFactory"]
        btl["IBattleEngine<br/>IBattleAIRegistry"]
        tod["ITimeOfDayService"]
        clk["IClockService"]
        dft["IDefeatService"]
        trd["IPokemonTradeService"]
        brd["IBreedingService"]
        slt["ISaveSlotService"]
        enc["IEncounterService"]
        sto["IStoryService"]
        evt["IEventService"]
        dev["IDescriptiveEventService"]
        itr["IInteractionService"]
        qst["IQuestService"]
        shp["IShopService"]
        ctr["ICenterService"]
        tre["ITrainerEncounterService"]
        wld["IWorldService"]
        sav["ISaveService"]
        model["Pokemon, Bag, GameState, 数据类型"]
    end

    subgraph core["core（内部基础设施：不要使用也不要修改）"]
        json["IJsonService"]
        res["IResourceProvider<br/>内嵌、目录、分层"]
        emb["内嵌的 JSON 数据"]
    end

    app --> ctx
    ctx --> data
    ctx --> loc
    ctx --> rnd
    ctx --> fac
    ctx --> item
    ctx --> trn
    ctx --> btl
    ctx --> tod
    tod --> data
    ctx --> clk
    clk --> tod
    ctx --> dft
    ctx --> trd
    ctx --> brd
    ctx --> slt
    dft --> data
    trd --> data
    brd --> data
    ctx --> enc
    ctx --> sto
    ctx --> evt
    evt --> sto
    ctx --> dev
    ctx --> itr
    ctx --> qst
    qst --> sto
    itr --> evt
    wld -.->|frozen| dev
    evt --> wld
    ctx --> shp
    ctx --> ctr
    ctx --> tre
    wld --> sto
    shp --> wld
    ctr --> wld
    tre --> wld
    tre --> sto
    tre --> btl
    enc --> tod
    enc --> wld
    enc --> fac
    ctx --> wld
    wld --> data
    ctx --> sav
    sav --> fac
    sav --> trn
    sav --> json
    btl --> item
    btl --> rnd
    btl --> data
    trn --> fac
    trn --> data
    fac --> data
    fac --> rnd
    item --> data
    item --> loc
    data --> json
    data --> res
    loc --> json
    loc --> res
    res --> emb
```

## 接口和实现

每个层级内部遵循同样的模式：

- **`interfaces/`**（应用层）和 `core` 的 `I*.hpp` 头文件只包含抽象类，以及它们之间交换的小型 struct。
- **`src/impl/`**（应用层）和 `core/src/` 包含具体的类，对使用库的人隐藏。
- **`model/`** 包含数据类型（`SpeciesData`、`MoveData`、`ItemData`、`Nature`、`TypeChart`……）和带有真正行为的领域类：`Pokemon`、`Bag`、`Trainer`（连同 `Player` 和 `Npc`）、`PcStorage` 和 `Pokedex`。

应用内部的组装函数（`createDataRepository`、`createPokemonFactory`……）位于私有头文件 `src/impl/Components.hpp` 中。公开的只有 `createGameContext()`。

## 游戏上下文

`createGameContext()` 是唯一的入口。它按顺序创建：

1. JSON 服务（core），
2. 资源提供者（core）：先是可能存在的覆盖文件夹，然后是内嵌数据，
3. 数据仓库，它在启动时加载并验证**所有**的 JSON，
4. 本地化服务，
5. 随机数生成器，
6. 宝可梦工厂，
7. 道具服务，
8. 训练家工厂，
9. 战斗 AI 注册表，
10. 战斗引擎，
11. 存档服务。

如果某个数据文件缺失或不一致，创建会立刻失败，并抛出一个 `DataError`，指明文件和问题所在。运行中的游戏永远不会遇到只有一半有效的数据。上下文只暴露应用层服务（`data()`、`localization()`、`random()`、`pokemonFactory()`、`itemService()`、`trainerFactory()`、`battleAis()`、`battleEngine()`、`saveService()`）。

## 数据如何进入程序

```mermaid
flowchart LR
    files["data/**/*.json"]
    embed["cmake/embed_data.cmake<br/>（构建时）"]
    bin["内嵌在 pokelib_core 中的字节"]
    over["覆盖文件夹（可选）"]
    layered["分层的 IResourceProvider"]
    repo["IDataRepository<br/>解析 + 验证"]
    err["DataError"]
    ok["有类型的对象：种类、招式、道具……"]

    files --> embed --> bin --> layered
    over -->|最先查询| layered
    layered --> repo
    repo -->|有效| ok
    repo -->|无效| err
```

1. 构建时，`cmake/embed_data.cmake` 把每个 `data/**/*.json` 转换成一个字节数组，编译进 `pokelib_core`。新的 JSON 文件会在 CMake 下一次 configure 时被发现。
2. 运行时，core 的一个 `IResourceProvider` 按相对路径（`config/types.json`）提供文件。共有三种实现：内嵌、目录和分层（第一个拥有该文件的层级生效）。
3. `IDataRepository` 通过 `IJsonService` 读取这些文件，验证它们，并暴露有类型的对象。

由于分层提供者先查询覆盖文件夹，一个 mod 可以只替换一个文件，并继承其他所有文件。

## 设计规则

- **本地化：** 应用从不在代码里写面向用户的文本。它返回 id（由 UI 翻译），或者，在使用道具时，返回用 `ILocalizationService` 构建的本地化消息。
- **确定性：** 所有随机性都经过 `IRandom`。使用固定的种子（`GameOptions::randomSeed`），整个游戏核心都可以复现，测试就是以此为基础的。
- **错误：** 无效的数据会抛出 `DataError`；无效的 JSON 访问会抛出 `core::JsonError`；模型中的无效参数会抛出 `std::invalid_argument` 或 `std::out_of_range`。
- **没有裸指针：** 非所有权的引用是 `T&` 或 `std::reference_wrapper`，可选的是 `OptionalRef<T>`，所有权是 `std::unique_ptr`（见 `prompts/09-no-raw-pointers.md`）。唯一剩下的 `char**` 是 example 里 `main` 的 `argv`。
- **对象的生命周期：** `Pokemon`、`Bag`、`Trainer`、`PcStorage` 和 `Pokedex` 都保存着对数据仓库的引用，因此 `IGameContext`（或者至少它的仓库）的寿命必须比每一个 `Pokemon`、`Bag`、`Trainer`、`PcStorage` 和 `Pokedex` 都长。
