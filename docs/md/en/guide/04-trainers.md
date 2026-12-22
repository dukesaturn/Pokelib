# 4. Trainers, PC, Pokédex, trades and eggs

[Italiano](../../it/guide/04-trainers.md) · [Index](../00-index.md)

There are two kinds of trainer: the `Player` (who plays) and the `Npc` (the others). Both have a **party, a bag and money**.

```cpp
pokelib::Player me = game->trainerFactory().createPlayer("player", "Red");
pokelib::Npc rival = game->trainerFactory().createNpc("rival_blue");   // from data/trainers/
```

The player has two identifiers. `id()` is the text key you choose (here `"player"`): it is used for Pokémon (`ownerId`) and for saving. `trainerNumber()` is the **trainer ID**: 16 random decimal digits, generated when the `Player` is created and written to the save file (`trainerNumber`), so it does not change at every load. An old save without the field gets a new one; a value that is not 16 digits makes loading throw `SaveError`. `Npc`s do not have it.

You usually do not create the player this way: you use `game->newGame(...)`, which also gives the [starting equipment](12-game-loop.md#the-new-game).

## In short

| I want to... | I use |
|---|---|
| give a Pokémon | `gifts().give(player, pokemon)` |
| the starter | `gifts().chooseStarter(player, pokemon)` |
| a trainer from the data | `trainerFactory().createNpc("rival_blue")` |
| trade | `pokemonTrade().trade(a, 0, b, 0)` |
| use the day care | `breeding().deposit(player, 0)` |

- **Events that fire:** `pokemon_received`, `starter_chosen`, `trade_completed`, `egg_hatched`
- **You can change:** what happens next, with the [events](02-events.md); eggs in `game.json`
- **All the details:** [services](../reference/02-pokemon-trainers.md), [models](../reference/06-models.md)

## The party

```cpp
player.party();                   // up to 6 Pokémon
player.swapParty(0, 1);           // change the order
player.partyMember(0).heal(10);   // modify one Pokémon
player.ableCount();               // how many can fight
player.healAll();                 // heal them all
```

## Giving the player a Pokémon

Starter, catch, gift: the call is always one.

```cpp
const auto where = player.receivePokemon(game->pokemonFactory().create("pidgey", 4));
if (where == pokelib::ReceiveDestination::Pc) {
    /* "it was sent to the PC" */
}
if (where == pokelib::ReceiveDestination::None) {
    /* there is no room */
}
```

It fills the party, then the PC, and records the species in the Pokédex.

If it is a moment of the game (a gift, the starter) go through `gifts()`: it does the same thing and runs the event, so you can react.

```cpp
game->gifts().give(player, game->pokemonFactory().create("eevee", 10));
// sets has_starter
game->gifts().chooseStarter(player, game->pokemonFactory().create("squirtle", 5));
```

## The PC

```cpp
player.depositToPc(1);               // false if it would be the last one able to fight
player.withdrawFromPc(0, 0);         // box 0, slot 0
if (auto p = player.pc().at(0, 0)) {
    /* p->get() is the Pokémon in that slot */
}
```

The PC also holds items (`player.pcItems()`). The number and size of the boxes are in the data. If the PC should work only in Centers, use the [Center service](11-places-and-people.md#pokémon-center-and-pc).

## The Pokédex

Each species is unseen, seen or caught. Battles update it by themselves.

```cpp
player.pokedex().markSeen("mew");   // for example after a cutscene
player.pokedex().caughtCount();
for (const auto& entry : player.pokedex().entries()) {
    /* dexNumber, speciesId, status */
}
```

A species' card (height, weight, abilities, gender, egg groups, catch rate and description) is read from the data, with no extra service:

```cpp
const auto& species = context.data().species("bulbasaur");
species.heightDm;      // decimetres: 7 = 0.7 m
species.weightHg;      // hectograms: 69 = 6.9 kg
species.abilities;     // ids; the name is ability.<id>
species.malePercent;   // empty = genderless
species.eggGroups;     // ids; the name is egg_group.<id>
species.catchRate;
context.localization().text("species_description." + species.id);
```

## Money, badges and steps

```cpp
player.addMoney(500);
if (player.spendMoney(200)) {
    /* paid */
}
player.addBadge("boulder");
player.hasBadge("boulder");
```

## NPC trainers

They are written in the data. An `Npc` also tells you how to present it:

```cpp
auto& text = game->localization();
text.text(rival.nameKey());   // the name
rival.trainerClass();         // the class, to pick the sprite
if (auto line = rival.dialogueKey("intro"))
    text.text(*line);
```

To put them on the map and have them challenge you, see [chapter 11](11-places-and-people.md#trainers-on-the-map).

## Trades

A trade happens between two players (two playthroughs, or an NPC you built as a `Player`).

```cpp
pokelib::Player friendly = game->trainerFactory().createPlayer("friend", "Green");
friendly.receivePokemon(game->pokemonFactory().create("kadabra", 20));

auto& trades = game->pokemonTrade();
if (trades.canTrade(player, 0, friendly, 0)) {
    const auto result = trades.trade(player, 0, friendly, 0);
    if (result.firstEvolvedInto) {
        /* the Pokémon received by player has evolved */
    }
}
```

The Pokémon remembers its first trainer: `originalTrainerId()` (the text key), `originalTrainerName()` (the name) and `originalTrainerNumber()` (the 16-digit trainer ID, empty for `Npc`s), and trade evolutions kick in here. Moving the data from one machine to another (network, files) is your job.

## Day care and eggs

You decide where the day care is; the library handles what happens inside.

```cpp
auto& dayCare = game->breeding();
dayCare.deposit(player, 0);   // leave the first Pokémon (two at most)
dayCare.deposit(player, 0);
dayCare.step(player, 1);   // advance the day care by one step
if (dayCare.hasEgg(player))
    dayCare.collectEgg(player);

for (std::size_t i : dayCare.stepEggs(player, 1)) {
    /* the egg in slot i has hatched */
}
dayCare.withdraw(player, 0);
```

- Two Pokémon make eggs if they are male and female and have an egg group in common (`compatible`).
- The baby is the first stage of the mother's line and inherits some IVs.
- An egg (`isEgg()`) does not fight and is not healed.
- Chances and steps needed are set in `config/game.json`.

If you move the player with [`exploration().step`](12-game-loop.md), the day care and the eggs already advance by themselves (`step_taken` event): do **not** call `step` and `stepEggs`, or you would count every step twice.

Examples: `trainer_factory_example`, `trade_example`, `breeding_example`.

Next: [5. Items](05-items.md)
