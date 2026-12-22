# Architecture

[Italiano](../it/01-architecture.md) · [English](../en/01-architecture.md) · [Index](00-index.md)

Si tu écris un jeu, tu n'as pas besoin de cette page : commence par le [guide](guide/01-first-steps.md). Cette page explique comment la bibliothèque est construite.

## Objectifs

- **Pilotée par les données :** les contenus du jeu sont du JSON, pas du code. Ajouter une espèce, une capacité ou une traduction ne demande pas de recompiler si on utilise le dossier d'override.
- **Pièces remplaçables :** chaque service est une interface abstraite. L'implémentation par défaut peut être changée (par exemple un autre générateur aléatoire ou, plus tard, une autre IA de combat).
- **Infrastructure cachée :** la bibliothèque JSON (`nlohmann_json`), les fournisseurs de fichiers et les données incorporées sont internes. Un jeu écrit au-dessus de Pokélib n'y touche jamais.

## Deux niveaux : `core` et `pokelib`

Le code est divisé en deux niveaux, chacun avec sa propre cible CMake.

| | `core` (`pokelib_core`) | `pokelib` (applicatif) |
|---|---|---|
| Rôle | infrastructure technique | le jeu proprement dit : Pokémon, objets, sac, dresseurs et combats |
| Qui l'utilise | Pokélib en interne, plus ses propres tests et examples | **toi**, pour écrire le jeu |
| Namespace | `pokelib::core` | `pokelib` |
| Header | `core/include/pokelib/core/` | `include/pokelib/` |
| Contient | `IJsonService` (read and write), `IResourceProvider` (embedded, directory, en couches), les données JSON incorporées, des primitives génériques (`Registry`, `TurnOrder`, `applyBounded`) | `IGameContext`, `IDataRepository`, `ILocalizationService`, `IRandom`, `IPokemonFactory`, `IItemService`, `ITrainerFactory`, `IBattleEngine`, `IBattleAIRegistry`, `IWorldService`, `ITimeOfDayService`, `IClockService`, `IDefeatService`, `IEncounterService`, `IStoryService`, `IEventService`, `IDescriptiveEventService`, `IInteractionService`, `IQuestService`, `IShopService`, `ICenterService`, `ITrainerEncounterService`, `ISaveService`, `Pokemon`, `Bag`, `Trainer`, `Player`, `GameState`, `Npc`, `PcStorage`, `Pokedex` et le modèle de données |

Règles :

- Un jeu ne lie que `pokelib::pokelib` et n'inclut que `pokelib/Services.hpp` (plus les header d'interfaces et de modèle qu'il renvoie). Les header de `core` ne sont **pas** dans son include path et aucun header public de Pokélib ne les nomme.
- `core` ne dépend jamais de `pokelib`. La dépendance va dans un seul sens : `pokelib` → `core`.
- Si, dans le code du jeu, tu as besoin de quelque chose de `core`, cela veut dire qu'il manque à Pokélib une fonction applicative : ajoute-la à Pokélib.

