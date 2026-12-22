#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>

#include <stdexcept>

#include "MemoryResourceProvider.hpp"
#include "Components.hpp"
#include "pokelib/Services.hpp"
#include "pokelib/core/CoreServices.hpp"

using namespace pokelib;
using Catch::Matchers::ContainsSubstring;

namespace {

std::unique_ptr<IDataRepository> load(const core::IResourceProvider& res) {
    return createDataRepository(*core::createJsonService(), res);
}

std::string replaceOnce(std::string text, const std::string& from, const std::string& to) {
    const auto pos = text.find(from);
    REQUIRE(pos != std::string::npos);
    text.replace(pos, from.size(), to);
    return text;
}

}

TEST_CASE("every hour belongs to exactly one period", "[time]") {
    auto game = createGameContext();
    ITimeOfDayService& time = game->timeOfDay();
    CHECK(time.periods().size() == 4);

    CHECK(time.periodAt(0).id == "night");
    CHECK(time.periodAt(4).id == "night");
    CHECK(time.periodAt(5).id == "dawn");
    CHECK(time.periodAt(9).id == "dawn");
    CHECK(time.periodAt(10).id == "day");
    CHECK(time.periodAt(17).id == "day");
    CHECK(time.periodAt(18).id == "evening");
    CHECK(time.periodAt(20).id == "evening");
    CHECK(time.periodAt(21).id == "night");
    CHECK(time.periodAt(23).id == "night");
    CHECK_THROWS_AS(time.periodAt(-1), std::out_of_range);
    CHECK_THROWS_AS(time.periodAt(24), std::out_of_range);
}

TEST_CASE("a list of periods matches an hour", "[time]") {
    auto game = createGameContext();
    ITimeOfDayService& time = game->timeOfDay();

    CHECK(time.matches({}, 3));
    CHECK(time.matches({}, 15));
    CHECK(time.matches({"night"}, 22));
    CHECK(time.matches({"night"}, 2));
    CHECK_FALSE(time.matches({"night"}, 12));
    CHECK(time.matches({"dawn", "day"}, 12));
    CHECK_FALSE(time.matches({"dawn", "day"}, 19));
}

TEST_CASE("species list where and when they live", "[time]") {
    auto game = createGameContext();
    const auto& data = game->data();

    const SpeciesData& rattata = data.species("rattata");
    REQUIRE(rattata.encounters.size() == 3);
    CHECK(rattata.encounters[0].mapId == "route_1");
    CHECK(rattata.encounters[0].kind == "grass");
    CHECK(rattata.encounters[0].minLevel == 2);
    CHECK(rattata.encounters[0].maxLevel == 4);
    CHECK(rattata.encounters[0].weight == 40);
    CHECK(rattata.encounters[0].periods.empty());

    const SpeciesData& caterpie = data.species("caterpie");
    CHECK(caterpie.encounters[0].periods == std::vector<std::string>{"day"});
    CHECK(caterpie.encounters[1].periods == std::vector<std::string>{"day", "dawn"});

    CHECK(data.species("zubat").encounters[0].periods == std::vector<std::string>{"night"});
    CHECK(data.species("magikarp").encounters[0].kind == "water");
    CHECK(data.species("charizard").encounters.empty());
}

TEST_CASE("time of day and encounter data are validated", "[time]") {
    auto mem = MemoryResourceProvider::fromEmbedded();

    SECTION("a gap between periods") {
        mem.files["config/world.json"] = replaceOnce(mem.files["config/world.json"], "\"from\": 21", "\"from\": 22");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("hour 21 belongs to no time of day period"));
    }
    SECTION("overlapping periods") {
        mem.files["config/world.json"] = replaceOnce(mem.files["config/world.json"], "\"to\": 10", "\"to\": 11");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("hour 10 belongs to two time of day periods"));
    }
    SECTION("an empty period") {
        mem.files["config/world.json"] = replaceOnce(mem.files["config/world.json"], "\"from\": 5", "\"from\": 10");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("invalid hours in time of day period 'dawn'"));
    }
    SECTION("an encounter at an unknown time of day") {
        mem.files["species/pidgey.json"] = replaceOnce(mem.files["species/pidgey.json"], "\"dawn\"", "\"dusk\"");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("unknown time of day 'dusk'"));
    }
    SECTION("an encounter on an unknown map") {
        mem.files["species/pidgey.json"] = replaceOnce(mem.files["species/pidgey.json"], "\"route_1\"", "\"nowhere\"");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("encounter on map 'nowhere': unknown map"));
    }
    SECTION("an encounter kind the map does not have") {
        mem.files["species/abra.json"] = replaceOnce(mem.files["species/abra.json"], "\"grass\"", "\"water\"");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("the map has no 'water' tiles"));
    }
    SECTION("levels out of order") {
        mem.files["species/pidgey.json"] = replaceOnce(mem.files["species/pidgey.json"], "\"minLevel\": 2", "\"minLevel\": 9");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("encounter levels must satisfy"));
    }
    SECTION("a weight of zero") {
        mem.files["species/pidgey.json"] = replaceOnce(mem.files["species/pidgey.json"], "\"weight\": 40", "\"weight\": 0");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("encounter weight must be at least 1"));
    }
    SECTION("an empty time of day list") {
        mem.files["species/gastly.json"] = replaceOnce(mem.files["species/gastly.json"], "\"timeOfDay\": \"night\"", "\"timeOfDay\": []");
        CHECK_THROWS_WITH(load(mem), ContainsSubstring("use null for always"));
    }
}
