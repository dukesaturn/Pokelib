# 2. Pokémon and trainers

[Italiano](../../it/reference/02-pokemon-trainers.md) · [← Reference](00-index.md)

Guide chapters: [Pokémon](../guide/03-pokemon.md), [Trainers](../guide/04-trainers.md), [Items](../guide/05-items.md).

**On this page**

| Entry | What it is for |
|---|---|
| [IPokemonFactory: `pokemonFactory()`](#ipokemonfactory-pokemonfactory) | Creates and rebuilds Pokémon |
| [ITrainerFactory: `trainerFactory()`](#itrainerfactory-trainerfactory) | Creates players and trainers |
| [IEvolutionService: `evolutions()`](#ievolutionservice-evolutions) | Evolves Pokémon |
| [IFriendshipService: `friendship()`](#ifriendshipservice-friendship) | Changes friendship |
| [IGiftService: `gifts()`](#igiftservice-gifts) | Gives the player a Pokémon |
| [IItemService: `itemService()`](#iitemservice-itemservice) | Uses items |
| [IPokedexService: `pokedex()`](#ipokedexservice-pokedex) | Records seen and caught species |
| [IObedienceService: `obedience()`](#iobedienceservice-obedience) | The level up to which Pokémon obey |
| [IBreedingService: `breeding()`](#ibreedingservice-breeding) | Day care and eggs |
| [IPokemonTradeService: `pokemonTrade()`](#ipokemontradeservice-pokemontrade) | Trades between trainers |

## IPokemonFactory: `pokemonFactory()`

### Methods

| Method | Does |
|---|---|
| `create(species, level)` | a Pokémon with random nature, IVs, gender and ability |
| `create(PokemonSpec)` | a Pokémon with what you decide |
| `restore(PokemonState)` | rebuilds a Pokémon from `snapshot()` |

If you do not specify the moves, it receives the last ones learned at its level.

### Declaration

```cpp
class IPokemonFactory {
public:
    Pokemon create(const PokemonSpec& spec) const;
    Pokemon restore(const PokemonState& state) const;

    Pokemon create(std::string speciesId, int level) const;
};
```

### Example

```cpp
PokemonSpec spec;
spec.speciesId = "pikachu";
spec.level = 20;
spec.shiny = true;
spec.moves = std::vector<std::string>{"thunder_shock", "quick_attack"};
Pokemon special = game.pokemonFactory().create(spec);
Pokemon copy = game.pokemonFactory().restore(special.snapshot());
```

### What you can do with it

Starters, legendaries with fixed IVs, event shinies, gift eggs, copies of a Pokémon.

### Replace

No. Rules like maximum IVs and shiny probability are in `config/game.json`. To force something use `PokemonSpec`.

### Used by the library in

Trainers, wild encounters, day care, saves. A wrapper does not change the Pokémon created there.

## ITrainerFactory: `trainerFactory()`

### Methods

| Method | Does |
|---|---|
| `createPlayer(id, name)` | an empty player, without the `new_game` event |
| `createNpc(trainerId)` | the trainer from the JSON, with party and bag |

### Declaration

```cpp
class ITrainerFactory {
public:
    Player createPlayer(TrainerId id, std::string name) const;
    Npc createNpc(std::string_view trainerId) const;
};
```

### Example

```cpp
Player friendPlayer = game.trainerFactory().createPlayer("friend", "Blue");
Npc leader = game.trainerFactory().createNpc("leader_flint");
for (const Pokemon& pokemon : leader.party())
    std::cout << pokemon.species().id << "\n";
```

To start a game use `game.newGame`.

### What you can do with it

A second player for trades and local battles, the preview of a gym leader's party.

### Replace

No. The parties are in `trainers/*.json`. To change the start of the game change `config/newgame.json` or replace the `new_game` event.

### Used by the library in

`newGame`, trainers on the map, battle sessions, saves.

## IEvolutionService: `evolutions()`

### Methods

| Method | Does |
|---|---|
| `pending(player, index)` | the species it can evolve into by level, if any |
| `evolve(player, index)` | makes it evolve |
| `evolveTo(player, index, species)` | an evolution you decide |

It runs the `evolution` event.

### Declaration

```cpp
class IEvolutionService {
public:
    std::optional<std::string> pending(const Player& player, std::size_t partyIndex) const;
    std::optional<std::string> evolve(Player& player, std::size_t partyIndex) const;
    void evolveTo(Player& player, std::size_t partyIndex, std::string_view speciesId) const;
};
```

### Example

```cpp
if (auto target = game.evolutions().pending(player, 0))
    game.evolutions().evolve(player, 0);
```

Careful: the `victory`, `wild_victory`, `caught` and `fled` events evolve whoever is ready by themselves. To ask for confirmation you have to replace them.

### What you can do with it

Ask for confirmation before evolving, special evolutions in a place.

### Replace

The conditions are in the species JSON.

### Used by the library in

The end-of-battle events.

## IFriendshipService: `friendship()`

`change(player, index, delta)` changes the friendship and returns the new value. It runs `friendship_changed` (an empty event: to fill in or to observe).

### Declaration

```cpp
class IFriendshipService {
public:
    int change(Player& player, std::size_t partyIndex, int delta) const;
};
```

### Example

```cpp
game.friendship().change(player, 0, 10);
```

### What you can do with it

Massages, berries, penalties.

### Replace

The automatic increases are in the `level_up` and `pokemon_fainted` events: replace those.

### Used by the library in

`level_up`, `pokemon_fainted`.

## IGiftService: `gifts()`

### Methods

| Method | Does | Events |
|---|---|---|
| `give(player, pokemon)` | into the party, or into the PC if it is full | `pokemon_received` |
| `chooseStarter(player, pokemon)` | same as above | also `starter_chosen` |

It returns `Party`, `Pc` or `None` (no room).

### Declaration

```cpp
class IGiftService {
public:
    ReceiveDestination give(Player& player, Pokemon pokemon) const;
    ReceiveDestination chooseStarter(Player& player, Pokemon pokemon) const;
};
```

### Example

```cpp
auto where = game.gifts().chooseStarter(player, game.pokemonFactory().create("squirtle", 5));
if (where == ReceiveDestination::None)
    std::cout << "No room\n";
```

### Replace

Where the Pokémon ends up, no. What happens next, yes: `pokemon_received` records it in the Pokédex, `starter_chosen` sets the `has_starter` flag.

### Used by the library in

Nobody. A wrapper is enough.

## IItemService: `itemService()`

### Methods

| Method | Does |
|---|---|
| `canUse(item, pokemon)` | tells whether it would have an effect |
| `use(item, pokemon)` | applies it, without touching the bag |
| `useFromBag(bag, id, pokemon)` | applies and consumes |
| `useOnParty(player, id, index)` | same as above, and runs the events |

`ItemUseContext` carries `moveSlot` (for Ethers) and `replaceMoveSlot` (for TMs with four moves). `ItemUseResult` says whether it was used, with the messages already translated. HMs are not consumed.

### Declaration

```cpp
class IItemService {
public:
    bool canUse(const ItemData& item, const Pokemon& target,
                const ItemUseContext& context = {}) const;
    ItemUseResult use(const ItemData& item, Pokemon& target,
                      const ItemUseContext& context = {}) const;
    ItemUseResult useFromBag(Bag& bag, std::string_view itemId, Pokemon& target,
                             const ItemUseContext& context = {}) const;
    ItemUseResult useOnParty(Player& player, std::string_view itemId, std::size_t partyIndex,
                             const ItemUseContext& context = {}) const;
};
```

### Example

```cpp
ItemUseResult result = game.itemService().useOnParty(player, "potion", 0);
for (const std::string& message : result.messages)
    std::cout << message << "\n";
```

In the game use `useOnParty`: it is the only one that runs `item_used`, `level_up` and `evolution`.

### What you can do with it

A bag menu, disabling useless entries, TMs, evolution stones.

### Replace

The service, no. A new item is made in JSON by combining the existing effects. A truly new effect requires C++ in the library.

### Used by the library in

Battle engine and battle menu.

## IPokedexService: `pokedex()`

It records the species seen and caught. The `Pokedex` model only knows how to count; the service knows how a species is recorded: it records it together with its base form.

### Methods

| Method | Does |
|---|---|
| `registerSeen(player, species)` | marks a species as seen |
| `registerCaught(player, species)` | marks a species as caught (and seen) |
| `seenCount(player)`, `caughtCount(player)` | how many base species |

### Declaration

```cpp
class IPokedexService {
public:
    void registerSeen(Player& player, std::string_view speciesId) const;
    void registerCaught(Player& player, std::string_view speciesId) const;
    int seenCount(const Player& player) const;
    int caughtCount(const Player& player) const;
};
```

### Example

```cpp
std::cout << game.pokedex().caughtCount(player) << " caught\n";
```

### What you can do with it

A Pokédex screen, rewards for milestones (for example in a `caught` observer).

### Replace

The events that call it.

### Used by the library in

The `evolution`, `pokemon_received`, `trade_completed` and `egg_hatched` events (`registerCaught`).

## IObedienceService: `obedience()`

It holds the **level up to which Pokémon obey you**. It starts at 10 (`kBaseObedienceLevel`) and rises with badges.

### Methods

| Method | Does |
|---|---|
| `level(player)` | the current level |
| `raise(player, level)` | raises it (never lowers it) up to `maxLevel` |
| `obeys(player, pokemon)` | `true` if the Pokémon obeys: you trained it (you are its original trainer) or its level does not exceed the obedience level |

The level comes from `badge_earned`: whoever gives the badge has `"obedienceLevel"` in their JSON (from 1 to `maxLevel`; `VictoryEvent` passes it as `amount`, the League passes the maximum). **The battle engine does not apply disobedience yet**: `obeys` is there for you to do it in your controller.

### Declaration

```cpp
class IObedienceService {
public:
    int level(const Player& player) const;
    void raise(Player& player, int level) const;
    bool obeys(const Player& player, const Pokemon& pokemon) const;
};
```

### Example

```cpp
if (!game.obedience().obeys(player, pokemon))
    showDisobeys(pokemon);
```

## IBreedingService: `breeding()`

### Methods

| Method | Does |
|---|---|
| `compatible(a, b)`, `eggChancePercent(a, b)` | to tell the player whether the pair is good |
| `deposit(player, index)`, `withdraw(player, position)` | the day care |
| `step(player, steps)` | advances the day care |
| `hasEgg(player)`, `collectEgg(player)` | the egg that is ready |
| `stepEggs(player, steps)` | advances the eggs in the party, returns the ones that hatched |
| `makeEgg(player, a, b)` | an egg right away |

It runs `egg_hatched`, which records the species in the Pokédex and brings friendship to at least 120. The steps already advance by themselves with `exploration().step`.

### Declaration

```cpp
class IBreedingService {
public:
    bool compatible(const Pokemon& first, const Pokemon& second) const;
    int eggChancePercent(const Pokemon& first, const Pokemon& second) const;
    Pokemon makeEgg(const Player& player, const Pokemon& first, const Pokemon& second) const;

    bool deposit(Player& player, std::size_t partyIndex) const;
    bool withdraw(Player& player, std::size_t slot) const;
    void step(Player& player, int steps) const;
    bool hasEgg(const Player& player) const;
    bool collectEgg(Player& player) const;

    std::vector<std::size_t> stepEggs(Player& player, int steps) const;
};
```

### Example

```cpp
game.breeding().deposit(player, 1);
game.breeding().deposit(player, 1);
game.breeding().step(player, 1000);
if (game.breeding().hasEgg(player))
    game.breeding().collectEgg(player);
```

### Replace

Probabilities and steps are in `config/game.json`. To change what happens at every step replace `step_taken`.

### Used by the library in

`step_taken`.

## IPokemonTradeService: `pokemonTrade()`

`canTrade(a, i, b, j)` and `trade(a, i, b, j)`. It evolves whoever evolves by trade. It runs `trade_completed` for both.

### Declaration

```cpp
struct PokemonTradeResult {
    std::optional<std::string> firstEvolvedInto;
    std::optional<std::string> secondEvolvedInto;
};

class IPokemonTradeService {
public:
    bool canTrade(const Player& first, std::size_t firstIndex, const Player& second,
                  std::size_t secondIndex) const;
    PokemonTradeResult trade(Player& first, std::size_t firstIndex, Player& second,
                             std::size_t secondIndex) const;
};
```

### Example

```cpp
Player other = game.trainerFactory().createPlayer("friend", "Blue");
other.receivePokemon(game.pokemonFactory().create("kadabra", 30));
if (game.pokemonTrade().canTrade(player, 0, other, 0))
    game.pokemonTrade().trade(player, 0, other, 0);
```

### What you can do with it

Trades with an NPC or between two saves.

### Replace

No.

### Used by the library in

Nobody. A wrapper is enough.
