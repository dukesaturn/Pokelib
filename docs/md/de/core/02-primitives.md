# Generische Primitive

[Italiano](../../it/core/02-primitives.md) · [English](../../en/core/02-primitives.md) · [Français](../../fr/core/02-primitives.md) · [Español](../../es/core/02-primitives.md) · [Index](../00-index.md)

Header-only-Bausteine ohne jedes Wissen über Pokémon. Die Kampf-Engine, das KI-Register und die Statuswert-Stufen stützen sich auf sie. Beispiel: `examples/core/primitives_example.cpp`; Test: `tests/core/test_primitives.cpp`.

## Registry

`Registry<Product, Args...>` enthält benannte Factories.

```cpp
Registry<Greeter> registry;
registry.add("en", [] {
    return std::make_unique<English>();
});
registry.has("en");
registry.ids();          // in alphabetischer Reihenfolge
registry.create("en");   // std::unique_ptr<Greeter>, wirft std::out_of_range, wenn unbekannt
```

`add` mit einer bereits vorhandenen Id ersetzt den Eintrag. `IBattleAIRegistry` ist eine `Registry` von Kampf-KIs.

## TurnOrder

`TurnOrder<T>` sortiert die Elemente nach einer Liste ganzzahliger Schlüssel, vom höchsten an, wobei die Schlüssel nacheinander verglichen werden; Elemente mit gleichen Schlüsseln werden mit einer Zufallsquelle gemischt, die als Callable übergeben wird.

```cpp
TurnOrder<Action> order;
order.add(action, {priority, speed});
auto ordered = order.resolve([&](int low, int high) {
    return random.nextInt(low, high);
});
```

`resolve` leert die Reihenfolge, sie lässt sich also wiederverwenden.

## applyBounded

`applyBounded(value, delta, min, max)` ändert `value` um `delta`, begrenzt auf das Intervall, und gibt ein `BoundedChange` mit `before`, `after` und `changed()` zurück. Die Statuswert-Stufen benutzen es, um „ist gestiegen“ von „kann nicht weiter steigen“ zu unterscheiden.
