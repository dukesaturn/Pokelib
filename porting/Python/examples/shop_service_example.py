import pokelib
from example_world import create_game

game = create_game()
shops = game.shops
player = game.trainer_factory.create_player("player", "Red")
player.add_money(1200)
player.location = pokelib.Location(map_id="marlow", position=pokelib.Position(x=21, y=20))
print("outside:", shops.buy(player, "potion", 1).name)

game.world.enter(player)
for entry in shops.shop_here(player).stock:
    print(entry.item_id, entry.price)
print("buy 3 potions:", shops.buy(player, "potion", 3).name, "money", player.money)
print("sell 1 potion:", shops.sell(player, "potion", 1).name, "money", player.money)
player.bag.add("hm_cut")
print("sell an HM:", shops.sell(player, "hm_cut", 1).name)
