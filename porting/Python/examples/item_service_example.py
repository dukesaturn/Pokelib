import pokelib
from example_world import create_game

game = create_game(random_seed=1)
bag = pokelib.Bag(game.data)
for item, quantity in [("potion", 3), ("antidote", 1), ("thunder_stone", 1), ("rare_candy", 2)]:
    bag.add(item, quantity)
print([(entry.item_id, entry.quantity) for entry in bag.entries()])

pikachu = game.pokemon_factory.create("pikachu", 20)
pikachu.take_damage(25)
pikachu.set_status(pokelib.Status.POISON)
for item in ["potion", "antidote", "antidote", "rare_candy", "thunder_stone"]:
    result = game.item_service.use_from_bag(bag, item, pikachu)
    print(item, result.used, result.messages)
print("now a", pikachu.species.id, "at level", pikachu.level)
