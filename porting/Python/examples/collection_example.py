import pokelib
from example_world import create_game

game = create_game()
charmander = game.pokemon_factory.create("charmander", 20)
bag = pokelib.Bag(game.data)
bag.add("protein", 3)
bag.add("pp_up", 2)

print(game.item_service.use_from_bag(bag, "protein", charmander).messages)
print("attack EVs:", charmander.ev(pokelib.Stat.ATTACK))
before = charmander.moves[0].max_pp
game.item_service.use_from_bag(bag, "pp_up", charmander, pokelib.ItemUseContext(move_slot=0))
print("PP:", before, "->", charmander.moves[0].max_pp)
print("relearnable:", charmander.relearnable_moves())
shiny = game.pokemon_factory.create(pokelib.PokemonSpec(species_id="pikachu", level=5, shiny=True))
print("shiny:", shiny.shiny)
