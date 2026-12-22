import tempfile
from pathlib import Path

import pokelib
from example_world import create_game

game = create_game()
state = game.new_game("player", "Red")
state.player.receive_pokemon(game.pokemon_factory.create("charmander", 5))
state.set_setting("textSpeed", "fast")
game.world.move(state.player, pokelib.Direction.LEFT)
game.clock.advance(state, 90)

with tempfile.TemporaryDirectory() as directory:
    file = Path(directory) / "state.json"
    game.save_service.save(state, file)
    loaded = game.save_service.load_state(file)

print("play time:", loaded.play_time_seconds)
print("text speed:", loaded.setting("textSpeed", "normal"))
print("facing:", pokelib.direction_id(loaded.player.facing), "party:", len(loaded.player.party))
