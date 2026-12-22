#include "DataProject.hpp"

#include <algorithm>
#include <exception>

#include "JsonConvert.hpp"
#include "pokelib/Services.hpp"

namespace pokelib::editor {

namespace {

std::string stringOf(const core::JsonValue& object, std::string_view key) {
    for (const auto& [name, value] : object.asObject())
        if (name == key && value.isString()) return value.asString();
    return {};
}

int intOf(const core::JsonValue& object, std::string_view key) {
    for (const auto& [name, value] : object.asObject())
        if (name == key && value.isInteger()) return static_cast<int>(value.asInteger());
    return 0;
}

const core::JsonValue* memberOf(const core::JsonValue& object, std::string_view key) {
    for (const auto& [name, value] : object.asObject())
        if (name == key) return &value;
    return nullptr;
}

}

DataProject::DataProject(std::filesystem::path root) : root_(std::move(root)) {
    if (!std::filesystem::is_directory(root_)) throw std::invalid_argument("not a directory: " + root_.string());
}

std::vector<std::string> DataProject::files() const {
    std::vector<std::string> result;
    for (const auto& entry : std::filesystem::recursive_directory_iterator(root_)) {
        if (!entry.is_regular_file() || entry.path().extension() != ".json") continue;
        result.push_back(std::filesystem::relative(entry.path(), root_).generic_string());
    }
    std::ranges::sort(result);
    return result;
}

std::vector<std::string> DataProject::idsIn(const std::string& directory) const {
    std::vector<std::string> result;
    const std::string prefix = directory + "/";
    for (const auto& file : files())
        if (file.starts_with(prefix) && file.find('/', prefix.size()) == std::string::npos)
            result.push_back(std::filesystem::path(file).stem().string());
    return result;
}

namespace {

bool mentions(const core::JsonValue& value, const std::string& id) {
    if (value.isString()) return value.asString() == id;
    if (value.isArray()) {
        for (const auto& item : value.asArray())
            if (mentions(item, id)) return true;
    } else if (value.isObject()) {
        for (const auto& [key, item] : value.asObject())
            if (mentions(item, id)) return true;
    }
    return false;
}

}

std::vector<std::string> DataProject::filesUsing(const std::string& id, const std::string& exceptFile) const {
    std::vector<std::string> result;
    for (const auto& file : files()) {
        if (file == exceptFile || file.starts_with("locales/")) continue;
        try {
            if (mentions(read(file), id)) result.push_back(file);
        } catch (const std::exception&) {
            continue;
        }
    }
    return result;
}

core::JsonValue DataProject::read(const std::string& relative) const { return readJsonFile(root_ / relative); }

void DataProject::write(const std::string& relative, const core::JsonValue& value) const {
    writeJsonFile(root_ / relative, value);
}

WorldCatalog DataProject::catalog() const {
    WorldCatalog result;
    const core::JsonValue world = read("config/world.json");
    if (const auto* tiles = memberOf(world, "tiles"))
        for (const auto& tile : tiles->asArray()) {
            const std::string symbol = stringOf(tile, "symbol");
            if (symbol.size() != 1) continue;
            result.tiles.push_back(TileInfo{stringOf(tile, "id"), symbol[0], stringOf(tile, "kind")});
        }
    for (const auto& id : idsIn("buildings")) {
        const core::JsonValue building = read("buildings/" + id + ".json");
        BuildingInfo info;
        info.id = stringOf(building, "id");
        info.kind = stringOf(building, "kind");
        info.width = intOf(building, "width");
        info.height = intOf(building, "height");
        if (const auto* door = memberOf(building, "door")) {
            info.doorX = intOf(*door, "x");
            info.doorY = intOf(*door, "y");
        }
        if (const auto* facade = memberOf(building, "facade"))
            for (const auto& row : facade->asArray()) info.facade.push_back(row.asString());
        result.buildings.push_back(std::move(info));
    }
    result.trainerIds = idsIn("trainers");
    result.itemIds = idsIn("items");
    result.mapIds = idsIn("maps");
    return result;
}

Lookups DataProject::lookups() const {
    Lookups result;
    for (const auto& [name, directory] : std::vector<std::pair<std::string, std::string>>{
             {"species", "species"}, {"moves", "moves"}, {"items", "items"}, {"abilities", "abilities"},
             {"trainers", "trainers"}, {"shops", "shops"}, {"maps", "maps"}, {"buildings", "buildings"}})
        result[name] = idsIn(directory);

    auto idsOf = [&](const std::string& file, const std::string& key) {
        std::vector<std::string> ids;
        const core::JsonValue json = read(file);
        if (const auto* list = memberOf(json, key))
            for (const auto& item : list->asArray()) ids.push_back(stringOf(item, "id"));
        return ids;
    };
    result["types"] = idsOf("config/types.json", "types");
    result["natures"] = idsOf("config/natures.json", "natures");
    result["growthRates"] = idsOf("config/growth_rates.json", "growthRates");
    result["periods"] = idsOf("config/world.json", "timeOfDay");
    result["tileIds"] = idsOf("config/world.json", "tiles");

    const core::JsonValue world = read("config/world.json");
    if (const auto* kinds = memberOf(world, "buildingKinds"))
        for (const auto& k : kinds->asArray()) result["buildingKinds"].push_back(k.asString());
    if (const auto* flags = memberOf(world, "flags"))
        for (const auto& f : flags->asArray()) result["flags"].push_back(f.asString());
    if (const auto* tiles = memberOf(world, "tiles"))
        for (const auto& tile : tiles->asArray()) {
            const std::string kind = stringOf(tile, "encounter");
            if (!kind.empty() && std::ranges::find(result["encounterKinds"], kind) == result["encounterKinds"].end())
                result["encounterKinds"].push_back(kind);
        }
    for (const auto& itemId : idsIn("items")) {
        const core::JsonValue item = read("items/" + itemId + ".json");
        if (const auto* rod = memberOf(item, "rod")) {
            const std::string kind = stringOf(*rod, "encounter");
            if (!kind.empty() && std::ranges::find(result["encounterKinds"], kind) == result["encounterKinds"].end())
                result["encounterKinds"].push_back(kind);
        }
    }
    const core::JsonValue battle = read("config/battle.json");
    if (const auto* weathers = memberOf(battle, "weathers"))
        for (const auto& [name, value] : weathers->asObject()) result["weathers"].push_back(name);
    if (const auto* terrains = memberOf(battle, "terrains"))
        for (const auto& [name, value] : terrains->asObject()) result["terrains"].push_back(name);
    result["stats"] = {"hp", "attack", "defense", "spAttack", "spDefense", "speed"};
    result["statuses"] = {"burn", "freeze", "paralysis", "poison", "badPoison", "sleep"};
    if (const auto* custom = memberOf(battle, "customStatuses"))
        for (const auto& id : custom->asArray())
            if (id.isString()) result["statuses"].push_back(id.asString());
    for (const auto& id : result["trainers"]) {
        const std::string cls = stringOf(read("trainers/" + id + ".json"), "class");
        if (!cls.empty() && std::ranges::find(result["trainerClasses"], cls) == result["trainerClasses"].end())
            result["trainerClasses"].push_back(cls);
    }
    return result;
}

std::string DataProject::validate() const {
    try {
        GameOptions options;
        options.dataOverrideDirectory = root_;
        auto game = createGameContext(options);
        return {};
    } catch (const std::exception& e) {
        return e.what();
    }
}

}
