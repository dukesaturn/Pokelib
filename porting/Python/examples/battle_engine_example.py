import pokelib
from example_world import create_game
from console import ConsoleObserver, ScriptedController

game = create_game(random_seed=11)
observer = ConsoleObserver(game.localization)

player = game.trainer_factory.create_player("player", "Red")
player.receive_pokemon(game.pokemon_factory.create("charmander", 22))
player.receive_pokemon(game.pokemon_factory.create("pikachu", 20))
player.bag.add("potion", 3)
player.bag.add("poke_ball", 5)

print("== Wild battle ==")
throw = pokelib.BattleAction.throw_ball("poke_ball")
script = ScriptedController([pokelib.BattleAction.fight(1), throw, throw, throw])
wild = game.pokemon_factory.create("pidgey", 8)
game.battle_engine.run(pokelib.BattleSetup.against_wild(player, wild), script, observer)

print("\n== Automatic battle with the greedy AI ==")
player.heal_all()
pilot = game.battle_ais.create_controller("greedy")
rival = game.trainer_factory.create_npc("rival_blue")
outcome = game.battle_engine.run(pokelib.BattleSetup.against_trainer(player, rival), pilot, observer)
print(outcome.name, "money", player.money)

print("\n== Double battle in a sandstorm ==")
pair = game.trainer_factory.create_player("pair", "Ethan")
pair.receive_pokemon(game.pokemon_factory.create("geodude", 26))
pair.receive_pokemon(game.pokemon_factory.create("bulbasaur", 26))
again = game.trainer_factory.create_npc("rival_blue")
setup = pokelib.BattleSetup.against_trainer(pair, again, active_per_side=2, weather="sandstorm")
game.battle_engine.run(setup, pilot, observer)
