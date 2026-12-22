import gc
import subprocess
import sys
import unittest
from pathlib import Path

import pokelib

EXAMPLES = Path(__file__).resolve().parent.parent / "examples"


class First(pokelib.BattleController):
    def __init__(self):
        self.battle = None

    def choose_action(self, battle):
        self.battle = battle
        return pokelib.BattleAction.fight(0)

    def choose_switch(self, battle):
        return battle.first_able_index(0)


class Failing(First):
    def choose_action(self, battle):
        raise KeyError("boom")


def setup_player(game):
    player = game.trainer_factory.create_player("player", "Red")
    player.receive_pokemon(game.pokemon_factory.create("charmander", 30))
    return player


class Examples(unittest.TestCase):
    def test_every_example_runs(self):
        for script in sorted(EXAMPLES.glob("*_example.py")):
            with self.subTest(script.name):
                run = subprocess.run([sys.executable, str(script)], capture_output=True, text=True, timeout=60)
                self.assertEqual(run.returncode, 0, run.stderr)


class Lifetimes(unittest.TestCase):
    def test_objects_keep_the_context_alive(self):
        def build():
            game = pokelib.create_game_context()
            return (setup_player(game), game.data.species("pikachu"), game.new_game("p", "Blue"),
                    game.pokemon_factory.create("pidgey", 3))

        player, species, state, pidgey = build()
        gc.collect()
        self.assertEqual(player.party[0].species.id, "charmander")
        self.assertEqual(species.id, "pikachu")
        self.assertEqual(state.player.name, "Blue")
        self.assertEqual(pidgey.species.id, "pidgey")

    def test_party_view_of_an_empty_slot_raises(self):
        game = pokelib.create_game_context()
        player = setup_player(game)
        view = player.party[0]
        removed = player.remove_from_party(0)
        with self.assertRaises(IndexError):
            view.level
        self.assertEqual(removed.level, 30)

    def test_party_view_mutates_the_party(self):
        game = pokelib.create_game_context()
        player = setup_player(game)
        player.party[0].take_damage(5)
        self.assertEqual(player.party[0].hp, player.party[0].max_hp - 5)

    def test_battle_expires_after_the_callback(self):
        game = pokelib.create_game_context(random_seed=1)
        controller = First()
        wild = game.pokemon_factory.create("pidgey", 3)
        game.battle_engine.run(pokelib.BattleSetup.against_wild(setup_player(game), wild), controller)
        with self.assertRaises(RuntimeError):
            controller.battle.turn


class Extensions(unittest.TestCase):
    def test_callback_errors_propagate(self):
        game = pokelib.create_game_context()
        wild = game.pokemon_factory.create("pidgey", 3)
        with self.assertRaises(KeyError):
            game.battle_engine.run(pokelib.BattleSetup.against_wild(setup_player(game), wild), Failing())

    def test_python_ai_drives_a_trainer(self):
        calls = []

        class Ai(pokelib.BattleAI):
            def choose_action(self, battle, side, slot):
                calls.append(side)
                return pokelib.BattleAction.fight(0)

            def choose_switch(self, battle, side):
                return 0

        game = pokelib.create_game_context(random_seed=1)
        game.battle_ais.add("python", Ai)
        self.assertTrue(game.battle_ais.has("python"))
        outcome = game.battle_engine.run(
            pokelib.BattleSetup.against_wild(setup_player(game), game.pokemon_factory.create("pidgey", 3)),
            game.battle_ais.create_controller("python"))
        self.assertEqual(outcome, pokelib.BattleOutcome.WON)
        self.assertTrue(calls)

    def test_battle_form_is_exposed(self):
        game = pokelib.create_game_context()
        pokemon = game.pokemon_factory.create("charizard", 50)
        pokemon.assume_form(game.data.species("charizard_mega"))
        self.assertTrue(pokemon.is_battle_form)
        self.assertEqual(pokemon.base_species.id, "charizard")
        self.assertEqual(game.data.species("charizard_mega").form_of, "charizard")
        self.assertTrue(game.data.species("charizard").battle_forms)

    def test_held_item_fields_and_gender_helpers(self):
        game = pokelib.create_game_context()
        self.assertTrue(game.data.item("focus_sash").held.survive_at_full)
        self.assertGreater(game.data.item("life_orb").held.recoil_percent, 0)
        species = game.data.species("pikachu")
        self.assertTrue(pokelib.species_allows_gender(species, pokelib.gender_from_roll(species, 0)))

    def test_transform_state(self):
        game = pokelib.create_game_context()
        ditto = game.pokemon_factory.create("ditto", 20)
        self.assertIsNone(ditto.transform_state)
        ditto.transform_into(game.pokemon_factory.create("pikachu", 20), 5)
        self.assertEqual(ditto.transform_state.species.id, "pikachu")
        self.assertFalse(ditto.transform_state.battle_form)

    def test_unknown_field_is_rejected(self):
        with self.assertRaises(TypeError):
            pokelib.PokemonSpec(specie="pikachu")


if __name__ == "__main__":
    unittest.main()
