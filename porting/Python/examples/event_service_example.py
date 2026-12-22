import pokelib
from example_world import create_game


class ChooseStarter(pokelib.GameEvent):
    def id(self):
        return "choose_starter"

    def run(self, context):
        context.player.receive_pokemon(context.game.pokemon_factory.create("charmander", 5))
        context.game.story.set(context.player, "has_starter")


class MeetRival(pokelib.GameEvent):
    def id(self):
        return "meet_rival"

    def run(self, context):
        rival = context.game.trainer_factory.create_npc("rival_blue")
        pilot = context.game.battle_ais.create_controller("greedy")
        setup = pokelib.BattleSetup.against_trainer(context.player, rival)
        print("  outcome:", context.game.battle_engine.run(setup, pilot).name)
        context.game.story.set(context.player, "met_rival")


game = create_game(random_seed=8)
events = game.events
events.add(ChooseStarter())
events.add(MeetRival())
print("events still missing:", len(events.missing()))

player = game.trainer_factory.create_player("player", "Red")
events.run(player, "choose_starter")
print("party:", len(player.party), "has run:", events.has_run(player, "choose_starter"))
events.run(player, "meet_rival")

try:
    events.run(player, "fly_to_the_moon")
except pokelib.WorldError as error:
    print("expected error:", error)
