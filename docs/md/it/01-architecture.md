# Architettura

[English version](../en/01-architecture.md)

Se stai scrivendo un gioco non ti serve questa pagina: parti dalla [guida](guide/01-first-steps.md). Questa pagina spiega come è costruita la libreria.

## Obiettivi

- **Guidata dai dati:** i contenuti di gioco sono JSON, non codice. Aggiungere una specie, una mossa o una traduzione non richiede di ricompilare se si usa la cartella di override.
- **Parti sostituibili:** ogni servizio è un'interfaccia astratta. L'implementazione predefinita si può cambiare (per esempio un altro generatore casuale o, più avanti, un'altra AI di battaglia).
- **Infrastruttura nascosta:** la libreria JSON (`nlohmann_json`), i provider di file e i dati incorporati sono interni. Un gioco scritto sopra Pokélib non li tocca mai.

## Due livelli: `core` e `pokelib`

Il codice è diviso in due livelli, ciascuno con il proprio target CMake.

| | `core` (`pokelib_core`) | `pokelib` (applicativo) |
|---|---|---|
| Scopo | infrastruttura tecnica | il gioco vero e proprio: Pokémon, strumenti, zaino, allenatori e battaglie |
| Chi lo usa | Pokélib internamente, più i propri test ed example | **tu**, per scrivere il gioco |
| Namespace | `pokelib::core` | `pokelib` |
| Header | `core/include/pokelib/core/` | `include/pokelib/` |
| Contiene | `IJsonService` (read and write), `IResourceProvider` (embedded, directory, a strati), i dati JSON incorporati, primitive generiche (`Registry`, `TurnOrder`, `applyBounded`) | `IGameContext`, `IDataRepository`, `ILocalizationService`, `IRandom`, `IPokemonFactory`, `IItemService`, `ITrainerFactory`, `IBattleEngine`, `IBattleAIRegistry`, `IWorldService`, `ITimeOfDayService`, `IClockService`, `IDefeatService`, `IEncounterService`, `IStoryService`, `IEventService`, `IDescriptiveEventService`, `IInteractionService`, `IQuestService`, `IShopService`, `ICenterService`, `ITrainerEncounterService`, `ISaveService`, `Pokemon`, `Bag`, `Trainer`, `Player`, `GameState`, `Npc`, `PcStorage`, `Pokedex` e il modello dei dati |

Regole:

- Un gioco collega solo `pokelib::pokelib` e include solo `pokelib/Services.hpp` (più gli header di interfacce e modello che restituisce). Gli header di `core` **non** sono nel suo include path e nessun header pubblico di Pokélib li nomina.
- `core` non dipende mai da `pokelib`. La dipendenza va in una sola direzione: `pokelib` → `core`.
- Se nel codice di gioco ti serve qualcosa di `core`, vuol dire che a Pokélib manca una funzione applicativa: aggiungila a Pokélib.

```mermaid
flowchart TD
    app["Il tuo gioco / UI"]

    subgraph pokelib["Pokélib (livello applicativo: ciò che usi)"]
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
        model["Pokemon, Bag, GameState, tipi di dato"]
    end

    subgraph core["core (infrastruttura interna: non usare né modificare)"]
        json["IJsonService"]
        res["IResourceProvider<br/>embedded, directory, a strati"]
        emb["Dati JSON incorporati"]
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

## Interfacce e implementazioni

Dentro ogni livello vale lo stesso schema:

- **`interfaces/`** (applicativo) e gli header `I*.hpp` di `core` contengono solo classi astratte e le piccole struct che si scambiano.
- **`src/impl/`** (applicativo) e `core/src/` contengono le classi concrete, nascoste a chi usa la libreria.
- **`model/`** contiene i tipi di dato (`SpeciesData`, `MoveData`, `ItemData`, `Nature`, `TypeChart`...) e le classi di dominio con comportamento vero: `Pokemon`, `Bag`, `Trainer` (con `Player` e `Npc`), `PcStorage` e `Pokedex`.

Le funzioni di assemblaggio interne all'applicazione (`createDataRepository`, `createPokemonFactory`...) stanno nell'header privato `src/impl/Components.hpp`. Pubblica è solo `createGameContext()`.

## Il contesto di gioco

`createGameContext()` è l'unico punto d'ingresso. Crea, in ordine:

1. il servizio JSON (core),
2. il provider di risorse (core): prima l'eventuale cartella di override, poi i dati embedded,
3. il repository dei dati, che carica e valida **tutto** il JSON all'avvio,
4. il servizio di localizzazione,
5. il generatore casuale,
6. la factory dei Pokémon,
7. il servizio degli strumenti,
8. la factory degli allenatori,
9. il registro delle IA di battaglia,
10. il motore di battaglia,
11. il servizio di salvataggio.

Se un file di dati manca o è incoerente, la creazione fallisce subito con un `DataError` che indica il file e il problema. Un gioco in esecuzione non incontra mai dati validi a metà. Il contesto espone solo servizi applicativi (`data()`, `localization()`, `random()`, `pokemonFactory()`, `itemService()`, `trainerFactory()`, `battleAis()`, `battleEngine()`, `saveService()`).

## Come entrano i dati nel programma

```mermaid
flowchart LR
    files["data/**/*.json"]
    embed["cmake/embed_data.cmake<br/>(in fase di build)"]
    bin["Byte incorporati in pokelib_core"]
    over["Cartella di override (facoltativa)"]
    layered["Layered IResourceProvider"]
    repo["IDataRepository<br/>parsing + validazione"]
    err["DataError"]
    ok["Oggetti tipizzati: specie, mosse, strumenti..."]

    files --> embed --> bin --> layered
    over -->|consultata per prima| layered
    layered --> repo
    repo -->|valido| ok
    repo -->|non valido| err
```

1. In fase di build `cmake/embed_data.cmake` converte ogni `data/**/*.json` in un array di byte compilato in `pokelib_core`. Un nuovo file JSON viene rilevato al successivo configure di CMake.
2. A runtime un `IResourceProvider` di core serve i file per percorso relativo (`config/types.json`). Esistono tre implementazioni: embedded, directory e a strati (vince il primo livello che ha il file).
3. `IDataRepository` legge quei file tramite `IJsonService`, li valida ed espone oggetti tipizzati.

Poiché il provider a strati consulta prima la cartella di override, una mod può sostituire un solo file ed ereditare tutti gli altri.

## Regole di design

- **Localizzazione:** l'applicazione non scrive mai testo visibile all'utente nel codice. Restituisce id (che la UI traduce) oppure, per l'uso degli strumenti, messaggi localizzati costruiti con `ILocalizationService`.
- **Determinismo:** tutta la casualità passa da `IRandom`. Con un seed fisso (`GameOptions::randomSeed`) l'intero core di gioco è riproducibile, ed è ciò su cui si basano i test.
- **Errori:** dati non validi sollevano `DataError`; accessi JSON non validi sollevano `core::JsonError`; argomenti non validi nel modello sollevano `std::invalid_argument` o `std::out_of_range`.
- **Niente puntatori raw:** i riferimenti non proprietari sono `T&` o `std::reference_wrapper`, quelli facoltativi `OptionalRef<T>`, il possesso è `std::unique_ptr` (vedi `prompts/09-no-raw-pointers.md`). L'unico `char**` rimasto è l'`argv` del `main` degli example.
- **Durata degli oggetti:** `Pokemon`, `Bag`, `Trainer`, `PcStorage` e `Pokedex` conservano un riferimento al repository dei dati, quindi l'`IGameContext` (o almeno il suo repository) deve vivere più a lungo di ogni `Pokemon`, `Bag`, `Trainer`, `PcStorage` e `Pokedex`.
