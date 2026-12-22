#pragma once

#include <map>

#include "pokelib/core/CoreServices.hpp"

class MemoryResourceProvider final : public pokelib::core::IResourceProvider {
public:

    static MemoryResourceProvider fromEmbedded() {
        MemoryResourceProvider m;
        auto emb = pokelib::core::createEmbeddedResourceProvider();
        for (const auto& p : emb->list("")) m.files[p] = *emb->read(p);
        return m;
    }

    std::optional<std::string> read(std::string_view path) const override {
        auto it = files.find(std::string(path));
        if (it == files.end()) return std::nullopt;
        return it->second;
    }

    std::vector<std::string> list(std::string_view directory) const override {
        std::string prefix(directory);
        if (!prefix.empty() && prefix.back() != '/') prefix += '/';
        std::vector<std::string> out;
        for (const auto& [p, _] : files)
            if (p.starts_with(prefix)) out.push_back(p);
        return out;
    }

    std::map<std::string, std::string> files;
};
