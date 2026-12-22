#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include <utility>
#include <variant>
#include <vector>

namespace pokelib::core {

class JsonValue {
public:
    using Array = std::vector<JsonValue>;
    using Object = std::vector<std::pair<std::string, JsonValue>>;

    JsonValue() = default;

    static JsonValue null() { return JsonValue(); }
    static JsonValue boolean(bool value) { return JsonValue(Storage(value)); }
    static JsonValue integer(std::int64_t value) { return JsonValue(Storage(value)); }
    static JsonValue number(double value) { return JsonValue(Storage(value)); }
    static JsonValue string(std::string_view value) { return JsonValue(Storage(std::string(value))); }
    static JsonValue array() { return JsonValue(Storage(Array{})); }
    static JsonValue object() { return JsonValue(Storage(Object{})); }

    JsonValue& push(JsonValue value) {
        std::get<Array>(storage_).push_back(std::move(value));
        return *this;
    }

    JsonValue& set(std::string_view key, JsonValue value) {
        std::get<Object>(storage_).emplace_back(std::string(key), std::move(value));
        return *this;
    }

    bool isNull() const noexcept { return std::holds_alternative<std::monostate>(storage_); }
    bool isBool() const noexcept { return std::holds_alternative<bool>(storage_); }
    bool isInteger() const noexcept { return std::holds_alternative<std::int64_t>(storage_); }
    bool isNumber() const noexcept { return std::holds_alternative<double>(storage_); }
    bool isString() const noexcept { return std::holds_alternative<std::string>(storage_); }
    bool isArray() const noexcept { return std::holds_alternative<Array>(storage_); }
    bool isObject() const noexcept { return std::holds_alternative<Object>(storage_); }

    bool asBool() const { return std::get<bool>(storage_); }
    std::int64_t asInteger() const { return std::get<std::int64_t>(storage_); }
    double asNumber() const { return std::get<double>(storage_); }
    const std::string& asString() const { return std::get<std::string>(storage_); }
    const Array& asArray() const { return std::get<Array>(storage_); }
    const Object& asObject() const { return std::get<Object>(storage_); }

private:
    using Storage = std::variant<std::monostate, bool, std::int64_t, double, std::string, Array, Object>;

    explicit JsonValue(Storage storage) : storage_(std::move(storage)) {}

    Storage storage_;
};

}
