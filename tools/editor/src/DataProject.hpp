#pragma once

#include <filesystem>
#include <string>
#include <vector>

#include "MapDocument.hpp"
#include "Schema.hpp"

namespace pokelib::editor {

class DataProject {
public:
    explicit DataProject(std::filesystem::path root);

    const std::filesystem::path& root() const noexcept { return root_; }

    std::vector<std::string> files() const;
    std::vector<std::string> idsIn(const std::string& directory) const;

    std::vector<std::string> filesUsing(const std::string& id, const std::string& exceptFile) const;

    core::JsonValue read(const std::string& relative) const;
    void write(const std::string& relative, const core::JsonValue& value) const;

    WorldCatalog catalog() const;
    Lookups lookups() const;

    std::string validate() const;

private:
    std::filesystem::path root_;
};

}
