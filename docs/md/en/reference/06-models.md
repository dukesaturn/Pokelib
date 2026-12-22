# 6. Models

[Italiano](../../it/reference/06-models.md) · [← Reference](00-index.md)

Models are the objects the services give you. They are not replaced: the library creates them. To add information of your own use flags, `GameState::setSetting` or a map of yours that you keep separately.

**On this page**

| Entry | What it is for |
|---|---|
| [Pokemon](#pokemon) | A living Pokémon |
| [Trainer, Player, Npc](#trainer-player-npc) | Trainers and the player |
| [Bag, PcStorage, DayCare, Pokedex](#bag-pcstorage-daycare-pokedex) | Bag, PC, day care and Pokédex |
| [GameState](#gamestate) | The saved game |
| [Game data](#game-data) | They are read-only and come from `data()` |
| [World](#world) | Position, directions and the map view |
| [Battle](#battle) | Side 0 is you, side 1 is the opponent |
| [Errors](#errors) | Out-of-range indices and negative quantities throw the standard exceptions |

## Pokemon

A live Pokémon. It is created with `pokemonFactory()`.

| Group | Methods |
|---|---|
| identity | `species`, `baseSpecies`, `nature`, `nickname`, `setNickname`, `gender`, `abilityId`, `shiny`, `ownerId`, `originalTrainerId`, `originalTrainerName`, `originalTrainerNumber` |
| growth | `level`, `maxLevel`, `experience`, `experienceForNextLevel`, `gainExperience` |
| stats | `stats`, `stat`, `ivs`, `evs`, `ev`, `totalEvs`, `addEv` |
| health | `hp`, `maxHp`, `isFainted`, `takeDamage`, `heal`, `revive`, `restoreFully` |
| status | `status`, `canHaveStatus`, `setStatus`, `clearStatus` |
| moves | `moves`, `knowsMove`, `canLearnByMachine`, `hasFreeMoveSlot`, `learnMove`, `replaceMove`, `canForgetMove`, `usePp`, `restorePp`, `raiseMaxPp`, `relearnableMoves` |
| pending moves | `pendingMoves`, `learnPendingMove`, `discardPendingMove` |
| item and friendship | `heldItemId`, `setHeldItem`, `friendship`, `changeFriendship` |
| eggs | `isEgg`, `eggSteps`, `stepEgg` |
| evolution | `levelEvolution`, `itemEvolution`, `friendshipEvolution`, `tradeEvolution`, `evolveTo` |
| battle | `transformInto`, `overrideMove`, `assumeForm`, `revertTransform`, `isTransformed`, `isBattleForm` |
| copy | `snapshot` |

**What you can do with it:** a summary screen, an experience bar, "wants to learn a move", a move reminder.

```cpp
Pokemon& pokemon = player.partyMember(0);
pokemon.setNickname("Flame");
if (!pokemon.pendingMoves().empty())
    pokemon.learnPendingMove(pokemon.pendingMoves().front(), 0);
```

The model methods do not run events. To evolve or change friendship use the services.

## Trainer, Player, Npc

`Trainer` is the base.

| Common to all | Methods |
|---|---|
| identity | `id`, `gender`, `setGender` |
| money and bag | `money`, `addMoney`, `spendMoney`, `bag` |
| party | `party`, `partyMember`, `partyFull`, `addToParty`, `removeFromParty`, `swapParty`, `firstAbleIndex`, `ableCount`, `hasAblePokemon`, `healAll` |

| `Player` only | Methods |
|---|---|
| name, trainer ID and collections | `name`, `trainerNumber`, `setTrainerNumber`, `pokedex`, `pc`, `dayCare` |
| receiving | `receivePokemon`, `depositToPc`, `withdrawFromPc` |
| badges and flags | `addBadge`, `hasBadge`, `badges`, `flags`, `hasFlag`, `setFlag`, `clearFlag` |
| position | `location`, `setLocation`, `facing`, `setFacing`, `front`, `lastCenter`, `setLastCenter` |
| obedience and PC | `obedienceLevel`, `setObedienceLevel`, `pcItems` (items put in the PC) |
| world | `visitedMaps`, `hasVisited`, `markVisited`, `repelSteps`, `setRepelSteps`, `tileChanges`, `changeTile` |

| `Npc` only | Methods |
|---|---|
| data | `nameKey`, `trainerClass`, `reward`, `aiId`, `activePerSide`, `dialogueKey` |

```cpp
player.swapParty(0, 1);
for (const std::string& badge : player.badges())
    std::cout << badge << "\n";
```

The model's `setFlag` does not check the name. `story().set` does.

## Bag, PcStorage, DayCare, Pokedex

| Model | Methods |
|---|---|
| `Bag` | `add`, `canAdd`, `remove`, `count`, `has`, `empty`, `pocket(category)`, `entries` |
| `PcStorage` | `boxCount`, `boxSize`, `count`, `countInBox`, `isFull`, `at`, `deposit`, `depositAt`, `withdraw` |
| `DayCare` | `pokemon`, `full`, `empty`, `hasEgg`, `egg`, `steps` |
| `Pokedex` | `status`, `markSeen`, `markCaught`, `seenCount`, `caughtCount`, `totalSpecies`, `entries` |

```cpp
for (const BagEntry& entry : player.bag().pocket(ItemCategory::Ball))
    std::cout << entry.itemId << " x" << entry.quantity << "\n";
std::cout << player.pokedex().caughtCount() << "/" << player.pokedex().totalSpecies() << "\n";
```

## GameState

The whole game: it is what gets saved. It is a container that holds together the player, the play time, the world time and your settings, so that saving is a single line. It is created with `newGame`. For the full explanation see [How the library thinks](../guide/00-concepts.md#gamestate-the-whole-game).

| Method | Does |
|---|---|
| `player` | the player |
| `playTimeSeconds`, `addPlayTime` | play time |
| `gameSeconds`, `setGameSeconds` | game clock |
| `setting`, `setSetting`, `clearSetting`, `settings` | data of your own, text by text |

```cpp
state.setSetting("difficulty", "hard");
std::string difficulty = state.setting("difficulty", "normal");
```

## Game data

They are read-only and come from `data()`.

| Type | Contains |
|---|---|
| `SpeciesData` | types, base stats, abilities, moves by level (`learnset`), moves from TMs/HMs (`machineMoves`), evolutions, forms, encounters, eggs |
| `MoveData` | type, category, power, accuracy, PP, priority, target, effects |
| `AbilityData` | effects |
| `ItemData` | category, price, effects, held item, rod, repel |
| `Nature` | stat that goes up and stat that goes down |
| `GrowthRate` | experience per level |
| `TypeChart` | types and effectiveness |
| `TrainerData` | party, bag, reward, AI, dialogues, `obedienceLevel` (for whoever gives badges) |
| `ShopData`, `QuestData` | wares; conditions, objectives and rewards |
| `GameConfig`, `BattleConfig`, `WorldConfig`, `NewGameConfig` | the numeric rules |

Effects are `std::variant`. With `std::get_if` you find out what a move does:

```cpp
for (const MoveEffect& effect : game.data().move("ember").effects)
    if (const auto* status = std::get_if<InflictStatusEffect>(&effect))
        std::cout << statusId(status->status) << " " << status->chancePercent << "%\n";
```

## World

| Type | Contains |
|---|---|
| `MapData` | squares, buildings, exits, trainers, events, people, items |
| `TileData` | kind (`Walkable`, `Blocked`, `Water`, `Air`, `Breakable`), required move, encounters |
| `BuildingData` | door, interior, shop, services, facade |
| `Location` | map, position, building, return point |
| `WorldView` | everything needed to draw the scene |
| `TileChange` | a square changed by Cut or Rock Smash |

```cpp
WorldView view = game.exploration().view(player);
for (int y = 0; y < view.height; ++y)
    for (int x = 0; x < view.width; ++x)
        std::cout << view.tiles[static_cast<std::size_t>(y * view.width + x)] << " ";
```

## Battle

| Type | Contains |
|---|---|
| `Battle` | the state, read-only: `turn`, `trainer(side)`, `active(side, slot)`, `stage`, `weather`, `terrain`, `isTrapped`, `log`, `history` |
| `BattleAction` | `fight`, `switchTo`, `useItem`, `throwBall`, `run`, with `.from(slot)` and `.at(side, slot)` |
| `BattleSetup` | against whom and under which conditions |
| `BattleEvent` | key and parameters: `key`, `has`, `number`, `text` |
| `BattleHistory` | moves used, entries, KOs |
| `BattleMenu`, `BattlePrompt`, `BattleStep` | what a session gives |

Side 0 is you, side 1 is the opponent.

## Errors

| Type | When |
|---|---|
| `DataError` | wrong JSON, unknown id |
| `SaveError` | a save that cannot be read or written |
| `WorldError` | action not possible in the world |

Out-of-range indices and negative quantities throw the standard exceptions.
