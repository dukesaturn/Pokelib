# Resource provider

[English version](../../en/core/03-resources.md)

`IResourceProvider` legge i file di dati per percorso relativo (`config/types.json`), indipendentemente da dove sono salvati.

```cpp
class IResourceProvider {
    std::optional<std::string> read(std::string_view path) const;
    std::vector<std::string> list(std::string_view directory) const;
};
```

Tre implementazioni:

- `core::createEmbeddedResourceProvider()`: i file di `data/` compilati nel binario.
- `core::createDirectoryResourceProvider(path)`: file su disco. Rifiuta percorsi assoluti e `..`.
- `core::createLayeredResourceProvider({a, b})`: chiede prima ad `a`, poi a `b`. `createGameContext` mette la cartella di override facoltativa prima dei dati incorporati, così una mod può sostituire un file ed ereditare tutti gli altri.

Il provider incorporato è generato a tempo di build: `cmake/embed_data.cmake` converte ogni `data/**/*.json` in un array di byte, rilevato al successivo configure di CMake. I dati sono esposti come `std::span` di percorsi `std::string_view` e di span di byte, senza puntatori raw.

Example: `examples/core/resource_provider_example.cpp`. Test: `tests/core/test_resource_provider.cpp`.
