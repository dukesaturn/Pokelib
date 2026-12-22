# 9. Deine Inhalte

[Italiano](../../../../it/porting/python/guide/09-your-content.md) · [English](../../../../en/porting/python/guide/09-your-content.md) · [Français](../../../../fr/porting/python/guide/09-your-content.md) · [Español](../../../../es/porting/python/guide/09-your-content.md) · [Index](../00-index.md)

Arten, Attacken, Karten, Quests: Alles sind JSON-Dateien (nur die [Events](11-places-and-people.md#events) sind Code). **Ein neues Spiel ist zum großen Teil ein neuer Ordner `data/`.** Wenn du Formulare dem Text vorziehst, benutze den [Editor](13-data-editor.md).

> **Was in den mitgelieferten Daten steckt.** Der Ordner `data/` ist die Basis, von der du ausgehst: die 151 Arten, alle Attacken (293), die Fähigkeiten, die Items, die Typen, die Wesen, die Kurven und die Regeln. **Es gibt keinerlei Spielinhalte**: keine Quests, Trainer, Läden, Gebäude, Begegnungen oder Starter, und nur eine einzige leere Karte `start` (das Laden verlangt eine Startkarte). Karten, Städte, Läden und Starter erstellst du selbst, von Hand oder mit dem Editor. Die Beispiele dieses Leitfadens, die `route_1`, Flint, die Liga oder `marlow` nennen, stammen aus der Testwelt in `tests/data/` (die auch die ausführbaren Beispiele benutzen).

## Kurz gesagt

| Ich will... | Ich benutze |
|---|---|
| deine Daten benutzen | `create_game_context(data_override_directory="mein_spiel/data")` |
| eine Art lesen | `data.species("pikachu")` |
| ohne Fehler suchen | `data.find_move("ember")` |

- **Events, die ausgelöst werden:** keine
- **Das kannst du ändern:** alles, was in `data/` liegt
- **Alle Details:** [`data`](../reference/01-context-data.md), [Spieldaten](../reference/06-models.md)

## Wie du anfängst

1. Kopiere `data/` nach `mein_spiel/data/`.
2. Sage der Bibliothek, dass sie sie benutzen soll:

```python
game = pokelib.create_game_context(data_override_directory="mein_spiel/data")
```

Die Beispieldaten sind in die Bibliothek eingebettet; dein Ordner **überschreibt sie Datei für Datei**. Es genügt, nur zu behalten, was du änderst oder hinzufügst.

```
data/
  config/     allgemeine Regeln, Typen, Welt, neues Spiel
  species/    abilities/   moves/   items/
  trainers/   shops/       maps/    buildings/
  quests/     locales/
```

Die Ids sind kleingeschrieben mit Unterstrichen (`thunder_stone`). Die Werte heißen `hp`, `attack`, `defense`, `spAttack`, `spDefense`, `speed`.

## Die Daten aus dem Spiel lesen

```python
daten = game.data
for art in daten.all_species():
    ...  # dein Pokédex-Bildschirm
attacke = daten.move("ember")  # DataError, wenn es sie nicht gibt
# oder frage vorher
s = daten.find_species("mew")
if s:
    s
```

Es funktioniert genauso für Items, Fähigkeiten, Trainer, Karten, Gebäude, Läden, Quests, Wesen und Typen.

## Arten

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

- Ein oder zwei Typen. `"genderless": true` anstelle von `malePercent` für alle ohne Geschlecht.
- Optional: `hiddenAbilities`, `heightDm`, `weightHg`, `eggGroups` (ohne sie keine Eier), `hatchSteps`.
- `encounters` sagt, [wo man sie findet](10-world.md#wilde-pokémon); ohne `timeOfDay` gilt es immer.
- `learnset` sind die Attacken, die man **durch Levelaufstieg** lernt.
- `machines` sind die Attacken, die man mit einer **TM oder VM** lernt: die Liste der Attacken-Ids. Optional: ohne sie kann die Art keine Attacke durch Maschinen lernen. Jede Attacke muss existieren, und es muss mindestens eine TM oder VM geben, die sie lehrt; Wiederholungen sind nicht erlaubt. Eine TM an einem Pokémon, dessen Art sie nicht aufführt, lässt sich nicht benutzen (`item_service.can_use` antwortet `false`).
- Die beiden Listen sind absichtlich getrennt: Eine Attacke kann per TM lernbar sein, ohne im `learnset` vorzukommen, und umgekehrt. Um ein Pokémon zu fragen, ob es eine Attacke per Maschine lernen kann, benutze `pokemon.can_learn_by_machine("thunderbolt")`.

Eine Entwicklung hat nur einen Auslöser:

| Auslöser | JSON |
|---|---|
| Level | `"level": 16` |
| Item | `"item": "fire_stone"` |
| Zuneigung | `"friendship": 220`, mit optionalem `"period": "night"` |
| Tausch | `"trade": true`, mit optionalem `"heldItem"` |

### Kampfformen

```json
"battleForms": [
  {
    "species": "castform_sunny",
    "trigger": "weather",
    "weather": "sun"
  }
]
```

`trigger` kann `weather`, `heldItem` (mit `item`, wie eine Mega-Entwicklung) oder `hpBelow` (mit `percent`) sein. Die Form ist eine eigene Art mit `"formOf": "castform"` und derselben Pokédex-Nummer. Am Kampfende verschwindet sie.

## Attacken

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

`category` ist `physical`, `special` oder `status`. `accuracy` 0 bedeutet, dass sie nie danebengeht. `target` ist `selected` (normal), `self`, `allOpponents` oder `allOthers`. `"hm": true` macht sie zu einer VM-Attacke. `"typeless": true` ignoriert die Typen.

Eine neue Attacke baust du, indem du **Effekte kombinierst**:

| Effekt | Felder | Was er tut |
|---|---|---|
| `inflictStatus` | `status`, `chance`, `target` | verursacht einen Status |
| `statStage` | `stat`, `stages`, `chance`, `target` | erhöht oder senkt einen Wert |
| `inflictConfusion` | `chance`, `target` | verwirrt |
| `infatuate` | `chance` | lässt sich verlieben |
| `flinch` | `chance` | lässt zurückschrecken |
| `multiHit` | `min`, `max` | trifft mehrmals |
| `criticalStage` | `stage` | mehr Volltreffer |
| `fixedDamage` | `amount` oder `level: true` | fester Schaden |
| `ohko` | | K.O. mit einem Schlag |
| `drain` | `percent` | gewinnt einen Teil des Schadens zurück |
| `recoil` | `percent` | Rückstoß, abhängig vom Schaden |
| `recoilMaxHp` | `percent` | Rückstoß, abhängig von den maximalen KP |
| `heal` | `percent` | heilt sich |
| `protect` | | schützt sich (mit `priority` 4, `target` `self`) |
| `screen` | `category`, `turns`, `multiplier` | Reflektor, Lichtschild |
| `charge` | `skipWeather` | eine Runde Aufladen |
| `trap` | `minTurns`, `maxTurns` | hält fest |
| `switchOut` | | wechselt nach dem Treffer das Pokémon |
| `setWeather` | `weather` | ändert das Wetter |
| `setTerrain` | `terrain` | ändert das Feld |
| `transform` | | wird zu einer Kopie des Ziels |
| `copyMove` | `pp` | lernt auf der Stelle die letzte Attacke des Ziels |
| `callMove` | `source`: `target` oder `anyone` | wiederholt die zuletzt eingesetzte Attacke |

`target` innerhalb eines Effekts ist `target` oder `self`. Ein fehlendes `chance` gilt als 100.

Ein Verhalten, das es noch nicht gibt, erfordert einen neuen Handler in der C++-Bibliothek (`src/impl/battle/MoveEffects.cpp`); das Python-Modul kann keine Attacken-Effekte hinzufügen. Danach kann jede Attacke es aus JSON benutzen.

## Fähigkeiten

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

| Effekt | Felder | Beispiel |
|---|---|---|
| `typeImmunity` | `moveType` | Schwebe |
| `lowHpBoost` | `moveType`, `hpBelowPercent`, `multiplier` | Großbrand |
| `contactStatus` | `status`, `chance` | Statik |
| `statusImmunity` | `statuses` | Immunität |
| `entryStatStage` | `stat`, `stages` | Bedroher |
| `reflectStatus` | | Synchro |
| `encounterRate` | `percent` | Duftnote (50), Erleuchtung (200) |

`effects` darf leer sein. Es werden `ability.<id>` und `ability_description.<id>` in jeder Sprache gebraucht.

## Items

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

`category`: `medicine`, `ball`, `machine`, `hiddenMachine`, `evolution`, `battle`, `berry`, `key`, `misc`. `price` 0 = wird nicht verkauft. `maxStack` ist optional.

Effekte: `healHp` (`amount` oder `full: true`), `cureStatus` (`status`, oder nichts für alle), `revive` (`percent`), `restorePp` (`amount`, `allMoves`), `gainLevels` (`levels`), `addEv` (`stat`, `amount`, `limit`), `raisePp` (`percent`, `maxUps`), `evolve`, `teachMove` (`move`), `catch` (`multiplier` oder `guaranteed`).

Angel und Schutz-Item (Repel) sind Items mit einem zusätzlichen Schlüssel:

```json
"rod": { "encounter": "fishing_old", "biteChance": 60 }
"repel": { "steps": 100 }
```

Ein **getragenes** Item hat ein Objekt `held`:

| `held` | Was es tut |
|---|---|
| `{ "trigger": "hpBelow", "percent": 50, "consume": true }` | benutzt seine `effects`, wenn die KP sinken |
| `{ "trigger": "status", "consume": true }` | benutzt seine `effects`, wenn ein Status eintrifft |
| `{ "trigger": "hpBelow", "percent": 25, "consume": true, "stageBoost": { "stat": "attack", "stages": 1 } }` | stärkt einen Wert |
| `{ "trigger": "endOfTurn", "healPercent": 6 }` | heilt am Rundenende |
| `{ "boost": { "type": "fire", "multiplier": 1.2 } }` | stärkt einen Typ |
| `{ "categoryBoost": { "category": "physical", "multiplier": 1.5 } }` | stärkt die physischen oder speziellen Attacken |
| `{ "damageMultiplier": 1.3, "recoilPercent": 10 }` | mehr Schaden, aber Rückstoß |
| `{ "contactDamagePercent": 17 }` | verletzt den, der es berührt |
| `{ "surviveAtFull": true }` | übersteht einen Treffer bei vollen KP |
| `{ "shareExperience": 50 }` | Erfahrung auch ohne zu kämpfen |

## Trainer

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
      "nickname": "Flügel"
    }
  ],
  "bag": { "potion": 2 },
  "dialogue": {
    "intro": "trainer.dialogue.rival_blue.intro"
  }
}
```

Jedes Teammitglied akzeptiert `species`, `level`, `nature`, `ivs`, `nickname`, `moves`, `ability`, `gender`, `heldItem`. `activePerSide: 2` macht seinen Kampf zu einem Doppelkampf. Ein Arenaleiter oder der Champion hat außerdem `"obedienceLevel": 20`: das Level, bis zu dem die Pokémon gehorchen, wenn der Spieler seinen Orden bekommt (von 1 bis `maxLevel`).

## Karten, Gebäude, Läden, Quests

Sie werden dort erklärt, wo man sie benutzt: [Karten und Gebäude](10-world.md), [Läden](11-places-and-people.md#läden), [Quests](11-places-and-people.md#quests), [neues Spiel](12-game-loop.md#das-neue-spiel).

## Der Ordner config

| Datei | Enthält |
|---|---|
| `types.json` | die Typen und die Wirksamkeiten: `"fire": { "grass": 2, "water": 0.5 }`; was fehlt, gilt als 1, 0 ist Immunität |
| `natures.json` | `{ "id": "adamant", "increase": "attack", "decrease": "spAttack" }` |
| `growth_rates.json` | die insgesamt nötige Erfahrung für jedes Level |
| `game.json` | Team, Attacken, Boxen, Stapel, IVs, EVs, anfängliche Zuneigung, `maxLevel`, `shinyOdds`, Eier |
| `battle.json` | Schaden, Volltreffer, Status, Fang, KI, Doppelkämpfe, Wetter, Felder, Statusimmunitäten |
| `world.json` | Tiles, Tageszeiten, Flags, Flugpunkte, Niederlage, Uhr, Verkaufspreis |
| `newgame.json` | womit der Spieler beginnt |

`shinyOdds` ist standardmäßig 0 (keine schillernden Pokémon): Setze es auf 4096, um welche zu haben.

### game.json

Alle sind optional.

| Feld | Standard | Was es regelt |
|---|---|---|
| `maxPartySize`, `maxMoves` | 6, 4 | Team und Attacken pro Pokémon |
| `maxItemStack` | 99 | wie viele gleiche Items im Beutel |
| `pcBoxCount`, `pcBoxSize` | 8, 30 | Boxen des PCs |
| `maxLevel` | 100 | Höchstlevel |
| `maxIv`, `maxEvPerStat`, `maxEvTotal` | 31, 252, 510 | IVs und EVs |
| `natureIncreasePercent`, `natureDecreasePercent` | 110, 90 | Gewicht des Wesens |
| `baseFriendship` | 70 | anfängliche Zuneigung |
| `shinyOdds` | 0 | ein schillerndes Pokémon unter N |
| `defaultHatchSteps` | 1280 | Schritte für ein Ei, wenn die Art nichts sagt |
| `eggCheckSteps` | 256 | nach wie vielen Schritten die Pension versucht, ein Ei zu erzeugen |
| `eggSameSpeciesPercent`, `eggDifferentSpeciesPercent` | 70, 50 | Wahrscheinlichkeit des Eis |
| `eggInheritedIvs` | 3 | von den Eltern geerbte IVs |
| `friendshipOnLevelUp` | `[{below:100,gain:5},{below:200,gain:4}]` | beim Levelaufstieg gewonnene Zuneigung: Es gilt die erste Stufe, deren `below` über der aktuellen Zuneigung liegt |
| `friendshipOnLevelUpOtherwise` | 3 | gewonnene Zuneigung, wenn keine Stufe gilt |
| `friendshipOnFaint`, `friendshipOnHatch` | -1, 120 | Zuneigung, wenn es besiegt wird; Mindestzuneigung eines frisch geschlüpften Pokémon |
| `hallOfFameMoney`, `hallOfFameBadge` | 20000, `champion` | Belohnung und Orden der Ruhmeshalle |
| `dayCareCapacity` | 2 | wie viele Pokémon die Pension aufnimmt |
| `baseObedienceLevel` | 10 | Gehorsamslevel zu Spielbeginn |
| `statBaseMultiplier`, `statEvDivisor`, `statLevelDivisor` | 2, 4, 100 | Formel der Werte: `(Multiplikator·Basis + IV + EV/Divisor)·Level/Level-Divisor` |
| `hpLevelBonus`, `statFlatBonus` | 10, 5 | Bonus der KP (plus das Level) und der anderen Werte |

### battle.json

| Felder | Was sie regeln |
|---|---|
| `stabMultiplier`, `criticalMultiplier`, `criticalStageDenominators` | Typbonus und Volltreffer |
| `randomDamageMinPercent`, `randomDamageMaxPercent` | zufällige Schwankung des Schadens |
| `statStageLimit`, `burnAttackMultiplier` | Limit der Stärkungen, Malus der Verbrennung |
| `paralysisFullParalysisPercent`, `thawPercent`, `sleepMinTurns`, `sleepMaxTurns` | Paralyse, Einfrieren, Schlaf |
| `burnDamageDenominator`, `poisonDamageDenominator`, `badPoisonDamageDenominator`, `trapDamageDenominator` | Schaden am Rundenende: maximale KP geteilt durch die Zahl |
| `confusionMinTurns`, `confusionMaxTurns`, `confusionSelfHitPercent`, `confusionSelfHitPower` | Verwirrung |
| `infatuationImmobilizePercent` | Anziehung |
| `catchSleepFreezeBonus`, `catchOtherStatusBonus` | Fang: Boni der Status |
| `catchShakes`, `catchGuaranteedAbove`, `catchShakeNumerator`, `catchShakeDenominator`, `catchRollRange` | Fangformel: nötige Schüttler, Wert, ab dem der Fang sicher ist, und Konstanten der Wahrscheinlichkeit jedes Schüttelns |
| `escapeSpeedFactor`, `escapeAttemptBonus`, `escapeRollRange` | Fluchtformel |
| `experienceDivisor`, `trainerExperiencePercent` | Erfahrung: `baseExp·Level/Divisor`, und Prozent gegen einen Trainer (150 = ×1,5) |
| `customStatuses` | Ids neuer Status, deren Verhalten du im Code schreibst ([Erklärung](06-battles.md#statusveränderungen)) |
| `aiSwitchThreatMultiplier`, `aiSwitchChancePercent`, `aiHealBelowPercent` | Verhalten von `smart` |
| `activePerSide`, `spreadDamageMultiplier` | Doppelkämpfe |
| `struggleMove` | die Attacke, die benutzt wird, wenn die AP aufgebraucht sind |
| `weathers` | pro Id: `turns`, `damageMultipliers`, `residualDenominator`, `immuneTypes` |
| `terrains` | pro Id: `turns`, `damageMultipliers`, `healDenominator`, `blockedStatuses` |
| `groundedExceptType` | der Typ, der den Boden nicht berührt und die Felder ignoriert |
| `statusImmunities` | welche Typen jeden Status nicht bekommen |

## Sprachen

```json
{
  "name": "Deutsch",
  "texts": {
    "move": { "ember": "Glut" }
  }
}
```

Die Verschachtelung wird zum Schlüssel `move.ember`; die Platzhalter schreibt man `{name}`. Für eine neue Sprache füge `locales/<code>.json` hinzu. Englisch ist die Ersatzsprache.

## Checkliste

| Du fügst hinzu... | Denk daran... |
|---|---|
| eine Art | `species.<id>`, `species_description.<id>` und ein `egg_group.<id>` für jede neue Eigruppe |
| eine Attacke | `move.<id>` |
| eine Fähigkeit | Name, Beschreibung, und sie einer Art zuzuweisen |
| ein Item | `item.<id>` |
| einen Trainer | Name, Klasse, Sprüche, und ihn auf eine Karte zu setzen |
| eine Karte oder ein Gebäude | Name, und es mit einem Ausgang zu verbinden |

Ist etwas inkonsistent (eine Attacke, die es nicht gibt, eine Tür außerhalb des Gebäudes), schlägt der Start fehl und nennt Datei und Problem.

Beispiel: `data_repository_example`.

Weiter: [10. Die Welt](10-world.md)
