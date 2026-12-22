import pokelib
from example_world import create_game

game = create_game()
red = game.trainer_factory.create_player("red", "Red")
blue = game.trainer_factory.create_player("blue", "Blue")
red.receive_pokemon(game.pokemon_factory.create("kadabra", 25))
blue.receive_pokemon(game.pokemon_factory.create("pikachu", 12))

print("can trade:", game.pokemon_trade.can_trade(red, 0, blue, 0))
result = game.pokemon_trade.trade(red, 0, blue, 0)
print("Red has", red.party[0].species.id, "Blue has", blue.party[0].species.id,
      "evolved:", result.second_evolved_into)

golbat = game.pokemon_factory.create("golbat", 30)
period = game.data.world_config().time_of_day[0].id
golbat.change_friendship(255)
print("golbat evolves into", golbat.friendship_evolution(period))
