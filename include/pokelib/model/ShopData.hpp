#pragma once

#include <string>
#include <vector>

namespace pokelib {

struct ShopEntry {
    std::string itemId;
    int price = 0;
};

struct ShopData {
    std::string id;
    std::string nameKey;
    std::vector<ShopEntry> stock;
};

}
