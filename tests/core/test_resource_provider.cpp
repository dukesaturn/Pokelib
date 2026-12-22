#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <fstream>

#include "pokelib/core/CoreServices.hpp"

using namespace pokelib::core;

namespace {
bool contains(const std::vector<std::string>& v, const std::string& s) {
    return std::find(v.begin(), v.end(), s) != v.end();
}

struct TempDir {
    std::filesystem::path path = std::filesystem::temp_directory_path() / "pokelib_test_dir";
    TempDir() {
        std::filesystem::remove_all(path);
        std::filesystem::create_directories(path / "config");
    }
    ~TempDir() { std::filesystem::remove_all(path); }
    void write(const std::string& rel, const std::string& text) {
        std::ofstream(path / rel) << text;
    }
};
}

TEST_CASE("embedded: reads and lists the files in data/", "[resource]") {
    auto res = createEmbeddedResourceProvider();
    auto types = res->read("config/types.json");
    REQUIRE(types.has_value());
    CHECK(types->find("\"fire\"") != std::string::npos);
    CHECK_FALSE(res->read("config/nope.json").has_value());

    auto cfg = res->list("config");
    CHECK(contains(cfg, "config/types.json"));
    CHECK(contains(cfg, "config/natures.json"));
    CHECK(std::is_sorted(cfg.begin(), cfg.end()));
    CHECK(res->list("config/").size() == cfg.size());
    CHECK(res->list("nonexistent").empty());
}

TEST_CASE("directory: reading, listing and path traversal protection", "[resource]") {
    TempDir dir;
    dir.write("config/a.json", "{\"a\":1}");
    auto res = createDirectoryResourceProvider(dir.path);

    CHECK(res->read("config/a.json") == "{\"a\":1}");
    CHECK_FALSE(res->read("config/missing.json").has_value());
    CHECK_FALSE(res->read("../outside.json").has_value());
    CHECK_FALSE(res->read("/etc/passwd").has_value());
    CHECK(res->list("config") == std::vector<std::string>{"config/a.json"});
    CHECK(res->list("nonexistent").empty());
}

TEST_CASE("layered: the first layer takes precedence", "[resource]") {
    TempDir dir;
    dir.write("config/types.json", "{\"override\":true}");
    dir.write("config/extra.json", "{}");

    std::vector<std::unique_ptr<IResourceProvider>> layers;
    layers.push_back(createDirectoryResourceProvider(dir.path));
    layers.push_back(createEmbeddedResourceProvider());
    auto res = createLayeredResourceProvider(std::move(layers));

    CHECK(res->read("config/types.json") == "{\"override\":true}");
    CHECK(res->read("config/natures.json")->find("adamant") != std::string::npos);
    CHECK_FALSE(res->read("config/none.json").has_value());

    auto cfg = res->list("config");
    CHECK(contains(cfg, "config/extra.json"));
    CHECK(contains(cfg, "config/natures.json"));
    CHECK(std::count(cfg.begin(), cfg.end(), "config/types.json") == 1);
}
