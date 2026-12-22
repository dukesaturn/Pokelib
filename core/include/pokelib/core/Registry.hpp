#pragma once

#include <functional>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace pokelib::core {

template <typename Product, typename... Args>
class Registry {
public:
    using Factory = std::function<std::unique_ptr<Product>(Args...)>;

    void add(std::string id, Factory factory) {
        factories_.insert_or_assign(std::move(id), std::move(factory));
    }

    bool has(std::string_view id) const { return factories_.find(id) != factories_.end(); }

    std::vector<std::string> ids() const {
        std::vector<std::string> out;
        for (const auto& [id, factory] : factories_) out.push_back(id);
        return out;
    }

    std::unique_ptr<Product> create(std::string_view id, Args... args) const {
        auto it = factories_.find(id);
        if (it == factories_.end()) throw std::out_of_range("unknown id: " + std::string(id));
        return it->second(std::forward<Args>(args)...);
    }

private:
    std::map<std::string, Factory, std::less<>> factories_;
};

}
