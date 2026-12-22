# Arquitetura

[Italiano](../it/01-architecture.md) · [English](../en/01-architecture.md) · [Français](../fr/01-architecture.md) · [Español](../es/01-architecture.md) · [Deutsch](../de/01-architecture.md) · [日本語](../ja/01-architecture.md) · [简体中文](../zh/01-architecture.md)

Se você está escrevendo um jogo, não precisa desta página: comece pelo [guia](guide/01-first-steps.md). Esta página explica como a biblioteca é construída.

## Objetivos

- **Guiada por dados:** o conteúdo do jogo é JSON, não código. Adicionar uma espécie, um golpe ou uma tradução não exige recompilar se a pasta de override for usada.
- **Partes substituíveis:** cada serviço é uma interface abstrata. A implementação padrão pode ser trocada (por exemplo, outro gerador aleatório ou, mais adiante, outra IA de batalha).
- **Infraestrutura escondida:** a biblioteca JSON (`nlohmann_json`), os provedores de arquivos e os dados embutidos são internos. Um jogo escrito sobre o Pokélib nunca mexe neles.

## Dois níveis: `core` e `pokelib`

O código é dividido em dois níveis, cada um com o seu próprio target CMake.

| | `core` (`pokelib_core`) | `pokelib` (aplicação) |
|---|---|---|
| Objetivo | infraestrutura técnica | o jogo de verdade: Pokémon, itens, mochila, treinadores e batalhas |
| Quem usa | o Pokélib internamente, além dos próprios testes e exemplos | **você**, para escrever o jogo |
| Namespace | `pokelib::core` | `pokelib` |
| Headers | `core/include/pokelib/core/` | `include/pokelib/` |
| Contém | `IJsonService` (read and write), `IResourceProvider` (embedded, directory, em camadas), os dados JSON embutidos, primitivas genéricas (`Registry`, `TurnOrder`, `applyBounded`) | `IGameContext`, `IDataRepository`, `ILocalizationService`, `IRandom`, `IPokemonFactory`, `IItemService`, `ITrainerFactory`, `IBattleEngine`, `IBattleAIRegistry`, `IWorldService`, `ITimeOfDayService`, `IClockService`, `IDefeatService`, `IEncounterService`, `IStoryService`, `IEventService`, `IDescriptiveEventService`, `IInteractionService`, `IQuestService`, `IShopService`, `ICenterService`, `ITrainerEncounterService`, `ISaveService`, `Pokemon`, `Bag`, `Trainer`, `Player`, `GameState`, `Npc`, `PcStorage`, `Pokedex` e o modelo de dados |

Regras:

- Um jogo linka apenas `pokelib::pokelib` e inclui apenas `pokelib/Services.hpp` (além dos headers de interfaces e modelo que ele retorna). Os headers do `core` **não** estão no include path do jogo, e nenhum header público do Pokélib os menciona.
- O `core` nunca depende do `pokelib`. A dependência vai em uma só direção: `pokelib` → `core`.
- Se no código do jogo você precisa de algo do `core`, significa que falta ao Pokélib uma função de aplicação: adicione-a ao Pokélib.

