import sys
import time
import unittest
from pathlib import Path

import pokelib

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "examples"))
from example_world import create_game  # noqa: E402


def finish(session, answer, timeout=30):
    deadline = time.time() + timeout
    updates = []
    while time.time() < deadline:
        update = session.poll()
        if update is None:
            time.sleep(0.001)
            continue
        updates.append(update)
        if isinstance(update, pokelib.BattlePrompt):
            session.answer(answer(update))
        elif isinstance(update, pokelib.BattleFinished):
            return updates
    raise AssertionError("the battle session did not finish")


class Status(unittest.TestCase):
    def test_status_is_a_value(self):
        self.assertEqual(pokelib.Status("burn"), pokelib.Status.BURN)
        self.assertEqual(hash(pokelib.Status("burn")), hash(pokelib.Status.BURN))
        self.assertTrue(pokelib.Status.NONE.is_none)
        self.assertEqual(pokelib.Status.BAD_POISON.id, "badPoison")
        self.assertEqual(pokelib.status_id(pokelib.Status.SLEEP), "sleep")

    def test_custom_status_effect_replaces_the_standard_one(self):
        class Deadly(pokelib.StatusEffect):
            def id(self):
                return "burn"

            def residual_damage(self, counter, max_hp, config):
                counter.value += 1
                return max_hp

        game = create_game(random_seed=4)
        self.assertEqual(game.status_effects.missing(), [])
        self.assertTrue(game.status_effects.has("burn"))
        game.status_effects.replace(Deadly())

        player = game.trainer_factory.create_player("player", "Red")
        burned = game.pokemon_factory.create(pokelib.PokemonSpec(species_id="snorlax", level=50, moves=["growl"]))
        burned.set_status(pokelib.Status.BURN)
        player.receive_pokemon(burned)

        class Stay(pokelib.BattleController):
            def choose_action(self, battle):
                return pokelib.BattleAction.fight(0)

            def choose_switch(self, battle):
                return 0

        game.battle_engine.run(
            pokelib.BattleSetup.against_wild(player, game.pokemon_factory.create("rattata", 3)), Stay())
        self.assertTrue(player.party[0].is_fainted)


class Events(unittest.TestCase):
    def test_context_carries_subject_index_and_amount(self):
        seen = []

        class Spy(pokelib.GameEvent):
            def id(self):
                return "badge_earned"

            def run(self, context):
                seen.append((context.subject, context.index, context.amount))

        game = create_game()
        game.events.replace(Spy())
        player = game.new_game("p", "Red").player
        game.events.run(player, "badge_earned", subject="boulder", index=2, amount=7)
        game.events.run(player, "badge_earned")
        self.assertEqual(seen, [("boulder", 2, 7), ("", None, 0)])

    def test_observers_see_notices_and_can_be_removed(self):
        game = create_game()
        notices = []
        handle = game.events.add_observer(lambda notice, player: notices.append((notice.id, notice.subject)))
        player = game.new_game("p", "Red").player
        game.events.run(player, "map_enter", subject="somewhere")
        game.events.remove_observer(handle)
        game.events.run(player, "map_enter", subject="elsewhere")
        self.assertIn(("map_enter", "somewhere"), notices)
        self.assertNotIn(("map_enter", "elsewhere"), notices)

    def test_observer_errors_propagate(self):
        game = create_game()

        def fail(notice, player):
            raise KeyError("boom")

        player = game.new_game("p", "Red").player
        game.events.add_observer(fail)
        with self.assertRaises(KeyError):
            game.events.run(player, "map_enter", subject="x")


