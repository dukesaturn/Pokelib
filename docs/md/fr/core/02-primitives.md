# Primitives génériques

[Italiano](../../it/core/02-primitives.md) · [English](../../en/core/02-primitives.md) · [Index](../00-index.md)

Briques header-only sans aucune connaissance des Pokémon. Le moteur de combat, le registre des IA et les paliers de statistiques s'appuient sur elles. Example : `examples/core/primitives_example.cpp` ; test : `tests/core/test_primitives.cpp`.

## Registry

`Registry<Product, Args...>` contient des fabriques nommées.

```cpp
Registry<Greeter> registry;
registry.add("en", [] {
    return std::make_unique<English>();
});
registry.has("en");
registry.ids();          // par ordre alphabétique
registry.create("en");   // std::unique_ptr<Greeter>, lève std::out_of_range si inconnu
```

`add` avec un id déjà présent le remplace. `IBattleAIRegistry` est un `Registry` d'IA de combat.

## TurnOrder

`TurnOrder<T>` trie les éléments selon une liste de clés entières, de la plus haute, en comparant les clés l'une après l'autre ; les éléments aux clés égales sont mélangés avec une source aléatoire passée sous forme de callable.

```cpp
TurnOrder<Action> order;
order.add(action, {priority, speed});
auto ordered = order.resolve([&](int low, int high) {
    return random.nextInt(low, high);
});
```

`resolve` vide l'ordre, on peut donc le réutiliser.

## applyBounded

`applyBounded(value, delta, min, max)` change `value` de `delta`, limité à l'intervalle, et renvoie un `BoundedChange` avec `before`, `after` et `changed()`. Les paliers de statistiques l'utilisent pour distinguer « a augmenté » de « ne peut pas monter davantage ».
