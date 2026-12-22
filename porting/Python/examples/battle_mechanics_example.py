import pokelib
from example_world import create_game
from console import ConsoleObserver, ScriptedController

game = create_game(random_seed=5)
observer = ConsoleObserver(game.localization)


def make(species, level, moves):
    return game.pokemon_factory.create(pokelib.PokemonSpec(species_id=species, level=level, moves=moves))


print("== Transform, with the battle history read by the controller ==")


class HistoryController(ScriptedController):
    def choose_action(self, battle):
        last = battle.history.last_move()
        if last:
            print(f"  (last move used: {last.move_id})")
        return super().choose_action(battle)


green = game.trainer_factory.create_player("green", "Green")
green.receive_pokemon(make("ditto", 30, ["transform"]))
foe = make("venusaur", 20, ["growl"])
game.battle_engine.run(pokelib.BattleSetup.against_wild(green, foe), HistoryController([]), observer)
print("after the battle ditto is", green.party[0].species.id, "again")