```mermaid
flowchart TD
    app["O seu jogo / UI"]

    subgraph pokelib["Pokélib (nível de aplicação: o que você usa)"]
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
        model["Pokemon, Bag, GameState, tipos de dado"]
    end

    subgraph core["core (infraestrutura interna: não use nem modifique)"]
        json["IJsonService"]
        res["IResourceProvider<br/>embedded, directory, em camadas"]
        emb["Dados JSON embutidos"]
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

## Interfaces e implementações

Dentro de cada nível vale o mesmo esquema:

- **`interfaces/`** (aplicação) e os headers `I*.hpp` do `core` contêm apenas classes abstratas e as pequenas structs que elas trocam entre si.
- **`src/impl/`** (aplicação) e `core/src/` contêm as classes concretas, escondidas de quem usa a biblioteca.
- **`model/`** contém os tipos de dado (`SpeciesData`, `MoveData`, `ItemData`, `Nature`, `TypeChart`...) e as classes de domínio com comportamento de verdade: `Pokemon`, `Bag`, `Trainer` (com `Player` e `Npc`), `PcStorage` e `Pokedex`.

As funções de montagem internas à aplicação (`createDataRepository`, `createPokemonFactory`...) ficam no header privado `src/impl/Components.hpp`. Pública é apenas `createGameContext()`.

## O contexto de jogo

`createGameContext()` é o único ponto de entrada. Ele cria, nesta ordem:

1. o serviço JSON (core),
2. o provedor de recursos (core): primeiro a eventual pasta de override, depois os dados embutidos,
3. o repositório de dados, que carrega e valida **todo** o JSON na inicialização,
4. o serviço de localização,
5. o gerador aleatório,
6. a factory de Pokémon,
7. o serviço de itens,
8. a factory de treinadores,
9. o registro das IAs de batalha,
10. o motor de batalha,
11. o serviço de salvamento.

Se um arquivo de dados estiver faltando ou inconsistente, a criação falha imediatamente com um `DataError` que indica o arquivo e o problema. Um jogo em execução nunca encontra dados válidos pela metade. O contexto expõe apenas serviços de aplicação (`data()`, `localization()`, `random()`, `pokemonFactory()`, `itemService()`, `trainerFactory()`, `battleAis()`, `battleEngine()`, `saveService()`).

## Como os dados entram no programa

```mermaid
flowchart LR
    files["data/**/*.json"]
    embed["cmake/embed_data.cmake<br/>(na etapa de build)"]
    bin["Bytes embutidos em pokelib_core"]
    over["Pasta de override (opcional)"]
    layered["Layered IResourceProvider"]
    repo["IDataRepository<br/>parsing + validação"]
    err["DataError"]
    ok["Objetos tipados: espécies, golpes, itens..."]

    files --> embed --> bin --> layered
    over -->|consultada primeiro| layered
    layered --> repo
    repo -->|válido| ok
    repo -->|inválido| err
```

1. Na etapa de build, `cmake/embed_data.cmake` converte cada `data/**/*.json` em um array de bytes compilado em `pokelib_core`. Um novo arquivo JSON é detectado no próximo configure do CMake.
2. Em tempo de execução, um `IResourceProvider` do core serve os arquivos por caminho relativo (`config/types.json`). Existem três implementações: embedded, directory e em camadas (vence a primeira camada que tiver o arquivo).
3. O `IDataRepository` lê esses arquivos através do `IJsonService`, valida-os e expõe objetos tipados.

Como o provedor em camadas consulta primeiro a pasta de override, um mod pode substituir um único arquivo e herdar todos os outros.

## Regras de design

- **Localização:** a aplicação nunca escreve no código um texto visível ao usuário. Ela retorna ids (que a UI traduz) ou, no uso de itens, mensagens localizadas montadas com `ILocalizationService`.
- **Determinismo:** toda a aleatoriedade passa pelo `IRandom`. Com uma seed fixa (`GameOptions::randomSeed`), todo o núcleo do jogo é reproduzível, e é nisso que os testes se apoiam.
- **Erros:** dados inválidos lançam `DataError`; acessos JSON inválidos lançam `core::JsonError`; argumentos inválidos no modelo lançam `std::invalid_argument` ou `std::out_of_range`.
- **Nada de ponteiros crus:** as referências não proprietárias são `T&` ou `std::reference_wrapper`, as opcionais `OptionalRef<T>`, a posse é `std::unique_ptr` (veja `prompts/09-no-raw-pointers.md`). O único `char**` que sobrou é o `argv` do `main` dos exemplos.
- **Tempo de vida dos objetos:** `Pokemon`, `Bag`, `Trainer`, `PcStorage` e `Pokedex` guardam uma referência ao repositório de dados, portanto o `IGameContext` (ou pelo menos o seu repositório) precisa viver mais que qualquer `Pokemon`, `Bag`, `Trainer`, `PcStorage` e `Pokedex`.
