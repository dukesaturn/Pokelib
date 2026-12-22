# Architecture

[Italiano](../it/01-architecture.md) · [Index](00-index.md)

If you are writing a game, you do not need this page: start with the [guide](guide/01-first-steps.md). This page explains how the library is built.

## Goals

- **Data-driven:** game content is JSON, not code. Adding a species, a move or a translation never needs a recompile if you use the override directory.
- **Replaceable parts:** every service is an abstract interface. The default implementation can be swapped (for example a different random generator, or later a different battle AI).
- **Hidden infrastructure:** the JSON library (`nlohmann_json`), the file providers and the embedded data are internal. A game written on top of Pokélib never touches them.

## Two layers: `core` and `pokelib`

The code is split in two layers, each its own CMake target.

| | `core` (`pokelib_core`) | `pokelib` (application) |
|---|---|---|
| Purpose | technical infrastructure | the game itself: Pokémon, items, bag, trainers and battles |
| Who uses it | Pokélib internally, plus its own tests and examples | **you**, to write the game |
| Namespace | `pokelib::core` | `pokelib` |
| Headers | `core/include/pokelib/core/` | `include/pokelib/` |
| Contains | `IJsonService` (read and write), `IResourceProvider` (embedded, directory, layered), the embedded JSON data, generic primitives (`Registry`, `TurnOrder`, `applyBounded`) | `IGameContext`, `IDataRepository`, `ILocalizationService`, `IRandom`, `IPokemonFactory`, `IItemService`, `ITrainerFactory`, `IBattleEngine`, `IBattleAIRegistry`, `IWorldService`, `ITimeOfDayService`, `IClockService`, `IDefeatService`, `IEncounterService`, `IStoryService`, `IEventService`, `IDescriptiveEventService`, `IInteractionService`, `IQuestService`, `IShopService`, `ICenterService`, `ITrainerEncounterService`, `ISaveService`, `Pokemon`, `Bag`, `Trainer`, `Player`, `GameState`, `Npc`, `PcStorage`, `Pokedex` and the data model |

Rules:

- A game links only `pokelib::pokelib` and includes only `pokelib/Services.hpp` (plus the interface and model headers it returns). The `core` headers are **not** on its include path and no public Pokélib header mentions them.
- `core` never depends on `pokelib`. The dependency goes one way: `pokelib` → `core`.
- If you find yourself needing something from `core` in game code, that is a sign Pokélib is missing an application-level feature: add it to Pokélib instead.

```mermaid
flowchart TD
    app["Your game / UI"]

    subgraph pokelib["Pokélib (application layer: what you use)"]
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
        model["Pokemon, Bag, Trainer, Player, GameState, Npc,<br/>PcStorage, Pokedex, data types"]
    end

    subgraph core["core (internal infrastructure: do not use or edit)"]
        json["IJsonService"]
        res["IResourceProvider<br/>embedded, directory, layered"]
        emb["Embedded JSON data"]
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

## Interfaces and implementations

Inside each layer the same pattern applies:

- **`interfaces/`** (application) and the `I*.hpp` headers of `core` contain only abstract classes and the small structs they exchange.
- **`src/impl/`** (application) and `core/src/` contain the concrete classes, hidden from users.
- **`model/`** holds the data types (`SpeciesData`, `MoveData`, `ItemData`, `Nature`, `TypeChart`...) and the domain classes with real behavior: `Pokemon`, `Bag`, `Trainer` (with `Player` and `Npc`), `PcStorage` and `Pokedex`.

The application's own wiring functions (`createDataRepository`, `createPokemonFactory`...) live in the private header `src/impl/Components.hpp`. Only `createGameContext()` is public.

## The game context

`createGameContext()` is the single entry point. It creates, in order:

1. the JSON service (core),
2. the resource provider (core): the optional override directory first, then the embedded data,
3. the data repository, which loads and validates **all** JSON at startup,
4. the localization service,
5. the random generator,
6. the Pokémon factory,
7. the item service,
8. the trainer factory,
9. the battle AI registry,
10. the battle engine,
11. the save service.

If any data file is missing or inconsistent, creation fails immediately with a `DataError` that names the file and the problem. A running game therefore never meets half-valid data. The context exposes only application services (`data()`, `localization()`, `random()`, `pokemonFactory()`, `itemService()`, `trainerFactory()`, `battleAis()`, `battleEngine()`, `saveService()`).

## How data gets into the program

```mermaid
flowchart LR
    files["data/**/*.json"]
    embed["cmake/embed_data.cmake<br/>(build time)"]
    bin["Embedded bytes in pokelib_core"]
    over["Override directory (optional)"]
    layered["Layered IResourceProvider"]
    repo["IDataRepository<br/>parse + validate"]
    err["DataError"]
    ok["Typed objects: species, moves, items..."]

    files --> embed --> bin --> layered
    over -->|checked first| layered
    layered --> repo
    repo -->|valid| ok
    repo -->|invalid| err
```

1. At build time `cmake/embed_data.cmake` converts every `data/**/*.json` into a byte array compiled into `pokelib_core`. Adding a new JSON file is picked up at the next CMake configure.
2. At runtime a core `IResourceProvider` serves files by relative path (`config/types.json`). Three implementations exist: embedded, directory, and layered (first layer that has the file wins).
3. `IDataRepository` reads those files through `IJsonService`, validates them, and exposes typed objects.

Because the layered provider consults the override directory first, a mod can replace one single file and inherit all the others.

## Design rules

- **Localization:** the application never hardcodes user-visible text. It either returns ids (the UI translates them) or, for item use, localized messages built through `ILocalizationService`.
- **Determinism:** all randomness goes through `IRandom`. With a fixed seed (`GameOptions::randomSeed`) the whole game core is reproducible, which is what the tests rely on.
- **Errors:** invalid data raises `DataError`; invalid JSON access raises `core::JsonError`; invalid arguments to the model raise `std::invalid_argument` or `std::out_of_range`.
- **No raw pointers:** non-owning references are `T&` or `std::reference_wrapper`, optional ones `OptionalRef<T>`, ownership is `std::unique_ptr` (see `prompts/09-no-raw-pointers.md`). The only `char**` left is the `argv` of the examples' `main`.
- **Lifetime:** `Pokemon`, `Bag`, `Trainer`, `PcStorage` and `Pokedex` keep a reference to the data repository, so the `IGameContext` (or at least its repository) must outlive every `Pokemon`, `Bag`, `Trainer`, `PcStorage` and `Pokedex`.
