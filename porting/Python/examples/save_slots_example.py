import tempfile

import pokelib
from example_world import create_game

game = create_game()
with tempfile.TemporaryDirectory() as directory:
    slots = game.save_slots(directory)
    for slot, name in [("slot_1", "Red"), ("slot_2", "Blue")]:
        state = game.new_game("player", name)
        state.player.receive_pokemon(game.pokemon_factory.create("charmander", 12))
        state.add_play_time(3600)
        slots.save(slot, state)
    for info in slots.list():
        print(info.slot, info.valid, info.summary.player_name, info.summary.party_size)
    print("loaded", slots.load("slot_2").player.name)
    slots.remove("slot_1")
    print("slots left:", len(slots.list()))
