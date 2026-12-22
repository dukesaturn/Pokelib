import tempfile
from pathlib import Path

import pokelib
from example_world import create_game

game = create_game(random_seed=11)
player = game.trainer_factory.create_player("player", "Red")
player.add_money(1500)
player.add_badge("boulder")
player.bag.add("poke_ball", 5)
player.receive_pokemon(game.pokemon_factory.create("charmander", 8))
player.pokedex.mark_seen("pidgey")

saves = game.save_service
with tempfile.TemporaryDirectory() as directory:
    file = Path(directory) / "save.json"
    saves.save(player, file)
    loaded = saves.load(file)
print("format", pokelib.SAVE_FORMAT_VERSION, loaded.name, loaded.money, loaded.party[0].species.id)

try:
    saves.deserialize('{"version": 99}')
except pokelib.SaveError as error:
    print("expected error:", error)
