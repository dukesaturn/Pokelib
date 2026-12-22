# 6. Modelli

[← Reference](00-index.md)

I modelli sono gli oggetti che i servizi ti danno. Non si sostituiscono: li crea la libreria. Per aggiungere informazioni tue usa i flag, `GameState::setSetting` oppure una tua mappa che tieni a parte.

**In questa pagina**

| Voce | A cosa serve |
|---|---|
| [Pokemon](#pokemon) | Un Pokémon vivo |
| [Trainer, Player, Npc](#trainer-player-npc) | Allenatori e giocatore |
| [Bag, PcStorage, DayCare, Pokedex](#bag-pcstorage-daycare-pokedex) | Zaino, PC, pensione e Pokédex |
| [GameState](#gamestate) | La partita che si salva |
| [Dati di gioco](#dati-di-gioco) | Sono in sola lettura e arrivano da `data()` |
| [Mondo](#mondo) | Posizione, direzioni e la vista della mappa |
| [Lotta](#lotta) | Il lato 0 sei tu, il lato 1 è l'avversario |
| [Errori](#errori) | Indici fuori dai limiti e quantità negative lanciano le eccezioni standard |

## Pokemon

Un Pokémon vivo. Si crea con `pokemonFactory()`.

| Gruppo | Metodi |
|---|---|
| identità | `species`, `baseSpecies`, `nature`, `nickname`, `setNickname`, `gender`, `abilityId`, `shiny`, `ownerId`, `originalTrainerId`, `originalTrainerName`, `originalTrainerNumber` |
| crescita | `level`, `maxLevel`, `experience`, `experienceForNextLevel`, `gainExperience` |
| statistiche | `stats`, `stat`, `ivs`, `evs`, `ev`, `totalEvs`, `addEv` |
| salute | `hp`, `maxHp`, `isFainted`, `takeDamage`, `heal`, `revive`, `restoreFully` |
| stato | `status`, `canHaveStatus`, `setStatus`, `clearStatus` |
| mosse | `moves`, `knowsMove`, `canLearnByMachine`, `hasFreeMoveSlot`, `learnMove`, `replaceMove`, `canForgetMove`, `usePp`, `restorePp`, `raiseMaxPp`, `relearnableMoves` |
| mosse in attesa | `pendingMoves`, `learnPendingMove`, `discardPendingMove` |
| strumento e amicizia | `heldItemId`, `setHeldItem`, `friendship`, `changeFriendship` |
| uova | `isEgg`, `eggSteps`, `stepEgg` |
| evoluzione | `levelEvolution`, `itemEvolution`, `friendshipEvolution`, `tradeEvolution`, `evolveTo` |
| lotta | `transformInto`, `overrideMove`, `assumeForm`, `revertTransform`, `isTransformed`, `isBattleForm` |
| copia | `snapshot` |

**Cosa puoi farci:** schermata riepilogo, barra esperienza, "vuole imparare una mossa", ricordamosse.

```cpp
Pokemon& pokemon = player.partyMember(0);
pokemon.setNickname("Fiamma");
if (!pokemon.pendingMoves().empty())
    pokemon.learnPendingMove(pokemon.pendingMoves().front(), 0);
```

I metodi del modello non eseguono eventi. Per evolvere o cambiare amicizia usa i servizi.

## Trainer, Player, Npc

`Trainer` è la base.

| Di tutti | Metodi |
|---|---|
| identità | `id`, `gender`, `setGender` |
| soldi e zaino | `money`, `addMoney`, `spendMoney`, `bag` |
| squadra | `party`, `partyMember`, `partyFull`, `addToParty`, `removeFromParty`, `swapParty`, `firstAbleIndex`, `ableCount`, `hasAblePokemon`, `healAll` |

| Solo `Player` | Metodi |
|---|---|
| nome, ID allenatore e raccolte | `name`, `trainerNumber`, `setTrainerNumber`, `pokedex`, `pc`, `dayCare` |
| ricevere | `receivePokemon`, `depositToPc`, `withdrawFromPc` |
| medaglie e flag | `addBadge`, `hasBadge`, `badges`, `flags`, `hasFlag`, `setFlag`, `clearFlag` |
| posizione | `location`, `setLocation`, `facing`, `setFacing`, `front`, `lastCenter`, `setLastCenter` |
| obbedienza e PC | `obedienceLevel`, `setObedienceLevel`, `pcItems` (strumenti messi nel PC) |
| mondo | `visitedMaps`, `hasVisited`, `markVisited`, `repelSteps`, `setRepelSteps`, `tileChanges`, `changeTile` |

| Solo `Npc` | Metodi |
|---|---|
| dati | `nameKey`, `trainerClass`, `reward`, `aiId`, `activePerSide`, `dialogueKey` |

```cpp
player.swapParty(0, 1);
for (const std::string& badge : player.badges())
    std::cout << badge << "\n";
```

`setFlag` del modello non controlla il nome. `story().set` sì.

## Bag, PcStorage, DayCare, Pokedex

| Modello | Metodi |
|---|---|
| `Bag` | `add`, `canAdd`, `remove`, `count`, `has`, `empty`, `pocket(categoria)`, `entries` |
| `PcStorage` | `boxCount`, `boxSize`, `count`, `countInBox`, `isFull`, `at`, `deposit`, `depositAt`, `withdraw` |
| `DayCare` | `pokemon`, `full`, `empty`, `hasEgg`, `egg`, `steps` |
| `Pokedex` | `status`, `markSeen`, `markCaught`, `seenCount`, `caughtCount`, `totalSpecies`, `entries` |

```cpp
for (const BagEntry& entry : player.bag().pocket(ItemCategory::Ball))
    std::cout << entry.itemId << " x" << entry.quantity << "\n";
std::cout << player.pokedex().caughtCount() << "/" << player.pokedex().totalSpecies() << "\n";
```

## GameState

La partita intera: è ciò che si salva. È un contenitore che tiene insieme il giocatore, il tempo giocato, l'ora del mondo e le tue impostazioni, così salvare è una riga sola. Si crea con `newGame`. Per la spiegazione completa vedi [Come ragiona la libreria](../guide/00-concepts.md#gamestate-la-partita-intera).

| Metodo | Fa |
|---|---|
| `player` | il giocatore |
| `playTimeSeconds`, `addPlayTime` | tempo giocato |
| `gameSeconds`, `setGameSeconds` | orologio di gioco |
| `setting`, `setSetting`, `clearSetting`, `settings` | dati tuoi, testo per testo |

```cpp
state.setSetting("difficulty", "hard");
std::string difficulty = state.setting("difficulty", "normal");
```

## Dati di gioco

Sono in sola lettura e arrivano da `data()`.

| Tipo | Contiene |
|---|---|
| `SpeciesData` | tipi, statistiche base, abilità, mosse per livello (`learnset`), mosse da MT/MN (`machineMoves`), evoluzioni, forme, incontri, uova |
| `MoveData` | tipo, categoria, potenza, precisione, PP, priorità, bersaglio, effetti |
| `AbilityData` | effetti |
| `ItemData` | categoria, prezzo, effetti, strumento tenuto, canna, repellente |
| `Nature` | statistica che sale e che scende |
| `GrowthRate` | esperienza per livello |
| `TypeChart` | tipi ed efficacia |
| `TrainerData` | squadra, zaino, premio, IA, dialoghi, `obedienceLevel` (per chi dà medaglie) |
| `ShopData`, `QuestData` | merce; condizioni, obiettivi e premi |
| `GameConfig`, `BattleConfig`, `WorldConfig`, `NewGameConfig` | le regole numeriche |

Gli effetti sono `std::variant`. Con `std::get_if` scopri cosa fa una mossa:

```cpp
for (const MoveEffect& effect : game.data().move("ember").effects)
    if (const auto* status = std::get_if<InflictStatusEffect>(&effect))
        std::cout << statusId(status->status) << " " << status->chancePercent << "%\n";
```

## Mondo

| Tipo | Contiene |
|---|---|
| `MapData` | caselle, edifici, uscite, allenatori, eventi, persone, oggetti |
| `TileData` | genere (`Walkable`, `Blocked`, `Water`, `Air`, `Breakable`), mossa richiesta, incontri |
| `BuildingData` | porta, interno, negozio, servizi, facciata |
| `Location` | mappa, posizione, edificio, punto di ritorno |
| `WorldView` | tutto ciò che serve per disegnare la scena |
| `TileChange` | una casella cambiata da Taglio o Spaccaroccia |

```cpp
WorldView view = game.exploration().view(player);
for (int y = 0; y < view.height; ++y)
    for (int x = 0; x < view.width; ++x)
        std::cout << view.tiles[static_cast<std::size_t>(y * view.width + x)] << " ";
```

## Lotta

| Tipo | Contiene |
|---|---|
| `Battle` | lo stato, in sola lettura: `turn`, `trainer(lato)`, `active(lato, posto)`, `stage`, `weather`, `terrain`, `isTrapped`, `log`, `history` |
| `BattleAction` | `fight`, `switchTo`, `useItem`, `throwBall`, `run`, con `.from(posto)` e `.at(lato, posto)` |
| `BattleSetup` | contro chi e con quali condizioni |
| `BattleEvent` | chiave e parametri: `key`, `has`, `number`, `text` |
| `BattleHistory` | mosse usate, ingressi, KO |
| `BattleMenu`, `BattlePrompt`, `BattleStep` | ciò che dà una sessione |

Il lato 0 sei tu, il lato 1 è l'avversario.

## Errori

| Tipo | Quando |
|---|---|
| `DataError` | JSON sbagliato, id sconosciuto |
| `SaveError` | salvataggio illeggibile o non scrivibile |
| `WorldError` | azione non possibile nel mondo |

Indici fuori dai limiti e quantità negative lanciano le eccezioni standard.
