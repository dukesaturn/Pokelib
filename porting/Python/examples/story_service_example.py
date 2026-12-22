import pokelib
from example_world import create_game

game = create_game()
story = game.story
player = game.trainer_factory.create_player("player", "Red")
print("town hall open:", story.satisfied(player, ["beat_flint"]))
story.set(player, "beat_flint")
print("town hall open:", story.satisfied(player, ["beat_flint"]))
story.set(player, story.defeated_flag("rival_blue"))
print("flags:", sorted(player.flags))
try:
    story.set(player, "not_declared")
except pokelib.WorldError as error:
    print("expected error:", error)
