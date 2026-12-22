# 2. Pokémon and trainers

[Italiano](../../../../it/porting/python/reference/02-pokemon-trainers.md) · [← Reference](00-index.md)

Guide chapters: [Pokémon](../guide/03-pokemon.md), [Trainers](../guide/04-trainers.md), [Items](../guide/05-items.md).

**On this page**

| Entry | What it is for |
|---|---|
| [PokemonFactory: `pokemon_factory`](#pokemonfactory-pokemon_factory) | Creates and rebuilds Pokémon |
| [TrainerFactory: `trainer_factory`](#trainerfactory-trainer_factory) | Creates players and trainers |
| [EvolutionService: `evolutions`](#evolutionservice-evolutions) | Evolves Pokémon |
| [FriendshipService: `friendship`](#friendshipservice-friendship) | Changes friendship |
| [GiftService: `gifts`](#giftservice-gifts) | Gives the player a Pokémon |
| [ItemService: `item_service`](#itemservice-item_service) | Uses items |
| [PokedexService: `pokedex`](#pokedexservice-pokedex) | Records seen and caught species |
| [ObedienceService: `obedience`](#obedienceservice-obedience) | The level up to which Pokémon obey |
| [BreedingService: `breeding`](#breedingservice-breeding) | Day care and eggs |
| [PokemonTradeService: `pokemon_trade`](#pokemontradeservice-pokemon_trade) | Trades between trainers |

## PokemonFactory: `pokemon_factory`

### Methods

| Method | Does |
|---|---|
| `create(species, level)` | a Pokémon with random nature, IVs, gender and ability |
| `create(PokemonSpec)` | a Pokémon with what you decide |
| `restore(PokemonState)` | rebuilds a Pokémon from `snapshot()` |

If you do not specify the moves, it receives the last ones learned at its level.

### Example

```python
spec = pokelib.PokemonSpec()
spec.species_id = "pikachu"
spec.level = 20
spec.shiny = True
spec.moves = ["thunder_shock", "quick_attack"]
special = game.pokemon_factory.create(spec)
copy = game.pokemon_factory.restore(special.snapshot())
```

### What you can do with it

Starters, legendaries with fixed IVs, event shinies, gift eggs, copies of a Pokémon.

### Replace

No. Rules like maximum IVs and shiny probability are in `config/game.json`. To force something use `PokemonSpec`.

### Used by the library in

Trainers, wild encounters, day care, saves. A wrapper does not change the Pokémon created there.

## TrainerFactory: `trainer_factory`

### Methods

| Method | Does |
|---|---|
| `create_player(id, name)` | an empty player, without the `new_game` event |
| `create_npc(trainerId)` | the trainer from the JSON, with party and bag |

### Example

```python
friend_player = game.trainer_factory.create_player("friend", "Blue")
leader = game.trainer_factory.create_npc("leader_flint")
for pokemon in leader.party:
    print(pokemon.species.id)
```

To start a game use `game.new_game`.

### What you can do with it

A second player for trades and local battles, the preview of a gym leader's party.

### Replace

No. The parties are in `trainers/*.json`. To change the start of the game change `config/newgame.json` or replace the `new_game` event.

### Used by the library in

`new_game`, trainers on the map, battle sessions, saves.

## EvolutionService: `evolutions`

### Methods

| Method | Does |
|---|---|
| `pending(player, index)` | the species it can evolve into by level, if any |
| `evolve(player, index)` | makes it evolve |
| `evolve_to(player, index, species)` | an evolution you decide |

It runs the `evolution` event.

### Example

```python
target = game.evolutions.pending(player, 0)
if target:
    game.evolutions.evolve(player, 0)
```

Careful: the `victory`, `wild_victory`, `caught` and `fled` events evolve whoever is ready by themselves. To ask for confirmation you have to replace them.

### What you can do with it

Ask for confirmation before evolving, special evolutions in a place.

### Replace

The conditions are in the species JSON.

### Used by the library in

The end-of-battle events.

## FriendshipService: `friendship`

`change(player, index, delta)` changes the friendship and returns the new value. It runs `friendship_changed` (an empty event: to fill in or to observe).

### Example

```python
game.friendship.change(player, 0, 10)
```

### What you can do with it

Massages, berries, penalties.

### Replace

The automatic increases are in the `level_up` and `pokemon_fainted` events: replace those.

### Used by the library in

`level_up`, `pokemon_fainted`.

## GiftService: `gifts`

### Methods

| Method | Does | Events |
|---|---|---|
| `give(player, pokemon)` | into the party, or into the PC if it is full | `pokemon_received` |
| `choose_starter(player, pokemon)` | same as above | also `starter_chosen` |

It returns `Party`, `Pc` or `None` (no room).

### Example

```python
where = game.gifts.choose_starter(player, game.pokemon_factory.create("squirtle", 5))
if where == pokelib.ReceiveDestination.NONE:
    "No room\n"
```

### Replace

Where the Pokémon ends up, no. What happens next, yes: `pokemon_received` records it in the Pokédex, `starter_chosen` sets the `has_starter` flag.

### Used by the library in

Nobody. A wrapper is enough.

## ItemService: `item_service`

### Methods

| Method | Does |
|---|---|
| `can_use(item, pokemon)` | tells whether it would have an effect |
| `use(item, pokemon)` | applies it, without touching the bag |
| `use_from_bag(bag, id, pokemon)` | applies and consumes |
| `use_on_party(player, id, index)` | same as above, and runs the events |

`ItemUseContext` carries `move_slot` (for Ethers) and `replace_move_slot` (for TMs with four moves). `ItemUseResult` says whether it was used, with the messages already translated. HMs are not consumed.

### Example

```python
result = game.item_service.use_on_party(player, "potion", 0)
for message in result.messages:
    print(message)
```

In the game use `use_on_party`: it is the only one that runs `item_used`, `level_up` and `evolution`.

### What you can do with it

A bag menu, disabling useless entries, TMs, evolution stones.

### Replace

The service, no. A new item is made in JSON by combining the existing effects. A truly new effect requires C++ in the library.

### Used by the library in

Battle engine and battle menu.

## PokedexService: `pokedex`

It records the species seen and caught. The `Pokedex` model only knows how to count; the service knows how a species is recorded: it records it together with its base form.

### Methods

| Method | Does |
|---|---|
| `register_seen(player, species)` | marks a species as seen |
| `register_caught(player, species)` | marks a species as caught (and seen) |
| `seen_count(player)`, `caught_count(player)` | how many base species |

### Example

```python
print(f"{game.pokedex.caught_count(player)} caught\n")
```

### What you can do with it

A Pokédex screen, rewards for milestones (for example in a `caught` observer).

### Replace

The events that call it.

### Used by the library in

The `evolution`, `pokemon_received`, `trade_completed` and `egg_hatched` events (`register_caught`).

## ObedienceService: `obedience`

It holds the **level up to which Pokémon obey you**. It starts at 10 (`baseObedienceLevel` in `game.json`) and rises with badges.

### Methods

| Method | Does |
|---|---|
| `level(player)` | the current level |
| `raise(player, level)` | raises it (never lowers it) up to `maxLevel` |
| `obeys(player, pokemon)` | `true` if the Pokémon obeys: you trained it (you are its original trainer) or its level does not exceed the obedience level |

The level comes from `badge_earned`: whoever gives the badge has `"obedienceLevel"` in their JSON (from 1 to `maxLevel`; `VictoryEvent` passes it as `amount`, the League passes the maximum). **The battle engine does not apply disobedience yet**: `obeys` is there for you to do it in your controller.

### Example

```python
if not game.obedience.obeys(player, pokemon):
    show_disobeys(pokemon)
```

## BreedingService: `breeding`

### Methods

| Method | Does |
|---|---|
| `compatible(a, b)`, `egg_chance_percent(a, b)` | to tell the player whether the pair is good |
| `deposit(player, index)`, `withdraw(player, position)` | the day care |
| `step(player, steps)` | advances the day care |
| `has_egg(player)`, `collect_egg(player)` | the egg that is ready |
| `step_eggs(player, steps)` | advances the eggs in the party, returns the ones that hatched |
| `make_egg(player, a, b)` | an egg right away |

It runs `egg_hatched`, which records the species in the Pokédex and brings friendship to at least 120. The steps already advance by themselves with `exploration.step`.

### Example

```python
game.breeding.deposit(player, 1)
game.breeding.deposit(player, 1)
game.breeding.step(player, 1000)
if game.breeding.has_egg(player):
    game.breeding.collect_egg(player)
```

### Replace

Probabilities and steps are in `config/game.json`. To change what happens at every step replace `step_taken`.

### Used by the library in

`step_taken`.

## PokemonTradeService: `pokemon_trade`

`can_trade(a, i, b, j)` and `trade(a, i, b, j)`. It evolves whoever evolves by trade. It runs `trade_completed` for both.

### Example

```python
other = game.trainer_factory.create_player("friend", "Blue")
other.receive_pokemon(game.pokemon_factory.create("kadabra", 30))
if game.pokemon_trade.can_trade(player, 0, other, 0):
    game.pokemon_trade.trade(player, 0, other, 0)
```

### What you can do with it

Trades with an NPC or between two saves.

### Replace

No.

### Used by the library in

Nobody. A wrapper is enough.
