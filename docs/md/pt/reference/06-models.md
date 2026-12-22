# 6. Modelos

[← Referência](00-index.md)

Os modelos são os objetos que os serviços entregam a você. Não se substituem: quem os cria é a biblioteca. Para acrescentar informações suas, use as flags, `GameState::setSetting` ou um mapa seu mantido à parte.

**Nesta página**

| Item | Para que serve |
|---|---|
| [Pokemon](#pokemon) | Um Pokémon vivo |
| [Trainer, Player, Npc](#trainer-player-npc) | Treinadores e jogador |
| [Bag, PcStorage, DayCare, Pokedex](#bag-pcstorage-daycare-pokedex) | Mochila, PC, creche e Pokédex |
| [GameState](#gamestate) | A partida que se salva |
| [Dados de jogo](#dados-de-jogo) | São somente leitura e vêm de `data()` |
| [Mundo](#mundo) | Posição, direções e a vista do mapa |
| [Batalha](#batalha) | O lado 0 é você, o lado 1 é o adversário |
| [Erros](#erros) | Índices fora dos limites e quantidades negativas lançam as exceções padrão |

## Pokemon

Um Pokémon vivo. É criado com `pokemonFactory()`.

| Grupo | Métodos |
|---|---|
| identidade | `species`, `baseSpecies`, `nature`, `nickname`, `setNickname`, `gender`, `abilityId`, `shiny`, `ownerId`, `originalTrainerId`, `originalTrainerName`, `originalTrainerNumber` |
| crescimento | `level`, `maxLevel`, `experience`, `experienceForNextLevel`, `gainExperience` |
| estatísticas | `stats`, `stat`, `ivs`, `evs`, `ev`, `totalEvs`, `addEv` |
| saúde | `hp`, `maxHp`, `isFainted`, `takeDamage`, `heal`, `revive`, `restoreFully` |
| status | `status`, `canHaveStatus`, `setStatus`, `clearStatus` |
| golpes | `moves`, `knowsMove`, `canLearnByMachine`, `hasFreeMoveSlot`, `learnMove`, `replaceMove`, `canForgetMove`, `usePp`, `restorePp`, `raiseMaxPp`, `relearnableMoves` |
| golpes em espera | `pendingMoves`, `learnPendingMove`, `discardPendingMove` |
| item e amizade | `heldItemId`, `setHeldItem`, `friendship`, `changeFriendship` |
| ovos | `isEgg`, `eggSteps`, `stepEgg` |
| evolução | `levelEvolution`, `itemEvolution`, `friendshipEvolution`, `tradeEvolution`, `evolveTo` |
| batalha | `transformInto`, `overrideMove`, `assumeForm`, `revertTransform`, `isTransformed`, `isBattleForm` |
| cópia | `snapshot` |

**O que você pode fazer com ele:** tela de resumo, barra de experiência, “quer aprender um golpe”, relembrador de golpes.

```cpp
Pokemon& pokemon = player.partyMember(0);
pokemon.setNickname("Chama");
if (!pokemon.pendingMoves().empty())
    pokemon.learnPendingMove(pokemon.pendingMoves().front(), 0);
```

Os métodos do modelo não executam eventos. Para evoluir ou mudar a amizade, use os serviços.

## Trainer, Player, Npc

`Trainer` é a base.

| De todos | Métodos |
|---|---|
| identidade | `id`, `gender`, `setGender` |
| dinheiro e mochila | `money`, `addMoney`, `spendMoney`, `bag` |
| equipe | `party`, `partyMember`, `partyFull`, `addToParty`, `removeFromParty`, `swapParty`, `firstAbleIndex`, `ableCount`, `hasAblePokemon`, `healAll` |

| Só `Player` | Métodos |
|---|---|
| nome, ID de treinador e coleções | `name`, `trainerNumber`, `setTrainerNumber`, `pokedex`, `pc`, `dayCare` |
| receber | `receivePokemon`, `depositToPc`, `withdrawFromPc` |
| insígnias e flags | `addBadge`, `hasBadge`, `badges`, `flags`, `hasFlag`, `setFlag`, `clearFlag` |
| posição | `location`, `setLocation`, `facing`, `setFacing`, `front`, `lastCenter`, `setLastCenter` |
| obediência e PC | `obedienceLevel`, `setObedienceLevel`, `pcItems` (itens colocados no PC) |
| mundo | `visitedMaps`, `hasVisited`, `markVisited`, `repelSteps`, `setRepelSteps`, `tileChanges`, `changeTile` |

| Só `Npc` | Métodos |
|---|---|
| dados | `nameKey`, `trainerClass`, `reward`, `aiId`, `activePerSide`, `dialogueKey` |

```cpp
player.swapParty(0, 1);
for (const std::string& badge : player.badges())
    std::cout << badge << "\n";
```

O `setFlag` do modelo não verifica o nome. O `story().set`, sim.

## Bag, PcStorage, DayCare, Pokedex

| Modelo | Métodos |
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

A partida inteira: é o que se salva. É um contêiner que mantém juntos o jogador, o tempo jogado, a hora do mundo e as suas configurações, assim salvar é uma linha só. É criado com `newGame`. Para a explicação completa, veja [Como a biblioteca pensa](../guide/00-concepts.md#gamestate-a-partida-inteira).

| Método | Faz |
|---|---|
| `player` | o jogador |
| `playTimeSeconds`, `addPlayTime` | tempo jogado |
| `gameSeconds`, `setGameSeconds` | relógio do jogo |
| `setting`, `setSetting`, `clearSetting`, `settings` | dados seus, texto por texto |

```cpp
state.setSetting("difficulty", "hard");
std::string difficulty = state.setting("difficulty", "normal");
```

## Dados de jogo

São somente leitura e vêm de `data()`.

| Tipo | Contém |
|---|---|
| `SpeciesData` | tipos, estatísticas base, habilidades, golpes por nível (`learnset`), golpes de TM/HM (`machineMoves`), evoluções, formas, encontros, ovos |
| `MoveData` | tipo, categoria, poder, precisão, PP, prioridade, alvo, efeitos |
| `AbilityData` | efeitos |
| `ItemData` | categoria, preço, efeitos, item segurado, vara, repelente |
| `Nature` | estatística que sobe e que desce |
| `GrowthRate` | experiência por nível |
| `TypeChart` | tipos e eficácia |
| `TrainerData` | equipe, mochila, prêmio, IA, diálogos, `obedienceLevel` (para quem dá insígnias) |
| `ShopData`, `QuestData` | mercadoria; condições, objetivos e prêmios |
| `GameConfig`, `BattleConfig`, `WorldConfig`, `NewGameConfig` | as regras numéricas |

Os efeitos são `std::variant`. Com `std::get_if` você descobre o que um golpe faz:

```cpp
for (const MoveEffect& effect : game.data().move("ember").effects)
    if (const auto* status = std::get_if<InflictStatusEffect>(&effect))
        std::cout << statusId(status->status) << " " << status->chancePercent << "%\n";
```

## Mundo

| Tipo | Contém |
|---|---|
| `MapData` | casas, prédios, saídas, treinadores, eventos, pessoas, itens |
| `TileData` | gênero (`Walkable`, `Blocked`, `Water`, `Air`, `Breakable`), golpe exigido, encontros |
| `BuildingData` | porta, interior, loja, serviços, fachada |
| `Location` | mapa, posição, prédio, ponto de retorno |
| `WorldView` | tudo o que é preciso para desenhar a cena |
| `TileChange` | uma casa alterada por Cut ou Rock Smash |

```cpp
WorldView view = game.exploration().view(player);
for (int y = 0; y < view.height; ++y)
    for (int x = 0; x < view.width; ++x)
        std::cout << view.tiles[static_cast<std::size_t>(y * view.width + x)] << " ";
```

## Batalha

| Tipo | Contém |
|---|---|
| `Battle` | o estado, somente leitura: `turn`, `trainer(lado)`, `active(lado, posicao)`, `stage`, `weather`, `terrain`, `isTrapped`, `log`, `history` |
| `BattleAction` | `fight`, `switchTo`, `useItem`, `throwBall`, `run`, com `.from(posicao)` e `.at(lado, posicao)` |
| `BattleSetup` | contra quem e em quais condições |
| `BattleEvent` | chave e parâmetros: `key`, `has`, `number`, `text` |
| `BattleHistory` | golpes usados, entradas, nocautes |
| `BattleMenu`, `BattlePrompt`, `BattleStep` | o que uma sessão entrega |

O lado 0 é você, o lado 1 é o adversário.

## Erros

| Tipo | Quando |
|---|---|
| `DataError` | JSON errado, id desconhecido |
| `SaveError` | salvamento ilegível ou não gravável |
| `WorldError` | ação impossível no mundo |

Índices fora dos limites e quantidades negativas lançam as exceções padrão.
