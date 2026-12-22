#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "pokelib/core/JsonValue.hpp"

namespace pokelib::core {

class JsonError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

enum class JsonType { Null, Bool, Integer, Float, String, Array, Object };

class IJsonNode;
using JsonNodePtr = std::unique_ptr<const IJsonNode>;

class IJsonNode {
public:
    virtual ~IJsonNode() = default;

    virtual JsonType type() const = 0;

    virtual const std::string& path() const = 0;

    virtual std::size_t size() const = 0;

    virtual bool contains(std::string_view key) const = 0;

    virtual JsonNodePtr at(std::string_view key) const = 0;

    virtual JsonNodePtr at(std::size_t index) const = 0;

    virtual std::vector<JsonNodePtr> elements() const = 0;

    virtual std::vector<std::pair<std::string, JsonNodePtr>> members() const = 0;

    virtual std::string asString() const = 0;
    virtual std::int64_t asInt() const = 0;

    virtual double asDouble() const = 0;
    virtual bool asBool() const = 0;

    bool isNull() const { return type() == JsonType::Null; }
    bool isObject() const { return type() == JsonType::Object; }
    bool isArray() const { return type() == JsonType::Array; }

    std::string getString(std::string_view key) const { return at(key)->asString(); }
    std::int64_t getInt(std::string_view key) const { return at(key)->asInt(); }
    double getDouble(std::string_view key) const { return at(key)->asDouble(); }
    bool getBool(std::string_view key) const { return at(key)->asBool(); }

    std::string getStringOr(std::string_view key, std::string fallback) const {
        return contains(key) ? at(key)->asString() : std::move(fallback);
    }
    std::int64_t getIntOr(std::string_view key, std::int64_t fallback) const {
        return contains(key) ? at(key)->asInt() : fallback;
    }
    double getDoubleOr(std::string_view key, double fallback) const {
        return contains(key) ? at(key)->asDouble() : fallback;
    }
    bool getBoolOr(std::string_view key, bool fallback) const {
        return contains(key) ? at(key)->asBool() : fallback;
    }
};

class IJsonService {
public:
    virtual ~IJsonService() = default;

    virtual JsonNodePtr parse(std::string_view text) const = 0;

    virtual JsonNodePtr parseFile(const std::filesystem::path& file) const = 0;

    virtual std::string serialize(const JsonValue& value, bool pretty = true) const = 0;

    virtual void writeFile(const std::filesystem::path& file, const JsonValue& value) const = 0;
};

}
