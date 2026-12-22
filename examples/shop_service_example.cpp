#include <iostream>

#include "ExampleWorld.hpp"
#include "pokelib/Services.hpp"

namespace {

const char* describe(pokelib::TradeResult result) {
    switch (result) {
        case pokelib::TradeResult::Ok: return "done";
        case pokelib::TradeResult::NotHere: return "no shop here";
        case pokelib::TradeResult::NotInStock: return "not sold here";
        case pokelib::TradeResult::NotEnoughMoney: return "not enough money";
        case pokelib::TradeResult::BagFull: return "the bag cannot hold more";
        case pokelib::TradeResult::NotSellable: return "the shop does not buy that";
        case pokelib::TradeResult::NotInBag: return "you do not have that";
        case pokelib::TradeResult::InvalidQuantity: return "invalid quantity";
    }
    return "";
}

}

int main() {
    using namespace pokelib;

    auto game = createGameContext(withExampleWorld());
    IShopService& shops = game->shops();
    ILocalizationService& text = game->localization();

    Player player = game->trainerFactory().createPlayer("player", "Red");
    player.addMoney(1200);
    player.setLocation(Location{"marlow", {21, 20}, {}, {}, {}});
    std::cout << "outside: " << describe(shops.buy(player, "potion", 1)) << '\n';

    game->world().enter(player);
    const ShopData& shop = shops.shopHere(player)->get();
    std::cout << text.text(shop.nameKey) << ":\n";
    for (const auto& entry : shop.stock)
        std::cout << "  " << text.text("item." + entry.itemId) << " " << entry.price << '\n';

    std::cout << "buy 3 potions: " << describe(shops.buy(player, "potion", 3)) << ", money " << player.money() << '\n';
    std::cout << "buy 2 ethers: " << describe(shops.buy(player, "ether", 2)) << '\n';
    std::cout << "sell 1 potion for " << shops.sellPrice("potion") << ": " << describe(shops.sell(player, "potion", 1))
              << ", money " << player.money() << '\n';
    player.bag().add("hm_cut");
    std::cout << "sell an HM: " << describe(shops.sell(player, "hm_cut", 1)) << '\n';
    return 0;
}
