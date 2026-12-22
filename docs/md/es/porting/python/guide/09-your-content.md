# 9. Tus contenidos

[Italiano](../../../../it/porting/python/guide/09-your-content.md) · [English](../../../../en/porting/python/guide/09-your-content.md) · [Français](../../../../fr/porting/python/guide/09-your-content.md) · [Índice](../00-index.md)

Especies, movimientos, mapas, misiones: todo son archivos JSON (solo los [eventos](11-places-and-people.md#eventos) son código). **Un juego nuevo es en gran parte una carpeta `data/` nueva.** Si prefieres los formularios al texto, usa el [editor](13-data-editor.md).

> **Qué hay en los datos de serie.** La carpeta `data/` es la base de la que partir: las 151 especies, todos los movimientos (293), las habilidades, los objetos, los tipos, las naturalezas, las curvas y las reglas. **No hay ningún contenido de juego**: ni misiones, ni entrenadores, ni tiendas, ni edificios, ni encuentros, ni iniciales, y un solo mapa vacío `start` (la carga quiere un mapa de inicio). Mapas, ciudades, tiendas e iniciales los creas tú, a mano o con el editor. Los ejemplos de esta guía que nombran `route_1`, Flint, la Liga o `marlow` vienen del mundo de prueba de `tests/data/` (usado también por los ejemplos ejecutables).

## En breve

| Quiero... | Uso |
|---|---|
| usar tus datos | `create_game_context(data_override_directory="mi_juego/data")` |
| leer una especie | `data.species("pikachu")` |
| buscar sin errores | `data.find_move("ember")` |

- **Eventos que se lanzan:** ninguno
- **Puedes cambiar:** todo lo que está en `data/`
- **Todos los detalles:** [`data`](../reference/01-context-data.md), [datos de juego](../reference/06-models.md)

## Cómo empezar

1. Copia `data/` en `mi_juego/data/`.
2. Dile a la biblioteca que la use:

```python
game = pokelib.create_game_context(data_override_directory="mi_juego/data")
```

Los datos de ejemplo están incrustados en la biblioteca; tu carpeta los **sobrescribe archivo por archivo**. Te basta con conservar lo que cambias o añades.

```
data/
  config/     reglas generales, tipos, mundo, partida nueva
  species/    abilities/   moves/   items/
  trainers/   shops/       maps/    buildings/
  quests/     locales/
```

Los ids son minúsculas con guiones bajos (`thunder_stone`). Las estadísticas se llaman `hp`, `attack`, `defense`, `spAttack`, `spDefense`, `speed`.

## Leer los datos desde el juego

```python
datos = game.data
for especie in datos.all_species():
    ...  # tu pantalla de la Pokédex
movimiento = datos.move("ember")  # DataError si no existe
# o pregunta antes
s = datos.find_species("mew")
if s:
    s
```

Funciona del mismo modo para objetos, habilidades, entrenadores, mapas, edificios, tiendas, misiones, naturalezas y tipos.

## Especies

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

- Uno o dos tipos. `"genderless": true` en lugar de `malePercent` para quien no tiene sexo.
- Opcionales: `hiddenAbilities`, `heightDm`, `weightHg`, `eggGroups` (sin él, no hay huevos), `hatchSteps`.
- `encounters` dice [dónde se encuentra](10-world.md#salvajes); sin `timeOfDay` vale siempre.
- `learnset` son los movimientos que se aprenden **subiendo de nivel**.
- `machines` son los movimientos que se aprenden con una **MT o una MO**: la lista de los ids de los movimientos. Opcional: sin ella, la especie no puede aprender ningún movimiento por máquina. Cada movimiento debe existir y haber al menos una MT o MO que lo enseñe, y no se pueden repetir. Una MT en un Pokémon cuya especie no la enumera no se puede usar (`item_service.can_use` responde `false`).
- Las dos listas están separadas a propósito: un movimiento puede ser aprendible por MT sin aparecer en el `learnset`, y viceversa. Para preguntar a un Pokémon si puede aprender un movimiento por máquina usa `pokemon.can_learn_by_machine("thunderbolt")`.

Una evolución tiene un solo desencadenante:

| Desencadenante | JSON |
|---|---|
| nivel | `"level": 16` |
| objeto | `"item": "fire_stone"` |
| afecto | `"friendship": 220`, con `"period": "night"` opcional |
| intercambio | `"trade": true`, con `"heldItem"` opcional |

### Formas en combate

```json
"battleForms": [
  {
    "species": "castform_sunny",
    "trigger": "weather",
    "weather": "sun"
  }
]
```

`trigger` puede ser `weather`, `heldItem` (con `item`, como una megaevolución) o `hpBelow` (con `percent`). La forma es una especie aparte con `"formOf": "castform"` y el mismo número de Pokédex. Al final del combate desaparece.

## Movimientos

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

`category` es `physical`, `special` o `status`. `accuracy` 0 significa que nunca falla. `target` es `selected` (normal), `self`, `allOpponents` o `allOthers`. `"hm": true` lo convierte en un movimiento MO. `"typeless": true` ignora los tipos.

Un movimiento nuevo se construye **combinando efectos**:

| Efecto | Campos | Qué hace |
|---|---|---|
| `inflictStatus` | `status`, `chance`, `target` | aplica un estado |
| `statStage` | `stat`, `stages`, `chance`, `target` | sube o baja una estadística |
| `inflictConfusion` | `chance`, `target` | confunde |
| `infatuate` | `chance` | enamora |
| `flinch` | `chance` | hace retroceder |
| `multiHit` | `min`, `max` | golpea varias veces |
| `criticalStage` | `stage` | más golpes críticos |
| `fixedDamage` | `amount` o `level: true` | daño fijo |
| `ohko` | | KO de un golpe |
| `drain` | `percent` | recupera parte del daño |
| `recoil` | `percent` | daño por retroceso sobre el daño |
| `recoilMaxHp` | `percent` | daño por retroceso sobre los PS máximos |
| `heal` | `percent` | se cura |
| `protect` | | se protege (con `priority` 4, `target` `self`) |
| `screen` | `category`, `turns`, `multiplier` | Reflejo, Pantalla de Luz |
| `charge` | `skipWeather` | un turno de carga |
| `trap` | `minTurns`, `maxTurns` | atrapa |
| `switchOut` | | tras el golpe, cambia de Pokémon |
| `setWeather` | `weather` | cambia el clima |
| `setTerrain` | `terrain` | cambia el campo |
| `transform` | | se convierte en una copia del objetivo |
| `copyMove` | `pp` | aprende al vuelo el último movimiento del objetivo |
| `callMove` | `source`: `target` o `anyone` | repite el último movimiento usado |

`target` dentro de un efecto es `target` o `self`. Un `chance` omitido vale 100.

Un comportamiento que aún no existe requiere un handler nuevo en la biblioteca C++ (`src/impl/battle/MoveEffects.cpp`); el módulo Python no puede añadir efectos de movimiento. Después, cualquier movimiento puede usarlo desde JSON.

## Habilidades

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

| Efecto | Campos | Ejemplo |
|---|---|---|
| `typeImmunity` | `moveType` | Levitación |
| `lowHpBoost` | `moveType`, `hpBelowPercent`, `multiplier` | Mar Llamas |
| `contactStatus` | `status`, `chance` | Elec. Estática |
| `statusImmunity` | `statuses` | Inmunidad |
| `entryStatStage` | `stat`, `stages` | Intimidación |
| `reflectStatus` | | Sincronía |
| `encounterRate` | `percent` | Hedor (50), Iluminación (200) |

`effects` puede estar vacío. Hacen falta `ability.<id>` y `ability_description.<id>` en cada idioma.

## Objetos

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

`category`: `medicine`, `ball`, `machine`, `hiddenMachine`, `evolution`, `battle`, `berry`, `key`, `misc`. `price` 0 = no se vende. `maxStack` opcional.

Efectos: `healHp` (`amount` o `full: true`), `cureStatus` (`status`, o nada para todos), `revive` (`percent`), `restorePp` (`amount`, `allMoves`), `gainLevels` (`levels`), `addEv` (`stat`, `amount`, `limit`), `raisePp` (`percent`, `maxUps`), `evolve`, `teachMove` (`move`), `catch` (`multiplier` o `guaranteed`).

Caña y repelente son objetos con una clave más:

```json
"rod": { "encounter": "fishing_old", "biteChance": 60 }
"repel": { "steps": 100 }
```

Un objeto **equipado** tiene un objeto `held`:

| `held` | Qué hace |
|---|---|
| `{ "trigger": "hpBelow", "percent": 50, "consume": true }` | usa sus `effects` cuando bajan los PS |
| `{ "trigger": "status", "consume": true }` | usa sus `effects` cuando llega un estado |
| `{ "trigger": "hpBelow", "percent": 25, "consume": true, "stageBoost": { "stat": "attack", "stages": 1 } }` | potencia una estadística |
| `{ "trigger": "endOfTurn", "healPercent": 6 }` | cura al final del turno |
| `{ "boost": { "type": "fire", "multiplier": 1.2 } }` | potencia un tipo |
| `{ "categoryBoost": { "category": "physical", "multiplier": 1.5 } }` | potencia los movimientos físicos o especiales |
| `{ "damageMultiplier": 1.3, "recoilPercent": 10 }` | más daño, pero retroceso |
| `{ "contactDamagePercent": 17 }` | hiere a quien lo toca |
| `{ "surviveAtFull": true }` | resiste un golpe con los PS llenos |
| `{ "shareExperience": 50 }` | experiencia también sin combatir |

## Entrenadores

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

Cada miembro del equipo acepta `species`, `level`, `nature`, `ivs`, `nickname`, `moves`, `ability`, `gender`, `heldItem`. `activePerSide: 2` hace que su combate sea doble. Un líder de gimnasio o el campeón tiene además `"obedienceLevel": 20`: el nivel hasta el que los Pokémon obedecen cuando el jugador consigue su medalla (de 1 a `maxLevel`).

## Mapas, edificios, tiendas, misiones

Se explican donde se usan: [mapas y edificios](10-world.md), [tiendas](11-places-and-people.md#tiendas), [misiones](11-places-and-people.md#misiones), [partida nueva](12-game-loop.md#la-partida-nueva).

## La carpeta config

| Archivo | Contiene |
|---|---|
| `types.json` | los tipos y las eficacias: `"fire": { "grass": 2, "water": 0.5 }`; lo que falta vale 1, 0 es inmunidad |
| `natures.json` | `{ "id": "adamant", "increase": "attack", "decrease": "spAttack" }` |
| `growth_rates.json` | la experiencia total requerida para cada nivel |
| `game.json` | equipo, movimientos, cajas, pilas, IV, EV, afecto inicial, `maxLevel`, `shinyOdds`, huevos |
| `battle.json` | daño, críticos, estados, captura, IA, combates dobles, clima, campos, inmunidades a los estados |
| `world.json` | tiles, horas del día, flags, puntos de vuelo, derrota, reloj, precio de venta |
| `newgame.json` | con qué empieza el jugador |

`shinyOdds` es 0 de base (ningún variocolor): ponlo en 4096 para tenerlos.

### game.json

Todos son opcionales.

| Campo | Base | Qué regula |
|---|---|---|
| `maxPartySize`, `maxMoves` | 6, 4 | equipo y movimientos por Pokémon |
| `maxItemStack` | 99 | cuántos objetos iguales en la mochila |
| `pcBoxCount`, `pcBoxSize` | 8, 30 | cajas del PC |
| `maxLevel` | 100 | nivel máximo |
| `maxIv`, `maxEvPerStat`, `maxEvTotal` | 31, 252, 510 | IV y EV |
| `natureIncreasePercent`, `natureDecreasePercent` | 110, 90 | peso de la naturaleza |
| `baseFriendship` | 70 | afecto inicial |
| `shinyOdds` | 0 | un variocolor cada N |
| `defaultHatchSteps` | 1280 | pasos para un huevo, si la especie no lo dice |
| `eggCheckSteps` | 256 | cada cuántos pasos la guardería intenta hacer un huevo |
| `eggSameSpeciesPercent`, `eggDifferentSpeciesPercent` | 70, 50 | probabilidad del huevo |
| `eggInheritedIvs` | 3 | IV heredados de los padres |
| `friendshipOnLevelUp` | `[{below:100,gain:5},{below:200,gain:4}]` | afecto ganado al subir de nivel: vale el primer tramo cuyo `below` está por encima del afecto actual |
| `friendshipOnLevelUpOtherwise` | 3 | afecto ganado si no vale ningún tramo |
| `friendshipOnFaint`, `friendshipOnHatch` | -1, 120 | afecto cuando queda KO; afecto mínimo de un Pokémon recién nacido |
| `hallOfFameMoney`, `hallOfFameBadge` | 20000, `champion` | premio y medalla del Salón de la Fama |
| `dayCareCapacity` | 2 | cuántos Pokémon admite la guardería |
| `baseObedienceLevel` | 10 | nivel de obediencia al inicio de la partida |
| `statBaseMultiplier`, `statEvDivisor`, `statLevelDivisor` | 2, 4, 100 | fórmula de las estadísticas: `(multiplicador·base + IV + EV/divisor)·nivel/divisor de nivel` |
| `hpLevelBonus`, `statFlatBonus` | 10, 5 | bonus de los PS (más el nivel) y de las demás estadísticas |

### battle.json

| Campos | Qué regulan |
|---|---|
| `stabMultiplier`, `criticalMultiplier`, `criticalStageDenominators` | bonus de tipo y golpes críticos |
| `randomDamageMinPercent`, `randomDamageMaxPercent` | variación aleatoria del daño |
| `statStageLimit`, `burnAttackMultiplier` | límite de las mejoras, penalización de la quemadura |
| `paralysisFullParalysisPercent`, `thawPercent`, `sleepMinTurns`, `sleepMaxTurns` | parálisis, congelación, sueño |
| `burnDamageDenominator`, `poisonDamageDenominator`, `badPoisonDamageDenominator`, `trapDamageDenominator` | daño al final del turno: PS máximos divididos por el número |
| `confusionMinTurns`, `confusionMaxTurns`, `confusionSelfHitPercent`, `confusionSelfHitPower` | confusión |
| `infatuationImmobilizePercent` | atracción |
| `catchSleepFreezeBonus`, `catchOtherStatusBonus` | captura: bonus de los estados |
| `catchShakes`, `catchGuaranteedAbove`, `catchShakeNumerator`, `catchShakeDenominator`, `catchRollRange` | fórmula de la captura: sacudidas necesarias, valor a partir del cual es segura y constantes de la probabilidad de cada sacudida |
| `escapeSpeedFactor`, `escapeAttemptBonus`, `escapeRollRange` | fórmula de la huida |
| `experienceDivisor`, `trainerExperiencePercent` | experiencia: `baseExp·nivel/divisor`, y por ciento contra un entrenador (150 = ×1,5) |
| `customStatuses` | ids de estados nuevos, cuyo comportamiento escribes en código ([explicación](06-battles.md#los-estados-alterados)) |
| `aiSwitchThreatMultiplier`, `aiSwitchChancePercent`, `aiHealBelowPercent` | comportamiento de `smart` |
| `activePerSide`, `spreadDamageMultiplier` | combates dobles |
| `struggleMove` | el movimiento usado cuando se acaban los PP |
| `weathers` | por id: `turns`, `damageMultipliers`, `residualDenominator`, `immuneTypes` |
| `terrains` | por id: `turns`, `damageMultipliers`, `healDenominator`, `blockedStatuses` |
| `groundedExceptType` | el tipo que no toca el suelo e ignora los campos |
| `statusImmunities` | qué tipos no reciben cada estado |

## Idiomas

```json
{
  "name": "Español",
  "texts": {
    "move": { "ember": "Ascuas" }
  }
}
```

El anidamiento se convierte en la clave `move.ember`; los marcadores se escriben `{nombre}`. Para un idioma nuevo añade `locales/<código>.json`. El inglés es el idioma de reserva.

## Lista de control

| Añades... | Acuérdate de... |
|---|---|
| una especie | `species.<id>`, `species_description.<id>` y un `egg_group.<id>` por cada grupo huevo nuevo |
| un movimiento | `move.<id>` |
| una habilidad | nombre, descripción, y asignarla a una especie |
| un objeto | `item.<id>` |
| un entrenador | nombre, clase, frases, y ponerlo en un mapa |
| un mapa o un edificio | nombre, y conectarlo con una salida |

Si algo es incoherente (un movimiento que no existe, una puerta fuera del edificio), el arranque falla indicando archivo y problema.

Ejemplo: `data_repository_example`.

Siguiente: [10. El mundo](10-world.md)
