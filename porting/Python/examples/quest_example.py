import pokelib
from example_world import create_game

game = create_game()
player = game.trainer_factory.create_player("player", "Red")
quest = "first_steps"


def show():
    done = [(objective.id, objective.done) for objective in game.quests.objectives(player, quest)]
    print(game.quests.status(player, quest).name, done)


show()
game.quests.start(player, quest)
for flag in ["has_starter", "met_rival", "beat_flint"]:
    game.story.set(player, flag)
    show()
reward = game.quests.complete(player, quest)
print("reward:", reward.money, "money now", player.money)
