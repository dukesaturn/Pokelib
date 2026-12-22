# リソースプロバイダ

[Italiano](../../it/core/03-resources.md) · [English](../../en/core/03-resources.md) · [Français](../../fr/core/03-resources.md) · [Español](../../es/core/03-resources.md) · [Deutsch](../../de/core/03-resources.md) · [目次](../00-index.md)

`IResourceProvider` は、データファイルを、どこに保存されているかに関係なく、相対パス(`config/types.json`)で読みます。

```cpp
class IResourceProvider {
    std::optional<std::string> read(std::string_view path) const;
    std::vector<std::string> list(std::string_view directory) const;
};
```

実装は3つあります。

- `core::createEmbeddedResourceProvider()`: バイナリにコンパイルされた `data/` のファイル。
- `core::createDirectoryResourceProvider(path)`: ディスク上のファイル。絶対パスと `..` は拒否します。
- `core::createLayeredResourceProvider({a, b})`: まず `a` に尋ね、次に `b` に尋ねます。`createGameContext` は、任意の上書き用フォルダを埋め込みデータの前に置くので、MOD は1つのファイルを置き換えて、ほかをすべて引き継げます。

埋め込みプロバイダは、ビルド時に生成されます。`cmake/embed_data.cmake` が、すべての `data/**/*.json` をバイト配列に変換し、次の CMake の configure で検出されます。データは、パスの `std::string_view` とバイトの span の `std::span` として公開され、生ポインタはありません。

サンプル: `examples/core/resource_provider_example.cpp`。テスト: `tests/core/test_resource_provider.cpp`。
