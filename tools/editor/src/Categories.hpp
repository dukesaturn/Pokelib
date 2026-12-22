#pragma once

#include <string>
#include <vector>

#include "Schema.hpp"

namespace pokelib::editor {

enum class PageKind { Entities, Settings, Maps, Types, Texts, Raw };

struct TextBinding {
    std::string label;
    std::string path;
    std::string jsonField;
};

struct Category {
    std::string id;
    std::string title;
    std::string group;
    std::string noun;
    PageKind kind = PageKind::Entities;
    std::string directory;
    std::string file;
    NodePtr schema;
    std::vector<TextBinding> bindings;
    std::string nameKeyTemplate;
    bool hasInterior = false;
};

const std::vector<Category>& categories();

const Category* findCategory(std::string_view id);

std::string expandPath(const std::string& pattern, const std::string& id, const std::string& nameKey);

}
