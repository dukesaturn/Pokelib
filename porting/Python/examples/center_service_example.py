import pokelib
from example_world import create_game

game = create_game()
center = game.center
player = game.trainer_factory.create_player("player", "Red")
player.receive_pokemon(game.pokemon_factory.create("pidgey", 10))
player.receive_pokemon(game.pokemon_factory.create("rattata", 10))
player.party[0].take_damage(8)
player.party[0].set_status(pokelib.Status.POISON)
player.location = pokelib.Location(map_id="marlow", position=pokelib.Position(x=9, y=20))

print("outside, can heal:", center.can_heal(player))
game.world.enter(player)
print("inside, can heal:", center.can_heal(player), "can use the PC:", center.can_use_pc(player))
center.heal(player)
print("healed:", player.party[0].hp, "/", player.party[0].max_hp)
print("deposit:", center.deposit(player, 1), "party", len(player.party), "PC", player.pc.count)
print("withdraw:", center.withdraw(player, 0, 0), "party", len(player.party))
