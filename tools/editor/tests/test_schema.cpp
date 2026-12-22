#include <catch2/catch_test_macros.hpp>

#include <algorithm>

#include "Categories.hpp"
#include "DataProject.hpp"
#include "LocaleStore.hpp"
#include "JsonConvert.hpp"

using namespace pokelib;
using namespace pokelib::editor;

namespace {

Lookups lookups() { return DataProject(POKELIB_DATA_DIR).lookups(); }

}

TEST_CASE("lookups list what the data contains", "[editor]") {
    const auto l = lookups();
    CHECK(std::ranges::find(l.at("species"), "pikachu") != l.at("species").end());
    CHECK(std::ranges::find(l.at("types"), "electric") != l.at("types").end());
    CHECK(std::ranges::find(l.at("encounterKinds"), "grass") != l.at("encounterKinds").end());
    CHECK(std::ranges::find(l.at("weathers"), "rain") != l.at("weathers").end());
    CHECK(std::ranges::find(l.at("periods"), "dawn") != l.at("periods").end());
    CHECK(std::ranges::find(l.at("flags"), "beat_flint") != l.at("flags").end());
    CHECK(std::ranges::find(l.at("trainerClasses"), "rival") != l.at("trainerClasses").end());
    CHECK(l.at("types").size() == 18);
}

TEST_CASE("every entity file conforms to the schema of its category", "[editor]") {
    DataProject project(POKELIB_DATA_DIR);
    const auto l = project.lookups();
    std::size_t checked = 0;
    for (const auto& category : categories()) {
        if (category.kind != PageKind::Entities || category.directory == "maps") continue;
        for (const auto& id : project.idsIn(category.directory)) {
            const auto problems = conformance(*category.schema, project.read(category.directory + "/" + id + ".json"), l, category.directory + "/" + id);
            INFO(category.id << " " << id);
            for (const auto& problem : problems) INFO(problem);
            CHECK(problems.empty());
            ++checked;
        }
    }
    CHECK(checked > 100);
}

TEST_CASE("every settings file conforms to its schema", "[editor]") {
    DataProject project(POKELIB_DATA_DIR);
    const auto l = project.lookups();
    for (const auto& category : categories()) {
        if (category.kind != PageKind::Settings) continue;
        const auto problems = conformance(*category.schema, project.read(category.file), l, category.file);
        INFO(category.id);
        for (const auto& problem : problems) INFO(problem);
        CHECK(problems.empty());
    }
}

TEST_CASE("a default value conforms to its schema", "[editor]") {
    const auto l = lookups();
    for (const auto& category : categories()) {
        if (category.kind != PageKind::Entities || category.directory == "maps") continue;
        const auto value = defaultValue(*category.schema, l);
        INFO(category.id);
        auto problems = conformance(*category.schema, value, l);
        std::erase_if(problems, [](const std::string& p) { return p.find("missing key") != std::string::npos; });
        for (const auto& problem : problems) INFO(problem);
        CHECK(problems.empty());
    }
}

TEST_CASE("the schema rejects data that does not fit", "[editor]") {
    const auto l = lookups();
    const auto& species = *findCategory("species")->schema;
    auto json = DataProject(POKELIB_DATA_DIR).read("species/pikachu.json");
    auto text = toText(json);
    auto replaced = [&](const std::string& from, const std::string& to) {
        auto copy = text;
        copy.replace(copy.find(from), from.size(), to);
        return parseJson(copy);
    };
    CHECK_FALSE(conformance(species, replaced("\"electric\"", "\"cosmic\""), l).empty());
    CHECK_FALSE(conformance(species, replaced("\"dex\"", "\"index\""), l).empty());
    CHECK_FALSE(conformance(species, replaced("\"dex\": 25", "\"dex\": \"x\""), l).empty());
    CHECK_FALSE(conformance(species, replaced("\"dex\": 25", "\"dex\": 0"), l).empty());
}

TEST_CASE("levels are not limited to 100 in the forms", "[editor]") {
    const auto l = lookups();
    auto text = toText(DataProject(POKELIB_DATA_DIR).read("config/game.json"));
    const auto pos = text.find("\"maxLevel\": 100");
    REQUIRE(pos != std::string::npos);
    text.replace(pos, 15, "\"maxLevel\": 250");
    CHECK(conformance(*findCategory("game")->schema, parseJson(text), l).empty());

    auto species = toText(DataProject(POKELIB_DATA_DIR).read("species/pikachu.json"));
    const auto level = species.find("\"level\": ");
    REQUIRE(level != std::string::npos);
    const auto end = species.find_first_not_of("0123456789", level + 9);
    species.replace(level + 9, end - level - 9, "180");
    CHECK(conformance(*findCategory("species")->schema, parseJson(species), l).empty());
}

