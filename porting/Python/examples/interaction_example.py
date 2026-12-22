import pokelib
from example_world import create_game

game = create_game()
player = game.trainer_factory.create_player("player", "Red")
route = game.data.map("route_1")
hiker = route.talkers[0]
pickup = route.pickups[0]


def stand(x, y):
    player.location = pokelib.Location(map_id="route_1", position=pokelib.Position(x=x, y=y))


stand(hiker.at.x - 1, hiker.at.y)
game.world.move(player, pokelib.Direction.RIGHT)
talk = game.interactions.interact(player)
print("talk:", game.localization.text(talk.text_key))

stand(pickup.at.x + 1, pickup.at.y)
game.world.move(player, pokelib.Direction.LEFT)
found = game.interactions.interact(player)
print("pickup:", found.quantity, found.item_id, "bag", player.bag.count(found.item_id))
print("again:", game.interactions.interact(player).kind.name)
