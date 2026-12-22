import pokelib
from example_world import create_game

first = create_game(random_seed=42)
second = create_game(random_seed=42)
print([first.random.next_int(1, 100) for _ in range(5)])
print([second.random.next_int(1, 100) for _ in range(5)])
game = create_game()
print("chance(30):", sum(game.random.chance(30) for _ in range(1000)), "of 1000")
print("next double:", game.random.next_double())
