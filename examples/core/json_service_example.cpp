#include <iostream>

#include "pokelib/core/CoreServices.hpp"

int main() {
    using namespace pokelib::core;

    std::unique_ptr<IJsonService> json = createJsonService();

    JsonNodePtr root = json->parse(R"({
        "id": "pikachu",
        "types": ["electric"],
        "base_stats": { "hp": 35, "attack": 55, "speed": 90 },
        "catch_rate": 190
    })");

    std::cout << "id: " << root->getString("id") << '\n';
    std::cout << "catch_rate: " << root->getInt("catch_rate") << '\n';

    std::cout << "friendship: " << root->getIntOr("friendship", 70) << " (default)\n";

    for (const auto& t : root->at("types")->elements())
        std::cout << "type: " << t->asString() << '\n';

    for (const auto& [name, value] : root->at("base_stats")->members())
        std::cout << "stat " << name << " = " << value->asInt() << '\n';

    try {
        root->at("base_stats")->getString("hp");
    } catch (const JsonError& e) {
        std::cout << "expected error: " << e.what() << '\n';
    }

    JsonValue out = JsonValue::object();
    out.set("id", JsonValue::string("eevee"))
        .set("types", JsonValue::array().push(JsonValue::string("normal")))
        .set("catch_rate", JsonValue::integer(45));
    std::cout << json->serialize(out, false) << '\n';

    return 0;
}
