# 6. Modelos

[← Referencia](00-index.md)

Los modelos son los objetos que te dan los servicios. No se sustituyen: los crea la biblioteca. Para añadir información tuya usa los flags, `GameState::setSetting` o un mapa tuyo que guardes aparte.

**En esta página**

| Entrada | Para qué sirve |
|---|---|
| [Pokemon](#pokemon) | Un Pokémon vivo |
| [Trainer, Player, Npc](#trainer-player-npc) | Entrenadores y jugador |
| [Bag, PcStorage, DayCare, Pokedex](#bag-pcstorage-daycare-pokedex) | Mochila, PC, guardería y Pokédex |
| [GameState](#gamestate) | La partida que se guarda |
| [Datos de juego](#datos-de-juego) | Son de solo lectura y llegan de `data()` |
| [Mundo](#mundo) | Posición, direcciones y la vista del mapa |
| [Combate](#combate) | El lado 0 eres tú, el lado 1 es el rival |
| [Errores](#errores) | Índices fuera de los límites y cantidades negativas lanzan las excepciones estándar |

## Pokemon

Un Pokémon vivo. Se crea con `pokemonFactory()`.

| Grupo | Métodos |
|---|---|
| identidad | `species`, `baseSpecies`, `nature`, `nickname`, `setNickname`, `gender`, `abilityId`, `shiny`, `ownerId`, `originalTrainerId`, `originalTrainerName`, `originalTrainerNumber` |
| crecimiento | `level`, `maxLevel`, `experience`, `experienceForNextLevel`, `gainExperience` |
| estadísticas | `stats`, `stat`, `ivs`, `evs`, `ev`, `totalEvs`, `addEv` |
| salud | `hp`, `maxHp`, `isFainted`, `takeDamage`, `heal`, `revive`, `restoreFully` |
| estado | `status`, `canHaveStatus`, `setStatus`, `clearStatus` |
| movimientos | `moves`, `knowsMove`, `canLearnByMachine`, `hasFreeMoveSlot`, `learnMove`, `replaceMove`, `canForgetMove`, `usePp`, `restorePp`, `raiseMaxPp`, `relearnableMoves` |
| movimientos en espera | `pendingMoves`, `learnPendingMove`, `discardPendingMove` |
| objeto y amistad | `heldItemId`, `setHeldItem`, `friendship`, `changeFriendship` |
| huevos | `isEgg`, `eggSteps`, `stepEgg` |
| evolución | `levelEvolution`, `itemEvolution`, `friendshipEvolution`, `tradeEvolution`, `evolveTo` |
| combate | `transformInto`, `overrideMove`, `assumeForm`, `revertTransform`, `isTransformed`, `isBattleForm` |
| copia | `snapshot` |

**Qué puedes hacer:** pantalla de resumen, barra de experiencia, «quiere aprender un movimiento», recordador de movimientos.

```cpp
Pokemon& pokemon = player.partyMember(0);
pokemon.setNickname("Llama");
if (!pokemon.pendingMoves().empty())
    pokemon.learnPendingMove(pokemon.pendingMoves().front(), 0);
```

Los métodos del modelo no ejecutan eventos. Para evolucionar o cambiar la amistad usa los servicios.

## Trainer, Player, Npc

`Trainer` es la base.

| De todos | Métodos |
|---|---|
| identidad | `id`, `gender`, `setGender` |
| dinero y mochila | `money`, `addMoney`, `spendMoney`, `bag` |
| equipo | `party`, `partyMember`, `partyFull`, `addToParty`, `removeFromParty`, `swapParty`, `firstAbleIndex`, `ableCount`, `hasAblePokemon`, `healAll` |

| Solo `Player` | Métodos |
|---|---|
| nombre, ID de entrenador y colecciones | `name`, `trainerNumber`, `setTrainerNumber`, `pokedex`, `pc`, `dayCare` |
| recibir | `receivePokemon`, `depositToPc`, `withdrawFromPc` |
| medallas y flags | `addBadge`, `hasBadge`, `badges`, `flags`, `hasFlag`, `setFlag`, `clearFlag` |
| posición | `location`, `setLocation`, `facing`, `setFacing`, `front`, `lastCenter`, `setLastCenter` |
| obediencia y PC | `obedienceLevel`, `setObedienceLevel`, `pcItems` (objetos puestos en el PC) |
| mundo | `visitedMaps`, `hasVisited`, `markVisited`, `repelSteps`, `setRepelSteps`, `tileChanges`, `changeTile` |

| Solo `Npc` | Métodos |
|---|---|
| datos | `nameKey`, `trainerClass`, `reward`, `aiId`, `activePerSide`, `dialogueKey` |

```cpp
player.swapParty(0, 1);
for (const std::string& badge : player.badges())
    std::cout << badge << "\n";
```

`setFlag` del modelo no comprueba el nombre. `story().set` sí.

## Bag, PcStorage, DayCare, Pokedex

| Modelo | Métodos |
|---|---|
| `Bag` | `add`, `canAdd`, `remove`, `count`, `has`, `empty`, `pocket(categoría)`, `entries` |
| `PcStorage` | `boxCount`, `boxSize`, `count`, `countInBox`, `isFull`, `at`, `deposit`, `depositAt`, `withdraw` |
| `DayCare` | `pokemon`, `full`, `empty`, `hasEgg`, `egg`, `steps` |
| `Pokedex` | `status`, `markSeen`, `markCaught`, `seenCount`, `caughtCount`, `totalSpecies`, `entries` |

```cpp
for (const BagEntry& entry : player.bag().pocket(ItemCategory::Ball))
    std::cout << entry.itemId << " x" << entry.quantity << "\n";
std::cout << player.pokedex().caughtCount() << "/" << player.pokedex().totalSpecies() << "\n";
```

## GameState

La partida entera: es lo que se guarda. Es un contenedor que mantiene juntos al jugador, el tiempo jugado, la hora del mundo y tus ajustes, así guardar es una sola línea. Se crea con `newGame`. Para la explicación completa mira [Cómo razona la biblioteca](../guide/00-concepts.md#gamestate-la-partida-entera).

| Método | Hace |
|---|---|
| `player` | el jugador |
| `playTimeSeconds`, `addPlayTime` | tiempo jugado |
| `gameSeconds`, `setGameSeconds` | reloj de juego |
| `setting`, `setSetting`, `clearSetting`, `settings` | datos tuyos, texto por texto |

```cpp
state.setSetting("difficulty", "hard");
std::string difficulty = state.setting("difficulty", "normal");
```

## Datos de juego

Son de solo lectura y llegan de `data()`.

| Tipo | Contiene |
|---|---|
| `SpeciesData` | tipos, estadísticas base, habilidades, movimientos por nivel (`learnset`), movimientos de MT/MO (`machineMoves`), evoluciones, formas, encuentros, huevos |
| `MoveData` | tipo, categoría, potencia, precisión, PP, prioridad, objetivo, efectos |
| `AbilityData` | efectos |
| `ItemData` | categoría, precio, efectos, objeto equipado, caña, repelente |
| `Nature` | estadística que sube y que baja |
| `GrowthRate` | experiencia por nivel |
| `TypeChart` | tipos y eficacia |
| `TrainerData` | equipo, mochila, premio, IA, diálogos, `obedienceLevel` (para quien da medallas) |
| `ShopData`, `QuestData` | mercancía; condiciones, objetivos y premios |
| `GameConfig`, `BattleConfig`, `WorldConfig`, `NewGameConfig` | las reglas numéricas |

Los efectos son `std::variant`. Con `std::get_if` descubres qué hace un movimiento:

```cpp
for (const MoveEffect& effect : game.data().move("ember").effects)
    if (const auto* status = std::get_if<InflictStatusEffect>(&effect))
        std::cout << statusId(status->status) << " " << status->chancePercent << "%\n";
```

## Mundo

| Tipo | Contiene |
|---|---|
| `MapData` | casillas, edificios, salidas, entrenadores, eventos, personas, objetos |
| `TileData` | género (`Walkable`, `Blocked`, `Water`, `Air`, `Breakable`), movimiento requerido, encuentros |
| `BuildingData` | puerta, interior, tienda, servicios, fachada |
| `Location` | mapa, posición, edificio, punto de retorno |
| `WorldView` | todo lo que hace falta para dibujar la escena |
| `TileChange` | una casilla cambiada por Corte o Rompe Rocas |

```cpp
WorldView view = game.exploration().view(player);
for (int y = 0; y < view.height; ++y)
    for (int x = 0; x < view.width; ++x)
        std::cout << view.tiles[static_cast<std::size_t>(y * view.width + x)] << " ";
```

## Combate

| Tipo | Contiene |
|---|---|
| `Battle` | el estado, de solo lectura: `turn`, `trainer(lado)`, `active(lado, puesto)`, `stage`, `weather`, `terrain`, `isTrapped`, `log`, `history` |
| `BattleAction` | `fight`, `switchTo`, `useItem`, `throwBall`, `run`, con `.from(puesto)` y `.at(lado, puesto)` |
| `BattleSetup` | contra quién y con qué condiciones |
| `BattleEvent` | clave y parámetros: `key`, `has`, `number`, `text` |
| `BattleHistory` | movimientos usados, entradas, KO |
| `BattleMenu`, `BattlePrompt`, `BattleStep` | lo que da una sesión |

El lado 0 eres tú, el lado 1 es el rival.

## Errores

| Tipo | Cuándo |
|---|---|
| `DataError` | JSON incorrecto, id desconocido |
| `SaveError` | guardado ilegible o que no se puede escribir |
| `WorldError` | acción no posible en el mundo |

Los índices fuera de los límites y las cantidades negativas lanzan las excepciones estándar.
