#pragma once

#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace pokelib::core {

class IResourceProvider {
public:
    virtual ~IResourceProvider() = default;

    virtual std::optional<std::string> read(std::string_view path) const = 0;

    virtual std::vector<std::string> list(std::string_view directory) const = 0;
};

}
