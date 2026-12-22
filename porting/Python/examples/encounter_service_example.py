import pokelib
from example_world import create_game
from console import ConsoleObserver


class RunAway(pokelib.BattleController):
    def choose_action(self, battle):
        return pokelib.BattleAction.run()

    def choose_switch(self, battle):
        return battle.first_able_index(0)


game = create_game(random_seed=21)
text = game.localization
for entry in game.encounters.table("route_1", "grass", 23):
    print(text.text("species." + entry.species_id), entry.min_level, entry.max_level, "weight", entry.weight)

player = game.trainer_factory.create_player("player", "Red")
player.receive_pokemon(game.pokemon_factory.create("charmander", 12))
player.location = pokelib.Location(map_id="route_1", position=pokelib.Position(x=10, y=3))

for step in range(1, 301):
    game.world.move(player, pokelib.Direction.LEFT if step % 2 == 0 else pokelib.Direction.RIGHT)
    wild = game.encounters.on_step(player, 23)
    if wild:
        print("step", step, "a wild", wild.species.id, "appears")
        game.battle_engine.run(pokelib.BattleSetup.against_wild(player, wild), RunAway(), ConsoleObserver(text))
        break
