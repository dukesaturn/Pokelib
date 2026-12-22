#pragma once

#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace pokelib {

using TextParams = std::vector<std::pair<std::string, std::string>>;

class ILocalizationService {
public:
    virtual ~ILocalizationService() = default;

    virtual const std::string& language() const = 0;
    virtual const std::string& defaultLanguage() const = 0;
    virtual std::vector<std::string> languages() const = 0;
    virtual std::string languageName(std::string_view language) const = 0;
    virtual void setLanguage(std::string_view language) = 0;

    virtual bool has(std::string_view key) const = 0;
    virtual std::string text(std::string_view key, const TextParams& params = {}) const = 0;
};

}
