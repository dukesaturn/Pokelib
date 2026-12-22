# JSON

[Italiano](../../it/core/01-json.md) · [English](../../en/core/01-json.md) · [Français](../../fr/core/01-json.md) · [Español](../../es/core/01-json.md) · [Deutsch](../../de/core/01-json.md) · [日本語](../../ja/core/01-json.md) · [目录](../00-index.md)

## IJsonService

把 JSON 文本或文件解析成一棵只读的 `IJsonNode` 树，并把 `JsonValue` 树写成文本或文件。

```cpp
auto json = pokelib::core::createJsonService();
auto root = json->parse(R"({"name":"Pikachu","level":5})");
root->getString("name");            // "Pikachu"
root->getIntOr("friendship", 70);   // 键不存在时的默认值
for (const auto& type : root->at("types")->elements())
    type->asString();
```

- 节点：`type()`、`at(key)`、`at(index)`、`elements()`、`members()`、`contains(key)`、`size()`、`asString/asInt/asDouble/asBool`，以及快捷方式 `getString/getInt/getDouble/getBool`，其 `...Or` 变体接受一个默认值。
- 错误是 `JsonError`，并带有节点的路径（`/stats/hp: expected string, found number`）。`parseFile` 还会指出文件名。
- 服务销毁之后，节点依然有效。

## 写入：JsonValue

`JsonValue` 是一棵简单的值树。用静态函数来构造它（而不是用构造函数，这样文本字面量就永远不会被错当成布尔值）：

```cpp
using pokelib::core::JsonValue;
JsonValue value = JsonValue::object()
                      .set("id", JsonValue::string("eevee"))
                      .set("catchRate", JsonValue::integer(45))
                      .set("types", JsonValue::array().push(JsonValue::string("normal")));

json->serialize(value, true);   // 格式化的文本
json->writeFile("eevee.json", value);
```

`writeFile` 是原子的：它先写 `<file>.tmp`，再把它重命名到目标文件之上，因此崩溃永远不会留下写了一半的文件。如果文件无法写入，会抛出 `JsonError`。对象的成员保持它们被插入时的顺序。

Example：`examples/core/json_service_example.cpp`。测试：`tests/core/test_json_service.cpp`。
