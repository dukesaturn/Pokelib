#include <algorithm>

#include "Components.hpp"

namespace pokelib {
namespace impl {
namespace {

class ShopService final : public IShopService {
public:
    ShopService(const IDataRepository& data, const IWorldService& world, IEventService& events)
        : data_(data), world_(world), events_(events) {}

    OptionalRef<const ShopData> shopHere(const Player& player) const override {
        const auto building = world_.currentBuilding(player);
        if (!building || building->get().shopId.empty()) return std::nullopt;
        return data_.findShop(building->get().shopId);
    }

    int sellPrice(std::string_view itemId) const override {
        return data_.item(itemId).price * data_.worldConfig().sellPercent / 100;
    }

    TradeResult canBuy(const Player& player, std::string_view itemId, int quantity) const override {
        if (quantity < 1) return TradeResult::InvalidQuantity;
        const auto shop = shopHere(player);
        if (!shop) return TradeResult::NotHere;
        const auto entry = std::ranges::find(shop->get().stock, itemId, &ShopEntry::itemId);
        if (entry == shop->get().stock.end()) return TradeResult::NotInStock;
        if (static_cast<long long>(entry->price) * quantity > player.money()) return TradeResult::NotEnoughMoney;
        if (player.bag().count(itemId) + quantity > data_.item(itemId).maxStack) return TradeResult::BagFull;
        return TradeResult::Ok;
    }

    TradeResult buy(Player& player, std::string_view itemId, int quantity) const override {
        const TradeResult result = canBuy(player, itemId, quantity);
        if (result != TradeResult::Ok) return result;
        events_.run(player, "shop_bought", EventPayload{std::string(itemId), kNoPartyIndex, quantity});
        return TradeResult::Ok;
    }

    void settlePurchase(Player& player, std::string_view itemId, int quantity) const override {
        const auto shop = shopHere(player);
        if (!shop) throw WorldError("there is no shop here");
        const auto entry = std::ranges::find(shop->get().stock, itemId, &ShopEntry::itemId);
        if (entry == shop->get().stock.end()) throw WorldError("the shop does not sell this item");
        player.spendMoney(entry->price * quantity);
        player.bag().add(itemId, quantity);
    }

    void settleSale(Player& player, std::string_view itemId, int quantity) const override {
        player.bag().remove(itemId, quantity);
        player.addMoney(sellPrice(itemId) * quantity);
    }

    TradeResult canSell(const Player& player, std::string_view itemId, int quantity) const override {
        if (quantity < 1) return TradeResult::InvalidQuantity;
        if (!shopHere(player)) return TradeResult::NotHere;
        if (player.bag().count(itemId) < quantity) return TradeResult::NotInBag;
        if (sellPrice(itemId) < 1) return TradeResult::NotSellable;
        return TradeResult::Ok;
    }

    TradeResult sell(Player& player, std::string_view itemId, int quantity) const override {
        const TradeResult result = canSell(player, itemId, quantity);
        if (result != TradeResult::Ok) return result;
        events_.run(player, "shop_sold", EventPayload{std::string(itemId), kNoPartyIndex, quantity});
        return TradeResult::Ok;
    }

private:
    const IDataRepository& data_;
    const IWorldService& world_;
    IEventService& events_;
};

}
}

std::unique_ptr<IShopService> createShopService(const IDataRepository& data, const IWorldService& world,
                                               IEventService& events) {
    return std::make_unique<impl::ShopService>(data, world, events);
}

}
