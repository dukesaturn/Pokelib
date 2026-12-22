# Arquitectura

[Italiano](../it/01-architecture.md) · [English](../en/01-architecture.md) · [Français](../fr/01-architecture.md) · [Índice](00-index.md)

Si estás escribiendo un juego no necesitas esta página: empieza por la [guía](guide/01-first-steps.md). Esta página explica cómo está construida la biblioteca.

## Objetivos

- **Guiada por datos:** los contenidos del juego son JSON, no código. Añadir una especie, un movimiento o una traducción no obliga a recompilar si se usa la carpeta de override.
- **Piezas sustituibles:** cada servicio es una interfaz abstracta. La implementación predeterminada se puede cambiar (por ejemplo otro generador aleatorio o, más adelante, otra IA de combate).
- **Infraestructura oculta:** la biblioteca JSON (`nlohmann_json`), los proveedores de archivos y los datos incrustados son internos. Un juego escrito sobre Pokélib nunca los toca.

## Dos niveles: `core` y `pokelib`

El código está dividido en dos niveles, cada uno con su propio target de CMake.

| | `core` (`pokelib_core`) | `pokelib` (aplicación) |
|---|---|---|
| Propósito | infraestructura técnica | el juego propiamente dicho: Pokémon, objetos, mochila, entrenadores y combates |
| Quién lo usa | Pokélib internamente, más sus propios tests y examples | **tú**, para escribir el juego |
| Namespace | `pokelib::core` | `pokelib` |
| Headers | `core/include/pokelib/core/` | `include/pokelib/` |
| Contiene | `IJsonService` (read and write), `IResourceProvider` (embedded, directory, por capas), los datos JSON incrustados, primitivas genéricas (`Registry`, `TurnOrder`, `applyBounded`) | `IGameContext`, `IDataRepository`, `ILocalizationService`, `IRandom`, `IPokemonFactory`, `IItemService`, `ITrainerFactory`, `IBattleEngine`, `IBattleAIRegistry`, `IWorldService`, `ITimeOfDayService`, `IClockService`, `IDefeatService`, `IEncounterService`, `IStoryService`, `IEventService`, `IDescriptiveEventService`, `IInteractionService`, `IQuestService`, `IShopService`, `ICenterService`, `ITrainerEncounterService`, `ISaveService`, `Pokemon`, `Bag`, `Trainer`, `Player`, `GameState`, `Npc`, `PcStorage`, `Pokedex` y el modelo de datos |

Reglas:

- Un juego enlaza solo `pokelib::pokelib` e incluye solo `pokelib/Services.hpp` (más los headers de interfaces y modelo que este devuelve). Los headers de `core` **no** están en su include path y ningún header público de Pokélib los nombra.
- `core` nunca depende de `pokelib`. La dependencia va en una sola dirección: `pokelib` → `core`.
- Si en el código del juego necesitas algo de `core`, significa que a Pokélib le falta una función de aplicación: añádela a Pokélib.