class Exploration(unittest.TestCase):
    def test_step_view_and_confirm(self):
        game = create_game(random_seed=7)
        state = game.new_game("p", "Red")
        state.player.receive_pokemon(game.pokemon_factory.create("charizard", 30))
        house = game.data.map("dawnbrook").buildings[0]
        state.player.location = pokelib.Location(
            map_id="dawnbrook", position=pokelib.Position(x=house.door.x, y=house.door.y + 1))
        self.assertEqual(game.exploration.step(state, pokelib.Direction.UP).outcome,
                         pokelib.StepOutcome.ENTERED_BUILDING)
        self.assertTrue(game.exploration.view(state.player).interior)
        self.assertEqual(game.exploration.step(state, pokelib.Direction.DOWN).outcome,
                         pokelib.StepOutcome.LEFT_BUILDING)

        talker = game.data.map("route_1").talkers[0]
        state.player.location = pokelib.Location(
            map_id="route_1", position=pokelib.Position(x=talker.at.x, y=talker.at.y + 1))
        state.player.facing = pokelib.Direction.UP
        result = game.exploration.confirm(state)
        self.assertEqual(result.outcome, pokelib.ConfirmOutcome.TALK)
        self.assertTrue(game.localization.has(result.text_key))

    def test_wild_encounter_and_battle_setup(self):
        game = create_game(random_seed=7)
        state = game.new_game("p", "Red")
        state.player.receive_pokemon(game.pokemon_factory.create("charizard", 30))
        state.player.location = pokelib.Location(map_id="route_1", position=pokelib.Position(x=10, y=7))
        wild = []
        for i in range(400):
            result = game.exploration.step(state, pokelib.Direction.UP if i % 2 == 0 else pokelib.Direction.DOWN)
            if result.wild_encounter:
                wild = result.wild
                break
        self.assertTrue(wild)

        class Fight(pokelib.BattleController):
            def choose_action(self, battle):
                return pokelib.BattleAction.fight(0)

            def choose_switch(self, battle):
                return 0

        setup = game.exploration.wild_battle(state.player, wild)
        outcome = game.battle_engine.run(setup, Fight())
        game.exploration.finish_wild(state.player, outcome, wild)
        self.assertEqual(outcome, pokelib.BattleOutcome.WON)


class Sessions(unittest.TestCase):
    def test_wild_session_runs_to_the_end(self):
        game = create_game(random_seed=3)
        player = game.new_game("p", "Red").player
        player.receive_pokemon(game.pokemon_factory.create("charizard", 40))
        session = game.battle_sessions.wild(player, [game.pokemon_factory.create("rattata", 4)])
        updates = finish(session, lambda prompt: pokelib.BattleAction.fight(0))
        self.assertTrue(any(isinstance(u, pokelib.BattleStep) for u in updates))
        self.assertEqual(updates[-1].outcome, pokelib.BattleOutcome.WON)
        prompt = next(u for u in updates if isinstance(u, pokelib.BattlePrompt))
        self.assertEqual(len(prompt.menu.moves), 4)
        self.assertTrue(prompt.menu.can_run)

    def test_trainer_session(self):
        game = create_game(random_seed=3)
        player = game.new_game("p", "Red").player
        player.receive_pokemon(game.pokemon_factory.create("charizard", 60))
        placement = game.data.map("route_1").trainers[0]
        trainer_id = placement.trainer_id
        player.location = pokelib.Location(map_id="route_1", position=placement.at)
        session = game.battle_sessions.trainer(player, trainer_id)
        updates = finish(session, lambda prompt: pokelib.BattleAction.fight(0))
        self.assertEqual(updates[-1].error, "")

    def test_session_with_a_python_fight(self):
        game = create_game(random_seed=3)
        player = game.new_game("p", "Red").player
        player.receive_pokemon(game.pokemon_factory.create("charizard", 40))
        foe = game.pokemon_factory.create("rattata", 4)
        calls = []

        def fight(controller, observer):
            calls.append("fight")
            setup = pokelib.BattleSetup.against_wild(player, foe)
            return game.battle_engine.run(setup, controller, observer)

        session = game.battle_sessions.start(player, [foe], fight)
        updates = finish(session, lambda prompt: pokelib.BattleAction.fight(0))
        self.assertEqual(calls, ["fight"])
        self.assertEqual(updates[-1].outcome, pokelib.BattleOutcome.WON)

    def test_python_fight_errors_are_reported(self):
        game = create_game(random_seed=3)
        player = game.new_game("p", "Red").player
        player.receive_pokemon(game.pokemon_factory.create("charizard", 40))

        def fight(controller, observer):
            raise ValueError("no")

        session = game.battle_sessions.start(player, [], fight)
        updates = finish(session, lambda prompt: pokelib.BattleAction.run())
        self.assertIn("no", updates[-1].error)

    def test_abandoned_session_does_not_hang(self):
        game = create_game(random_seed=3)
        player = game.new_game("p", "Red").player
        player.receive_pokemon(game.pokemon_factory.create("charizard", 40))
        session = game.battle_sessions.wild(player, [game.pokemon_factory.create("rattata", 4)])
        for _ in range(2000):
            if isinstance(session.poll(), pokelib.BattlePrompt):
                break
            time.sleep(0.001)
        del session


