# Resource Provider

[Italiano](../../it/core/03-resources.md) · [English](../../en/core/03-resources.md) · [Français](../../fr/core/03-resources.md) · [Español](../../es/core/03-resources.md) · [Index](../00-index.md)

`IResourceProvider` liest Datendateien über den relativen Pfad (`config/types.json`), unabhängig davon, wo sie gespeichert sind.

```cpp
class IResourceProvider {
    std::optional<std::string> read(std::string_view path) const;
    std::vector<std::string> list(std::string_view directory) const;
};
```

Drei Implementierungen:

- `core::createEmbeddedResourceProvider()`: die Dateien aus `data/`, in die Binärdatei kompiliert.
- `core::createDirectoryResourceProvider(path)`: Dateien auf der Festplatte. Lehnt absolute Pfade und `..` ab.
- `core::createLayeredResourceProvider({a, b})`: fragt zuerst `a`, dann `b`. `createGameContext` setzt den optionalen Override-Ordner vor die eingebetteten Daten, sodass eine Mod eine Datei ersetzen und alle anderen erben kann.

Der eingebettete Provider wird beim Build erzeugt: `cmake/embed_data.cmake` wandelt jede `data/**/*.json` in ein Byte-Array um, das beim nächsten CMake-Configure erkannt wird. Die Daten werden als `std::span` von `std::string_view`-Pfaden und von Byte-Spans bereitgestellt, ohne rohe Zeiger.

Beispiel: `examples/core/resource_provider_example.cpp`. Test: `tests/core/test_resource_provider.cpp`.
