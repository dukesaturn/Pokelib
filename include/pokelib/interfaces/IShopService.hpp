#pragma once

#include <string_view>

#include "pokelib/model/OptionalRef.hpp"
#include "pokelib/model/ShopData.hpp"
#include "pokelib/model/Trainer.hpp"

namespace pokelib {

enum class TradeResult { Ok, NotHere, NotInStock, NotEnoughMoney, BagFull, NotSellable, NotInBag, InvalidQuantity };

class IShopService {
public:
    virtual ~IShopService() = default;

    virtual OptionalRef<const ShopData> shopHere(const Player& player) const = 0;

    virtual int sellPrice(std::string_view itemId) const = 0;

    virtual TradeResult canBuy(const Player& player, std::string_view itemId, int quantity) const = 0;
    virtual TradeResult buy(Player& player, std::string_view itemId, int quantity) const = 0;

    virtual TradeResult canSell(const Player& player, std::string_view itemId, int quantity) const = 0;
    virtual TradeResult sell(Player& player, std::string_view itemId, int quantity) const = 0;
    virtual void settlePurchase(Player& player, std::string_view itemId, int quantity) const = 0;
    virtual void settleSale(Player& player, std::string_view itemId, int quantity) const = 0;
};

}
