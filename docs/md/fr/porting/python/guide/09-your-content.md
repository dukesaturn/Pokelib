# 9. Tes contenus

[Italiano](../../../../it/porting/python/guide/09-your-content.md) · [English](../../../../en/porting/python/guide/09-your-content.md) · [Index](../00-index.md)

Espèces, capacités, cartes, quêtes : ce sont tous des fichiers JSON (seuls les [événements](11-places-and-people.md#événements) sont du code). **Un nouveau jeu est en grande partie un nouveau dossier `data/`.** Si tu préfères les formulaires au texte, utilise l'[éditeur](13-data-editor.md).

> **Ce qu'il y a dans les données de série.** Le dossier `data/` est la base d'où partir : les 151 espèces, toutes les capacités (293), les talents, les objets, les types, les natures, les courbes et les règles. **Il n'y a aucun contenu de jeu** : ni quêtes, dresseurs, boutiques, bâtiments, rencontres ou starters, et une seule carte vide `start` (le chargement veut une carte de départ). Cartes, villes, boutiques et starters, c'est toi qui les crées, à la main ou avec l'éditeur. Les exemples de ce guide qui nomment `route_1`, Flint, la Ligue ou `marlow` viennent du monde d'essai dans `tests/data/` (utilisé aussi par les exemples exécutables).

## En bref

| Je veux... | J'utilise |
|---|---|
| utiliser tes données | `create_game_context(data_override_directory="mon_jeu/data")` |
| lire une espèce | `data.species("pikachu")` |
| chercher sans erreurs | `data.find_move("ember")` |

- **Événements qui partent :** aucun
- **Tu peux changer :** tout ce qui est dans `data/`
- **Tous les détails :** [`data`](../reference/01-context-data.md), [données de jeu](../reference/06-models.md)

## Comment commencer

1. Copie `data/` dans `mon_jeu/data/`.
2. Dis à la bibliothèque de l'utiliser :

```python
game = pokelib.create_game_context(data_override_directory="mon_jeu/data")
```

Les données d'exemple sont incorporées dans la bibliothèque ; ton dossier les **écrase fichier par fichier**. Il te suffit de garder ce que tu changes ou ajoutes.

```
data/
  config/     règles générales, types, monde, nouvelle partie
  species/    abilities/   moves/   items/
  trainers/   shops/       maps/    buildings/
  quests/     locales/
```

Les id sont en minuscules avec des tirets bas (`thunder_stone`). Les statistiques s'appellent `hp`, `attack`, `defense`, `spAttack`, `spDefense`, `speed`.

## Lire les données depuis le jeu

```python
donnees = game.data
for espece in donnees.all_species():
    ...  # ton écran du Pokédex
capacite = donnees.move("ember")  # DataError s'il n'existe pas
# ou demande d'abord
s = donnees.find_species("mew")
if s:
    s
```

Cela fonctionne de la même façon pour objets, talents, dresseurs, cartes, bâtiments, boutiques, quêtes, natures et types.

## Espèces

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

- Un ou deux types. `"genderless": true` à la place de `malePercent` pour qui n'a pas de sexe.
- Facultatifs : `hiddenAbilities`, `heightDm`, `weightHg`, `eggGroups` (sans, pas d'œufs), `hatchSteps`.
- `encounters` dit [où on la trouve](10-world.md#sauvages) ; sans `timeOfDay` elle vaut toujours.
- `learnset` sont les capacités qu'on apprend **en montant de niveau**.
- `machines` sont les capacités qu'on apprend avec une **CT ou une CS** : la liste des id des capacités. Facultatif : sans, l'espèce ne peut apprendre aucune capacité par machine. Chaque capacité doit exister et il doit y avoir au moins une CT ou CS qui l'enseigne, et on ne peut pas les répéter. Une CT sur un Pokémon dont l'espèce ne la liste pas ne peut pas être utilisée (`item_service.can_use` répond `false`).
- Les deux listes sont séparées exprès : une capacité peut être apprenable par CT sans figurer dans le `learnset`, et inversement. Pour demander à un Pokémon s'il peut apprendre une capacité par machine, utilise `pokemon.can_learn_by_machine("thunderbolt")`.

Une évolution n'a qu'un seul déclencheur :

| Déclencheur | JSON |
|---|---|
| niveau | `"level": 16` |
| objet | `"item": "fire_stone"` |
| affection | `"friendship": 220`, avec `"period": "night"` facultatif |
| échange | `"trade": true`, avec `"heldItem"` facultatif |

### Formes en combat

```json
"battleForms": [
  {
    "species": "castform_sunny",
    "trigger": "weather",
    "weather": "sun"
  }
]
```

`trigger` peut être `weather`, `heldItem` (avec `item`, comme une méga-évolution) ou `hpBelow` (avec `percent`). La forme est une espèce à part avec `"formOf": "castform"` et le même numéro de Pokédex. À la fin du combat, elle disparaît.

## Capacités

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

`category` est `physical`, `special` ou `status`. `accuracy` 0 veut dire qu'elle ne rate jamais. `target` est `selected` (normal), `self`, `allOpponents` ou `allOthers`. `"hm": true` en fait une capacité CS. `"typeless": true` ignore les types.

Une nouvelle capacité se construit en **combinant des effets** :

| Effet | Champs | Ce qu'il fait |
|---|---|---|
| `inflictStatus` | `status`, `chance`, `target` | donne un statut |
| `statStage` | `stat`, `stages`, `chance`, `target` | monte ou baisse une statistique |
| `inflictConfusion` | `chance`, `target` | rend confus |
| `infatuate` | `chance` | rend amoureux |
| `flinch` | `chance` | fait fléchir |
| `multiHit` | `min`, `max` | frappe plusieurs fois |
| `criticalStage` | `stage` | plus de coups critiques |
| `fixedDamage` | `amount` ou `level: true` | dégâts fixes |
| `ohko` | | K.O. en un coup |
| `drain` | `percent` | récupère une partie des dégâts |
| `recoil` | `percent` | contrecoup sur les dégâts |
| `recoilMaxHp` | `percent` | contrecoup sur les PV maximum |
| `heal` | `percent` | se soigne |
| `protect` | | se protège (avec `priority` 4, `target` `self`) |
| `screen` | `category`, `turns`, `multiplier` | Protection, Mur Lumière |
| `charge` | `skipWeather` | un tour de charge |
| `trap` | `minTurns`, `maxTurns` | piège |
| `switchOut` | | après le coup, change de Pokémon |
| `setWeather` | `weather` | change la météo |
| `setTerrain` | `terrain` | change le terrain |
| `transform` | | devient une copie de la cible |
| `copyMove` | `pp` | apprend à la volée la dernière capacité de la cible |
| `callMove` | `source` : `target` ou `anyone` | répète la dernière capacité utilisée |

`target` dans un effet est `target` ou `self`. `chance` omise vaut 100.

Un comportement qui n'existe pas encore demande un nouveau handler dans la bibliothèque C++ (`src/impl/battle/MoveEffects.cpp`) ; le module Python ne peut pas ajouter d'effets de capacité. Après, n'importe quelle capacité peut l'utiliser depuis le JSON.

## Talents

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

| Effet | Champs | Exemple |
|---|---|---|
| `typeImmunity` | `moveType` | Lévitation |
| `lowHpBoost` | `moveType`, `hpBelowPercent`, `multiplier` | Brasier |
| `contactStatus` | `status`, `chance` | Statik |
| `statusImmunity` | `statuses` | Vaccin |
| `entryStatStage` | `stat`, `stages` | Intimidation |
| `reflectStatus` | | Synchro |
| `encounterRate` | `percent` | Puanteur (50), Lumiattirance (200) |

`effects` peut être vide. Il faut `ability.<id>` et `ability_description.<id>` dans chaque langue.

## Objets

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

`category` : `medicine`, `ball`, `machine`, `hiddenMachine`, `evolution`, `battle`, `berry`, `key`, `misc`. `price` 0 = ne se vend pas. `maxStack` facultatif.

Effets : `healHp` (`amount` ou `full: true`), `cureStatus` (`status`, ou rien pour tous), `revive` (`percent`), `restorePp` (`amount`, `allMoves`), `gainLevels` (`levels`), `addEv` (`stat`, `amount`, `limit`), `raisePp` (`percent`, `maxUps`), `evolve`, `teachMove` (`move`), `catch` (`multiplier` ou `guaranteed`).

Canne et repousse sont des objets avec une clé en plus :

```json
"rod": { "encounter": "fishing_old", "biteChance": 60 }
"repel": { "steps": 100 }
```

Un objet **tenu** a un objet `held` :

| `held` | Ce qu'il fait |
|---|---|
| `{ "trigger": "hpBelow", "percent": 50, "consume": true }` | utilise ses `effects` quand les PV baissent |
| `{ "trigger": "status", "consume": true }` | utilise ses `effects` quand un statut arrive |
| `{ "trigger": "hpBelow", "percent": 25, "consume": true, "stageBoost": { "stat": "attack", "stages": 1 } }` | augmente une statistique |
| `{ "trigger": "endOfTurn", "healPercent": 6 }` | soigne en fin de tour |
| `{ "boost": { "type": "fire", "multiplier": 1.2 } }` | renforce un type |
| `{ "categoryBoost": { "category": "physical", "multiplier": 1.5 } }` | renforce les capacités physiques ou spéciales |
| `{ "damageMultiplier": 1.3, "recoilPercent": 10 }` | plus de dégâts, mais contrecoup |
| `{ "contactDamagePercent": 17 }` | blesse qui le touche |
| `{ "surviveAtFull": true }` | résiste à un coup à PV pleins |
| `{ "shareExperience": 50 }` | expérience même sans combattre |

## Dresseurs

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
      "nickname": "Aile"
    }
  ],
  "bag": { "potion": 2 },
  "dialogue": {
    "intro": "trainer.dialogue.rival_blue.intro"
  }
}
```

Chaque membre de l'équipe accepte `species`, `level`, `nature`, `ivs`, `nickname`, `moves`, `ability`, `gender`, `heldItem`. `activePerSide: 2` rend son combat en double. Un champion d'arène ou le Maître a aussi `"obedienceLevel": 20` : le niveau jusqu'auquel les Pokémon obéissent quand le joueur obtient son badge (de 1 à `maxLevel`).

## Cartes, bâtiments, boutiques, quêtes

Ils sont expliqués là où on les utilise : [cartes et bâtiments](10-world.md), [boutiques](11-places-and-people.md#boutiques), [quêtes](11-places-and-people.md#quêtes), [nouvelle partie](12-game-loop.md#la-nouvelle-partie).

## Le dossier config

| Fichier | Contient |
|---|---|
| `types.json` | les types et les efficacités : `"fire": { "grass": 2, "water": 0.5 }` ; ce qui manque vaut 1, 0 est immunité |
| `natures.json` | `{ "id": "adamant", "increase": "attack", "decrease": "spAttack" }` |
| `growth_rates.json` | l'expérience totale requise pour chaque niveau |
| `game.json` | équipe, capacités, boîtes, piles, IV, EV, affection initiale, `maxLevel`, `shinyOdds`, œufs |
| `battle.json` | dégâts, critiques, statuts, capture, IA, combats en double, météo, terrains, immunités aux statuts |
| `world.json` | tuiles, heures du jour, drapeaux, points de vol, défaite, horloge, prix de vente |
| `newgame.json` | avec quoi le joueur commence |

`shinyOdds` est 0 par défaut (pas de chromatiques) : mets-le à 4096 pour en avoir.

### game.json

Ils sont tous facultatifs.

| Champ | Base | Ce qu'il règle |
|---|---|---|
| `maxPartySize`, `maxMoves` | 6, 4 | équipe et capacités par Pokémon |
| `maxItemStack` | 99 | combien d'objets identiques dans le sac |
| `pcBoxCount`, `pcBoxSize` | 8, 30 | boîtes du PC |
| `maxLevel` | 100 | niveau maximum |
| `maxIv`, `maxEvPerStat`, `maxEvTotal` | 31, 252, 510 | IV et EV |
| `natureIncreasePercent`, `natureDecreasePercent` | 110, 90 | poids de la nature |
| `baseFriendship` | 70 | affection initiale |
| `shinyOdds` | 0 | un chromatique sur N |
| `defaultHatchSteps` | 1280 | pas pour un œuf, si l'espèce ne le dit pas |
| `eggCheckSteps` | 256 | tous les combien de pas la pension essaie de faire un œuf |
| `eggSameSpeciesPercent`, `eggDifferentSpeciesPercent` | 70, 50 | probabilité de l'œuf |
| `eggInheritedIvs` | 3 | IV hérités des parents |
| `friendshipOnLevelUp` | `[{below:100,gain:5},{below:200,gain:4}]` | affection gagnée en montant de niveau : vaut la première tranche dont le `below` est au-dessus de l'affection actuelle |
| `friendshipOnLevelUpOtherwise` | 3 | affection gagnée si aucune tranche ne vaut |
| `friendshipOnFaint`, `friendshipOnHatch` | -1, 120 | affection quand il est K.O. ; affection minimale d'un Pokémon qui vient d'éclore |
| `hallOfFameMoney`, `hallOfFameBadge` | 20000, `champion` | récompense et badge de la Salle d'Honneur |
| `dayCareCapacity` | 2 | combien de Pokémon la pension garde |
| `baseObedienceLevel` | 10 | niveau d'obéissance en début de partie |
| `statBaseMultiplier`, `statEvDivisor`, `statLevelDivisor` | 2, 4, 100 | formule des statistiques : `(multiplicateur·base + IV + EV/diviseur)·niveau/diviseur niveau` |
| `hpLevelBonus`, `statFlatBonus` | 10, 5 | bonus des PV (plus le niveau) et des autres statistiques |

### battle.json

| Champs | Ce qu'ils règlent |
|---|---|
| `stabMultiplier`, `criticalMultiplier`, `criticalStageDenominators` | bonus de type et coups critiques |
| `randomDamageMinPercent`, `randomDamageMaxPercent` | variation aléatoire des dégâts |
| `statStageLimit`, `burnAttackMultiplier` | limite des améliorations, malus de la brûlure |
| `paralysisFullParalysisPercent`, `thawPercent`, `sleepMinTurns`, `sleepMaxTurns` | paralysie, gel, sommeil |
| `burnDamageDenominator`, `poisonDamageDenominator`, `badPoisonDamageDenominator`, `trapDamageDenominator` | dégâts en fin de tour : PV maximum divisés par le nombre |
| `confusionMinTurns`, `confusionMaxTurns`, `confusionSelfHitPercent`, `confusionSelfHitPower` | confusion |
| `infatuationImmobilizePercent` | attraction |
| `catchSleepFreezeBonus`, `catchOtherStatusBonus` | capture : bonus des statuts |
| `catchShakes`, `catchGuaranteedAbove`, `catchShakeNumerator`, `catchShakeDenominator`, `catchRollRange` | formule de capture : secousses nécessaires, valeur au-delà de laquelle elle est sûre et constantes de la probabilité de chaque secousse |
| `escapeSpeedFactor`, `escapeAttemptBonus`, `escapeRollRange` | formule de fuite |
| `experienceDivisor`, `trainerExperiencePercent` | expérience : `baseExp·niveau/diviseur`, et pour cent contre un dresseur (150 = ×1,5) |
| `customStatuses` | id de nouveaux statuts, dont tu écris le comportement en code ([explication](06-battles.md#les-statuts)) |
| `aiSwitchThreatMultiplier`, `aiSwitchChancePercent`, `aiHealBelowPercent` | comportement de `smart` |
| `activePerSide`, `spreadDamageMultiplier` | combats en double |
| `struggleMove` | la capacité utilisée quand les PP sont épuisés |
| `weathers` | par id : `turns`, `damageMultipliers`, `residualDenominator`, `immuneTypes` |
| `terrains` | par id : `turns`, `damageMultipliers`, `healDenominator`, `blockedStatuses` |
| `groundedExceptType` | le type qui ne touche pas terre et ignore les terrains |
| `statusImmunities` | quels types ne prennent pas chaque statut |

## Langues

```json
{
  "name": "Français",
  "texts": {
    "move": { "ember": "Flammèche" }
  }
}
```

L'imbrication devient la clé `move.ember` ; les paramètres fictifs s'écrivent `{nom}`. Pour une nouvelle langue, ajoute `locales/<code>.json`. L'anglais est la langue de secours.

## Liste de contrôle

| Tu ajoutes... | Rappelle-toi de... |
|---|---|
| une espèce | `species.<id>`, `species_description.<id>` et un `egg_group.<id>` pour chaque nouveau groupe d'œufs |
| une capacité | `move.<id>` |
| un talent | nom, description, et l'assigner à une espèce |
| un objet | `item.<id>` |
| un dresseur | nom, classe, répliques, et le placer sur une carte |
| une carte ou un bâtiment | nom, et le relier avec une sortie |

Si quelque chose est incohérent (une capacité qui n'existe pas, une porte hors du bâtiment), le démarrage échoue en indiquant fichier et problème.

Exemple : `data_repository_example`.

Suite : [10. Le monde](10-world.md)
