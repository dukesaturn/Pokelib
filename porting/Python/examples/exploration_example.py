import pokelib
from example_world import create_game

NAMES = {
    pokelib.StepOutcome.BLOCKED: "blocked",
    pokelib.StepOutcome.NEEDS_MOVE: "needs a field move",
    pokelib.StepOutcome.MOVED: "moved",
    pokelib.StepOutcome.ENTERED_BUILDING: "entered a building",
    pokelib.StepOutcome.LEFT_BUILDING: "left a building",
}

game = create_game(language="en", random_seed=7)
explore = game.exploration
state = game.new_game("player", "Red")
state.player.receive_pokemon(game.pokemon_factory.create("charizard", 30))

house = game.data.map("dawnbrook").buildings[0]
state.player.location = pokelib.Location(map_id="dawnbrook", position=pokelib.Position(x=house.door.x, y=house.door.y + 1))
print("up to the door:", NAMES[explore.step(state, pokelib.Direction.UP).outcome])
print("back out:", NAMES[explore.step(state, pokelib.Direction.DOWN).outcome])

state.player.location = pokelib.Location(map_id="route_1", position=pokelib.Position(x=20, y=10))
spotted = explore.step(state, pokelib.Direction.UP)
print("walking up the route:", NAMES[spotted.outcome], f", spotted by {spotted.trainer_id}" if spotted.trainer_id else "")

state.player.location = pokelib.Location(map_id="route_1", position=pokelib.Position(x=10, y=7))
for i in range(400):
    result = explore.step(state, pokelib.Direction.UP if i % 2 == 0 else pokelib.Direction.DOWN)
    if result.wild_encounter:
        name = game.localization.text("species." + result.wild[0].species.id)
        print(f"after {i + 1} steps, a group of {len(result.wild)} wild: {name}")
        break

view = explore.view(state.player)
print(f"view of {game.localization.text(view.name_key)}: {view.width}x{view.height}, "
      f"{len(view.trainers)} trainers, {len(view.talkers)} talkers, {len(view.pickups)} pickups")

talker = game.data.map("route_1").talkers[0]
state.player.location = pokelib.Location(map_id="route_1", position=pokelib.Position(x=talker.at.x, y=talker.at.y + 1))
state.player.facing = pokelib.Direction.UP
talk = explore.confirm(state)
print("talking:", game.localization.text(talk.text_key))
