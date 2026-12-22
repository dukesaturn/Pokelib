# JSON

[Italiano](../../it/core/01-json.md) · [English](../../en/core/01-json.md) · [Français](../../fr/core/01-json.md) · [Español](../../es/core/01-json.md) · [Index](../00-index.md)

## IJsonService

Parst JSON-Text oder -Dateien in einen schreibgeschützten Baum aus `IJsonNode` und schreibt `JsonValue`-Bäume als Text oder Datei.

```cpp
auto json = pokelib::core::createJsonService();
auto root = json->parse(R"({"name":"Pikachu","level":5})");
root->getString("name");            // "Pikachu"
root->getIntOr("friendship", 70);   // Standardwert, wenn der Schlüssel fehlt
for (const auto& type : root->at("types")->elements())
    type->asString();
```

- Knoten: `type()`, `at(key)`, `at(index)`, `elements()`, `members()`, `contains(key)`, `size()`, `asString/asInt/asDouble/asBool` und die Kurzformen `getString/getInt/getDouble/getBool` mit den `...Or`-Varianten, die einen Standardwert annehmen.
- Fehler sind `JsonError` und nennen den Pfad des Knotens (`/stats/hp: expected string, found number`). `parseFile` nennt außerdem die Datei.
- Die Knoten bleiben auch nach der Zerstörung des Services gültig.

## Schreiben: JsonValue

`JsonValue` ist ein einfacher Wertebaum. Er wird mit den statischen Funktionen gebaut (nicht mit Konstruktoren, damit ein Textliteral nie versehentlich zu einem Boolean wird):

```cpp
using pokelib::core::JsonValue;
JsonValue value = JsonValue::object()
                      .set("id", JsonValue::string("eevee"))
                      .set("catchRate", JsonValue::integer(45))
                      .set("types", JsonValue::array().push(JsonValue::string("normal")));

json->serialize(value, true);   // formatierter Text
json->writeFile("eevee.json", value);
```

`writeFile` ist atomar: Es schreibt `<file>.tmp` und benennt sie über die Zieldatei um, sodass ein Absturz nie eine halbe Datei hinterlässt. Es wirft `JsonError`, wenn die Datei nicht geschrieben werden kann. Die Mitglieder eines Objekts behalten die Reihenfolge, in der sie eingefügt wurden.

Beispiel: `examples/core/json_service_example.cpp`. Test: `tests/core/test_json_service.cpp`.
