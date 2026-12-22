import sys

import pokelib
from example_world import create_game

try:
    game = create_game(data_override_directory=sys.argv[1] if len(sys.argv) > 1 else None)
except pokelib.DataError as error:
    sys.exit(f"Invalid data: {error}")

data = game.data
types = data.types()
print(len(types), "types. fire -> grass x", types.effectiveness("fire", "grass"))
adamant = data.nature("adamant")
print("adamant: +", adamant.increase.name, "-", adamant.decrease.name)
growth = data.growth_rate("medium_slow")
print("level 50 at", growth.exp_for_level(50))
pikachu = data.species("pikachu")
print("pikachu: dex", pikachu.dex_number, "base speed", pikachu.base_stats[int(pokelib.Stat.SPEED)])
ember = data.move("ember")
print("ember: power", ember.power, "effects", [type(effect).__name__ for effect in ember.effects])
print(len(data.all_species()), "species,", len(data.all_moves()), "moves")
