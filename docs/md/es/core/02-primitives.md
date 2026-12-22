# Primitivas genéricas

[Italiano](../../it/core/02-primitives.md) · [English](../../en/core/02-primitives.md) · [Français](../../fr/core/02-primitives.md) · [Índice](../00-index.md)

Bloques header-only sin ningún conocimiento de los Pokémon. El motor de combate, el registro de IA y las etapas de las estadísticas se apoyan en ellos. Example: `examples/core/primitives_example.cpp`; test: `tests/core/test_primitives.cpp`.

## Registry

`Registry<Product, Args...>` contiene fábricas con nombre.

```cpp
Registry<Greeter> registry;
registry.add("en", [] {
    return std::make_unique<English>();
});
registry.has("en");
registry.ids();          // por orden alfabético
registry.create("en");   // std::unique_ptr<Greeter>, lanza std::out_of_range si es desconocido
```

`add` con un id ya presente lo sustituye. `IBattleAIRegistry` es un `Registry` de IA de combate.

## TurnOrder

`TurnOrder<T>` ordena los elementos según una lista de claves enteras, de la más alta a la más baja, comparando las claves una tras otra; los elementos con claves iguales se mezclan con una fuente aleatoria pasada como callable.

```cpp
TurnOrder<Action> order;
order.add(action, {priority, speed});
auto ordered = order.resolve([&](int low, int high) {
    return random.nextInt(low, high);
});
```

`resolve` vacía el orden, así que se puede reutilizar.

## applyBounded

`applyBounded(value, delta, min, max)` cambia `value` en `delta`, limitado al intervalo, y devuelve un `BoundedChange` con `before`, `after` y `changed()`. Las etapas de las estadísticas lo usan para distinguir «ha subido» de «no puede subir más».
