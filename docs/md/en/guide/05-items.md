# 5. Items and bag

[Italiano](../../it/guide/05-items.md) · [Index](../00-index.md)

## In short

| I want to... | I use |
|---|---|
| add to the bag | `player.bag().add("potion", 3)` |
| know whether it is useful for something | `itemService().canUse(item, pokemon)` |
| use it on a member | `itemService().useOnParty(player, "potion", 0)` |
| make it hold something | `pokemon.setHeldItem("leftovers")` |

- **Events that fire:** `item_used`, and if needed `level_up` and `evolution`
- **You can change:** new items in `items/*.json`
- **All the details:** [`itemService()`](../reference/02-pokemon-trainers.md)

## The bag

```cpp
player.bag().add("potion", 3);   // says how many actually fitted
player.bag().remove("potion");   // false if you do not have enough
player.bag().count("potion");
player.bag().has("town_map");   // handy for key items
```

For the bag menu, ask for one **pocket** at a time:

```cpp
for (const auto& entry : player.bag().pocket(pokelib::ItemCategory::Medicine))
    std::cout << game->localization().text("item." + entry.itemId) << " x" << entry.quantity
              << '\n';
```

The pockets are: `Medicine`, `Ball`, `Machine` (TM), `HiddenMachine` (HM), `Evolution`, `Battle`, `Berry`, `Key`, `Misc`.

## Using an item

```cpp
auto& items = game->itemService();
const pokelib::ItemData& potion = game->data().item("potion");

if (items.canUse(potion, pokemon)) {
    const auto result = items.useFromBag(player.bag(), "potion", pokemon);
    for (const std::string& line : result.messages)
        std::cout << line << '\n';
}
```

- `canUse` changes nothing: use it to grey out useless entries.
- `useFromBag` consumes the item **only if it did something**.
- The messages are already translated.
- `result.levelUp` and `result.evolvedInto` tell you whether you need to show an animation.

For a party member, during the game, prefer `useOnParty`: it does the same things and also runs the events (`item_used`, `level_up`, `evolution`).

```cpp
const auto result = game->itemService().useOnParty(player, "rare_candy", 0);
```

**TMs and HMs only for those who can:** a TM or an HM can be used on a Pokémon only if its species lists the move in `machines` (see [Your content](09-your-content.md#species)). Check first with `pokemon.canLearnByMachine("thunderbolt")` or with `itemService().canUse`: it tells you `false` if the species cannot learn it, if it already knows it, or if it has no room and you have not chosen a move to forget.

Some items need a move to be chosen (Ether, PP Up, a TM on a Pokémon with four moves):

```cpp
pokelib::ItemUseContext choice;
choice.moveSlot = 1;          // which move to refill
choice.replaceMoveSlot = 3;   // which move to forget
game->itemService().useFromBag(player.bag(), "ether", pokemon, choice);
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

```cpp
pokemon.setHeldItem("leftovers");   // Leftovers
pokemon.setHeldItem("");            // take it away
```

They act by themselves in battle: berries eaten at the right moment, Leftovers, Charcoal, Choice Band, Life Orb, Focus Sash, Exp. Share and so on. Moving an item between bag and Pokémon is up to your menu (`remove`, then `setHeldItem`).

Buying and selling: [shops](11-places-and-people.md#shops).

Example: `item_service_example`.

Next: [6. Battles](06-battles.md)