TEST_CASE("every text binding of the shipped data exists in every language", "[editor]") {
    DataProject project(POKELIB_DATA_DIR);
    LocaleStore locales(std::filesystem::path(POKELIB_DATA_DIR) / "locales");
    REQUIRE(locales.languages().size() == 2);
    for (const auto& category : categories()) {
        if (category.kind != PageKind::Entities) continue;
        for (const auto& id : project.idsIn(category.directory)) {
            const auto json = project.read(category.directory + "/" + id + ".json");
            std::string nameKey;
            for (const auto& [key, value] : json.asObject())
                if (key == "nameKey" && value.isString()) nameKey = value.asString();
            for (const auto& binding : category.bindings) {
                if (!binding.jsonField.empty()) continue;
                const auto path = expandPath(binding.path, id, nameKey);
                for (const auto& language : locales.languages()) {
                    INFO(category.id << " " << id << " " << path << " " << language);
                    CHECK(locales.text(language, path).has_value());
                }
            }
        }
    }
}

TEST_CASE("locale texts can be changed and removed", "[editor]") {
    const auto dir = std::filesystem::temp_directory_path() / "pokelib_editor_locale_test";
    std::filesystem::remove_all(dir);
    std::filesystem::copy(std::filesystem::path(POKELIB_DATA_DIR) / "locales", dir, std::filesystem::copy_options::recursive);
    {
        LocaleStore locales(dir);
        CHECK(locales.text("en", "species.pikachu") == "Pikachu");
        CHECK_FALSE(locales.modified());
        locales.setText("en", "species.pikachu", "Pika");
        locales.setText("en", "species.newmon", "New");
        locales.setText("it", "extra.deep.key", "x");
        CHECK(locales.modified());
        locales.save();
    }
    {
        LocaleStore locales(dir);
        CHECK(locales.text("en", "species.pikachu") == "Pika");
        CHECK(locales.text("en", "species.newmon") == "New");
        CHECK(locales.text("it", "extra.deep.key") == "x");
        CHECK_FALSE(locales.text("it", "species.newmon").has_value());
        locales.erase("species.newmon");
        locales.erase("extra.deep.key");
        locales.save();
    }
    {
        LocaleStore locales(dir);
        CHECK_FALSE(locales.text("en", "species.newmon").has_value());
        CHECK_FALSE(locales.text("it", "extra.deep.key").has_value());
        CHECK(locales.childKeys("trainer_class").size() == 9);
    }
    std::filesystem::remove_all(dir);
}

TEST_CASE("saving untouched locales changes nothing", "[editor]") {
    const auto dir = std::filesystem::temp_directory_path() / "pokelib_editor_locale_same";
    std::filesystem::remove_all(dir);
    std::filesystem::copy(std::filesystem::path(POKELIB_DATA_DIR) / "locales", dir, std::filesystem::copy_options::recursive);
    LocaleStore locales(dir);
    locales.save();
    for (const auto& language : {"en", "it"})
        CHECK(toText(readJsonFile(dir / (std::string(language) + ".json"))) ==
              toText(readJsonFile(std::filesystem::path(POKELIB_DATA_DIR) / "locales" / (std::string(language) + ".json"))));
    std::filesystem::remove_all(dir);
}

TEST_CASE("the editor schema knows the machine moves and the obedience level", "[editor]") {
    const auto& species = *findCategory("species")->schema;
    const auto& trainers = *findCategory("trainers")->schema;
    const auto l = lookups();
    auto text = toText(DataProject(POKELIB_DATA_DIR).read("species/pikachu.json"));
    CHECK(text.find("\"machines\"") != std::string::npos);
    CHECK(conformance(species, parseJson(text), l).empty());
    auto leader = toText(DataProject(POKELIB_DATA_DIR).read("trainers/leader_flint.json"));
    CHECK(leader.find("\"obedienceLevel\"") != std::string::npos);
    CHECK(conformance(trainers, parseJson(leader), l).empty());
}

TEST_CASE("the editor schema knows custom statuses", "[editor]") {
    const auto l = lookups();
    auto text = toText(DataProject(POKELIB_DATA_DIR).read("config/battle.json"));
    const auto pos = text.find("\"stabMultiplier\"");
    REQUIRE(pos != std::string::npos);
    text.insert(pos, "\"customStatuses\": [\"drowsy\"], ");
    CHECK(conformance(*findCategory("battle")->schema, parseJson(text), l).empty());
}
