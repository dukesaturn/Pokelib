import pokelib
from example_world import create_game

game = create_game()
rule = game.data.world_config().defeat
print("lose", rule.money_loss_percent, "% and return to", pokelib.defeat_return_id(rule.return_to))

player = game.trainer_factory.create_player("player", "Red")
player.receive_pokemon(game.pokemon_factory.create("pidgey", 10))
player.add_money(2000)
player.location = pokelib.Location(map_id="marlow", position=pokelib.Position(x=9, y=20))
game.world.enter(player)
game.center.heal(player)

player.location = pokelib.Location(map_id="route_1", position=pokelib.Position(x=10, y=3))
player.party[0].take_damage(player.party[0].hp)
result = game.defeat.resolve(player, pokelib.BattleOutcome.LOST)
print("lost", result.money_lost, "money, now", player.money)
print("back in", player.location.map_id, player.location.building_id, "healed", player.party[0].hp)
