# Resource provider

[Italiano](../../it/core/03-resources.md) · [English](../../en/core/03-resources.md) · [Français](../../fr/core/03-resources.md) · [Español](../../es/core/03-resources.md) · [Deutsch](../../de/core/03-resources.md) · [日本語](../../ja/core/03-resources.md) · [简体中文](../../zh/core/03-resources.md)

`IResourceProvider` lê os arquivos de dados por caminho relativo (`config/types.json`), independentemente de onde eles estão guardados.

```cpp
class IResourceProvider {
    std::optional<std::string> read(std::string_view path) const;
    std::vector<std::string> list(std::string_view directory) const;
};
```

Três implementações:

- `core::createEmbeddedResourceProvider()`: os arquivos de `data/` compilados no binário.
- `core::createDirectoryResourceProvider(path)`: arquivos em disco. Rejeita caminhos absolutos e `..`.
- `core::createLayeredResourceProvider({a, b})`: pergunta primeiro a `a`, depois a `b`. `createGameContext` coloca a pasta de override opcional antes dos dados embutidos, assim um mod pode substituir um arquivo e herdar todos os outros.

O provedor embutido é gerado em tempo de build: `cmake/embed_data.cmake` converte cada `data/**/*.json` em um array de bytes, detectado no próximo configure do CMake. Os dados são expostos como `std::span` de caminhos `std::string_view` e de spans de bytes, sem ponteiros crus.

Exemplo: `examples/core/resource_provider_example.cpp`. Teste: `tests/core/test_resource_provider.cpp`.
