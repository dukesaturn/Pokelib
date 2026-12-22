# JSON

[Italiano](../../it/core/01-json.md) · [English](../../en/core/01-json.md) · [Français](../../fr/core/01-json.md) · [Índice](../00-index.md)

## IJsonService

Interpreta texto o archivos JSON en un árbol de solo lectura de `IJsonNode`, y escribe árboles `JsonValue` como texto o archivo.

```cpp
auto json = pokelib::core::createJsonService();
auto root = json->parse(R"({"name":"Pikachu","level":5})");
root->getString("name");            // "Pikachu"
root->getIntOr("friendship", 70);   // valor predeterminado si falta la clave
for (const auto& type : root->at("types")->elements())
    type->asString();
```

- Nodos: `type()`, `at(key)`, `at(index)`, `elements()`, `members()`, `contains(key)`, `size()`, `asString/asInt/asDouble/asBool` y los atajos `getString/getInt/getDouble/getBool` con las variantes `...Or` que aceptan un valor predeterminado.
- Los errores son `JsonError` e indican la ruta del nodo (`/stats/hp: expected string, found number`). `parseFile` nombra además el archivo.
- Los nodos siguen siendo válidos después de destruir el servicio.

## Escritura: JsonValue

`JsonValue` es un sencillo árbol de valores. Se construye con las funciones estáticas (no con los constructores, para que un literal de texto no se convierta nunca en booleano por error):

```cpp
using pokelib::core::JsonValue;
JsonValue value = JsonValue::object()
                      .set("id", JsonValue::string("eevee"))
                      .set("catchRate", JsonValue::integer(45))
                      .set("types", JsonValue::array().push(JsonValue::string("normal")));

json->serialize(value, true);   // texto con formato
json->writeFile("eevee.json", value);
```

`writeFile` es atómico: escribe `<file>.tmp` y lo renombra sobre el archivo de destino, así que un fallo nunca deja un archivo a medias. Lanza `JsonError` si no se puede escribir el archivo. Los miembros de un objeto mantienen el orden en que se insertaron.

Example: `examples/core/json_service_example.cpp`. Test: `tests/core/test_json_service.cpp`.
