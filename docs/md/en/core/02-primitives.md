# Generic primitives

[Italiano](../../it/core/02-primitives.md) · [Index](../00-index.md)

Header-only building blocks with no knowledge of Pokémon. The battle engine, the AI registry and the stat stages rely on them. Example: `examples/core/primitives_example.cpp`; test: `tests/core/test_primitives.cpp`.

## Registry

`Registry<Product, Args...>` holds named factories.

```cpp
Registry<Greeter> registry;
registry.add("en", [] {
    return std::make_unique<English>();
});
registry.has("en");
registry.ids();          // in alphabetical order
registry.create("en");   // std::unique_ptr<Greeter>, throws std::out_of_range if unknown
```

`add` with an id that already exists replaces it. `IBattleAIRegistry` is a `Registry` of battle AIs.

## TurnOrder

`TurnOrder<T>` sorts elements by a list of integer keys, from the highest, comparing the keys one after the other; elements with equal keys are shuffled with a random source passed as a callable.

```cpp
TurnOrder<Action> order;
order.add(action, {priority, speed});
auto ordered = order.resolve([&](int low, int high) {
    return random.nextInt(low, high);
});
```

`resolve` empties the order, so it can be reused.

## applyBounded

`applyBounded(value, delta, min, max)` changes `value` by `delta`, limited to the range, and returns a `BoundedChange` with `before`, `after` and `changed()`. The stat stages use it to tell "it went up" from "it cannot go up any further".
