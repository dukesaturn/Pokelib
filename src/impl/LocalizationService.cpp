#include <algorithm>
#include <filesystem>
#include <map>

#include "Components.hpp"
#include "pokelib/model/OptionalRef.hpp"

namespace pokelib {
namespace impl {
namespace {

struct Language {
    std::string name;
    std::map<std::string, std::string, std::less<>> texts;
};

void flatten(const core::IJsonNode& node, const std::string& prefix,
             std::map<std::string, std::string, std::less<>>& out) {
    for (const auto& [name, child] : node.members()) {
        const std::string key = prefix.empty() ? name : prefix + "." + name;
        if (child->isObject())
            flatten(*child, key, out);
        else
            out[key] = child->asString();
    }
}

class LocalizationService final : public ILocalizationService {
public:
    LocalizationService(const core::IJsonService& json, const core::IResourceProvider& resources,
                        std::string defaultLanguage)
        : defaultLanguage_(std::move(defaultLanguage)), current_(defaultLanguage_) {
        for (const auto& file : resources.list("locales")) {
            if (!file.ends_with(".json")) continue;
            const std::string id = std::filesystem::path(file).stem().string();
            auto content = resources.read(file);
            if (!content) continue;
            try {
                auto root = json.parse(*content);
                Language lang;
                lang.name = root->getStringOr("name", id);
                flatten(*root->at("texts"), "", lang.texts);
                languages_.emplace(id, std::move(lang));
            } catch (const core::JsonError& e) {
                throw DataError(file + ": " + e.what());
            }
        }
        if (!languages_.contains(defaultLanguage_))
            throw DataError("missing locale file for default language: " + defaultLanguage_);
    }

    const std::string& language() const override { return current_; }
    const std::string& defaultLanguage() const override { return defaultLanguage_; }

    std::vector<std::string> languages() const override {
        std::vector<std::string> ids;
        for (const auto& [id, _] : languages_) ids.push_back(id);
        return ids;
    }

    std::string languageName(std::string_view language) const override {
        auto it = languages_.find(language);
        if (it == languages_.end()) throw DataError("unknown language: " + std::string(language));
        return it->second.name;
    }

    void setLanguage(std::string_view language) override {
        auto it = languages_.find(language);
        if (it == languages_.end()) throw DataError("unknown language: " + std::string(language));
        current_ = it->first;
    }

    bool has(std::string_view key) const override { return lookup(key).has_value(); }

    std::string text(std::string_view key, const TextParams& params) const override {
        const auto raw = lookup(key);
        if (!raw) return std::string(key);
        return substitute(raw->get(), params);
    }

private:
    OptionalRef<const std::string> lookup(std::string_view key) const {
        if (auto found = lookupIn(current_, key)) return found;
        return lookupIn(defaultLanguage_, key);
    }

    OptionalRef<const std::string> lookupIn(const std::string& language, std::string_view key) const {
        const auto& texts = languages_.find(language)->second.texts;
        auto it = texts.find(key);
        if (it == texts.end()) return std::nullopt;
        return std::cref(it->second);
    }

    static std::string substitute(const std::string& raw, const TextParams& params) {
        std::string out;
        for (std::size_t i = 0; i < raw.size();) {
            if (raw[i] == '{') {
                const std::size_t close = raw.find('}', i);
                if (close != std::string::npos) {
                    const std::string name = raw.substr(i + 1, close - i - 1);
                    auto it = std::find_if(params.begin(), params.end(),
                                           [&](const auto& p) { return p.first == name; });
                    if (it != params.end()) {
                        out += it->second;
                        i = close + 1;
                        continue;
                    }
                }
            }
            out.push_back(raw[i++]);
        }
        return out;
    }

    std::string defaultLanguage_;
    std::string current_;
    std::map<std::string, Language, std::less<>> languages_;
};

}
}

std::unique_ptr<ILocalizationService> createLocalizationService(
    const core::IJsonService& json, const core::IResourceProvider& resources, std::string defaultLanguage) {
    return std::make_unique<impl::LocalizationService>(json, resources, std::move(defaultLanguage));
}

}
