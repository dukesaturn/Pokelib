# Resource provider

[Italiano](../../it/core/03-resources.md) · [English](../../en/core/03-resources.md) · [Index](../00-index.md)

`IResourceProvider` lit les fichiers de données par chemin relatif (`config/types.json`), indépendamment de l'endroit où ils sont stockés.

```cpp
class IResourceProvider {
    std::optional<std::string> read(std::string_view path) const;
    std::vector<std::string> list(std::string_view directory) const;
};
```

Trois implémentations :

- `core::createEmbeddedResourceProvider()` : les fichiers de `data/` compilés dans le binaire.
- `core::createDirectoryResourceProvider(path)` : fichiers sur disque. Refuse les chemins absolus et `..`.
- `core::createLayeredResourceProvider({a, b})` : demande d'abord à `a`, puis à `b`. `createGameContext` place le dossier d'override facultatif avant les données incorporées, si bien qu'un mod peut remplacer un fichier et hériter de tous les autres.

Le fournisseur incorporé est généré au moment du build : `cmake/embed_data.cmake` convertit chaque `data/**/*.json` en un tableau d'octets, détecté au configure suivant de CMake. Les données sont exposées sous forme de `std::span` de chemins `std::string_view` et de span d'octets, sans pointeurs raw.

Example : `examples/core/resource_provider_example.cpp`. Test : `tests/core/test_resource_provider.cpp`.
