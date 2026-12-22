import pokelib
from example_world import create_game

game = create_game(random_seed=5)
trainers = game.trainer_encounters
player = game.trainer_factory.create_player("player", "Red")
player.receive_pokemon(game.pokemon_factory.create("charizard", 60))
player.location = pokelib.Location(map_id="route_1", position=pokelib.Position(x=20, y=12))

while not trainers.spotter(player):
    game.world.move(player, pokelib.Direction.UP)
trainer = trainers.spotter(player)
print("spotted by", trainer)
outcome = trainers.challenge(player, trainer, game.battle_ais.create_controller("greedy"))
print(outcome.name, "money", player.money, "defeated", trainers.defeated(player, trainer))
