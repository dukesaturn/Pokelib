#include <catch2/catch_test_macros.hpp>

#include "DataProject.hpp"
#include "JsonConvert.hpp"
#include "MapDocument.hpp"

using namespace pokelib;
using namespace pokelib::editor;

namespace {

WorldCatalog catalog() { return DataProject(POKELIB_DATA_DIR).catalog(); }

MapDocument load(const std::string& id) {
    return MapDocument::fromJson(DataProject(POKELIB_DATA_DIR).read("maps/" + id + ".json"));
}

}

TEST_CASE("every shipped map survives a round trip through the document", "[editor]") {
    DataProject project(POKELIB_DATA_DIR);
    for (const auto& id : project.idsIn("maps")) {
        INFO(id);
        const auto original = project.read("maps/" + id + ".json");
        CHECK(toText(MapDocument::fromJson(original).toJson()) == toText(original));
    }
}

TEST_CASE("a document exposes the grid and the placements", "[editor]") {
    const auto map = load("dawnbrook");
    CHECK(map.id() == "dawnbrook");
    CHECK(map.nameKey() == "map.name.dawnbrook");
    CHECK(map.width() == 32);
    CHECK(map.height() == 24);
    CHECK(map.tileAt(0, 0) == 'T');
    CHECK(map.tileAt(14, 15) == 'b');
    CHECK_THROWS(map.tileAt(99, 0));
    REQUIRE(map.placements().size() == 4);
    CHECK(map.placements()[0].kind == PlacementKind::Building);
    CHECK(map.placements()[0].buildingId() == "player_house");
    CHECK(map.placements()[3].kind == PlacementKind::Exit);
    CHECK(map.placements()[3].x() == 31);
}

TEST_CASE("tiles can be painted", "[editor]") {
    auto map = MapDocument::create("test", 4, 3, '.');
    map.setTile(1, 2, 'T');
    CHECK(map.tileAt(1, 2) == 'T');
    CHECK(map.rows()[2] == ".T..");
    CHECK_THROWS(map.setTile(4, 0, 'T'));
    CHECK_THROWS(MapDocument::create("bad", 0, 3, '.'));
}

TEST_CASE("buildings must fit and must not overlap", "[editor]") {
    const auto world = catalog();
    auto map = MapDocument::create("test", 30, 20, '.');

    CHECK(map.place(world, makeBuilding("player_house", 2, 2)));
    CHECK_FALSE(map.place(world, makeBuilding("player_house", 5, 4)));
    CHECK(map.place(world, makeBuilding("player_house", 10, 2)));
    CHECK_FALSE(map.place(world, makeBuilding("player_house", 25, 2)));
    CHECK_FALSE(map.place(world, makeBuilding("player_house", -1, 2)));
    CHECK_FALSE(map.place(world, makeBuilding("ghost_house", 2, 12)));
    CHECK(map.placements().size() == 2);
}

TEST_CASE("buildings can be moved only to valid places", "[editor]") {
    const auto world = catalog();
    auto map = MapDocument::create("test", 30, 20, '.');
    const auto first = map.place(world, makeBuilding("player_house", 2, 2));
    const auto second = map.place(world, makeBuilding("player_house", 15, 2));
    REQUIRE(first);
    REQUIRE(second);

    CHECK(map.move(world, *first, 3, 3));
    CHECK(map.placements()[*first].x() == 3);
    CHECK_FALSE(map.move(world, *first, 12, 2));
    CHECK(map.placements()[*first].x() == 3);
    CHECK_FALSE(map.move(world, *first, 28, 2));
    CHECK(map.move(world, *first, 4, 3));
    CHECK_THROWS(map.move(world, 9, 1, 1));
}

TEST_CASE("markers share no cell with buildings or each other", "[editor]") {
    const auto world = catalog();
    auto map = MapDocument::create("test", 30, 20, '.');
    REQUIRE(map.place(world, makeBuilding("player_house", 2, 2)));

    CHECK_FALSE(map.place(world, makeTrainer("youngster_joey", 3, 3)));
    CHECK(map.place(world, makeTrainer("youngster_joey", 12, 3)));
    CHECK_FALSE(map.place(world, makeEvent("hello", 12, 3)));
    CHECK(map.place(world, makeEvent("hello", 13, 3)));
    CHECK(map.place(world, makeExit("route_1", 0, 5)));
    CHECK_FALSE(map.place(world, makeExit("route_1", 30, 5)));
    CHECK_FALSE(map.place(world, makeBuilding("player_house", 11, 2)));
}

