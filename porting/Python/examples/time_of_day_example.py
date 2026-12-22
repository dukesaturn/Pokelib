import pokelib
from example_world import create_game

game = create_game()
time = game.time_of_day
for period in time.periods():
    print(period.id, period.start_hour, period.end_hour)
for hour in [3, 7, 12, 19, 23]:
    met = [species.id for species in game.data.all_species() for encounter in species.encounters
           if encounter.map_id == "route_1" and encounter.kind == "grass" and time.matches(encounter.periods, hour)]
    print(hour, time.period_at(hour).id, met)
