#pragma once

#include <functional>
#include <map>
#include <string>
#include <string_view>
#include <vector>

#include "pokelib/model/ItemData.hpp"
#include "pokelib/model/TrainerId.hpp"

namespace pokelib {

class IDataRepository;

struct BagEntry {
    std::string itemId;
    int quantity;
};

class Bag {
public:
    explicit Bag(const IDataRepository& data, TrainerId ownerId = {});

    const TrainerId& ownerId() const noexcept { return ownerId_; }
    void setOwnerId(TrainerId id) { ownerId_ = std::move(id); }

    int add(std::string_view itemId, int quantity = 1);
    bool canAdd(std::string_view itemId, int quantity = 1) const;
    bool remove(std::string_view itemId, int quantity = 1);

    int count(std::string_view itemId) const;
    bool has(std::string_view itemId) const { return count(itemId) > 0; }
    bool empty() const noexcept { return items_.empty(); }

    std::vector<BagEntry> pocket(ItemCategory category) const;
    std::vector<BagEntry> entries() const;

private:
    std::reference_wrapper<const IDataRepository> data_;
    TrainerId ownerId_;
    std::map<std::string, int, std::less<>> items_;
};

}
