#include "Schema.hpp"

#include <algorithm>

namespace pokelib::editor {

using core::JsonValue;

namespace schema {

namespace {

NodePtr make(Node node) { return std::make_shared<const Node>(std::move(node)); }

}

NodePtr text(bool singleChar) {
    Node n;
    n.kind = NodeKind::String;
    if (singleChar) n.max = 1;
    return make(std::move(n));
}

NodePtr integer(double min, double max, std::string unit) {
    Node n;
    n.kind = NodeKind::Int;
    n.min = min;
    n.max = max;
    n.unit = std::move(unit);
    return make(std::move(n));
}

NodePtr number(double min, double max) {
    Node n;
    n.kind = NodeKind::Number;
    n.min = min;
    n.max = max;
    return make(std::move(n));
}

NodePtr boolean() {
    Node n;
    n.kind = NodeKind::Bool;
    return make(std::move(n));
}

NodePtr choice(std::vector<std::string> choices, bool editable) {
    Node n;
    n.kind = NodeKind::Choice;
    n.choices = std::move(choices);
    n.editable = editable;
    return make(std::move(n));
}

NodePtr ref(std::string source, bool editable) {
    Node n;
    n.kind = NodeKind::Choice;
    n.source = std::move(source);
    n.editable = editable;
    return make(std::move(n));
}

NodePtr multi(std::string source, bool nullable) {
    Node n;
    n.kind = NodeKind::MultiChoice;
    n.source = std::move(source);
    n.nullable = nullable;
    return make(std::move(n));
}

NodePtr multiOf(std::vector<std::string> choices) {
    Node n;
    n.kind = NodeKind::MultiChoice;
    n.choices = std::move(choices);
    return make(std::move(n));
}

NodePtr object(std::vector<Field> fields) {
    Node n;
    n.kind = NodeKind::Object;
    n.fields = std::move(fields);
    return make(std::move(n));
}

NodePtr list(NodePtr item, ListLayout layout, std::size_t minItems) {
    Node n;
    n.kind = NodeKind::List;
    n.item = std::move(item);
    n.layout = layout;
    n.minItems = minItems;
    return make(std::move(n));
}

NodePtr map(std::string keySource, NodePtr value) {
    Node n;
    n.kind = NodeKind::Map;
    n.keySource = std::move(keySource);
    n.item = std::move(value);
    return make(std::move(n));
}

NodePtr variant(std::vector<std::pair<std::string, NodePtr>> alternatives) {
    Node n;
    n.kind = NodeKind::Variant;
    n.alternatives = std::move(alternatives);
    return make(std::move(n));
}

Field field(std::string key, std::string label, NodePtr node) { return Field{std::move(key), std::move(label), std::move(node)}; }

Field optionalField(std::string key, std::string label, NodePtr node) {
    Field f{std::move(key), std::move(label), std::move(node)};
    f.optional = true;
    return f;
}

Field readOnlyField(std::string key, std::string label, NodePtr node) {
    Field f{std::move(key), std::move(label), std::move(node)};
    f.readOnly = true;
    return f;
}

Field hiddenField(std::string key, NodePtr node) {
    Field f{key, key, std::move(node)};
    f.optional = true;
    f.hidden = true;
    return f;
}

}

std::vector<std::string> optionsOf(const Node& node, const Lookups& lookups) {
    if (!node.source.empty()) {
        const auto it = lookups.find(node.source);
        return it == lookups.end() ? std::vector<std::string>{} : it->second;
    }
    return node.choices;
}

namespace {

const JsonValue* find(const JsonValue::Object& object, std::string_view key) {
    for (const auto& [name, value] : object)
        if (name == key) return &value;
    return nullptr;
}

bool contains(const std::vector<std::string>& options, const std::string& value) {
    return std::ranges::find(options, value) != options.end();
}

void check(const Node& node, const JsonValue& value, const Lookups& lookups, const std::string& path,
           std::vector<std::string>& problems);

void checkChoice(const Node& node, const std::string& value, const Lookups& lookups, const std::string& path,
                 std::vector<std::string>& problems) {
    if (node.editable) return;
    if (!contains(optionsOf(node, lookups), value)) problems.push_back(path + ": '" + value + "' is not a valid choice");
}

void checkObject(const Node& node, const JsonValue::Object& object, const Lookups& lookups, const std::string& path,
                 std::vector<std::string>& problems, std::string_view ignoredKey = {}) {
    for (const auto& [key, value] : object) {
        if (key == ignoredKey) continue;
        const auto it = std::ranges::find_if(node.fields, [&](const Field& f) { return f.key == key; });
        if (it == node.fields.end()) {
            problems.push_back(path + ": unknown key '" + key + "'");
            continue;
        }
        check(*it->node, value, lookups, path + "/" + key, problems);
    }
    for (const auto& f : node.fields)
        if (!f.optional && !find(object, f.key)) problems.push_back(path + ": missing key '" + f.key + "'");
}

void check(const Node& node, const JsonValue& value, const Lookups& lookups, const std::string& path,
           std::vector<std::string>& problems) {
    if (value.isNull() && node.nullable) return;
    switch (node.kind) {
        case NodeKind::String:
            if (!value.isString()) problems.push_back(path + ": expected a string");
            break;
        case NodeKind::Int:
            if (!value.isInteger()) problems.push_back(path + ": expected an integer");
            else if (value.asInteger() < node.min || value.asInteger() > node.max)
                problems.push_back(path + ": " + std::to_string(value.asInteger()) + " is outside the range");
            break;
        case NodeKind::Number:
            if (!value.isNumber() && !value.isInteger()) problems.push_back(path + ": expected a number");
            break;
        case NodeKind::Bool:
            if (!value.isBool()) problems.push_back(path + ": expected a boolean");
            break;
        case NodeKind::Choice:
            if (!value.isString()) problems.push_back(path + ": expected a string");
            else checkChoice(node, value.asString(), lookups, path, problems);
            break;
        case NodeKind::MultiChoice:
            if (value.isString()) {
                checkChoice(node, value.asString(), lookups, path, problems);
            } else if (!value.isArray()) {
                problems.push_back(path + ": expected a list");
            } else {
                for (const auto& item : value.asArray()) {
                    if (!item.isString()) problems.push_back(path + ": expected strings");
                    else checkChoice(node, item.asString(), lookups, path, problems);
                }
            }
            break;
        case NodeKind::Object:
            if (!value.isObject()) problems.push_back(path + ": expected an object");
            else checkObject(node, value.asObject(), lookups, path, problems);
            break;
        case NodeKind::List:
            if (!value.isArray()) {
                problems.push_back(path + ": expected a list");
            } else {
                std::size_t i = 0;
                for (const auto& item : value.asArray()) check(*node.item, item, lookups, path + "/" + std::to_string(i++), problems);
            }
            break;
        case NodeKind::Map:
            if (!value.isObject()) {
                problems.push_back(path + ": expected an object");
            } else {
                for (const auto& [key, item] : value.asObject()) {
                    if (!node.keySource.empty() && !contains(lookups.contains(node.keySource) ? lookups.at(node.keySource) : std::vector<std::string>{}, key))
                        problems.push_back(path + ": '" + key + "' is not a valid key");
                    check(*node.item, item, lookups, path + "/" + key, problems);
                }
            }
            break;
        case NodeKind::Variant: {
            if (!value.isObject()) {
                problems.push_back(path + ": expected an object");
                break;
            }
            const JsonValue* tag = find(value.asObject(), node.tag);
            if (!tag || !tag->isString()) {
                problems.push_back(path + ": missing '" + node.tag + "'");
                break;
            }
            const auto it = std::ranges::find_if(node.alternatives, [&](const auto& a) { return a.first == tag->asString(); });
            if (it == node.alternatives.end()) problems.push_back(path + ": unknown " + node.tag + " '" + tag->asString() + "'");
            else checkObject(*it->second, value.asObject(), lookups, path, problems, node.tag);
            break;
        }
    }
}

}

std::vector<std::string> conformance(const Node& node, const JsonValue& value, const Lookups& lookups,
                                     const std::string& path) {
    std::vector<std::string> problems;
    check(node, value, lookups, path, problems);
    return problems;
}

JsonValue defaultValue(const Node& node, const Lookups& lookups) {
    switch (node.kind) {
        case NodeKind::String: return JsonValue::string("");
        case NodeKind::Int: return JsonValue::integer(static_cast<std::int64_t>(std::clamp(0.0, node.min, node.max)));
        case NodeKind::Number: return JsonValue::number(std::clamp(0.0, node.min, node.max));
        case NodeKind::Bool: return JsonValue::boolean(false);
        case NodeKind::Choice: {
            const auto options = optionsOf(node, lookups);
            return JsonValue::string(options.empty() ? std::string() : options.front());
        }
        case NodeKind::MultiChoice: return JsonValue::array();
        case NodeKind::Object: {
            JsonValue object = JsonValue::object();
            for (const auto& f : node.fields)
                if (!f.optional) object.set(f.key, defaultValue(*f.node, lookups));
            return object;
        }
        case NodeKind::List: {
            JsonValue array = JsonValue::array();
            for (std::size_t i = 0; i < node.minItems; ++i) array.push(defaultValue(*node.item, lookups));
            return array;
        }
        case NodeKind::Map: return JsonValue::object();
        case NodeKind::Variant: {
            const auto& first = node.alternatives.front();
            JsonValue object = JsonValue::object();
            object.set(node.tag, JsonValue::string(first.first));
            for (const auto& f : first.second->fields)
                if (!f.optional) object.set(f.key, defaultValue(*f.node, lookups));
            return object;
        }
    }
    return JsonValue::null();
}

}
