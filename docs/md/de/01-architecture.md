# Architektur

[Italiano](../it/01-architecture.md) · [English](../en/01-architecture.md) · [Français](../fr/01-architecture.md) · [Español](../es/01-architecture.md) · [Index](00-index.md)

Wenn du ein Spiel schreibst, brauchst du diese Seite nicht: Beginne mit dem [Leitfaden](guide/01-first-steps.md). Diese Seite erklärt, wie die Bibliothek aufgebaut ist.

## Ziele

- **Datengetrieben:** Die Spielinhalte sind JSON, kein Code. Eine Art, eine Attacke oder eine Übersetzung hinzuzufügen erfordert kein Neukompilieren, wenn du den Override-Ordner benutzt.
- **Austauschbare Teile:** Jeder Service ist eine abstrakte Schnittstelle. Die Standardimplementierung lässt sich ersetzen (zum Beispiel durch einen anderen Zufallsgenerator oder, später, eine andere Kampf-KI).
- **Versteckte Infrastruktur:** Die JSON-Bibliothek (`nlohmann_json`), die Datei-Provider und die eingebetteten Daten sind intern. Ein Spiel auf Basis von Pokélib berührt sie nie.

## Zwei Ebenen: `core` und `pokelib`

Der Code ist in zwei Ebenen geteilt, jede mit ihrem eigenen CMake-Target.

| | `core` (`pokelib_core`) | `pokelib` (Anwendung) |
|---|---|---|
| Zweck | technische Infrastruktur | das eigentliche Spiel: Pokémon, Items, Beutel, Trainer und Kämpfe |
| Wer es benutzt | Pokélib intern, dazu die eigenen Tests und Beispiele | **du**, um das Spiel zu schreiben |
| Namespace | `pokelib::core` | `pokelib` |
| Header | `core/include/pokelib/core/` | `include/pokelib/` |
| Enthält | `IJsonService` (read and write), `IResourceProvider` (embedded, directory, geschichtet), die eingebetteten JSON-Daten, generische Primitive (`Registry`, `TurnOrder`, `applyBounded`) | `IGameContext`, `IDataRepository`, `ILocalizationService`, `IRandom`, `IPokemonFactory`, `IItemService`, `ITrainerFactory`, `IBattleEngine`, `IBattleAIRegistry`, `IWorldService`, `ITimeOfDayService`, `IClockService`, `IDefeatService`, `IEncounterService`, `IStoryService`, `IEventService`, `IDescriptiveEventService`, `IInteractionService`, `IQuestService`, `IShopService`, `ICenterService`, `ITrainerEncounterService`, `ISaveService`, `Pokemon`, `Bag`, `Trainer`, `Player`, `GameState`, `Npc`, `PcStorage`, `Pokedex` und das Datenmodell |

Regeln:

- Ein Spiel linkt nur `pokelib::pokelib` und inkludiert nur `pokelib/Services.hpp` (plus die Header der Schnittstellen und Modelle, die es zurückbekommt). Die Header von `core` liegen **nicht** in seinem Include-Pfad, und kein öffentlicher Header von Pokélib nennt sie.
- `core` hängt nie von `pokelib` ab. Die Abhängigkeit geht in nur eine Richtung: `pokelib` → `core`.
- Wenn du im Spielcode etwas aus `core` brauchst, heißt das, dass Pokélib eine Anwendungsfunktion fehlt: Füge sie zu Pokélib hinzu.

