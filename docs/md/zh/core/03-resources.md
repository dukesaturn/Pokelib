# 资源提供者

[Italiano](../../it/core/03-resources.md) · [English](../../en/core/03-resources.md) · [Français](../../fr/core/03-resources.md) · [Español](../../es/core/03-resources.md) · [Deutsch](../../de/core/03-resources.md) · [日本語](../../ja/core/03-resources.md) · [目录](../00-index.md)

`IResourceProvider` 按相对路径（`config/types.json`）读取数据文件，而不管它们存放在哪里。

```cpp
class IResourceProvider {
    std::optional<std::string> read(std::string_view path) const;
    std::vector<std::string> list(std::string_view directory) const;
};
```

三种实现：

- `core::createEmbeddedResourceProvider()`：`data/` 中的文件，编译进二进制文件。
- `core::createDirectoryResourceProvider(path)`：磁盘上的文件。拒绝绝对路径和 `..`。
- `core::createLayeredResourceProvider({a, b})`：先问 `a`，再问 `b`。`createGameContext` 把可选的覆盖文件夹放在内嵌数据之前，所以一个 mod 可以替换一个文件，并继承其他所有文件。

内嵌的提供者在构建时生成：`cmake/embed_data.cmake` 把每个 `data/**/*.json` 转换成一个字节数组，在 CMake 下一次 configure 时被发现。数据以 `std::string_view` 路径的 `std::span` 和字节的 span 暴露出来，没有裸指针。

Example：`examples/core/resource_provider_example.cpp`。测试：`tests/core/test_resource_provider.cpp`。
