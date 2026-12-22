#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "pokelib/model/Bag.hpp"
#include "pokelib/model/ItemData.hpp"
#include "pokelib/model/Pokemon.hpp"
#include "pokelib/model/Trainer.hpp"

namespace pokelib {

struct ItemUseContext {
    std::optional<std::size_t> moveSlot;
    std::optional<std::size_t> replaceMoveSlot;
};

struct ItemUseResult {
    bool used = false;
    std::vector<std::string> messages;
    std::optional<LevelUpResult> levelUp;
    std::optional<std::string> evolvedInto;
};

class IItemService {
public:
    virtual ~IItemService() = default;

    virtual bool canUse(const ItemData& item, const Pokemon& target,
                        const ItemUseContext& context = {}) const = 0;
    virtual ItemUseResult use(const ItemData& item, Pokemon& target,
                              const ItemUseContext& context = {}) const = 0;
    virtual ItemUseResult useFromBag(Bag& bag, std::string_view itemId, Pokemon& target,
                                     const ItemUseContext& context = {}) const = 0;
    virtual ItemUseResult useOnParty(Player& player, std::string_view itemId, std::size_t partyIndex,
                                     const ItemUseContext& context = {}) const = 0;
};

}
