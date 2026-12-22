#include "pokelib/model/Bag.hpp"

#include <algorithm>
#include <stdexcept>

#include "pokelib/interfaces/IDataRepository.hpp"

namespace pokelib {

Bag::Bag(const IDataRepository& data, TrainerId ownerId)
    : data_(data), ownerId_(std::move(ownerId)) {}

int Bag::add(std::string_view itemId, int quantity) {
    if (quantity < 1) throw std::invalid_argument("quantity must be positive");
    const ItemData& item = data_.get().item(itemId);
    int& current = items_[item.id];
    const int added = std::min(quantity, item.maxStack - current);
    current += added;
    if (current == 0) items_.erase(item.id);
    return added;
}

bool Bag::canAdd(std::string_view itemId, int quantity) const {
    if (quantity < 1) throw std::invalid_argument("quantity must be positive");
    const ItemData& item = data_.get().item(itemId);
    return count(itemId) + quantity <= item.maxStack;
}

bool Bag::remove(std::string_view itemId, int quantity) {
    if (quantity < 1) throw std::invalid_argument("quantity must be positive");
    auto it = items_.find(itemId);
    if (it == items_.end() || it->second < quantity) return false;
    it->second -= quantity;
    if (it->second == 0) items_.erase(it);
    return true;
}

int Bag::count(std::string_view itemId) const {
    auto it = items_.find(itemId);
    return it == items_.end() ? 0 : it->second;
}

std::vector<BagEntry> Bag::pocket(ItemCategory category) const {
    std::vector<BagEntry> out;
    for (const auto& [id, quantity] : items_)
        if (data_.get().item(id).category == category) out.push_back({id, quantity});
    return out;
}

std::vector<BagEntry> Bag::entries() const {
    std::vector<BagEntry> out;
    for (const auto& [id, quantity] : items_) out.push_back({id, quantity});
    return out;
}

}