```mermaid
flowchart TD
    app["Tu juego / UI"]

    subgraph pokelib["Pokélib (nivel de aplicación: lo que usas)"]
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
        model["Pokemon, Bag, GameState, tipos de datos"]
    end

    subgraph core["core (infraestructura interna: no usar ni modificar)"]
        json["IJsonService"]
        res["IResourceProvider<br/>embedded, directory, por capas"]
        emb["Datos JSON incrustados"]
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

## Interfaces e implementaciones

Dentro de cada nivel vale el mismo esquema:

- **`interfaces/`** (aplicación) y los headers `I*.hpp` de `core` contienen solo clases abstractas y las pequeñas struct que se intercambian.
- **`src/impl/`** (aplicación) y `core/src/` contienen las clases concretas, ocultas para quien usa la biblioteca.
- **`model/`** contiene los tipos de datos (`SpeciesData`, `MoveData`, `ItemData`, `Nature`, `TypeChart`...) y las clases de dominio con comportamiento real: `Pokemon`, `Bag`, `Trainer` (con `Player` y `Npc`), `PcStorage` y `Pokedex`.

Las funciones de ensamblaje internas de la aplicación (`createDataRepository`, `createPokemonFactory`...) están en el header privado `src/impl/Components.hpp`. Lo único público es `createGameContext()`.

## El contexto de juego

`createGameContext()` es el único punto de entrada. Crea, por orden:

1. el servicio JSON (core),
2. el proveedor de recursos (core): primero la carpeta de override, si existe, y después los datos embedded,
3. el repositorio de datos, que carga y valida **todo** el JSON al arrancar,
4. el servicio de localización,
5. el generador aleatorio,
6. la factory de Pokémon,
7. el servicio de objetos,
8. la factory de entrenadores,
9. el registro de IA de combate,
10. el motor de combate,
11. el servicio de guardado.

Si falta un archivo de datos o es incoherente, la creación falla enseguida con un `DataError` que indica el archivo y el problema. Un juego en ejecución nunca se encuentra con datos válidos a medias. El contexto expone solo servicios de aplicación (`data()`, `localization()`, `random()`, `pokemonFactory()`, `itemService()`, `trainerFactory()`, `battleAis()`, `battleEngine()`, `saveService()`).

## Cómo entran los datos en el programa

```mermaid
flowchart LR
    files["data/**/*.json"]
    embed["cmake/embed_data.cmake<br/>(en la fase de build)"]
    bin["Bytes incrustados en pokelib_core"]
    over["Carpeta de override (opcional)"]
    layered["Layered IResourceProvider"]
    repo["IDataRepository<br/>parsing + validación"]
    err["DataError"]
    ok["Objetos tipados: especies, movimientos, objetos..."]

    files --> embed --> bin --> layered
    over -->|consultada primero| layered
    layered --> repo
    repo -->|válido| ok
    repo -->|no válido| err
```

1. En la fase de build, `cmake/embed_data.cmake` convierte cada `data/**/*.json` en un array de bytes compilado en `pokelib_core`. Un archivo JSON nuevo se detecta en el siguiente configure de CMake.
2. En tiempo de ejecución, un `IResourceProvider` de core sirve los archivos por ruta relativa (`config/types.json`). Existen tres implementaciones: embedded, directory y por capas (gana la primera capa que tiene el archivo).
3. `IDataRepository` lee esos archivos a través de `IJsonService`, los valida y expone objetos tipados.

Como el proveedor por capas consulta primero la carpeta de override, un mod puede sustituir un solo archivo y heredar todos los demás.

## Reglas de diseño

- **Localización:** la aplicación nunca escribe texto visible para el usuario en el código. Devuelve ids (que la UI traduce) o, para el uso de los objetos, mensajes localizados construidos con `ILocalizationService`.
- **Determinismo:** todo el azar pasa por `IRandom`. Con un seed fijo (`GameOptions::randomSeed`) todo el core del juego es reproducible, y en eso se basan los tests.
- **Errores:** los datos no válidos lanzan `DataError`; los accesos JSON no válidos lanzan `core::JsonError`; los argumentos no válidos en el modelo lanzan `std::invalid_argument` o `std::out_of_range`.
- **Sin punteros raw:** las referencias no propietarias son `T&` o `std::reference_wrapper`, las opcionales `OptionalRef<T>`, la propiedad es `std::unique_ptr` (ver `prompts/09-no-raw-pointers.md`). El único `char**` que queda es el `argv` del `main` de los examples.
- **Duración de los objetos:** `Pokemon`, `Bag`, `Trainer`, `PcStorage` y `Pokedex` conservan una referencia al repositorio de datos, así que el `IGameContext` (o al menos su repositorio) debe vivir más que cualquier `Pokemon`, `Bag`, `Trainer`, `PcStorage` y `Pokedex`.
