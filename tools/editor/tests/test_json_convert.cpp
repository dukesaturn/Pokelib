#include <catch2/catch_test_macros.hpp>

#include <filesystem>
#include <fstream>
#include <sstream>

#include "JsonConvert.hpp"

using namespace pokelib;

TEST_CASE("values keep their types and key order", "[editor]") {
    const auto value = editor::parseJson(R"({"zeta": 1, "alpha": [true, null, 2.5, "x"], "mid": {"b": 1, "a": 2}})");
    REQUIRE(value.isObject());
    const auto& members = value.asObject();
    CHECK(members[0].first == "zeta");
    CHECK(members[0].second.isInteger());
    CHECK(members[1].second.asArray()[0].isBool());
    CHECK(members[1].second.asArray()[1].isNull());
    CHECK(members[1].second.asArray()[2].isNumber());
    CHECK(members[1].second.asArray()[3].asString() == "x");
    CHECK(members[2].second.asObject()[0].first == "b");
}

TEST_CASE("invalid text is rejected", "[editor]") {
    CHECK_THROWS(editor::parseJson("{ nope"));
}

TEST_CASE("every shipped data file is written back with the same content and order", "[editor]") {
    std::size_t checked = 0;
    std::size_t identical = 0;
    auto compact = [](const core::JsonValue& value) { return core::createJsonService()->serialize(value, false); };
    for (const auto& entry : std::filesystem::recursive_directory_iterator(POKELIB_DATA_DIR)) {
        if (!entry.is_regular_file() || entry.path().extension() != ".json") continue;
        std::ifstream in(entry.path(), std::ios::binary);
        std::stringstream original;
        original << in.rdbuf();
        INFO(entry.path().string());

        const auto value = editor::readJsonFile(entry.path());
        const std::string text = editor::toText(value);
        CHECK(compact(editor::parseJson(text)) == compact(value));
        CHECK(compact(editor::parseJson(original.str())) == compact(value));
        CHECK(editor::toText(editor::parseJson(text)) == text);
        if (text + "\n" == original.str()) ++identical;
        ++checked;
    }
    CHECK(checked > 200);
    CHECK(identical + 10 > checked);
}
