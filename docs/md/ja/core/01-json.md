# JSON

[Italiano](../../it/core/01-json.md) · [English](../../en/core/01-json.md) · [Français](../../fr/core/01-json.md) · [Español](../../es/core/01-json.md) · [Deutsch](../../de/core/01-json.md) · [目次](../00-index.md)

## IJsonService

JSON のテキストやファイルを、読み取り専用の `IJsonNode` のツリーに解釈し、`JsonValue` のツリーをテキストやファイルとして書き出します。

```cpp
auto json = pokelib::core::createJsonService();
auto root = json->parse(R"({"name":"Pikachu","level":5})");
root->getString("name");            // "Pikachu"
root->getIntOr("friendship", 70);   // キーがなければデフォルト値
for (const auto& type : root->at("types")->elements())
    type->asString();
```

- ノード: `type()`、`at(key)`、`at(index)`、`elements()`、`members()`、`contains(key)`、`size()`、`asString/asInt/asDouble/asBool`、そしてショートカットの `getString/getInt/getDouble/getBool`。デフォルト値を受け取る `...Or` 版もあります。
- エラーは `JsonError` で、ノードのパス(`/stats/hp: expected string, found number`)を報告します。`parseFile` はファイル名も示します。
- ノードは、サービスが破棄されたあとも有効です。

## 書き込み: JsonValue

`JsonValue` は、単純な値のツリーです。静的関数で作ります(コンストラクタではなく。そうすれば、文字列リテラルが誤って真偽値になることがありません)。

```cpp
using pokelib::core::JsonValue;
JsonValue value = JsonValue::object()
                      .set("id", JsonValue::string("eevee"))
                      .set("catchRate", JsonValue::integer(45))
                      .set("types", JsonValue::array().push(JsonValue::string("normal")));

json->serialize(value, true);   // 整形されたテキスト
json->writeFile("eevee.json", value);
```

`writeFile` はアトミックです。`<file>.tmp` に書き込み、それを出力先のファイルの上に名前変更するので、クラッシュしても中途半端なファイルは残りません。ファイルに書き込めなければ `JsonError` を投げます。オブジェクトのメンバーは、挿入された順序を保ちます。

サンプル: `examples/core/json_service_example.cpp`。テスト: `tests/core/test_json_service.cpp`。
