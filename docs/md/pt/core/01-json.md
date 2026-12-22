# JSON

[Italiano](../../it/core/01-json.md) · [English](../../en/core/01-json.md) · [Français](../../fr/core/01-json.md) · [Español](../../es/core/01-json.md) · [Deutsch](../../de/core/01-json.md) · [日本語](../../ja/core/01-json.md) · [简体中文](../../zh/core/01-json.md)

## IJsonService

Interpreta texto ou arquivos JSON em uma árvore somente leitura de `IJsonNode`, e escreve árvores `JsonValue` como texto ou arquivo.

```cpp
auto json = pokelib::core::createJsonService();
auto root = json->parse(R"({"name":"Pikachu","level":5})");
root->getString("name");            // "Pikachu"
root->getIntOr("friendship", 70);   // valor padrão se a chave não existir
for (const auto& type : root->at("types")->elements())
    type->asString();
```

- Nós: `type()`, `at(key)`, `at(index)`, `elements()`, `members()`, `contains(key)`, `size()`, `asString/asInt/asDouble/asBool` e os atalhos `getString/getInt/getDouble/getBool` com as variantes `...Or`, que aceitam um valor padrão.
- Os erros são `JsonError` e informam o caminho do nó (`/stats/hp: expected string, found number`). `parseFile` também informa o arquivo.
- Os nós continuam válidos depois que o serviço é destruído.

## Escrita: JsonValue

`JsonValue` é uma simples árvore de valores. Ela é construída com as funções estáticas (e não com construtores, para que um literal de texto nunca vire um booleano por engano):

```cpp
using pokelib::core::JsonValue;
JsonValue value = JsonValue::object()
                      .set("id", JsonValue::string("eevee"))
                      .set("catchRate", JsonValue::integer(45))
                      .set("types", JsonValue::array().push(JsonValue::string("normal")));

json->serialize(value, true);   // texto formatado
json->writeFile("eevee.json", value);
```

`writeFile` é atômico: escreve `<file>.tmp` e o renomeia por cima do arquivo de destino, assim uma falha nunca deixa um arquivo pela metade. Lança `JsonError` se o arquivo não puder ser escrito. Os membros de um objeto mantêm a ordem em que foram inseridos.

Exemplo: `examples/core/json_service_example.cpp`. Teste: `tests/core/test_json_service.cpp`.
