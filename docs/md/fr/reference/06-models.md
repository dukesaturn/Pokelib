# 6. Modèles

[← Référence](00-index.md)

Les modèles sont les objets que les services te donnent. Ils ne se remplacent pas : c'est la bibliothèque qui les crée. Pour ajouter des informations à toi, utilise les drapeaux, `GameState::setSetting` ou une carte à toi que tu tiens à part.

**Dans cette page**

| Entrée | À quoi elle sert |
|---|---|
| [Pokemon](#pokemon) | Un Pokémon vivant |
| [Trainer, Player, Npc](#trainer-player-npc) | Dresseurs et joueur |
| [Bag, PcStorage, DayCare, Pokedex](#bag-pcstorage-daycare-pokedex) | Sac, PC, pension et Pokédex |
| [GameState](#gamestate) | La partie qui se sauvegarde |
| [Données de jeu](#données-de-jeu) | Elles sont en lecture seule et viennent de `data()` |
| [Monde](#monde) | Position, directions et la vue de la carte |
| [Combat](#combat) | Le côté 0, c'est toi, le côté 1 est l'adversaire |
| [Erreurs](#erreurs) | Indices hors limites et quantités négatives lèvent les exceptions standard |

## Pokemon

Un Pokémon vivant. Il se crée avec `pokemonFactory()`.

| Groupe | Méthodes |
|---|---|
| identité | `species`, `baseSpecies`, `nature`, `nickname`, `setNickname`, `gender`, `abilityId`, `shiny`, `ownerId`, `originalTrainerId`, `originalTrainerName`, `originalTrainerNumber` |
| croissance | `level`, `maxLevel`, `experience`, `experienceForNextLevel`, `gainExperience` |
| statistiques | `stats`, `stat`, `ivs`, `evs`, `ev`, `totalEvs`, `addEv` |
| santé | `hp`, `maxHp`, `isFainted`, `takeDamage`, `heal`, `revive`, `restoreFully` |
| statut | `status`, `canHaveStatus`, `setStatus`, `clearStatus` |
| capacités | `moves`, `knowsMove`, `canLearnByMachine`, `hasFreeMoveSlot`, `learnMove`, `replaceMove`, `canForgetMove`, `usePp`, `restorePp`, `raiseMaxPp`, `relearnableMoves` |
| capacités en attente | `pendingMoves`, `learnPendingMove`, `discardPendingMove` |
| objet et amitié | `heldItemId`, `setHeldItem`, `friendship`, `changeFriendship` |
| œufs | `isEgg`, `eggSteps`, `stepEgg` |
| évolution | `levelEvolution`, `itemEvolution`, `friendshipEvolution`, `tradeEvolution`, `evolveTo` |
| combat | `transformInto`, `overrideMove`, `assumeForm`, `revertTransform`, `isTransformed`, `isBattleForm` |
| copie | `snapshot` |

**Ce que tu peux en faire :** écran récapitulatif, barre d'expérience, « veut apprendre une capacité », rappel de capacités.

```cpp
Pokemon& pokemon = player.partyMember(0);
pokemon.setNickname("Flamme");
if (!pokemon.pendingMoves().empty())
    pokemon.learnPendingMove(pokemon.pendingMoves().front(), 0);
```

Les méthodes du modèle n'exécutent pas d'événements. Pour faire évoluer ou changer l'amitié, utilise les services.

## Trainer, Player, Npc

`Trainer` est la base.

| De tous | Méthodes |
|---|---|
| identité | `id`, `gender`, `setGender` |
| argent et sac | `money`, `addMoney`, `spendMoney`, `bag` |
| équipe | `party`, `partyMember`, `partyFull`, `addToParty`, `removeFromParty`, `swapParty`, `firstAbleIndex`, `ableCount`, `hasAblePokemon`, `healAll` |

| Seulement `Player` | Méthodes |
|---|---|
| nom, ID dresseur et collections | `name`, `trainerNumber`, `setTrainerNumber`, `pokedex`, `pc`, `dayCare` |
| recevoir | `receivePokemon`, `depositToPc`, `withdrawFromPc` |
| badges et drapeaux | `addBadge`, `hasBadge`, `badges`, `flags`, `hasFlag`, `setFlag`, `clearFlag` |
| position | `location`, `setLocation`, `facing`, `setFacing`, `front`, `lastCenter`, `setLastCenter` |
| obéissance et PC | `obedienceLevel`, `setObedienceLevel`, `pcItems` (objets mis dans le PC) |
| monde | `visitedMaps`, `hasVisited`, `markVisited`, `repelSteps`, `setRepelSteps`, `tileChanges`, `changeTile` |

| Seulement `Npc` | Méthodes |
|---|---|
| données | `nameKey`, `trainerClass`, `reward`, `aiId`, `activePerSide`, `dialogueKey` |

```cpp
player.swapParty(0, 1);
for (const std::string& badge : player.badges())
    std::cout << badge << "\n";
```

`setFlag` du modèle ne contrôle pas le nom. `story().set` si.

## Bag, PcStorage, DayCare, Pokedex

| Modèle | Méthodes |
|---|---|
| `Bag` | `add`, `canAdd`, `remove`, `count`, `has`, `empty`, `pocket(catégorie)`, `entries` |
| `PcStorage` | `boxCount`, `boxSize`, `count`, `countInBox`, `isFull`, `at`, `deposit`, `depositAt`, `withdraw` |
| `DayCare` | `pokemon`, `full`, `empty`, `hasEgg`, `egg`, `steps` |
| `Pokedex` | `status`, `markSeen`, `markCaught`, `seenCount`, `caughtCount`, `totalSpecies`, `entries` |

```cpp
for (const BagEntry& entry : player.bag().pocket(ItemCategory::Ball))
    std::cout << entry.itemId << " x" << entry.quantity << "\n";
std::cout << player.pokedex().caughtCount() << "/" << player.pokedex().totalSpecies() << "\n";
```

## GameState

La partie entière : c'est ce qui se sauvegarde. C'est un conteneur qui tient ensemble le joueur, le temps de jeu, l'heure du monde et tes réglages, si bien que sauvegarder tient en une seule ligne. Il se crée avec `newGame`. Pour l'explication complète, vois [Comment raisonne la bibliothèque](../guide/00-concepts.md#gamestate--la-partie-entière).

| Méthode | Fait |
|---|---|
| `player` | le joueur |
| `playTimeSeconds`, `addPlayTime` | temps de jeu |
| `gameSeconds`, `setGameSeconds` | horloge de jeu |
| `setting`, `setSetting`, `clearSetting`, `settings` | données à toi, texte pour texte |

```cpp
state.setSetting("difficulty", "hard");
std::string difficulty = state.setting("difficulty", "normal");
```

## Données de jeu

Elles sont en lecture seule et viennent de `data()`.

| Type | Contient |
|---|---|
| `SpeciesData` | types, statistiques de base, talents, capacités par niveau (`learnset`), capacités par CT/CS (`machineMoves`), évolutions, formes, rencontres, œufs |
| `MoveData` | type, catégorie, puissance, précision, PP, priorité, cible, effets |
| `AbilityData` | effets |
| `ItemData` | catégorie, prix, effets, objet tenu, canne, repousse |
| `Nature` | statistique qui monte et qui baisse |
| `GrowthRate` | expérience par niveau |
| `TypeChart` | types et efficacité |
| `TrainerData` | équipe, sac, récompense, IA, dialogues, `obedienceLevel` (pour qui donne des badges) |
| `ShopData`, `QuestData` | marchandises ; conditions, objectifs et récompenses |
| `GameConfig`, `BattleConfig`, `WorldConfig`, `NewGameConfig` | les règles numériques |

Les effets sont des `std::variant`. Avec `std::get_if` tu découvres ce que fait une capacité :

```cpp
for (const MoveEffect& effect : game.data().move("ember").effects)
    if (const auto* status = std::get_if<InflictStatusEffect>(&effect))
        std::cout << statusId(status->status) << " " << status->chancePercent << "%\n";
```

## Monde

| Type | Contient |
|---|---|
| `MapData` | cases, bâtiments, sorties, dresseurs, événements, personnages, objets |
| `TileData` | genre (`Walkable`, `Blocked`, `Water`, `Air`, `Breakable`), capacité requise, rencontres |
| `BuildingData` | porte, intérieur, boutique, services, façade |
| `Location` | carte, position, bâtiment, point de retour |
| `WorldView` | tout ce qu'il faut pour dessiner la scène |
| `TileChange` | une case changée par Coupe ou Éclate-Roc |

```cpp
WorldView view = game.exploration().view(player);
for (int y = 0; y < view.height; ++y)
    for (int x = 0; x < view.width; ++x)
        std::cout << view.tiles[static_cast<std::size_t>(y * view.width + x)] << " ";
```

## Combat

| Type | Contient |
|---|---|
| `Battle` | l'état, en lecture seule : `turn`, `trainer(côté)`, `active(côté, place)`, `stage`, `weather`, `terrain`, `isTrapped`, `log`, `history` |
| `BattleAction` | `fight`, `switchTo`, `useItem`, `throwBall`, `run`, avec `.from(place)` et `.at(côté, place)` |
| `BattleSetup` | contre qui et avec quelles conditions |
| `BattleEvent` | clé et paramètres : `key`, `has`, `number`, `text` |
| `BattleHistory` | capacités utilisées, entrées, K.O. |
| `BattleMenu`, `BattlePrompt`, `BattleStep` | ce que donne une session |

Le côté 0, c'est toi, le côté 1 est l'adversaire.

## Erreurs

| Type | Quand |
|---|---|
| `DataError` | JSON faux, id inconnu |
| `SaveError` | sauvegarde illisible ou non inscriptible |
| `WorldError` | action impossible dans le monde |

Indices hors limites et quantités négatives lèvent les exceptions standard.
