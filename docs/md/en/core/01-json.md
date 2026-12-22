# JSON

[Italiano](../../it/core/01-json.md) · [Index](../00-index.md)

## IJsonService

Parses JSON text or files into a read-only tree of `IJsonNode`, and writes `JsonValue` trees as text or files.

```cpp
auto json = pokelib::core::createJsonService();
auto root = json->parse(R"({"name":"Pikachu","level":5})");
root->getString("name");            // "Pikachu"
root->getIntOr("friendship", 70);   // default value if the key is missing
for (const auto& type : root->at("types")->elements())
    type->asString();
```

- Nodes: `type()`, `at(key)`, `at(index)`, `elements()`, `members()`, `contains(key)`, `size()`, `asString/asInt/asDouble/asBool` and the shortcuts `getString/getInt/getDouble/getBool` with the `...Or` variants that accept a default value.
- Errors are `JsonError` and report the path of the node (`/stats/hp: expected string, found number`). `parseFile` also names the file.
- Nodes stay valid after the service is destroyed.

## Writing: JsonValue

`JsonValue` is a simple tree of values. It is built with the static functions (not with constructors, so a text literal never becomes a boolean by mistake):

```cpp
using pokelib::core::JsonValue;
JsonValue value = JsonValue::object()
                      .set("id", JsonValue::string("eevee"))
                      .set("catchRate", JsonValue::integer(45))
                      .set("types", JsonValue::array().push(JsonValue::string("normal")));

json->serialize(value, true);   // formatted text
json->writeFile("eevee.json", value);
```

`writeFile` is atomic: it writes `<file>.tmp` and renames it over the destination file, so a crash never leaves a half-written file. It throws `JsonError` if the file cannot be written. The members of an object keep the order in which they were inserted.

Example: `examples/core/json_service_example.cpp`. Test: `tests/core/test_json_service.cpp`.
