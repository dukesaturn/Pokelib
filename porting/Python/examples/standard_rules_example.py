import pokelib
from example_world import create_game


class GenerousDefeat(pokelib.GameEvent):
    def id(self):
        return "defeat"

    def run(self, context):
        context.player.heal_all()
        context.player.add_money(100)


class MyStart(pokelib.GameEvent):
    def id(self):
        return "new_game"

    def run(self, context):
        context.player.add_money(1234)
        context.player.receive_pokemon(context.game.pokemon_factory.create("eevee", 5))


class Congratulations(pokelib.GameEvent):
    def id(self):
        return "evolution"

    def run(self, context):
        print(f"evolution: it became {context.subject}")


class Welcome(pokelib.GameEvent):
    def id(self):
        return "map_enter"

    def run(self, context):
        print(f"map_enter: welcome to '{context.subject}'")
        context.player.mark_visited(context.subject)


game = create_game()
for event_id in ("heal_party", "new_game", "defeat", "victory", "hall_of_fame"):
    print(f"standard event '{event_id}':", "registered" if game.events.has(event_id) else "missing")

state = game.new_game("player", "Red")
print(f"standard new game: {len(state.player.party)} Pokemon, {state.player.money} coins (set in config/newgame.json)")

state.player.receive_pokemon(game.pokemon_factory.create("pikachu", 5))
state.player.party[0].take_damage(4)
game.events.run(state.player, "heal_party")
print(f"after heal_party, HP {state.player.party[0].hp}/{state.player.party[0].max_hp}")

game.events.replace(MyStart())
mine = game.new_game("player", "Blue")
print(f"own new_game event: {mine.player.money} coins, {len(mine.player.party)} Pokemon")

game.events.replace(GenerousDefeat())
defeat = game.defeat.resolve(state.player, pokelib.BattleOutcome.LOST)
print(f"own defeat event: lost {defeat.money_lost if defeat else -1} coins, money now {state.player.money}")

game.events.replace(Welcome())
house = game.data.map("dawnbrook").buildings[0]
state.player.location = pokelib.Location(map_id="dawnbrook", position=pokelib.Position(x=house.door.x, y=house.door.y + 1))
game.exploration.step(state, pokelib.Direction.UP)

notices = []
handle = game.events.add_observer(lambda notice, player: (notices.append(notice.id),
                                                           print(f"observed '{notice.id}' about '{notice.subject}'")))
game.events.replace(Congratulations())
state.player.receive_pokemon(game.pokemon_factory.create("charmander", 20))
game.evolutions.evolve(state.player, len(state.player.party) - 1)
game.events.remove_observer(handle)

player = state.player
print("obedience level:", game.obedience.level(player))
game.events.run(player, "badge_earned", subject="boulder", amount=20)
print("after a badge:", game.obedience.level(player))
where = game.center.receive_item(player, "potion", 3)
print("found item went to the", "bag" if where == pokelib.ItemDestination.BAG else "PC")
print(f"caught species: {game.pokedex.caught_count(player)}, events observed: {len(notices)}")