TEST_CASE("placements can be found by cell, edited and removed", "[editor]") {
    const auto world = catalog();
    auto map = MapDocument::create("test", 30, 20, '.');
    REQUIRE(map.place(world, makeBuilding("player_house", 2, 2)));
    REQUIRE(map.place(world, makeTrainer("youngster_joey", 12, 3)));

    CHECK(map.placementAt(world, 4, 3) == 0);
    CHECK(map.placementAt(world, 12, 3) == 1);
    CHECK_FALSE(map.placementAt(world, 20, 10));

    auto fields = map.placements()[1].fields;
    for (auto& [key, value] : fields)
        if (key == "sight") value = core::JsonValue::integer(5);
    map.setFields(1, fields);
    CHECK(map.toJson().asObject().back().first == "trainers");

    map.remove(0);
    CHECK(map.placements().size() == 1);
    CHECK_THROWS(map.remove(5));
}

TEST_CASE("resizing keeps the tiles and drops what no longer fits", "[editor]") {
    const auto world = catalog();
    auto map = MapDocument::create("test", 20, 12, '.');
    map.setTile(1, 1, 'T');
    REQUIRE(map.place(world, makeBuilding("player_house", 2, 2)));
    REQUIRE(map.place(world, makeBuilding("player_house", 12, 2)));
    REQUIRE(map.place(world, makeTrainer("youngster_joey", 18, 10)));

    CHECK(map.resize(world, 25, 14, ',') == 0);
    CHECK(map.width() == 25);
    CHECK(map.tileAt(1, 1) == 'T');
    CHECK(map.tileAt(24, 13) == ',');

    CHECK(map.resize(world, 14, 8, '.') == 2);
    CHECK(map.placements().size() == 1);
    CHECK(map.rows().size() == 8);
    CHECK(map.rows()[0].size() == 14);
    CHECK_THROWS(map.resize(world, 0, 5, '.'));
}

TEST_CASE("empty placement lists are not written", "[editor]") {
    const auto world = catalog();
    auto map = load("dawnbrook");
    while (!map.placements().empty()) map.remove(0);
    const auto json = map.toJson();
    for (const auto& [key, value] : json.asObject()) {
        CHECK(key != "buildings");
        CHECK(key != "exits");
    }
}

TEST_CASE("an edited map validates", "[editor]") {
    const auto world = catalog();
    auto map = load("route_1");
    map.setTile(5, 8, 'T');
    map.setTile(5, 8, '.');
    CHECK(toText(map.toJson()) == toText(DataProject(POKELIB_DATA_DIR).read("maps/route_1.json")));
}

TEST_CASE("talking people and items on the ground are placements", "[editor]") {
    const auto cat = catalog();
    CHECK(!cat.itemIds.empty());
    auto map = load("route_1");
    std::size_t talkers = 0;
    std::size_t pickups = 0;
    for (const auto& placement : map.placements()) {
        if (placement.kind == PlacementKind::Talker) ++talkers;
        if (placement.kind == PlacementKind::Pickup) ++pickups;
    }
    CHECK(talkers == 1);
    CHECK(pickups == 1);

    const auto added = map.place(cat, makeTalker("guard", "talk.route_1.guard", 10, 8));
    REQUIRE(added.has_value());
    CHECK(map.placements()[*added].label() == "guard");
    CHECK_FALSE(map.place(cat, makePickup("potion_2", "potion", 10, 8)).has_value());
    const auto item = map.place(cat, makePickup("potion_2", "potion", 11, 8));
    REQUIRE(item.has_value());
    CHECK(map.placements()[*item].label() == "potion");

    const auto reloaded = MapDocument::fromJson(map.toJson());
    CHECK(reloaded.placements().size() == map.placements().size());
    map.remove(*item);
    map.remove(*added);
    CHECK(toText(map.toJson()) == toText(DataProject(POKELIB_DATA_DIR).read("maps/route_1.json")));
}
