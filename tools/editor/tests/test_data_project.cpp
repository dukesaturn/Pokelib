#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>

#include <algorithm>
#include <filesystem>

#include "DataProject.hpp"
#include "JsonConvert.hpp"

using namespace pokelib;
using Catch::Matchers::ContainsSubstring;

namespace {

struct TempCopy {
    std::filesystem::path dir = std::filesystem::temp_directory_path() / "pokelib_editor_project_test";

    TempCopy() {
        std::filesystem::remove_all(dir);
        std::filesystem::copy(POKELIB_DATA_DIR, dir, std::filesystem::copy_options::recursive);
    }

    ~TempCopy() { std::filesystem::remove_all(dir); }
};

}

TEST_CASE("a project lists its json files", "[editor]") {
    editor::DataProject project(POKELIB_DATA_DIR);
    const auto files = project.files();
    CHECK(files.size() > 200);
    CHECK(std::ranges::find(files, "config/world.json") != files.end());
    CHECK(std::ranges::find(files, "maps/route_1.json") != files.end());
    CHECK(std::ranges::find(files, "locales/en.json") != files.end());
    CHECK(std::ranges::is_sorted(files));
    CHECK_THROWS(editor::DataProject("/definitely/not/here"));
}

TEST_CASE("ids come from the file names of a directory", "[editor]") {
    editor::DataProject project(POKELIB_DATA_DIR);
    const auto maps = project.idsIn("maps");
    CHECK(std::ranges::find(maps, "dawnbrook") != maps.end());
    CHECK(std::ranges::find(maps, "marlow_gym_inside") != maps.end());
    CHECK(project.idsIn("nothing").empty());
}

TEST_CASE("the catalog describes tiles, buildings, trainers and maps", "[editor]") {
    editor::DataProject project(POKELIB_DATA_DIR);
    const auto catalog = project.catalog();

    REQUIRE(catalog.tileBySymbol('~'));
    CHECK(catalog.tileBySymbol('~')->id == "water");
    CHECK(catalog.tileBySymbol('~')->kind == "water");
    CHECK_FALSE(catalog.tileBySymbol('#'));
    CHECK(catalog.firstWalkableSymbol() == '.');

    REQUIRE(catalog.building("professor_lab"));
    CHECK(catalog.building("professor_lab")->width == 10);
    CHECK(catalog.building("professor_lab")->height == 8);
    CHECK(catalog.building("professor_lab")->doorX == 5);
    CHECK(catalog.building("professor_lab")->doorY == 7);
    CHECK_FALSE(catalog.building("nothing"));

    CHECK(std::ranges::find(catalog.trainerIds, "leader_flint") != catalog.trainerIds.end());
    CHECK(std::ranges::find(catalog.mapIds, "route_1") != catalog.mapIds.end());
}

TEST_CASE("files that mention an id are found before it is deleted", "[editor]") {
    TempCopy copy;
    editor::DataProject project(copy.dir);
    const auto users = project.filesUsing("potion", "items/potion.json");
    CHECK(std::ranges::find(users, "maps/route_1.json") != users.end());
    CHECK(std::ranges::find(users, "items/potion.json") == users.end());
    CHECK(std::ranges::none_of(users, [](const std::string& f) { return f.starts_with("locales/"); }));
    CHECK(project.filesUsing("no_such_thing_anywhere", "").empty());
}

TEST_CASE("the shipped data validates", "[editor]") {
    editor::DataProject project(POKELIB_DATA_DIR);
    CHECK(project.validate().empty());
}

TEST_CASE("validation names the broken file", "[editor]") {
    TempCopy copy;
    editor::DataProject project(copy.dir);
    auto map = project.read("maps/route_1.json");
    auto text = editor::toText(map);
    const auto pos = text.find("\"marlow\"");
    REQUIRE(pos != std::string::npos);
    text.replace(pos, 8, "\"atlantis\"");
    editor::writeJsonFile(copy.dir / "maps/route_1.json", editor::parseJson(text));
    CHECK_THAT(project.validate(), ContainsSubstring("atlantis"));
}

TEST_CASE("files can be written and read back", "[editor]") {
    TempCopy copy;
    editor::DataProject project(copy.dir);
    auto value = core::JsonValue::object().set("b", core::JsonValue::integer(1)).set("a", core::JsonValue::integer(2));
    project.write("config/extra.json", value);
    const auto back = project.read("config/extra.json");
    CHECK(back.asObject()[0].first == "b");
}