```mermaid
flowchart TD
    app["Ton jeu / UI"]

    subgraph pokelib["Pokélib (niveau applicatif : ce que tu utilises)"]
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
        model["Pokemon, Bag, GameState, types de données"]
    end

    subgraph core["core (infrastructure interne : ne pas utiliser ni modifier)"]
        json["IJsonService"]
        res["IResourceProvider<br/>embedded, directory, en couches"]
        emb["Données JSON incorporées"]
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

## Interfaces et implémentations

À l'intérieur de chaque niveau vaut le même schéma :

- **`interfaces/`** (applicatif) et les header `I*.hpp` de `core` ne contiennent que des classes abstraites et les petites struct qu'elles échangent.
- **`src/impl/`** (applicatif) et `core/src/` contiennent les classes concrètes, cachées à qui utilise la bibliothèque.
- **`model/`** contient les types de données (`SpeciesData`, `MoveData`, `ItemData`, `Nature`, `TypeChart`...) et les classes de domaine au vrai comportement : `Pokemon`, `Bag`, `Trainer` (avec `Player` et `Npc`), `PcStorage` et `Pokedex`.

Les fonctions d'assemblage internes à l'application (`createDataRepository`, `createPokemonFactory`...) se trouvent dans le header privé `src/impl/Components.hpp`. Seule `createGameContext()` est publique.

## Le contexte de jeu

`createGameContext()` est l'unique point d'entrée. Il crée, dans l'ordre :

1. le service JSON (core),
2. le fournisseur de ressources (core) : d'abord l'éventuel dossier d'override, puis les données embedded,
3. le dépôt de données, qui charge et valide **tout** le JSON au démarrage,
4. le service de localisation,
5. le générateur aléatoire,
6. la factory de Pokémon,
7. le service d'objets,
8. la factory de dresseurs,
9. le registre des IA de combat,
10. le moteur de combat,
11. le service de sauvegarde.

Si un fichier de données manque ou est incohérent, la création échoue tout de suite avec une `DataError` qui indique le fichier et le problème. Un jeu en cours d'exécution ne rencontre jamais de données à moitié valides. Le contexte n'expose que des services applicatifs (`data()`, `localization()`, `random()`, `pokemonFactory()`, `itemService()`, `trainerFactory()`, `battleAis()`, `battleEngine()`, `saveService()`).

## Comment les données entrent dans le programme

```mermaid
flowchart LR
    files["data/**/*.json"]
    embed["cmake/embed_data.cmake<br/>(au moment du build)"]
    bin["Octets incorporés dans pokelib_core"]
    over["Dossier d'override (facultatif)"]
    layered["Layered IResourceProvider"]
    repo["IDataRepository<br/>parsing + validation"]
    err["DataError"]
    ok["Objets typés : espèces, capacités, objets..."]

    files --> embed --> bin --> layered
    over -->|consulté en premier| layered
    layered --> repo
    repo -->|valide| ok
    repo -->|non valide| err
```

1. Au moment du build, `cmake/embed_data.cmake` convertit chaque `data/**/*.json` en un tableau d'octets compilé dans `pokelib_core`. Un nouveau fichier JSON est détecté au configure suivant de CMake.
2. À l'exécution, un `IResourceProvider` de core sert les fichiers par chemin relatif (`config/types.json`). Il existe trois implémentations : embedded, directory et en couches (la première couche qui possède le fichier l'emporte).
3. `IDataRepository` lit ces fichiers via `IJsonService`, les valide et expose des objets typés.

Comme le fournisseur en couches consulte d'abord le dossier d'override, un mod peut remplacer un seul fichier et hériter de tous les autres.

## Règles de conception

- **Localisation :** l'application n'écrit jamais de texte visible par l'utilisateur dans le code. Elle renvoie des ids (que l'UI traduit) ou, pour l'utilisation des objets, des messages localisés construits avec `ILocalizationService`.
- **Déterminisme :** tout le hasard passe par `IRandom`. Avec un seed fixe (`GameOptions::randomSeed`), tout le cœur du jeu est reproductible, et c'est sur cela que reposent les tests.
- **Erreurs :** des données non valides lèvent `DataError` ; des accès JSON non valides lèvent `core::JsonError` ; des arguments non valides dans le modèle lèvent `std::invalid_argument` ou `std::out_of_range`.
- **Pas de pointeurs raw :** les références non propriétaires sont `T&` ou `std::reference_wrapper`, les facultatives `OptionalRef<T>`, la possession est `std::unique_ptr` (voir `prompts/09-no-raw-pointers.md`). Le seul `char**` restant est l'`argv` du `main` des example.
- **Durée de vie des objets :** `Pokemon`, `Bag`, `Trainer`, `PcStorage` et `Pokedex` conservent une référence au dépôt de données, donc l'`IGameContext` (ou au moins son dépôt) doit vivre plus longtemps que chaque `Pokemon`, `Bag`, `Trainer`, `PcStorage` et `Pokedex`.
