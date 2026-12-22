# 汎用プリミティブ

[Italiano](../../it/core/02-primitives.md) · [English](../../en/core/02-primitives.md) · [Français](../../fr/core/02-primitives.md) · [Español](../../es/core/02-primitives.md) · [Deutsch](../../de/core/02-primitives.md) · [目次](../00-index.md)

ポケモンの知識をまったく持たない、ヘッダーのみの部品です。バトルエンジン、AI のレジストリ、能力ランクが、これらに頼っています。サンプル: `examples/core/primitives_example.cpp`。テスト: `tests/core/test_primitives.cpp`。

## Registry

`Registry<Product, Args...>` は、名前つきのファクトリーを保持します。

```cpp
Registry<Aisatsu> registry;
registry.add("en", [] {
    return std::make_unique<Eigo>();
});
registry.has("en");
registry.ids();          // アルファベット順
registry.create("en");   // std::unique_ptr<Aisatsu>。未知なら std::out_of_range を投げる
```

すでにある id で `add` すると、置き換えられます。`IBattleAIRegistry` は、バトル AI の `Registry` です。

## TurnOrder

`TurnOrder<T>` は、要素を整数のキーのリストで並べます。最も大きいものから、キーを1つずつ比べていきます。キーが同じ要素は、callable として渡された乱数の出どころでシャッフルされます。

```cpp
TurnOrder<Koudou> junban;
junban.add(koudou, {yuusendo, subayasa});
auto narabi = junban.resolve([&](int low, int high) {
    return random.nextInt(low, high);
});
```

`resolve` は順序を空にするので、再利用できます。

## applyBounded

`applyBounded(value, delta, min, max)` は、`value` を `delta` だけ変え、範囲内に収めて、`before`、`after`、`changed()` を持つ `BoundedChange` を返します。能力ランクは、これを使って「上がった」と「それ以上は上がらない」を区別します。
