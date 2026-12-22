import pokelib
from example_world import create_game

game = create_game(random_seed=7)
factory = game.pokemon_factory
starter = factory.create("bulbasaur", 5)
print(starter.species.id, starter.level, starter.nature.id, starter.hp, starter.max_hp)

spec = pokelib.PokemonSpec(species_id="charmander", level=15, nature_id="adamant", ivs=[31] * 6,
                           nickname="Blaze", gender=pokelib.Gender.FEMALE, moves=["ember", "scratch", "growl"])
custom = factory.create(spec)
print(custom.nickname, custom.stat(pokelib.Stat.ATTACK))
result = custom.gain_experience(custom.experience_for_next_level * 20)
print("gained", result.levels_gained, "levels, pending", result.pending_moves)
evolution = custom.level_evolution()
if evolution:
    custom.evolve_to(evolution)
    print("evolved into", custom.species.id)
restored = factory.restore(custom.snapshot())
print("restored", restored.species.id, restored.level, restored.hp)
