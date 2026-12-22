# core

[English version](../../en/core/00-index.md)

`core` è la fondamenta di basso livello sotto Pokélib: target `pokelib_core`, namespace `pokelib::core`, header in `core/include/pokelib/core/`. Non sa nulla dei Pokémon e non dipende mai da `pokelib`.

**Un gioco non lo usa.** Gli header di `core` non sono nel percorso di include di un gioco e nessun header pubblico di Pokélib li nomina. Se pensi di aver bisogno di qualcosa di `core` nel codice del gioco, a Pokélib manca una funzione di livello applicativo: aggiungila a `pokelib`. Questa sezione è per chi lavora sulla libreria stessa.

| Parte | Cosa fa | Pagina |
|---|---|---|
| `IJsonService`, `IJsonNode`, `JsonValue` | legge JSON in un albero tipizzato, scrive JSON da un albero di valori; nasconde `nlohmann_json` | [JSON](01-json.md) |
| `IResourceProvider` | legge i file di dati per percorso relativo da memoria, disco o strati | [Resource provider](03-resources.md) |
| `Registry`, `TurnOrder`, `applyBounded` | mattoni generici header-only usati dal motore di battaglia | [Primitive](02-primitives.md) |

## Regole

- Tutto si crea con le funzioni di fabbrica di `pokelib/core/CoreServices.hpp`.
- L'unico posto che include `nlohmann/json.hpp` è `core/src/NlohmannJsonService.cpp`.
- I dati incorporati (`data/**/*.json`) diventano byte a tempo di build con `cmake/embed_data.cmake` e vengono compilati in `pokelib_core`.
- Ogni parte ha un test in `tests/core/` e un example in `examples/core/`.
- Per ogni nuova classe decidi se è `core` (tecnica, senza conoscenza del gioco) o applicativa (concetto di gioco). Nel dubbio appartiene al livello applicativo.

Vedi l'[architettura](../01-architecture.md) per come `pokelib` usa `core`.
