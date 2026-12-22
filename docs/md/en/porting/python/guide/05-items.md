# 5. Items and bag

[Italiano](../../../../it/porting/python/guide/05-items.md) · [Index](../00-index.md)

## In short

| I want to... | I use |
|---|---|
| add to the bag | `player.bag.add("potion", 3)` |
| know whether it is useful for something | `item_service.can_use(item, pokemon)` |
| use it on a member | `item_service.use_on_party(player, "potion", 0)` |
| make it hold something | `pokemon.set_held_item("leftovers")` |

- **Events that fire:** `item_used`, and if needed `level_up` and `evolution`
- **You can change:** new items in `items/*.json`
- **All the details:** [`item_service`](../reference/02-pokemon-trainers.md)

## The bag

```python
player.bag.add("potion", 3)  # says how many actually fitted
player.bag.remove("potion")  # False if you do not have enough
player.bag.count("potion")
player.bag.has("town_map")  # handy for key items
```

For the bag menu, ask for one **pocket** at a time:

```python
for entry in player.bag.pocket(pokelib.ItemCategory.MEDICINE):
    name = game.localization.text("item." + entry.item_id)

    print(f"{name} x{entry.quantity}")
```

The pockets are: `Medicine`, `Ball`, `Machine` (TM), `HiddenMachine` (HM), `Evolution`, `Battle`, `Berry`, `Key`, `Misc`.

## Using an item

```python
items = game.item_service
potion = game.data.item("potion")

if items.can_use(potion, pokemon):
    result = items.use_from_bag(player.bag, "potion", pokemon)
    for line in result.messages:
        print(line)
```

- `can_use` changes nothing: use it to grey out useless entries.
- `use_from_bag` consumes the item **only if it did something**.
- The messages are already translated.
- `result.level_up` and `result.evolved_into` tell you whether you need to show an animation.

For a party member, during the game, prefer `use_on_party`: it does the same things and also runs the events (`item_used`, `level_up`, `evolution`).

```python
result = game.item_service.use_on_party(player, "rare_candy", 0)
```

**TMs and HMs only for those who can:** a TM or an HM can be used on a Pokémon only if its species lists the move in `machines` (see [Your content](09-your-content.md#species)). Check first with `pokemon.can_learn_by_machine("thunderbolt")` or with `item_service.can_use`: it tells you `false` if the species cannot learn it, if it already knows it, or if it has no room and you have not chosen a move to forget.

Some items need a move to be chosen (Ether, PP Up, a TM on a Pokémon with four moves):

```python
choice = pokelib.ItemUseContext()
choice.move_slot = 1  # which move to refill
choice.replace_move_slot = 3  # which move to forget
game.item_service.use_from_bag(player.bag, "ether", pokemon, choice)
```

## What an item can do

You decide it in its JSON file, without code:

| Effect | Example |
|---|---|
| restore HP | Potion |
| cure a status | Antidote, Full Heal |
| revive | Revive |
| restore PP | Ether, Elixir |
| gain levels | Rare Candy |
| give effort values | Protein |
| raise maximum PP | PP Up |
| evolve | stones |
| teach a move | TM (consumed), HM (kept) |
| catch | Balls (in battle only) |

Other items do different jobs: [fishing rods and repels](10-world.md#fishing-and-repels), and **held** items.

## Held items

```python
pokemon.set_held_item("leftovers")  # Leftovers
pokemon.set_held_item("")  # take it away
```

They act by themselves in battle: berries eaten at the right moment, Leftovers, Charcoal, Choice Band, Life Orb, Focus Sash, Exp. Share and so on. Moving an item between bag and Pokémon is up to your menu (`remove`, then `set_held_item`).

Buying and selling: [shops](11-places-and-people.md#shops).

Example: `item_service_example`.

Next: [6. Battles](06-battles.md)
