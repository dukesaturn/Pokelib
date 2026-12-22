import pokelib
from example_world import create_game


class GameIntro(pokelib.DescriptiveEvent):
    def id(self):
        return "game_intro"

    def prepare(self, context):
        context.events.then("first_gift")

    def run(self, context):
        print("  the professor welcomes", context.player.name)


class FirstGift(pokelib.DescriptiveEvent):
    def id(self):
        return "first_gift"

    def run(self, context):
        context.player.receive_pokemon(context.game.pokemon_factory.create("charmander", 5))


game = create_game()
events = game.descriptive_events
events.add(GameIntro())
events.add(FirstGift())
player = game.trainer_factory.create_player("player", "Red")

events.start(player, "game_intro")
print("frozen:", events.frozen, "can walk:", game.world.move(player, pokelib.Direction.LEFT).allowed)
events.execute(player)
events.start_next(player)
events.execute(player)
print("frozen:", events.frozen, "party:", len(player.party), "ran intro:", events.has_run(player, "game_intro"))
