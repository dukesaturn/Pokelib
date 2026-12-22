#pragma once

#include <filesystem>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "pokelib/core/CoreServices.hpp"

namespace pokelib::editor {

core::JsonValue toValue(const core::IJsonNode& node);

core::JsonValue readJsonFile(const std::filesystem::path& file);

core::JsonValue parseJson(const std::string& text);

void writeJsonFile(const std::filesystem::path& file, const core::JsonValue& value);

std::string toText(const core::JsonValue& value);

const core::JsonValue* member(const core::JsonValue& object, std::string_view key);

core::JsonValue withMember(const core::JsonValue& object, std::string_view key, core::JsonValue value);

core::JsonValue updated(const core::JsonValue& object, const std::vector<std::string>& path, std::optional<core::JsonValue> value);

}
