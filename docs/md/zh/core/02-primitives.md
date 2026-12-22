# 通用原语

[Italiano](../../it/core/02-primitives.md) · [English](../../en/core/02-primitives.md) · [Français](../../fr/core/02-primitives.md) · [Español](../../es/core/02-primitives.md) · [Deutsch](../../de/core/02-primitives.md) · [日本語](../../ja/core/02-primitives.md) · [目录](../00-index.md)

只有头文件的构件，对宝可梦毫无了解。战斗引擎、AI 注册表和能力等级都依赖它们。Example：`examples/core/primitives_example.cpp`；测试：`tests/core/test_primitives.cpp`。

## Registry

`Registry<Product, Args...>` 保存带名字的工厂。

```cpp
Registry<Greeter> registry;
registry.add("en", [] {
    return std::make_unique<English>();
});
registry.has("en");
registry.ids();          // 按字母顺序
registry.create("en");   // std::unique_ptr<Greeter>，未知时抛出 std::out_of_range
```

用已存在的 id 调用 `add` 会替换它。`IBattleAIRegistry` 是战斗 AI 的一个 `Registry`。

## TurnOrder

`TurnOrder<T>` 按一组整数键给元素排序，从最大的开始，依次比较各个键；键相同的元素会用一个作为 callable 传入的随机源打乱。

```cpp
TurnOrder<Action> order;
order.add(action, {priority, speed});
auto ordered = order.resolve([&](int low, int high) {
    return random.nextInt(low, high);
});
```

`resolve` 会清空这个顺序，所以可以重复使用。

## applyBounded

`applyBounded(value, delta, min, max)` 把 `value` 改变 `delta`，限制在区间之内，并返回一个带有 `before`、`after` 和 `changed()` 的 `BoundedChange`。能力等级用它来区分「提升了」和「不能再提升了」。
