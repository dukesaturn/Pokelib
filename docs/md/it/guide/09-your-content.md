# 9. I tuoi contenuti

[English version](../../en/guide/09-your-content.md) · [Indice](../00-index.md)

Specie, mosse, mappe, quest: sono tutti file JSON (solo gli [eventi](11-places-and-people.md#eventi) sono codice). **Un gioco nuovo è in gran parte una cartella `data/` nuova.** Se preferisci i moduli al testo, usa l'[editor](13-data-editor.md).

> **Cosa c'è nei dati di serie.** La cartella `data/` è la base da cui partire: le 151 specie, tutte le mosse (293), le abilità, gli strumenti, i tipi, le nature, le curve e le regole. **Non c'è nessun contenuto di gioco**: niente quest, allenatori, negozi, edifici, incontri né starter, e una sola mappa vuota `start` (il caricamento vuole una mappa di partenza). Mappe, città, negozi e starter li crei tu, a mano o con l'editor. Gli esempi di questa guida che nominano `route_1`, Flint, la Lega o `marlow` vengono dal mondo di prova in `tests/data/` (usato anche dagli esempi eseguibili).

## In breve

| Voglio... | Uso |
|---|---|
| usare i tuoi dati | `options.dataOverrideDirectory = "mio_gioco/data"` |
| leggere una specie | `data().species("pikachu")` |
| cercare senza errori | `data().findMove("ember")` |

- **Eventi che partono:** nessuno
- **Puoi cambiare:** tutto ciò che sta in `data/`
- **Tutti i dettagli:** [`data()`](../reference/01-context-data.md), [dati di gioco](../reference/06-models.md)

## Come iniziare

1. Copia `data/` in `mio_gioco/data/`.
2. Di' alla libreria di usarla:

```cpp
pokelib::GameOptions options;
options.dataOverrideDirectory = "mio_gioco/data";
auto game = pokelib::createGameContext(options);
```

I dati di esempio sono incorporati nella libreria; la tua cartella li **sovrascrive file per file**. Ti basta tenere quello che cambi o aggiungi.

```
data/
  config/     regole generali, tipi, mondo, nuova partita
  species/    abilities/   moves/   items/
  trainers/   shops/       maps/    buildings/
  quests/     locales/
```

Gli id sono minuscoli con trattini bassi (`thunder_stone`). Le statistiche si chiamano `hp`, `attack`, `defense`, `spAttack`, `spDefense`, `speed`.

## Leggere i dati dal gioco

```cpp
auto& dati = game->data();
for (const auto& specie : dati.allSpecies()) {
    /* la tua schermata del Pokédex */
}
const pokelib::MoveData& mossa = dati.move("ember");   // DataError se non esiste
// oppure chiedi prima
if (auto s = dati.findSpecies("mew")) {
    s->get();
}
```

Funziona allo stesso modo per strumenti, abilità, allenatori, mappe, edifici, negozi, quest, nature e tipi.

## Specie

```json
{
  "id": "pikachu",
  "dex": 25,
  "types": ["electric"],
  "malePercent": 50,
  "abilities": ["static"],
  "baseStats": {
    "hp": 35,
    "attack": 55,
    "defense": 40,
    "spAttack": 50,
    "spDefense": 50,
    "speed": 90
  },
  "growthRate": "medium_fast",
  "baseExperience": 112,
  "catchRate": 190,
  "evYield": { "speed": 2 },
  "learnset": [
    { "level": 1, "move": "thunder_shock" }
  ],
  "machines": ["thunderbolt", "flash"],
  "evolutions": [
    { "to": "raichu", "item": "thunder_stone" }
  ],
  "encounters": [
    {
      "map": "route_1",
      "kind": "grass",
      "minLevel": 3,
      "maxLevel": 5,
      "weight": 5,
      "timeOfDay": ["dawn", "day"]
    }
  ]
}
```

- Uno o due tipi. `"genderless": true` al posto di `malePercent` per chi non ha sesso.
- Facoltativi: `hiddenAbilities`, `heightDm`, `weightHg`, `eggGroups` (senza, niente uova), `hatchSteps`.
- `encounters` dice [dove si trova](10-world.md#selvatici); senza `timeOfDay` vale sempre.
- `learnset` sono le mosse che si imparano **salendo di livello**.
- `machines` sono le mosse che si imparano con una **MT o una MN**: l'elenco degli id delle mosse. Facoltativo: senza, la specie non può imparare nessuna mossa da macchina. Ogni mossa deve esistere ed esserci almeno una MT o MN che la insegna, e non si possono ripetere. Una MT su un Pokémon la cui specie non la elenca non si può usare (`itemService().canUse` risponde `false`).
- I due elenchi sono separati di proposito: una mossa può essere imparabile da MT senza comparire nel `learnset`, e viceversa. Per chiedere a un Pokémon se può imparare una mossa da macchina usa `pokemon.canLearnByMachine("thunderbolt")`.

Un'evoluzione ha un solo innesco:

| Innesco | JSON |
|---|---|
| livello | `"level": 16` |
| strumento | `"item": "fire_stone"` |
| affetto | `"friendship": 220`, con `"period": "night"` facoltativo |
| scambio | `"trade": true`, con `"heldItem"` facoltativo |

### Forme in lotta

```json
"battleForms": [
  {
    "species": "castform_sunny",
    "trigger": "weather",
    "weather": "sun"
  }
]
```

`trigger` può essere `weather`, `heldItem` (con `item`, come una megaevoluzione) o `hpBelow` (con `percent`). La forma è una specie a sé con `"formOf": "castform"` e lo stesso numero di Pokédex. A fine lotta sparisce.

## Mosse

```json
{
  "id": "ember",
  "type": "fire",
  "category": "special",
  "power": 40,
  "accuracy": 100,
  "pp": 25,
  "priority": 0,
  "effects": [
    {
      "type": "inflictStatus",
      "status": "burn",
      "chance": 10
    }
  ]
}
```

`category` è `physical`, `special` o `status`. `accuracy` 0 vuol dire che non sbaglia mai. `target` è `selected` (normale), `self`, `allOpponents` o `allOthers`. `"hm": true` la rende una mossa MN. `"typeless": true` ignora i tipi.

Una mossa nuova si costruisce **combinando effetti**:

| Effetto | Campi | Cosa fa |
|---|---|---|
| `inflictStatus` | `status`, `chance`, `target` | dà uno stato |
| `statStage` | `stat`, `stages`, `chance`, `target` | alza o abbassa una statistica |
| `inflictConfusion` | `chance`, `target` | confonde |
| `infatuate` | `chance` | fa innamorare |
| `flinch` | `chance` | fa tentennare |
| `multiHit` | `min`, `max` | colpisce più volte |
| `criticalStage` | `stage` | più colpi critici |
| `fixedDamage` | `amount` o `level: true` | danno fisso |
| `ohko` | | KO in un colpo |
| `drain` | `percent` | recupera parte del danno |
| `recoil` | `percent` | contraccolpo sul danno |
| `recoilMaxHp` | `percent` | contraccolpo sui PS massimi |
| `heal` | `percent` | si cura |
| `protect` | | si protegge (con `priority` 4, `target` `self`) |
| `screen` | `category`, `turns`, `multiplier` | Riflesso, Schermoluce |
| `charge` | `skipWeather` | un turno di carica |
| `trap` | `minTurns`, `maxTurns` | intrappola |
| `switchOut` | | dopo il colpo, cambia Pokémon |
| `setWeather` | `weather` | cambia il meteo |
| `setTerrain` | `terrain` | cambia il campo |
| `transform` | | diventa una copia del bersaglio |
| `copyMove` | `pp` | impara al volo l'ultima mossa del bersaglio |
| `callMove` | `source`: `target` o `anyone` | ripete l'ultima mossa usata |

`target` dentro un effetto è `target` o `self`. `chance` omessa vale 100.

Un comportamento che non esiste ancora richiede un nuovo handler in C++ (`src/impl/battle/MoveEffects.cpp`); dopo, qualsiasi mossa può usarlo da JSON.

## Abilità

```json
{
  "id": "static",
  "effects": [
    {
      "type": "contactStatus",
      "status": "paralysis",
      "chance": 30
    }
  ]
}
```

| Effetto | Campi | Esempio |
|---|---|---|
| `typeImmunity` | `moveType` | Levitazione |
| `lowHpBoost` | `moveType`, `hpBelowPercent`, `multiplier` | Aiutofuoco |
| `contactStatus` | `status`, `chance` | Statico |
| `statusImmunity` | `statuses` | Immunità |
| `entryStatStage` | `stat`, `stages` | Prepotenza |
| `reflectStatus` | | Sincronismo |
| `encounterRate` | `percent` | Tanfo (50), Risplendi (200) |

`effects` può essere vuoto. Servono `ability.<id>` e `ability_description.<id>` in ogni lingua.

## Strumenti

```json
{
  "id": "potion",
  "category": "medicine",
  "price": 200,
  "effects": [
    { "type": "healHp", "amount": 20 }
  ]
}
```

`category`: `medicine`, `ball`, `machine`, `hiddenMachine`, `evolution`, `battle`, `berry`, `key`, `misc`. `price` 0 = non si vende. `maxStack` facoltativo.

Effetti: `healHp` (`amount` o `full: true`), `cureStatus` (`status`, o nulla per tutti), `revive` (`percent`), `restorePp` (`amount`, `allMoves`), `gainLevels` (`levels`), `addEv` (`stat`, `amount`, `limit`), `raisePp` (`percent`, `maxUps`), `evolve`, `teachMove` (`move`), `catch` (`multiplier` o `guaranteed`).

Canna e repellente sono strumenti con una chiave in più:

```json
"rod": { "encounter": "fishing_old", "biteChance": 60 }
"repel": { "steps": 100 }
```

Uno strumento **tenuto** ha un oggetto `held`:

| `held` | Cosa fa |
|---|---|
| `{ "trigger": "hpBelow", "percent": 50, "consume": true }` | usa i suoi `effects` quando i PS calano |
| `{ "trigger": "status", "consume": true }` | usa i suoi `effects` quando arriva uno stato |
| `{ "trigger": "hpBelow", "percent": 25, "consume": true, "stageBoost": { "stat": "attack", "stages": 1 } }` | potenzia una statistica |
| `{ "trigger": "endOfTurn", "healPercent": 6 }` | cura a fine turno |
| `{ "boost": { "type": "fire", "multiplier": 1.2 } }` | potenzia un tipo |
| `{ "categoryBoost": { "category": "physical", "multiplier": 1.5 } }` | potenzia le mosse fisiche o speciali |
| `{ "damageMultiplier": 1.3, "recoilPercent": 10 }` | più danno, ma contraccolpo |
| `{ "contactDamagePercent": 17 }` | ferisce chi lo tocca |
| `{ "surviveAtFull": true }` | resiste a un colpo da PS pieni |
| `{ "shareExperience": 50 }` | esperienza anche senza combattere |

## Allenatori

```json
{
  "id": "rival_blue",
  "nameKey": "trainer.name.rival_blue",
  "class": "rival",
  "gender": "male",
  "ai": "smart",
  "reward": 800,
  "party": [
    {
      "species": "pidgeotto",
      "level": 17,
      "nature": "jolly",
      "nickname": "Ala"
    }
  ],
  "bag": { "potion": 2 },
  "dialogue": {
    "intro": "trainer.dialogue.rival_blue.intro"
  }
}
```

Ogni membro della squadra accetta `species`, `level`, `nature`, `ivs`, `nickname`, `moves`, `ability`, `gender`, `heldItem`. `activePerSide: 2` rende la sua lotta in doppio. Un capopalestra o il campione ha anche `"obedienceLevel": 20`: il livello fino a cui i Pokémon obbediscono quando il giocatore ottiene la sua medaglia (da 1 a `maxLevel`).

## Mappe, edifici, negozi, quest

Sono spiegati dove si usano: [mappe ed edifici](10-world.md), [negozi](11-places-and-people.md#negozi), [quest](11-places-and-people.md#quest), [nuova partita](12-game-loop.md#la-nuova-partita).

## La cartella config

| File | Contiene |
|---|---|
| `types.json` | i tipi e le efficacie: `"fire": { "grass": 2, "water": 0.5 }`; ciò che manca vale 1, 0 è immunità |
| `natures.json` | `{ "id": "adamant", "increase": "attack", "decrease": "spAttack" }` |
| `growth_rates.json` | l'esperienza totale richiesta per ogni livello |
| `game.json` | squadra, mosse, box, pile, IV, EV, affetto iniziale, `maxLevel`, `shinyOdds`, uova |
| `battle.json` | danno, critici, stati, cattura, IA, lotte in doppio, meteo, campi, immunità agli stati |
| `world.json` | tile, ore del giorno, flag, punti di volo, sconfitta, orologio, prezzo di vendita |
| `newgame.json` | con cosa inizia il giocatore |

`shinyOdds` è 0 di base (niente cromatici): mettilo a 4096 per averli.

### game.json

Sono tutti facoltativi.

| Campo | Base | Cosa regola |
|---|---|---|
| `maxPartySize`, `maxMoves` | 6, 4 | squadra e mosse per Pokémon |
| `maxItemStack` | 99 | quanti strumenti uguali nello zaino |
| `pcBoxCount`, `pcBoxSize` | 8, 30 | box del PC |
| `maxLevel` | 100 | livello massimo |
| `maxIv`, `maxEvPerStat`, `maxEvTotal` | 31, 252, 510 | IV ed EV |
| `natureIncreasePercent`, `natureDecreasePercent` | 110, 90 | peso della natura |
| `baseFriendship` | 70 | affetto iniziale |
| `shinyOdds` | 0 | un cromatico ogni N |
| `defaultHatchSteps` | 1280 | passi per un uovo, se la specie non lo dice |
| `eggCheckSteps` | 256 | ogni quanti passi la pensione prova a fare un uovo |
| `eggSameSpeciesPercent`, `eggDifferentSpeciesPercent` | 70, 50 | probabilità dell'uovo |
| `eggInheritedIvs` | 3 | IV ereditati dai genitori |
| `friendshipOnLevelUp` | `[{below:100,gain:5},{below:200,gain:4}]` | affetto guadagnato salendo di livello: vale il primo scaglione il cui `below` è sopra l'affetto attuale |
| `friendshipOnLevelUpOtherwise` | 3 | affetto guadagnato se nessuno scaglione vale |
| `friendshipOnFaint`, `friendshipOnHatch` | -1, 120 | affetto quando va KO; affetto minimo di un Pokémon appena schiuso |
| `hallOfFameMoney`, `hallOfFameBadge` | 20000, `champion` | premio e medaglia della Sala d'Onore |
| `dayCareCapacity` | 2 | quanti Pokémon tiene la pensione |
| `baseObedienceLevel` | 10 | livello di obbedienza a inizio partita |
| `statBaseMultiplier`, `statEvDivisor`, `statLevelDivisor` | 2, 4, 100 | formula delle statistiche: `(moltiplicatore·base + IV + EV/divisore)·livello/divisore livello` |
| `hpLevelBonus`, `statFlatBonus` | 10, 5 | bonus dei PS (più il livello) e delle altre statistiche |

### battle.json

| Campi | Cosa regolano |
|---|---|
| `stabMultiplier`, `criticalMultiplier`, `criticalStageDenominators` | bonus di tipo e colpi critici |
| `randomDamageMinPercent`, `randomDamageMaxPercent` | variazione casuale del danno |
| `statStageLimit`, `burnAttackMultiplier` | limite dei potenziamenti, malus della scottatura |
| `paralysisFullParalysisPercent`, `thawPercent`, `sleepMinTurns`, `sleepMaxTurns` | paralisi, congelamento, sonno |
| `burnDamageDenominator`, `poisonDamageDenominator`, `badPoisonDamageDenominator`, `trapDamageDenominator` | danno a fine turno: PS massimi divisi per il numero |
| `confusionMinTurns`, `confusionMaxTurns`, `confusionSelfHitPercent`, `confusionSelfHitPower` | confusione |
| `infatuationImmobilizePercent` | attrazione |
| `catchSleepFreezeBonus`, `catchOtherStatusBonus` | cattura: bonus degli stati |
| `catchShakes`, `catchGuaranteedAbove`, `catchShakeNumerator`, `catchShakeDenominator`, `catchRollRange` | formula della cattura: scosse necessarie, valore oltre il quale è sicura e costanti della probabilità di ogni scossa |
| `escapeSpeedFactor`, `escapeAttemptBonus`, `escapeRollRange` | formula della fuga |
| `experienceDivisor`, `trainerExperiencePercent` | esperienza: `baseExp·livello/divisore`, e per cento contro un allenatore (150 = ×1,5) |
| `customStatuses` | id di stati nuovi, il cui comportamento scrivi in codice ([spiegazione](06-battles.md#gli-stati-alterati)) |
| `aiSwitchThreatMultiplier`, `aiSwitchChancePercent`, `aiHealBelowPercent` | comportamento di `smart` |
| `activePerSide`, `spreadDamageMultiplier` | lotte in doppio |
| `struggleMove` | la mossa usata a PP finiti |
| `weathers` | per id: `turns`, `damageMultipliers`, `residualDenominator`, `immuneTypes` |
| `terrains` | per id: `turns`, `damageMultipliers`, `healDenominator`, `blockedStatuses` |
| `groundedExceptType` | il tipo che non tocca terra e ignora i campi |
| `statusImmunities` | quali tipi non prendono ogni stato |

## Lingue

```json
{
  "name": "Italiano",
  "texts": {
    "move": { "ember": "Braciere" }
  }
}
```

L'annidamento diventa la chiave `move.ember`; i segnaposto si scrivono `{nome}`. Per una lingua nuova aggiungi `locales/<codice>.json`. L'inglese è la lingua di riserva.

## Lista di controllo

| Aggiungi... | Ricordati di... |
|---|---|
| una specie | `species.<id>`, `species_description.<id>` e un `egg_group.<id>` per ogni gruppo uova nuovo |
| una mossa | `move.<id>` |
| un'abilità | nome, descrizione, e assegnarla a una specie |
| uno strumento | `item.<id>` |
| un allenatore | nome, classe, battute, e metterlo su una mappa |
| una mappa o un edificio | nome, e collegarlo con un'uscita |

Se qualcosa è incoerente (una mossa che non esiste, una porta fuori dall'edificio), l'avvio fallisce indicando file e problema.

Esempio: `data_repository_example`.

Avanti: [10. Il mondo](10-world.md)
