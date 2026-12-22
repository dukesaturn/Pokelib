import pokelib


class ConsoleObserver(pokelib.BattleObserver):
    def __init__(self, text):
        self.text = text

    def on_event(self, event):
        print("  " + pokelib.describe_battle_event(event, self.text))


class FirstMoveController(pokelib.BattleController):
    def choose_action(self, battle):
        moves = battle.active(0, battle.acting_slot).moves
        for index, move in enumerate(moves):
            if move.pp > 0:
                return pokelib.BattleAction.fight(index)
        return pokelib.BattleAction.fight(0)

    def choose_switch(self, battle):
        return battle.first_able_index(0)


class ScriptedController(FirstMoveController):
    def __init__(self, actions):
        self.actions = list(actions)

    def choose_action(self, battle):
        return self.actions.pop(0) if self.actions else super().choose_action(battle)
