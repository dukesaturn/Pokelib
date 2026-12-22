#include "pokelib/model/ItemData.hpp"

#include <array>

namespace pokelib {

namespace {
constexpr std::array<std::string_view, 9> kIds{"medicine", "ball", "machine", "hiddenMachine", "evolution",
                                                "battle",   "berry", "key",     "misc"};
}

std::string_view itemCategoryId(ItemCategory category) noexcept {
    return kIds[static_cast<std::size_t>(category)];
}

std::optional<ItemCategory> itemCategoryFromId(std::string_view id) noexcept {
    for (std::size_t i = 0; i < kIds.size(); ++i)
        if (kIds[i] == id) return static_cast<ItemCategory>(i);
    return std::nullopt;
}

}
