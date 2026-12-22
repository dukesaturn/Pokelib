# JSON

[Italiano](../../it/core/01-json.md) · [English](../../en/core/01-json.md) · [Index](../00-index.md)

## IJsonService

Interprète du texte ou des fichiers JSON dans un arbre en lecture seule d'`IJsonNode`, et écrit des arbres `JsonValue` sous forme de texte ou de fichiers.

```cpp
auto json = pokelib::core::createJsonService();
auto root = json->parse(R"({"name":"Pikachu","level":5})");
root->getString("name");            // "Pikachu"
root->getIntOr("friendship", 70);   // valeur par défaut si la clé manque
for (const auto& type : root->at("types")->elements())
    type->asString();
```

- Nœuds : `type()`, `at(key)`, `at(index)`, `elements()`, `members()`, `contains(key)`, `size()`, `asString/asInt/asDouble/asBool` et les raccourcis `getString/getInt/getDouble/getBool` avec les variantes `...Or` qui acceptent une valeur par défaut.
- Les erreurs sont des `JsonError` et indiquent le chemin du nœud (`/stats/hp: expected string, found number`). `parseFile` nomme aussi le fichier.
- Les nœuds restent valides après la destruction du service.

## Écriture : JsonValue

`JsonValue` est un simple arbre de valeurs. On le construit avec les fonctions statiques (pas avec les constructeurs, pour qu'un littéral de texte ne devienne jamais un booléen par erreur) :

```cpp
using pokelib::core::JsonValue;
JsonValue value = JsonValue::object()
                      .set("id", JsonValue::string("eevee"))
                      .set("catchRate", JsonValue::integer(45))
                      .set("types", JsonValue::array().push(JsonValue::string("normal")));

json->serialize(value, true);   // texte formaté
json->writeFile("eevee.json", value);
```

`writeFile` est atomique : il écrit `<file>.tmp` puis le renomme par-dessus le fichier de destination, si bien qu'un crash ne laisse jamais un fichier à moitié écrit. Il lève `JsonError` si le fichier ne peut pas être écrit. Les membres d'un objet gardent l'ordre dans lequel ils ont été insérés.

Example : `examples/core/json_service_example.cpp`. Test : `tests/core/test_json_service.cpp`.
