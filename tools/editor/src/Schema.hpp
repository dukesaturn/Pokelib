#pragma once

#include <map>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "pokelib/core/CoreServices.hpp"

namespace pokelib::editor {

using Lookups = std::map<std::string, std::vector<std::string>>;

enum class NodeKind { String, Int, Number, Bool, Choice, MultiChoice, Object, List, Map, Variant };

enum class ListLayout { Rows, Cards, Inline };

struct Node;
using NodePtr = std::shared_ptr<const Node>;

struct Field {
    std::string key;
    std::string label;
    NodePtr node;
    bool optional = false;
    bool readOnly = false;
    bool hidden = false;
};

struct Node {
    NodeKind kind = NodeKind::String;
    double min = 0;
    double max = 1000000;
    std::vector<std::string> choices;
    std::string source;
    bool editable = false;
    std::vector<Field> fields;
    NodePtr item;
    std::string keySource;
    ListLayout layout = ListLayout::Rows;
    std::vector<std::pair<std::string, NodePtr>> alternatives;
    std::string tag = "type";
    bool nullable = false;
    std::size_t minItems = 0;
    std::string unit;
};

namespace schema {

NodePtr text(bool singleChar = false);
NodePtr integer(double min, double max, std::string unit = {});
NodePtr number(double min, double max);
NodePtr boolean();
NodePtr choice(std::vector<std::string> choices, bool editable = false);
NodePtr ref(std::string source, bool editable = false);
NodePtr multi(std::string source, bool nullable = false);
NodePtr multiOf(std::vector<std::string> choices);
NodePtr object(std::vector<Field> fields);
NodePtr list(NodePtr item, ListLayout layout = ListLayout::Rows, std::size_t minItems = 0);
NodePtr map(std::string keySource, NodePtr value);
NodePtr variant(std::vector<std::pair<std::string, NodePtr>> alternatives);

Field field(std::string key, std::string label, NodePtr node);
Field optionalField(std::string key, std::string label, NodePtr node);
Field readOnlyField(std::string key, std::string label, NodePtr node);
Field hiddenField(std::string key, NodePtr node);

}

std::vector<std::string> optionsOf(const Node& node, const Lookups& lookups);

std::vector<std::string> conformance(const Node& node, const core::JsonValue& value, const Lookups& lookups,
                                     const std::string& path = "");

core::JsonValue defaultValue(const Node& node, const Lookups& lookups);

}
