import pokelib
from example_world import create_game

game = create_game(random_seed=7)
breeding = game.breeding
red = game.trainer_factory.create_player("red", "Red")
for species, gender in [("charmander", pokelib.Gender.MALE), ("pikachu", pokelib.Gender.FEMALE),
                        ("vulpix", pokelib.Gender.MALE)]:
    spec = pokelib.PokemonSpec(species_id=species, level=20, gender=gender)
    red.receive_pokemon(game.pokemon_factory.create(spec))

print("compatible:", breeding.compatible(red.party[1], red.party[2]),
      "egg chance", breeding.egg_chance_percent(red.party[1], red.party[2]))
breeding.deposit(red, 1)
breeding.deposit(red, 1)

steps = 0
while not breeding.has_egg(red) and steps < 100000:
    breeding.step(red, 1)
    steps += 1
print("an egg was found after", steps, "steps")
breeding.collect_egg(red)

needed = red.party[1].egg_steps
print("the egg needs", needed, "steps to hatch")
print("hatched early:", len(breeding.step_eggs(red, needed - 1)))
for index in breeding.step_eggs(red, 1):
    print("hatched", game.localization.text("species." + red.party[index].species.id))
