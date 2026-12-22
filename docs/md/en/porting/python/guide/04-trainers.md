# 4. Trainers, PC, Pokédex, trades and eggs

[Italiano](../../../../it/porting/python/guide/04-trainers.md) · [Index](../00-index.md)

There are two kinds of trainer: the `Player` (who plays) and the `Npc` (the others). Both have a **party, a bag and money**.

```python
me = game.trainer_factory.create_player("player", "Red")
rival = game.trainer_factory.create_npc("rival_blue")  # from data/trainers/
```

The player has two identifiers. `id` is the text key you choose (here `"player"`): it is used for Pokémon (`owner_id`) and for saving. `trainer_number` is the **trainer ID**: 16 random decimal digits, generated when the `Player` is created and written to the save file (`trainer_number`), so it does not change at every load. An old save without the field gets a new one; a value that is not 16 digits makes loading throw `SaveError`. `Npc`s do not have it.

You usually do not create the player this way: you use `game.new_game(...)`, which also gives the [starting equipment](12-game-loop.md#the-new-game).

## In short

| I want to... | I use |
|---|---|
| give a Pokémon | `gifts.give(player, pokemon)` |
| the starter | `gifts.choose_starter(player, pokemon)` |
| a trainer from the data | `trainer_factory.create_npc("rival_blue")` |
| trade | `pokemon_trade.trade(a, 0, b, 0)` |
| use the day care | `breeding.deposit(player, 0)` |

- **Events that fire:** `pokemon_received`, `starter_chosen`, `trade_completed`, `egg_hatched`
- **You can change:** what happens next, with the [events](02-events.md); eggs in `game.json`
- **All the details:** [services](../reference/02-pokemon-trainers.md), [models](../reference/06-models.md)

## The party

```python
player.party  # up to 6 Pokémon
player.swap_party(0, 1)  # change the order
player.party_member(0).heal(10)  # modify one Pokémon
player.able_count  # how many can fight
player.heal_all()  # heal them all
```

## Giving the player a Pokémon

Starter, catch, gift: the call is always one.

```python
where = player.receive_pokemon(game.pokemon_factory.create("pidgey", 4))
if where == pokelib.ReceiveDestination.PC:
    ...  # "it was sent to the PC"
if where == pokelib.ReceiveDestination.NONE:
    ...  # there is no room
```

It fills the party, then the PC, and records the species in the Pokédex.

If it is a moment of the game (a gift, the starter) go through `gifts`: it does the same thing and runs the event, so you can react.

```python
game.gifts.give(player, game.pokemon_factory.create("eevee", 10))
# sets has_starter
game.gifts.choose_starter(player, game.pokemon_factory.create("squirtle", 5))
```

## The PC

```python
player.deposit_to_pc(1)  # False if it would be the last one able to fight
player.withdraw_from_pc(0, 0)  # box 0, slot 0
p = player.pc.at(0, 0)
if p:
    ...  # p->get() is the Pokémon in that slot
```

The PC also holds items (`player.pc_items`). The number and size of the boxes are in the data. If the PC should work only in Centers, use the [Center service](11-places-and-people.md#pokémon-center-and-pc).

## The Pokédex

Each species is unseen, seen or caught. Battles update it by themselves.

```python
player.pokedex.mark_seen("mew")  # for example after a cutscene
player.pokedex.caught_count
for entry in player.pokedex.entries():
    ...  # dexNumber, speciesId, status
```

A species' card (height, weight, abilities, gender, egg groups, catch rate and description) is read from the data, with no extra service:

```python
species = game.data.species("bulbasaur")

species.height_dm       # decimetres: 7 = 0.7 m
species.weight_hg       # hectograms: 69 = 6.9 kg
species.abilities       # ids; the name is ability.<id>
species.male_percent    # None = genderless
species.egg_groups      # ids; the name is egg_group.<id>
species.catch_rate

game.localization.text("species_description." + species.id)
```

## Money, badges and steps

```python
player.add_money(500)
if player.spend_money(200):
    ...  # paid
player.add_badge("boulder")
player.has_badge("boulder")
```

## NPC trainers

They are written in the data. An `Npc` also tells you how to present it:

```python
text = game.localization
text.text(rival.name_key)  # the name
rival.trainer_class  # the class, to pick the sprite
line = rival.dialogue_key("intro")
if line:
    text.text(line)
```

To put them on the map and have them challenge you, see [chapter 11](11-places-and-people.md#trainers-on-the-map).

## Trades

A trade happens between two players (two playthroughs, or an NPC you built as a `Player`).

```python
friendly = game.trainer_factory.create_player("friend", "Green")
friendly.receive_pokemon(game.pokemon_factory.create("kadabra", 20))

trades = game.pokemon_trade
if trades.can_trade(player, 0, friendly, 0):
    result = trades.trade(player, 0, friendly, 0)
    if result.first_evolved_into:
        ...  # the Pokémon received by player has evolved
```

The Pokémon remembers its first trainer: `original_trainer_id` (the text key), `original_trainer_name` (the name) and `original_trainer_number` (the 16-digit trainer ID, empty for `Npc`s), and trade evolutions kick in here. Moving the data from one machine to another (network, files) is your job.

## Day care and eggs

You decide where the day care is; the library handles what happens inside.

```python
day_care = game.breeding
day_care.deposit(player, 0)  # leave the first Pokémon (two at most)
day_care.deposit(player, 0)
day_care.step(player, 1)  # advance the day care by one step
if day_care.has_egg(player):
    day_care.collect_egg(player)

for i in day_care.step_eggs(player, 1):
    ...  # the egg in slot i has hatched
day_care.withdraw(player, 0)
```

- Two Pokémon make eggs if they are male and female and have an egg group in common (`compatible`).
- The baby is the first stage of the mother's line and inherits some IVs.
- An egg (`is_egg`) does not fight and is not healed.
- Chances and steps needed are set in `config/game.json`.

If you move the player with [`exploration.step`](12-game-loop.md), the day care and the eggs already advance by themselves (`step_taken` event): do **not** call `step` and `step_eggs`, or you would count every step twice.

Examples: `trainer_factory_example`, `trade_example`, `breeding_example`.

Next: [5. Items](05-items.md)
