# Resource provider

[Italiano](../../it/core/03-resources.md) · [English](../../en/core/03-resources.md) · [Français](../../fr/core/03-resources.md) · [Índice](../00-index.md)

`IResourceProvider` lee los archivos de datos por ruta relativa (`config/types.json`), con independencia de dónde estén guardados.

```cpp
class IResourceProvider {
    std::optional<std::string> read(std::string_view path) const;
    std::vector<std::string> list(std::string_view directory) const;
};
```

Tres implementaciones:

- `core::createEmbeddedResourceProvider()`: los archivos de `data/` compilados en el binario.
- `core::createDirectoryResourceProvider(path)`: archivos en disco. Rechaza rutas absolutas y `..`.
- `core::createLayeredResourceProvider({a, b})`: pregunta primero a `a`, después a `b`. `createGameContext` pone la carpeta de override opcional antes de los datos incrustados, así que un mod puede sustituir un archivo y heredar todos los demás.

El proveedor incrustado se genera en tiempo de build: `cmake/embed_data.cmake` convierte cada `data/**/*.json` en un array de bytes, detectado en el siguiente configure de CMake. Los datos se exponen como `std::span` de rutas `std::string_view` y de spans de bytes, sin punteros raw.

Example: `examples/core/resource_provider_example.cpp`. Test: `tests/core/test_resource_provider.cpp`.
