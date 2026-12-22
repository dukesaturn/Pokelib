import pokelib
from example_world import create_game

game = create_game()
state = game.new_game("player", "Red")


def show():
    clock = game.clock
    print(f"day {clock.day(state)} {clock.hour(state):02}:{clock.minute(state):02} {clock.period(state).id}")


show()
game.clock.advance(state, 600)
show()
game.clock.set_time(state, 23, 45)
game.clock.skip_minutes(state, 30)
show()
