import pokelib
from example_world import create_game

game = create_game(random_seed=21)
encounters = game.encounters
route = game.data.map("route_1")
config = game.data.world_config()


def tile(x, y):
    return config.find_tile(route.tile_id_at(pokelib.Position(x=x, y=y)))


cells = [(x, y) for y in range(route.height) for x in range(route.width)]
grass = next((x, y) for x, y in cells if tile(x, y).encounter == "grass")
shore = next((x - 1, y) for x, y in cells
             if x > 0 and tile(x, y).kind == pokelib.TileKind.WATER
             and tile(x - 1, y).kind == pokelib.TileKind.WALKABLE)

player = game.trainer_factory.create_player("player", "Red")
player.receive_pokemon(game.pokemon_factory.create("charmander", 30))
player.bag.add("repel", 2)
player.bag.add("old_rod")

player.location = pokelib.Location(map_id="route_1", position=pokelib.Position(x=grass[0], y=grass[1]))
print("200 steps:", sum(1 for _ in range(200) if encounters.on_step(player, 12)), "wild")
encounters.use_repel(player, "repel")
print("100 steps with a repel:", sum(1 for _ in range(100) if encounters.on_step(player, 12)), "wild")

player.location = pokelib.Location(map_id="route_1", position=pokelib.Position(x=shore[0], y=shore[1]))
player.facing = pokelib.Direction.RIGHT
print("can fish:", encounters.can_fish(player, "old_rod"))
for cast in range(1, 11):
    fish = encounters.fish(player, "old_rod", 12)
    if fish:
        print("cast", cast, "a", fish.species.id, "bites")
        break
