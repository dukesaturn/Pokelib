import pokelib
from example_world import create_game


class HeavyBurn(pokelib.StatusEffect):
    def id(self):
        return "burn"

    def physical_attack_multiplier(self, config):
        return 0.25

    def residual_damage(self, counter, max_hp, config):
        return max(1, max_hp // 4)


class ThreeTurns(pokelib.BattleController):
    def __init__(self):
        self.turns = 3

    def choose_action(self, battle):
        self.turns -= 1
        return pokelib.BattleAction.fight(0) if self.turns >= 0 else pokelib.BattleAction.run()

    def choose_switch(self, battle):
        return 0


def burned_hp_after_three_turns(game):
    player = game.trainer_factory.create_player("player", "Red")
    burned = game.pokemon_factory.create(pokelib.PokemonSpec(species_id="snorlax", level=50, moves=["growl"]))
    burned.set_status(pokelib.Status.BURN)
    player.receive_pokemon(burned)
    wild = game.pokemon_factory.create("rattata", 3)
    game.battle_engine.run(pokelib.BattleSetup.against_wild(player, wild), ThreeTurns())
    return player.party[0].hp


game = create_game(random_seed=4)
print("standard statuses without a behaviour:", len(game.status_effects.missing()))
print("hp after burning with the standard rule:", burned_hp_after_three_turns(game))

applied = []
game.events.add_observer(lambda notice, player: applied.append(notice.id) if notice.id == "status_applied" else None)
game.status_effects.replace(HeavyBurn())
print("hp after burning with my rule:", burned_hp_after_three_turns(game))
print("status_applied events seen:", len(applied))
