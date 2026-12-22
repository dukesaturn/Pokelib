import time

import pokelib
from example_world import create_game

game = create_game(language="en", random_seed=3)
state = game.new_game("player", "Red")
player = state.player
player.receive_pokemon(game.pokemon_factory.create("charizard", 40))
player.bag.add("potion", 3)

session = game.battle_sessions.wild(player, [game.pokemon_factory.create("rattata", 4)])

finished = False
while not finished:
    update = session.poll()
    if update is None:
        time.sleep(0.001)
    elif isinstance(update, pokelib.BattleStep):
        print(update.message)
    elif isinstance(update, pokelib.BattlePrompt):
        menu = update.menu
        print(f"[menu] {len(menu.moves)} moves, {len(menu.items)} item kinds, {len(menu.bench)} on the bench, "
              f"run {'allowed' if menu.can_run else 'not allowed'}")
        for fighter in update.fighters:
            print(f"  {fighter.name} {fighter.hp}/{fighter.max_hp}")
        session.answer(pokelib.BattleAction.fight(0))
    else:
        print("outcome:", update.outcome.name)
        finished = True
