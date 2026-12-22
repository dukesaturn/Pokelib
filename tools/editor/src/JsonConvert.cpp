#include "JsonConvert.hpp"

namespace pokelib::editor {

core::JsonValue toValue(const core::IJsonNode& node) {
    switch (node.type()) {
        case core::JsonType::Null: return core::JsonValue::null();
        case core::JsonType::Bool: return core::JsonValue::boolean(node.asBool());
        case core::JsonType::Integer: return core::JsonValue::integer(node.asInt());
        case core::JsonType::Float: return core::JsonValue::number(node.asDouble());
        case core::JsonType::String: return core::JsonValue::string(node.asString());
        case core::JsonType::Array: {
            core::JsonValue array = core::JsonValue::array();
            for (const auto& element : node.elements()) array.push(toValue(*element));
            return array;
        }
        case core::JsonType::Object: {
            core::JsonValue object = core::JsonValue::object();
            for (const auto& [key, member] : node.members()) object.set(key, toValue(*member));
            return object;
        }
    }
    return core::JsonValue::null();
}

core::JsonValue readJsonFile(const std::filesystem::path& file) {
    return toValue(*core::createJsonService()->parseFile(file));
}

core::JsonValue parseJson(const std::string& text) {
    return toValue(*core::createJsonService()->parse(text));
}

void writeJsonFile(const std::filesystem::path& file, const core::JsonValue& value) {
    core::createJsonService()->writeFile(file, value);
}

std::string toText(const core::JsonValue& value) {
    return core::createJsonService()->serialize(value, true);
}

const core::JsonValue* member(const core::JsonValue& object, std::string_view key) {
    if (!object.isObject()) return nullptr;
    for (const auto& [name, value] : object.asObject())
        if (name == key) return &value;
    return nullptr;
}

core::JsonValue withMember(const core::JsonValue& object, std::string_view key, core::JsonValue value) {
    core::JsonValue result = core::JsonValue::object();
    bool done = false;
    for (const auto& [name, existing] : object.asObject()) {
        if (name == key) {
            result.set(name, value);
            done = true;
        } else {
            result.set(name, existing);
        }
    }
    if (!done) result.set(key, std::move(value));
    return result;
}

core::JsonValue updated(const core::JsonValue& object, const std::vector<std::string>& path, std::optional<core::JsonValue> value) {
    if (path.empty()) return object;
    const std::string& key = path.front();
    if (path.size() == 1) {
        if (value) return withMember(object, key, std::move(*value));
        core::JsonValue result = core::JsonValue::object();
        for (const auto& [name, existing] : object.asObject())
            if (name != key) result.set(name, existing);
        return result;
    }
    const core::JsonValue* child = member(object, key);
    const core::JsonValue base = child && child->isObject() ? *child : core::JsonValue::object();
    const std::vector<std::string> rest(path.begin() + 1, path.end());
    core::JsonValue inner = updated(base, rest, std::move(value));
    if (inner.asObject().empty()) return updated(object, {key}, std::nullopt);
    return withMember(object, key, std::move(inner));
}

}
