# 6. Modelle

[← Referenz](00-index.md)

Die Modelle sind die Objekte, die dir die Services geben. Sie lassen sich nicht ersetzen: Die Bibliothek erzeugt sie. Um eigene Informationen hinzuzufügen, benutze die Flags, `GameState::setSetting` oder eine eigene Map, die du getrennt hältst.

**Auf dieser Seite**

| Eintrag | Wofür |
|---|---|
| [Pokemon](#pokemon) | Ein lebendiges Pokémon |
| [Trainer, Player, Npc](#trainer-player-npc) | Trainer und Spieler |
| [Bag, PcStorage, DayCare, Pokedex](#bag-pcstorage-daycare-pokedex) | Beutel, PC, Pension und Pokédex |
| [GameState](#gamestate) | Der Spielstand, der gespeichert wird |
| [Spieldaten](#spieldaten) | Sind schreibgeschützt und kommen aus `data()` |
| [Welt](#welt) | Position, Richtungen und die Ansicht der Karte |
| [Kampf](#kampf) | Seite 0 bist du, Seite 1 ist der Gegner |
| [Fehler](#fehler) | Indizes außerhalb der Grenzen und negative Mengen lösen die Standard-Exceptions aus |

## Pokemon

Ein lebendiges Pokémon. Wird mit `pokemonFactory()` erzeugt.

| Gruppe | Methoden |
|---|---|
| Identität | `species`, `baseSpecies`, `nature`, `nickname`, `setNickname`, `gender`, `abilityId`, `shiny`, `ownerId`, `originalTrainerId`, `originalTrainerName`, `originalTrainerNumber` |
| Wachstum | `level`, `maxLevel`, `experience`, `experienceForNextLevel`, `gainExperience` |
| Werte | `stats`, `stat`, `ivs`, `evs`, `ev`, `totalEvs`, `addEv` |
| Gesundheit | `hp`, `maxHp`, `isFainted`, `takeDamage`, `heal`, `revive`, `restoreFully` |
| Status | `status`, `canHaveStatus`, `setStatus`, `clearStatus` |
| Attacken | `moves`, `knowsMove`, `canLearnByMachine`, `hasFreeMoveSlot`, `learnMove`, `replaceMove`, `canForgetMove`, `usePp`, `restorePp`, `raiseMaxPp`, `relearnableMoves` |
| ausstehende Attacken | `pendingMoves`, `learnPendingMove`, `discardPendingMove` |
| Item und Freundschaft | `heldItemId`, `setHeldItem`, `friendship`, `changeFriendship` |
| Eier | `isEgg`, `eggSteps`, `stepEgg` |
| Entwicklung | `levelEvolution`, `itemEvolution`, `friendshipEvolution`, `tradeEvolution`, `evolveTo` |
| Kampf | `transformInto`, `overrideMove`, `assumeForm`, `revertTransform`, `isTransformed`, `isBattleForm` |
| Kopie | `snapshot` |

**Was du damit tun kannst:** Übersichtsbildschirm, Erfahrungsbalken, „will eine Attacke lernen“, Attacken-Erinnerer.

```cpp
Pokemon& pokemon = player.partyMember(0);
pokemon.setNickname("Flamme");
if (!pokemon.pendingMoves().empty())
    pokemon.learnPendingMove(pokemon.pendingMoves().front(), 0);
```

Die Methoden des Modells führen keine Events aus. Um zu entwickeln oder die Freundschaft zu ändern, benutze die Services.

## Trainer, Player, Npc

`Trainer` ist die Basis.

| Aller | Methoden |
|---|---|
| Identität | `id`, `gender`, `setGender` |
| Geld und Beutel | `money`, `addMoney`, `spendMoney`, `bag` |
| Team | `party`, `partyMember`, `partyFull`, `addToParty`, `removeFromParty`, `swapParty`, `firstAbleIndex`, `ableCount`, `hasAblePokemon`, `healAll` |

| Nur `Player` | Methoden |
|---|---|
| Name, Trainer-ID und Sammlungen | `name`, `trainerNumber`, `setTrainerNumber`, `pokedex`, `pc`, `dayCare` |
| empfangen | `receivePokemon`, `depositToPc`, `withdrawFromPc` |
| Orden und Flags | `addBadge`, `hasBadge`, `badges`, `flags`, `hasFlag`, `setFlag`, `clearFlag` |
| Position | `location`, `setLocation`, `facing`, `setFacing`, `front`, `lastCenter`, `setLastCenter` |
| Gehorsam und PC | `obedienceLevel`, `setObedienceLevel`, `pcItems` (im PC abgelegte Items) |
| Welt | `visitedMaps`, `hasVisited`, `markVisited`, `repelSteps`, `setRepelSteps`, `tileChanges`, `changeTile` |

| Nur `Npc` | Methoden |
|---|---|
| Daten | `nameKey`, `trainerClass`, `reward`, `aiId`, `activePerSide`, `dialogueKey` |

```cpp
player.swapParty(0, 1);
for (const std::string& badge : player.badges())
    std::cout << badge << "\n";
```

`setFlag` des Modells prüft den Namen nicht. `story().set` schon.

## Bag, PcStorage, DayCare, Pokedex

| Modell | Methoden |
|---|---|
| `Bag` | `add`, `canAdd`, `remove`, `count`, `has`, `empty`, `pocket(kategorie)`, `entries` |
| `PcStorage` | `boxCount`, `boxSize`, `count`, `countInBox`, `isFull`, `at`, `deposit`, `depositAt`, `withdraw` |
| `DayCare` | `pokemon`, `full`, `empty`, `hasEgg`, `egg`, `steps` |
| `Pokedex` | `status`, `markSeen`, `markCaught`, `seenCount`, `caughtCount`, `totalSpecies`, `entries` |

```cpp
for (const BagEntry& entry : player.bag().pocket(ItemCategory::Ball))
    std::cout << entry.itemId << " x" << entry.quantity << "\n";
std::cout << player.pokedex().caughtCount() << "/" << player.pokedex().totalSpecies() << "\n";
```

## GameState

Der ganze Spielstand: Er ist das, was gespeichert wird. Er ist ein Container, der den Spieler, die Spielzeit, die Weltzeit und deine Einstellungen zusammenhält, sodass Speichern nur eine Zeile ist. Er wird mit `newGame` erzeugt. Für die vollständige Erklärung siehe [Wie die Bibliothek denkt](../guide/00-concepts.md#gamestate-der-ganze-spielstand).

| Methode | Tut |
|---|---|
| `player` | der Spieler |
| `playTimeSeconds`, `addPlayTime` | Spielzeit |
| `gameSeconds`, `setGameSeconds` | Spieluhr |
| `setting`, `setSetting`, `clearSetting`, `settings` | eigene Daten, Text für Text |

```cpp
state.setSetting("difficulty", "hard");
std::string difficulty = state.setting("difficulty", "normal");
```

## Spieldaten

Sie sind schreibgeschützt und kommen aus `data()`.

| Typ | Enthält |
|---|---|
| `SpeciesData` | Typen, Basiswerte, Fähigkeiten, Attacken nach Level (`learnset`), Attacken per TM/VM (`machineMoves`), Entwicklungen, Formen, Begegnungen, Eier |
| `MoveData` | Typ, Kategorie, Stärke, Genauigkeit, AP, Priorität, Ziel, Effekte |
| `AbilityData` | Effekte |
| `ItemData` | Kategorie, Preis, Effekte, getragenes Item, Angel, Schutz-Item |
| `Nature` | Wert, der steigt, und der sinkt |
| `GrowthRate` | Erfahrung pro Level |
| `TypeChart` | Typen und Wirksamkeit |
| `TrainerData` | Team, Beutel, Belohnung, KI, Dialoge, `obedienceLevel` (für alle, die Orden vergeben) |
| `ShopData`, `QuestData` | Waren; Bedingungen, Ziele und Belohnungen |
| `GameConfig`, `BattleConfig`, `WorldConfig`, `NewGameConfig` | die numerischen Regeln |

Die Effekte sind `std::variant`. Mit `std::get_if` findest du heraus, was eine Attacke tut:

```cpp
for (const MoveEffect& effect : game.data().move("ember").effects)
    if (const auto* status = std::get_if<InflictStatusEffect>(&effect))
        std::cout << statusId(status->status) << " " << status->chancePercent << "%\n";
```

## Welt

| Typ | Enthält |
|---|---|
| `MapData` | Felder, Gebäude, Ausgänge, Trainer, Events, Personen, Gegenstände |
| `TileData` | Art (`Walkable`, `Blocked`, `Water`, `Air`, `Breakable`), verlangte Attacke, Begegnungen |
| `BuildingData` | Tür, Innenraum, Laden, Dienste, Fassade |
| `Location` | Karte, Position, Gebäude, Rückkehrpunkt |
| `WorldView` | alles, was zum Zeichnen der Szene nötig ist |
| `TileChange` | ein durch Zerschneider oder Zertrümmerer verändertes Feld |

```cpp
WorldView view = game.exploration().view(player);
for (int y = 0; y < view.height; ++y)
    for (int x = 0; x < view.width; ++x)
        std::cout << view.tiles[static_cast<std::size_t>(y * view.width + x)] << " ";
```

## Kampf

| Typ | Enthält |
|---|---|
| `Battle` | der Zustand, schreibgeschützt: `turn`, `trainer(seite)`, `active(seite, platz)`, `stage`, `weather`, `terrain`, `isTrapped`, `log`, `history` |
| `BattleAction` | `fight`, `switchTo`, `useItem`, `throwBall`, `run`, mit `.from(platz)` und `.at(seite, platz)` |
| `BattleSetup` | gegen wen und unter welchen Bedingungen |
| `BattleEvent` | Schlüssel und Parameter: `key`, `has`, `number`, `text` |
| `BattleHistory` | eingesetzte Attacken, Einwechslungen, K.O.s |
| `BattleMenu`, `BattlePrompt`, `BattleStep` | was eine Sitzung liefert |

Seite 0 bist du, Seite 1 ist der Gegner.

## Fehler

| Typ | Wann |
|---|---|
| `DataError` | falsches JSON, unbekannte Id |
| `SaveError` | Spielstand unlesbar oder nicht schreibbar |
| `WorldError` | in der Welt nicht mögliche Aktion |

Indizes außerhalb der Grenzen und negative Mengen lösen die Standard-Exceptions aus.
