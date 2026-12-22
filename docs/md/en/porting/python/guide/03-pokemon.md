# 3. Pokémon

[Italiano](../../../../it/porting/python/guide/03-pokemon.md) · [Index](../00-index.md)

A `Pokemon` is a complete object: it has stats, moves, experience, a health status. The factory creates it, then you talk to it directly.

## In short

| I want to... | I use |
|---|---|
| create a Pokémon | `pokemon_factory.create("pikachu", 12)` |
| decide its details | `pokemon_factory.create(spec)` |
| make it evolve | `evolutions.evolve(player, 0)` |
| raise friendship | `friendship.change(player, 0, 5)` |
| heal it | `pokemon.restore_fully()` |

- **Events that fire:** `level_up`, `evolution`, `friendship_changed`
- **You can change:** the effects of levels and evolutions with the [events](02-events.md); the limits in `game.json`
- **All the details:** [services](../reference/02-pokemon-trainers.md), [`Pokemon` model](../reference/06-models.md)

## Creating one

```python
factory = game.pokemon_factory
simple = factory.create("charmander", 5)
```

To decide the details (a legendary, a gift, the rival's starter), fill in a `PokemonSpec`. Whatever you leave out is chosen for you.

```python
spec = pokelib.PokemonSpec()
spec.species_id = "pikachu"
spec.level = 12
spec.nickname = "Sparky"
spec.nature_id = "jolly"
spec.gender = pokelib.Gender.FEMALE
spec.shiny = True
spec.held_item_id = "oran_berry"
spec.moves = ["thunder_shock", "quick_attack"]
sparky = game.pokemon_factory.create(spec)
```

You can also fix `ivs` and `ability_id`. Without `moves`, it knows the last four moves its species learns up to that level.

## Reading it (for your screens)

| To show | Call |
|---|---|
| name and species | `nickname`, `species.id` |
| level and experience | `level`, `experience`, `experience_for_next_level` |
| health | `hp`, `max_hp`, `is_fainted`, `status` |
| stats | `stat(pokelib.Stat.ATTACK)`, `ivs`, `evs` |
| nature | `nature`, `gender`, `ability_id`, `shiny` |
| moves | `moves` (id, current and max PP) |
| the rest | `held_item_id`, `friendship`, `original_trainer_id` |

Remember that these are **ids**: the text comes from [localization](07-text-and-random.md).

## Health and status

```python
pokemon.take_damage(10)  # returns the damage actually dealt
pokemon.heal(20)
pokemon.set_status(pokelib.Status.POISON)  # False if it cannot get it
pokemon.restore_fully()  # HP, status and PP
```

- A Pokémon has one status at a time: burn, freeze, paralysis, poison, bad poison or sleep.
- Some types are immune (a Fire type cannot be burned). The list is in the data.
- At 0 HP it has fainted; `revive(hp)` brings it back.

## Experience, levels and new moves

In battle experience arrives by itself. Outside, you give it:

```python
up = pokemon.gain_experience(5000)
for move in up.learned_moves:
    ...  # announce: it learned...
```

If the four slots are full, the new move stays **pending**: ask the player what to do.

```python
while pokemon.pending_moves:
    move = pokemon.pending_moves[0]
    # in place of the first one
    if pokemon.can_forget_move(0):
        pokemon.learn_pending_move(move, 0)
    else:
        pokemon.discard_pending_move(move)  # or give it up
```

HM moves cannot be forgotten: that is why `can_forget_move` exists.

**Move reminder:** `relearnable_moves()` lists the moves the Pokémon could get back. Turn it into a character in your game, then use `learn_move` (free slot) or `replace_move(slot, move)`.

## Evolution

For Pokémon in the party use the `evolutions` service: it evolves them, records the species in the Pokédex and runs the `evolution` event.

```python
evolutions = game.evolutions
next = evolutions.pending(player, 0)  # can it evolve by level?
if next:
    # show the animation, let the player cancel
    evolutions.evolve(player, 0)
evolutions.evolve_to(player, 0, "raichu")  # you pick the species
```

For stones use the [item](05-items.md). With the Pokémon in hand you can also ask about the other triggers: `item_evolution("fire_stone")` and `friendship_evolution("night")`. Trade evolution is applied by the [trade service](04-trainers.md#trades).

**Careful:** after a battle that ends well (trainer, wild, catch, escape) the standard events evolve whoever is ready by themselves. To ask the player for confirmation, replace `victory`, `wild_victory`, `caught` and `fled` ([how to do it](11-places-and-people.md#the-ready-made-events)).

## Friendship

`friendship` goes from 0 to 255. It rises by itself with every level gained, drops by 1 when the Pokémon faints, and a newly hatched one starts at 120 at least. These are [standard events](11-places-and-people.md#the-ready-made-events): you can replace them.

To raise it with your own things (massages, berries, walks) go through the service:

```python
game.friendship.change(player, 0, 5)
```

## Other forms

A regional or alternate form is simply another species with its own file. Forms that appear only in battle (in the rain, with a mega stone, at low HP) are explained [here](09-your-content.md#battle-forms).

Examples: `pokemon_factory_example`, `collection_example`.

Next: [4. Trainers](04-trainers.md)
