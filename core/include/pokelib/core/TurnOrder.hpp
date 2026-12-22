#pragma once

#include <algorithm>
#include <utility>
#include <vector>

namespace pokelib::core {

template <typename T>
class TurnOrder {
public:
    void add(T item, std::vector<int> keys) {
        entries_.push_back({std::move(item), std::move(keys), 0});
    }

    std::size_t size() const noexcept { return entries_.size(); }

    template <typename NextInt>
    std::vector<T> resolve(NextInt&& nextInt) {
        for (auto& entry : entries_) entry.tiebreak = nextInt(0, 1 << 20);
        std::stable_sort(entries_.begin(), entries_.end(), [](const Entry& a, const Entry& b) {
            if (a.keys != b.keys) return a.keys > b.keys;
            return a.tiebreak > b.tiebreak;
        });
        std::vector<T> ordered;
        ordered.reserve(entries_.size());
        for (auto& entry : entries_) ordered.push_back(std::move(entry.item));
        entries_.clear();
        return ordered;
    }

private:
    struct Entry {
        T item;
        std::vector<int> keys;
        int tiebreak;
    };

    std::vector<Entry> entries_;
};

}
