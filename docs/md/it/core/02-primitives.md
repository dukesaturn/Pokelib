# Primitive generiche

[English version](../../en/core/02-primitives.md)

Mattoni header-only senza alcuna conoscenza dei Pokémon. Il motore di battaglia, il registro delle IA e gli stadi delle statistiche si appoggiano a loro. Example: `examples/core/primitives_example.cpp`; test: `tests/core/test_primitives.cpp`.

## Registry

`Registry<Product, Args...>` contiene fabbriche con nome.

```cpp
Registry<Greeter> registry;
registry.add("en", [] {
    return std::make_unique<English>();
});
registry.has("en");
registry.ids();          // in ordine alfabetico
registry.create("en");   // std::unique_ptr<Greeter>, lancia std::out_of_range se sconosciuto
```

`add` con un id già presente lo sostituisce. `IBattleAIRegistry` è un `Registry` di IA di battaglia.

## TurnOrder

`TurnOrder<T>` ordina gli elementi per una lista di chiavi intere, dalla più alta, confrontando le chiavi una dopo l'altra; gli elementi con chiavi uguali vengono mescolati con una sorgente casuale passata come callable.

```cpp
TurnOrder<Action> order;
order.add(action, {priority, speed});
auto ordered = order.resolve([&](int low, int high) {
    return random.nextInt(low, high);
});
```

`resolve` svuota l'ordine, quindi si può riusare.

## applyBounded

`applyBounded(value, delta, min, max)` cambia `value` di `delta`, limitato all'intervallo, e restituisce un `BoundedChange` con `before`, `after` e `changed()`. Gli stadi delle statistiche lo usano per distinguere "è salito" da "non può salire oltre".
