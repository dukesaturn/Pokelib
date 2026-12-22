# JSON

[English version](../../en/core/01-json.md)

## IJsonService

Interpreta testo o file JSON in un albero in sola lettura di `IJsonNode`, e scrive alberi `JsonValue` come testo o file.

```cpp
auto json = pokelib::core::createJsonService();
auto root = json->parse(R"({"name":"Pikachu","level":5})");
root->getString("name");            // "Pikachu"
root->getIntOr("friendship", 70);   // valore predefinito se la chiave manca
for (const auto& type : root->at("types")->elements())
    type->asString();
```

- Nodi: `type()`, `at(key)`, `at(index)`, `elements()`, `members()`, `contains(key)`, `size()`, `asString/asInt/asDouble/asBool` e le scorciatoie `getString/getInt/getDouble/getBool` con le varianti `...Or` che accettano un valore predefinito.
- Gli errori sono `JsonError` e riportano il percorso del nodo (`/stats/hp: expected string, found number`). `parseFile` nomina anche il file.
- I nodi restano validi dopo la distruzione del servizio.

## Scrittura: JsonValue

`JsonValue` è un semplice albero di valori. Si costruisce con le funzioni statiche (non con i costruttori, così un letterale di testo non diventa mai un booleano per errore):

```cpp
using pokelib::core::JsonValue;
JsonValue value = JsonValue::object()
                      .set("id", JsonValue::string("eevee"))
                      .set("catchRate", JsonValue::integer(45))
                      .set("types", JsonValue::array().push(JsonValue::string("normal")));

json->serialize(value, true);   // testo formattato
json->writeFile("eevee.json", value);
```

`writeFile` è atomico: scrive `<file>.tmp` e lo rinomina sopra il file di destinazione, così un crash non lascia mai un file a metà. Lancia `JsonError` se il file non si può scrivere. I membri di un oggetto mantengono l'ordine in cui sono stati inseriti.

Example: `examples/core/json_service_example.cpp`. Test: `tests/core/test_json_service.cpp`.
