import pokelib
from example_world import create_game

game = create_game(random_seed=3)
world = game.world
player = game.trainer_factory.create_player("player", "Red")


def walk(direction, steps):
    for _ in range(steps):
        world.move(player, direction)
    print(player.location.map_id, player.location.position.x, player.location.position.y)


walk(pokelib.Direction.RIGHT, 10)
walk(pokelib.Direction.UP, 3)
if world.can_enter(player):
    world.enter(player)
    print("inside", game.localization.text(world.current_building(player).name_key))
    world.leave(player)

walk(pokelib.Direction.DOWN, 3)
walk(pokelib.Direction.LEFT, 12)
walk(pokelib.Direction.DOWN, 2)
helper = game.pokemon_factory.create("charmander", 10)
helper.learn_move("cut")
player.receive_pokemon(helper)
if world.can_destroy(player, pokelib.Direction.DOWN):
    world.destroy(player, pokelib.Direction.DOWN)
    print("bush cut")
print("places to fly to:", world.fly_destinations(player))
