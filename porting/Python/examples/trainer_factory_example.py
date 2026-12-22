import pokelib
from example_world import create_game

game = create_game(random_seed=3)
player = game.trainer_factory.create_player("player", "Red")
player.add_money(3000)
player.receive_pokemon(game.pokemon_factory.create("charmander", 7))

rival = game.trainer_factory.create_npc("rival_blue")
print(game.localization.text(rival.name_key), rival.trainer_class, rival.ai_id, rival.reward)
for pokemon in rival.party:
    print(" ", pokemon.species.id, pokemon.level, pokemon.owner_id)

wild = game.pokemon_factory.create("pidgey", 4)
player.pokedex.mark_seen(wild.species.id)
print("sent to", player.receive_pokemon(wild).name)
for _ in range(6):
    player.receive_pokemon(game.pokemon_factory.create("rattata", 3))
print("party", len(player.party), "pc", player.pc.count)
player.deposit_to_pc(0)
print("party", len(player.party), "pc", player.pc.count)
