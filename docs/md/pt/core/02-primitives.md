# Primitivas genéricas

[Italiano](../../it/core/02-primitives.md) · [English](../../en/core/02-primitives.md) · [Français](../../fr/core/02-primitives.md) · [Español](../../es/core/02-primitives.md) · [Deutsch](../../de/core/02-primitives.md) · [日本語](../../ja/core/02-primitives.md) · [简体中文](../../zh/core/02-primitives.md)

Blocos header-only sem nenhum conhecimento sobre Pokémon. O motor de batalha, o registro das IAs e os estágios das estatísticas se apoiam neles. Exemplo: `examples/core/primitives_example.cpp`; teste: `tests/core/test_primitives.cpp`.

## Registry

`Registry<Product, Args...>` guarda fábricas com nome.

```cpp
Registry<Greeter> registry;
registry.add("en", [] {
    return std::make_unique<English>();
});
registry.has("en");
registry.ids();          // em ordem alfabética
registry.create("en");   // std::unique_ptr<Greeter>, lança std::out_of_range se for desconhecido
```

`add` com um id já existente o substitui. `IBattleAIRegistry` é um `Registry` de IAs de batalha.

## TurnOrder

`TurnOrder<T>` ordena elementos por uma lista de chaves inteiras, da maior para a menor, comparando as chaves uma após a outra; os elementos com chaves iguais são embaralhados com uma fonte aleatória passada como callable.

```cpp
TurnOrder<Action> order;
order.add(action, {priority, speed});
auto ordered = order.resolve([&](int low, int high) {
    return random.nextInt(low, high);
});
```

`resolve` esvazia a ordem, então dá para reutilizá-la.

## applyBounded

`applyBounded(value, delta, min, max)` altera `value` em `delta`, limitado ao intervalo, e retorna um `BoundedChange` com `before`, `after` e `changed()`. Os estágios das estatísticas o usam para distinguir “subiu” de “não pode subir mais”.
