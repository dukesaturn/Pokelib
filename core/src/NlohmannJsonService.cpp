#include <functional>
#include "NlohmannJsonService.hpp"

#include <fstream>
#include <system_error>
#include <iterator>

#include <nlohmann/json.hpp>

#include "pokelib/core/CoreServices.hpp"

namespace pokelib::core {

std::unique_ptr<IJsonService> createJsonService() {
    return std::make_unique<impl::NlohmannJsonService>();
}

}

namespace pokelib::core::impl {
namespace {

using Json = nlohmann::ordered_json;
using RootPtr = std::shared_ptr<const Json>;

class Node final : public IJsonNode {
public:
    Node(RootPtr root, const Json& node, std::string path)
        : root_(std::move(root)), node_(node), path_(std::move(path)) {}

    JsonType type() const override {
        switch (node_.get().type()) {
            case Json::value_t::null: return JsonType::Null;
            case Json::value_t::boolean: return JsonType::Bool;
            case Json::value_t::number_integer:
            case Json::value_t::number_unsigned: return JsonType::Integer;
            case Json::value_t::number_float: return JsonType::Float;
            case Json::value_t::string: return JsonType::String;
            case Json::value_t::array: return JsonType::Array;
            case Json::value_t::object: return JsonType::Object;
            default: return JsonType::Null;
        }
    }

    const std::string& path() const override { return path_; }

    std::size_t size() const override {
        return (node_.get().is_array() || node_.get().is_object()) ? node_.get().size() : 0;
    }

    bool contains(std::string_view key) const override {
        return node_.get().is_object() && node_.get().contains(std::string(key));
    }

    JsonNodePtr at(std::string_view key) const override {
        if (!node_.get().is_object()) fail("expected object, found " + typeName());
        auto it = node_.get().find(std::string(key));
        if (it == node_.get().end()) fail("missing key '" + std::string(key) + "'");
        return child(*it, path_ + "/" + std::string(key));
    }

    JsonNodePtr at(std::size_t index) const override {
        if (!node_.get().is_array()) fail("expected array, found " + typeName());
        if (index >= node_.get().size()) fail("index " + std::to_string(index) + " out of range");
        return child(node_.get()[index], path_ + "/" + std::to_string(index));
    }

    std::vector<JsonNodePtr> elements() const override {
        if (!node_.get().is_array()) fail("expected array, found " + typeName());
        std::vector<JsonNodePtr> out;
        out.reserve(node_.get().size());
        for (std::size_t i = 0; i < node_.get().size(); ++i) out.push_back(at(i));
        return out;
    }

    std::vector<std::pair<std::string, JsonNodePtr>> members() const override {
        if (!node_.get().is_object()) fail("expected object, found " + typeName());
        std::vector<std::pair<std::string, JsonNodePtr>> out;
        out.reserve(node_.get().size());
        for (auto it = node_.get().begin(); it != node_.get().end(); ++it)
            out.emplace_back(it.key(), child(*it, path_ + "/" + it.key()));
        return out;
    }

    std::string asString() const override {
        if (!node_.get().is_string()) fail("expected string, found " + typeName());
        return node_.get().get<std::string>();
    }

    std::int64_t asInt() const override {
        if (!node_.get().is_number_integer()) fail("expected integer, found " + typeName());
        if (node_.get().is_number_unsigned() &&
            node_.get().get<std::uint64_t>() > static_cast<std::uint64_t>(INT64_MAX))
            fail("integer out of range");
        return node_.get().get<std::int64_t>();
    }

    double asDouble() const override {
        if (!node_.get().is_number()) fail("expected number, found " + typeName());
        return node_.get().get<double>();
    }

    bool asBool() const override {
        if (!node_.get().is_boolean()) fail("expected boolean, found " + typeName());
        return node_.get().get<bool>();
    }

private:
    std::string typeName() const { return node_.get().type_name(); }

    [[noreturn]] void fail(const std::string& msg) const {
        throw JsonError((path_.empty() ? "/" : path_) + ": " + msg);
    }

    JsonNodePtr child(const Json& n, std::string p) const {
        return std::make_unique<Node>(root_, n, std::move(p));
    }

    RootPtr root_;
    std::reference_wrapper<const Json> node_;
    std::string path_;
};

Json toJson(const JsonValue& value) {
    if (value.isBool()) return value.asBool();
    if (value.isInteger()) return value.asInteger();
    if (value.isNumber()) return value.asNumber();
    if (value.isString()) return value.asString();
    if (value.isArray()) {
        Json out = Json::array();
        for (const auto& item : value.asArray()) out.push_back(toJson(item));
        return out;
    }
    if (value.isObject()) {
        Json out = Json::object();
        for (const auto& [key, item] : value.asObject()) out[key] = toJson(item);
        return out;
    }
    return nullptr;
}

JsonNodePtr makeRoot(Json&& doc) {
    auto root = std::make_shared<const Json>(std::move(doc));
    const Json& ref = *root;
    return std::make_unique<Node>(std::move(root), ref, "");
}

}

JsonNodePtr NlohmannJsonService::parse(std::string_view text) const {
    try {
        return makeRoot(Json::parse(text.begin(), text.end()));
    } catch (const Json::parse_error& e) {
        throw JsonError(std::string("JSON parse error: ") + e.what());
    }
}

JsonNodePtr NlohmannJsonService::parseFile(const std::filesystem::path& file) const {
    std::ifstream in(file, std::ios::binary);
    if (!in) throw JsonError("cannot open JSON file: " + file.string());
    std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    try {
        return parse(text);
    } catch (const JsonError& e) {
        throw JsonError(file.string() + ": " + e.what());
    }
}

std::string NlohmannJsonService::serialize(const JsonValue& value, bool pretty) const {
    return toJson(value).dump(pretty ? 2 : -1);
}

void NlohmannJsonService::writeFile(const std::filesystem::path& file, const JsonValue& value) const {
    std::filesystem::path temporary = file;
    temporary += ".tmp";
    {
        std::ofstream out(temporary, std::ios::binary | std::ios::trunc);
        if (!out) throw JsonError("cannot write JSON file: " + file.string());
        out << serialize(value, true) << '\n';
        out.flush();
        if (!out) throw JsonError("failed writing JSON file: " + file.string());
    }
    std::error_code error;
    std::filesystem::rename(temporary, file, error);
    if (error) {
        std::filesystem::remove(temporary, error);
        throw JsonError("cannot replace JSON file: " + file.string());
    }
}

}
