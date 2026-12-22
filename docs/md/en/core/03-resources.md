# Resource provider

[Italiano](../../it/core/03-resources.md) · [Index](../00-index.md)

`IResourceProvider` reads data files by relative path (`config/types.json`), regardless of where they are stored.

```cpp
class IResourceProvider {
    std::optional<std::string> read(std::string_view path) const;
    std::vector<std::string> list(std::string_view directory) const;
};
```

Three implementations:

- `core::createEmbeddedResourceProvider()`: the files in `data/` compiled into the binary.
- `core::createDirectoryResourceProvider(path)`: files on disk. It rejects absolute paths and `..`.
- `core::createLayeredResourceProvider({a, b})`: asks `a` first, then `b`. `createGameContext` puts the optional override folder before the embedded data, so a mod can replace one file and inherit all the others.

The embedded provider is generated at build time: `cmake/embed_data.cmake` converts every `data/**/*.json` into a byte array, picked up at the next CMake configure. The data is exposed as a `std::span` of `std::string_view` paths and of byte spans, with no raw pointers.

Example: `examples/core/resource_provider_example.cpp`. Test: `tests/core/test_resource_provider.cpp`.