```mermaid
flowchart TD
    app["Dein Spiel / UI"]

    subgraph pokelib["Pokélib (Anwendungsebene: was du benutzt)"]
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
        model["Pokemon, Bag, GameState, Datentypen"]
    end

    subgraph core["core (interne Infrastruktur: nicht benutzen und nicht ändern)"]
        json["IJsonService"]
        res["IResourceProvider<br/>embedded, directory, geschichtet"]
        emb["Eingebettete JSON-Daten"]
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

## Schnittstellen und Implementierungen

Innerhalb jeder Ebene gilt dasselbe Schema:

- **`interfaces/`** (Anwendung) und die `I*.hpp`-Header von `core` enthalten nur abstrakte Klassen und die kleinen Structs, die sie austauschen.
- **`src/impl/`** (Anwendung) und `core/src/` enthalten die konkreten Klassen, vor den Nutzern der Bibliothek versteckt.
- **`model/`** enthält die Datentypen (`SpeciesData`, `MoveData`, `ItemData`, `Nature`, `TypeChart`...) und die Domänenklassen mit echtem Verhalten: `Pokemon`, `Bag`, `Trainer` (mit `Player` und `Npc`), `PcStorage` und `Pokedex`.

Die anwendungsinternen Assemblierungsfunktionen (`createDataRepository`, `createPokemonFactory`...) liegen im privaten Header `src/impl/Components.hpp`. Öffentlich ist nur `createGameContext()`.

## Der Spielkontext

`createGameContext()` ist der einzige Einstiegspunkt. Er erzeugt der Reihe nach:

1. den JSON-Service (core),
2. den Ressourcen-Provider (core): zuerst der etwaige Override-Ordner, dann die eingebetteten Daten,
3. das Daten-Repository, das beim Start **das gesamte** JSON lädt und validiert,
4. den Lokalisierungs-Service,
5. den Zufallsgenerator,
6. die Pokémon-Factory,
7. den Item-Service,
8. die Trainer-Factory,
9. das Register der Kampf-KIs,
10. die Kampf-Engine,
11. den Speicher-Service.

Fehlt eine Datendatei oder ist sie inkonsistent, schlägt die Erzeugung sofort mit einem `DataError` fehl, der Datei und Problem nennt. Ein laufendes Spiel stößt nie auf halb gültige Daten. Der Kontext stellt nur Anwendungs-Services bereit (`data()`, `localization()`, `random()`, `pokemonFactory()`, `itemService()`, `trainerFactory()`, `battleAis()`, `battleEngine()`, `saveService()`).

## Wie die Daten ins Programm gelangen

```mermaid
flowchart LR
    files["data/**/*.json"]
    embed["cmake/embed_data.cmake<br/>(beim Build)"]
    bin["In pokelib_core eingebettete Bytes"]
    over["Override-Ordner (optional)"]
    layered["Layered IResourceProvider"]
    repo["IDataRepository<br/>Parsing + Validierung"]
    err["DataError"]
    ok["Typisierte Objekte: Arten, Attacken, Items..."]

    files --> embed --> bin --> layered
    over -->|wird zuerst abgefragt| layered
    layered --> repo
    repo -->|gültig| ok
    repo -->|ungültig| err
```

1. Beim Build wandelt `cmake/embed_data.cmake` jede `data/**/*.json` in ein Byte-Array um, das in `pokelib_core` kompiliert wird. Eine neue JSON-Datei wird beim nächsten CMake-Configure erkannt.
2. Zur Laufzeit liefert ein `IResourceProvider` aus core die Dateien über den relativen Pfad (`config/types.json`). Es gibt drei Implementierungen: embedded, directory und geschichtet (es gewinnt die erste Ebene, die die Datei hat).
3. `IDataRepository` liest diese Dateien über `IJsonService`, validiert sie und stellt typisierte Objekte bereit.

Da der geschichtete Provider zuerst den Override-Ordner abfragt, kann eine Mod eine einzelne Datei ersetzen und alle anderen erben.

## Designregeln

- **Lokalisierung:** Die Anwendung schreibt nie für den Benutzer sichtbaren Text in den Code. Sie liefert Ids (die die UI übersetzt) oder, bei der Benutzung von Items, lokalisierte Meldungen, die mit `ILocalizationService` gebaut werden.
- **Determinismus:** Der gesamte Zufall läuft über `IRandom`. Mit einem festen Seed (`GameOptions::randomSeed`) ist der ganze Spielkern reproduzierbar, und genau darauf stützen sich die Tests.
- **Fehler:** Ungültige Daten lösen `DataError` aus; ungültige JSON-Zugriffe lösen `core::JsonError` aus; ungültige Argumente im Modell lösen `std::invalid_argument` oder `std::out_of_range` aus.
- **Keine rohen Zeiger:** Nicht besitzende Referenzen sind `T&` oder `std::reference_wrapper`, optionale sind `OptionalRef<T>`, Besitz ist `std::unique_ptr` (siehe `prompts/09-no-raw-pointers.md`). Das einzige verbliebene `char**` ist das `argv` des `main` der Beispiele.
- **Lebensdauer der Objekte:** `Pokemon`, `Bag`, `Trainer`, `PcStorage` und `Pokedex` halten eine Referenz auf das Daten-Repository, daher muss der `IGameContext` (oder zumindest sein Repository) länger leben als jedes `Pokemon`, `Bag`, `Trainer`, `PcStorage` und `Pokedex`.
