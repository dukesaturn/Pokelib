#pragma once

#include "pokelib/core/IJsonService.hpp"

namespace pokelib::core::impl {

class NlohmannJsonService final : public IJsonService {
public:
    JsonNodePtr parse(std::string_view text) const override;
    JsonNodePtr parseFile(const std::filesystem::path& file) const override;
    std::string serialize(const JsonValue& value, bool pretty) const override;
    void writeFile(const std::filesystem::path& file, const JsonValue& value) const override;
};

}
