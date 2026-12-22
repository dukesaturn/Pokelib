#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>

#include <fstream>

#include "pokelib/core/CoreServices.hpp"

using namespace pokelib::core;
using Catch::Matchers::ContainsSubstring;

namespace {
constexpr std::string_view kDoc = R"({
  "name": "Pikachu", "level": 5, "ratio": 0.5, "shiny": false, "nothing": null,
  "types": ["electric"],
  "stats": { "hp": 35, "atk": 55 }
})";
}

TEST_CASE("parse and value access", "[json]") {
    auto svc = createJsonService();
    auto root = svc->parse(kDoc);

    REQUIRE(root->isObject());
    CHECK(root->getString("name") == "Pikachu");
    CHECK(root->getInt("level") == 5);
    CHECK(root->getDouble("ratio") == 0.5);
    CHECK(root->getDouble("level") == 5.0);
    CHECK_FALSE(root->getBool("shiny"));
    CHECK(root->at("nothing")->isNull());
    CHECK(root->at("types")->size() == 1);
    CHECK(root->at("types")->at(0)->asString() == "electric");
    CHECK(root->at("stats")->getInt("atk") == 55);
}

TEST_CASE("iterating arrays and objects", "[json]") {
    auto root = createJsonService()->parse(kDoc);

    auto elems = root->at("types")->elements();
    REQUIRE(elems.size() == 1);

    auto members = root->at("stats")->members();
    REQUIRE(members.size() == 2);
    CHECK(members[0].first == "hp");
    CHECK(members[0].second->asInt() == 35);
    CHECK(members[1].first == "atk");
    CHECK(members[1].second->asInt() == 55);
}

TEST_CASE("default values", "[json]") {
    auto root = createJsonService()->parse(kDoc);
    CHECK(root->getIntOr("missing", 7) == 7);
    CHECK(root->getStringOr("name", "x") == "Pikachu");
    CHECK(root->getBoolOr("missing", true));
    CHECK(root->getDoubleOr("missing", 1.5) == 1.5);
    CHECK(root->contains("name"));
    CHECK_FALSE(root->contains("missing"));
}

TEST_CASE("errors carry the node path", "[json]") {
    auto root = createJsonService()->parse(kDoc);

    CHECK_THROWS_WITH(root->at("missing"), ContainsSubstring("missing key 'missing'"));
    CHECK_THROWS_AS(root->getInt("name"), JsonError);
    CHECK_THROWS_WITH(root->at("stats")->getString("hp"), ContainsSubstring("/stats/hp"));
    CHECK_THROWS_AS(root->at("types")->at(5), JsonError);
    CHECK_THROWS_AS(root->at("types")->members(), JsonError);
    CHECK_THROWS_AS(root->getDouble("shiny"), JsonError);
    CHECK_THROWS_AS(root->at(0), JsonError);
}

TEST_CASE("malformed JSON", "[json]") {
    auto svc = createJsonService();
    CHECK_THROWS_AS(svc->parse("{ not json"), JsonError);
    CHECK_THROWS_AS(svc->parse(""), JsonError);
}

TEST_CASE("nodes outlive the service", "[json]") {
    JsonNodePtr stats;
    {
        auto svc = createJsonService();
        stats = svc->parse(kDoc)->at("stats");
    }
    CHECK(stats->getInt("hp") == 35);
    CHECK(stats->path() == "/stats");
}

TEST_CASE("parseFile", "[json]") {
    auto svc = createJsonService();
    auto file = std::filesystem::temp_directory_path() / "pokelib_test_json.json";
    { std::ofstream(file) << kDoc; }
    CHECK(svc->parseFile(file)->getString("name") == "Pikachu");
    std::filesystem::remove(file);

    CHECK_THROWS_WITH(svc->parseFile(file), ContainsSubstring("cannot open"));
}

TEST_CASE("serialize builds JSON from values", "[json]") {
    auto svc = createJsonService();
    JsonValue value = JsonValue::object();
    value.set("name", JsonValue::string("Pikachu"))
        .set("level", JsonValue::integer(5))
        .set("ratio", JsonValue::number(0.5))
        .set("shiny", JsonValue::boolean(false))
        .set("nothing", JsonValue::null())
        .set("types", JsonValue::array().push(JsonValue::string("electric")));

    auto parsed = svc->parse(svc->serialize(value));
    CHECK(parsed->getString("name") == "Pikachu");
    CHECK(parsed->getInt("level") == 5);
    CHECK(parsed->getDouble("ratio") == 0.5);
    CHECK_FALSE(parsed->getBool("shiny"));
    CHECK(parsed->at("nothing")->isNull());
    CHECK(parsed->at("types")->at(0)->asString() == "electric");
}

TEST_CASE("serialize escapes text and supports compact output", "[json]") {
    auto svc = createJsonService();
    JsonValue value = JsonValue::object().set("text", JsonValue::string("a\"b\n"));
    CHECK(svc->serialize(value, false) == R"({"text":"a\"b\n"})");
    CHECK(svc->parse(svc->serialize(value, true))->getString("text") == "a\"b\n");
}

TEST_CASE("writeFile replaces the file and leaves no temporary", "[json]") {
    auto svc = createJsonService();
    auto file = std::filesystem::temp_directory_path() / "pokelib_test_write.json";
    svc->writeFile(file, JsonValue::object().set("n", JsonValue::integer(1)));
    svc->writeFile(file, JsonValue::object().set("n", JsonValue::integer(2)));
    CHECK(svc->parseFile(file)->getInt("n") == 2);
    CHECK_FALSE(std::filesystem::exists(file.string() + ".tmp"));
    std::filesystem::remove(file);

    auto missing = std::filesystem::temp_directory_path() / "pokelib_no_such_dir" / "x.json";
    CHECK_THROWS_AS(svc->writeFile(missing, JsonValue::null()), JsonError);
}

TEST_CASE("objects keep the order of their keys when written", "[json]") {
    auto service = createJsonService();
    const std::string text = service->serialize(
        JsonValue::object().set("zeta", JsonValue::integer(1)).set("alpha", JsonValue::integer(2)), false);
    CHECK(text == R"({"zeta":1,"alpha":2})");
    auto back = service->parse(text)->members();
    REQUIRE(back.size() == 2);
    CHECK(back[0].first == "zeta");
}