class Services(unittest.TestCase):
    def test_evolutions_gifts_friendship_pokedex_obedience(self):
        game = create_game()
        player = game.new_game("p", "Red").player
        destination = game.gifts.give(player, game.pokemon_factory.create("charmander", 20))
        self.assertEqual(destination, pokelib.ReceiveDestination.PARTY)
        index = len(player.party) - 1
        self.assertEqual(game.evolutions.pending(player, index), "charmeleon")
        self.assertEqual(game.evolutions.evolve(player, index), "charmeleon")
        self.assertEqual(player.party[index].species.id, "charmeleon")
        game.evolutions.evolve_to(player, index, "charizard")
        self.assertEqual(player.party[index].species.id, "charizard")

        before = player.party[index].friendship
        self.assertEqual(game.friendship.change(player, index, 5), player.party[index].friendship)
        self.assertGreaterEqual(player.party[index].friendship, before)

        game.pokedex.register_seen(player, "mewtwo")
        game.pokedex.register_caught(player, "mew")
        self.assertGreaterEqual(game.pokedex.seen_count(player), 1)
        self.assertGreaterEqual(game.pokedex.caught_count(player), 1)

        level = game.obedience.level(player)
        game.obedience.raise_level(player, level + 10)
        self.assertEqual(player.obedience_level, level + 10)
        self.assertIsInstance(game.obedience.obeys(player, player.party[index]), bool)

    def test_starter_goes_to_the_party(self):
        game = create_game()
        player = game.new_game("p", "Red").player
        game.gifts.choose_starter(player, game.pokemon_factory.create("bulbasaur", 5))
        self.assertEqual(player.party[-1].species.id, "bulbasaur")

    def test_pc_storage_through_the_center(self):
        game = create_game()
        player = game.new_game("p", "Red").player
        for _ in range(2):
            player.receive_pokemon(game.pokemon_factory.create("pidgey", 5))
        self.assertTrue(game.center.store(player, 0))
        box = game.center.current_box(player)
        contents = game.center.box_contents(player, box)
        self.assertEqual(len(contents), 1)
        self.assertEqual(contents[0].species_id, "pidgey")
        self.assertTrue(game.center.fetch(player, box, contents[0].slot))
        game.center.select_box(player, 1)
        self.assertEqual(player.pc.current_box, 1)
        self.assertEqual(game.center.receive_item(player, "potion", 1), pokelib.ItemDestination.BAG)

    def test_quest_progress_and_shop_settlement(self):
        game = create_game()
        player = game.new_game("p", "Red").player
        progress = game.quests.advance(player)
        self.assertTrue(hasattr(progress, "started") and hasattr(progress, "completed"))
        player.add_money(1000)
        player.location = pokelib.Location(map_id="marlow", position=pokelib.Position(x=21, y=20))
        game.world.enter(player)
        game.shops.settle_purchase(player, "potion", 2)
        self.assertEqual(player.bag.count("potion"), 2)
        game.shops.settle_sale(player, "potion", 1)
        self.assertEqual(player.bag.count("potion"), 1)

    def test_world_helpers_and_save_game(self):
        game = create_game()
        state = game.new_game("p", "Red")
        self.assertTrue(game.world.location_exists(state.player))
        game.world.move_to_start(state.player)
        path = Path(__file__).resolve().parent / "save_game_test.json"
        try:
            game.save_service.save_game(state, path)
            self.assertEqual(game.save_service.describe(path).player_name, "Red")
        finally:
            path.unlink(missing_ok=True)

    def test_use_on_party_and_config(self):
        game = create_game()
        player = game.new_game("p", "Red").player
        player.receive_pokemon(game.pokemon_factory.create("pidgey", 5))
        player.party[0].take_damage(3)
        player.bag.add("potion", 1)
        self.assertTrue(game.item_service.use_on_party(player, "potion", 0).used)
        self.assertEqual(game.data.game_config().day_care_capacity, player.day_care.capacity)
        self.assertGreaterEqual(game.data.battle_config().catch_shakes, 1)
        self.assertTrue(game.data.new_game_config().facing in list(pokelib.Direction.__members__.values()))
        self.assertIsNotNone(player.trainer_number)


if __name__ == "__main__":
    unittest.main()
