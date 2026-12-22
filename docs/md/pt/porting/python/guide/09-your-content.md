# 9. O seu conteúdo

[Italiano](../../../../it/porting/python/guide/09-your-content.md) · [English](../../../../en/porting/python/guide/09-your-content.md) · [Français](../../../../fr/porting/python/guide/09-your-content.md) · [Español](../../../../es/porting/python/guide/09-your-content.md) · [Deutsch](../../../../de/porting/python/guide/09-your-content.md) · [日本語](../../../../ja/porting/python/guide/09-your-content.md) · [简体中文](../../../../zh/porting/python/guide/09-your-content.md)

Espécies, golpes, mapas, missões: são todos arquivos JSON (só os [eventos](11-places-and-people.md#eventos) são código). **Um jogo novo é em grande parte uma pasta `data/` nova.** Se você prefere formulários a texto, use o [editor](13-data-editor.md).

> **O que há nos dados padrão.** A pasta `data/` é a base de partida: as 151 espécies, todos os golpes (293), as habilidades, os itens, os tipos, as naturezas, as curvas e as regras. **Não há nenhum conteúdo de jogo**: nada de missões, treinadores, lojas, prédios, encontros nem iniciais, e um único mapa vazio `start` (o carregamento exige um mapa de partida). Mapas, cidades, lojas e iniciais você cria, à mão ou com o editor. Os exemplos deste guia que mencionam `route_1`, Flint, a Liga ou `marlow` vêm do mundo de teste em `tests/data/` (usado também pelos exemplos executáveis).

## Em resumo

| Quero... | Uso |
|---|---|
| usar os seus dados | `create_game_context(data_override_directory="meu_jogo/data")` |
| ler uma espécie | `data.species("pikachu")` |
| buscar sem erros | `data.find_move("ember")` |

- **Eventos que disparam:** nenhum
- **Você pode mudar:** tudo o que está em `data/`
- **Todos os detalhes:** [`data`](../reference/01-context-data.md), [dados de jogo](../reference/06-models.md)

## Como começar

1. Copie `data/` para `meu_jogo/data/`.
2. Diga à biblioteca para usá-la:

```python
game = pokelib.create_game_context(data_override_directory="meu_jogo/data")
```

Os dados de exemplo estão embutidos na biblioteca; a sua pasta os **sobrescreve arquivo por arquivo**. Basta manter o que você altera ou acrescenta.

```
data/
  config/     regras gerais, tipos, mundo, novo jogo
  species/    abilities/   moves/   items/
  trainers/   shops/       maps/    buildings/
  quests/     locales/
```

Os ids são em minúsculas com sublinhados (`thunder_stone`). As estatísticas se chamam `hp`, `attack`, `defense`, `spAttack`, `spDefense`, `speed`.

## Ler os dados a partir do jogo

```python
dados = game.data
for especie in dados.all_species():
    ...  # a sua tela da Pokédex
golpe = dados.move("ember")  # DataError se não existir
# ou pergunte antes
s = dados.find_species("mew")
if s:
    s
```

Funciona da mesma forma para itens, habilidades, treinadores, mapas, prédios, lojas, missões, naturezas e tipos.

## Espécies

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

- Um ou dois tipos. `"genderless": true` no lugar de `malePercent` para quem não tem sexo.
- Opcionais: `hiddenAbilities`, `heightDm`, `weightHg`, `eggGroups` (sem ele, nada de ovos), `hatchSteps`.
- `encounters` diz [onde se encontra](10-world.md#selvagens); sem `timeOfDay`, vale sempre.
- `learnset` são os golpes que se aprendem **subindo de nível**.
- `machines` são os golpes que se aprendem com uma **TM ou HM**: a lista dos ids dos golpes. Opcional: sem ela, a espécie não pode aprender nenhum golpe por máquina. Cada golpe precisa existir, precisa haver pelo menos uma TM ou HM que o ensine, e não pode haver repetições. Uma TM não pode ser usada em um Pokémon cuja espécie não a liste (`item_service.can_use` responde `false`).
- As duas listas são separadas de propósito: um golpe pode ser aprendido por TM sem aparecer no `learnset`, e vice-versa. Para perguntar a um Pokémon se ele pode aprender um golpe por máquina, use `pokemon.can_learn_by_machine("thunderbolt")`.

Uma evolução tem um único gatilho:

| Gatilho | JSON |
|---|---|
| nível | `"level": 16` |
| item | `"item": "fire_stone"` |
| afeto | `"friendship": 220`, com `"period": "night"` opcional |
| troca | `"trade": true`, com `"heldItem"` opcional |

### Formas em batalha

```json
"battleForms": [
  {
    "species": "castform_sunny",
    "trigger": "weather",
    "weather": "sun"
  }
]
```

`trigger` pode ser `weather`, `heldItem` (com `item`, como uma megaevolução) ou `hpBelow` (com `percent`). A forma é uma espécie à parte com `"formOf": "castform"` e o mesmo número da Pokédex. No fim da batalha ela desaparece.

## Golpes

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

`category` é `physical`, `special` ou `status`. `accuracy` 0 quer dizer que nunca erra. `target` é `selected` (normal), `self`, `allOpponents` ou `allOthers`. `"hm": true` o torna um golpe de HM. `"typeless": true` ignora os tipos.

Um golpe novo se constrói **combinando efeitos**:

| Efeito | Campos | O que faz |
|---|---|---|
| `inflictStatus` | `status`, `chance`, `target` | dá um status |
| `statStage` | `stat`, `stages`, `chance`, `target` | aumenta ou reduz uma estatística |
| `inflictConfusion` | `chance`, `target` | confunde |
| `infatuate` | `chance` | apaixona |
| `flinch` | `chance` | faz hesitar |
| `multiHit` | `min`, `max` | acerta várias vezes |
| `criticalStage` | `stage` | mais acertos críticos |
| `fixedDamage` | `amount` ou `level: true` | dano fixo |
| `ohko` | | nocaute em um golpe |
| `drain` | `percent` | recupera parte do dano |
| `recoil` | `percent` | recuo sobre o dano |
| `recoilMaxHp` | `percent` | recuo sobre os HP máximos |
| `heal` | `percent` | cura a si mesmo |
| `protect` | | se protege (com `priority` 4, `target` `self`) |
| `screen` | `category`, `turns`, `multiplier` | Reflect, Light Screen |
| `charge` | `skipWeather` | um turno de carga |
| `trap` | `minTurns`, `maxTurns` | prende |
| `switchOut` | | depois do golpe, troca de Pokémon |
| `setWeather` | `weather` | muda o clima |
| `setTerrain` | `terrain` | muda o terreno |
| `transform` | | vira uma cópia do alvo |
| `copyMove` | `pp` | aprende na hora o último golpe do alvo |
| `callMove` | `source`: `target` ou `anyone` | repete o último golpe usado |

`target` dentro de um efeito é `target` ou `self`. `chance` omitida vale 100.

Um comportamento que ainda não existe exige um novo handler na biblioteca C++ (`src/impl/battle/MoveEffects.cpp`); o módulo Python não pode adicionar efeitos de golpe. Depois, qualquer golpe pode usá-lo pelo JSON.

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

| Efeito | Campos | Exemplo |
|---|---|---|
| `typeImmunity` | `moveType` | Levitate |
| `lowHpBoost` | `moveType`, `hpBelowPercent`, `multiplier` | Blaze |
| `contactStatus` | `status`, `chance` | Static |
| `statusImmunity` | `statuses` | Immunity |
| `entryStatStage` | `stat`, `stages` | Intimidate |
| `reflectStatus` | | Synchronize |
| `encounterRate` | `percent` | Stench (50), Illuminate (200) |

`effects` pode ser vazio. São necessários `ability.<id>` e `ability_description.<id>` em cada idioma.

## Itens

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

`category`: `medicine`, `ball`, `machine`, `hiddenMachine`, `evolution`, `battle`, `berry`, `key`, `misc`. `price` 0 = não se vende. `maxStack` opcional.

Efeitos: `healHp` (`amount` ou `full: true`), `cureStatus` (`status`, ou nada para todos), `revive` (`percent`), `restorePp` (`amount`, `allMoves`), `gainLevels` (`levels`), `addEv` (`stat`, `amount`, `limit`), `raisePp` (`percent`, `maxUps`), `evolve`, `teachMove` (`move`), `catch` (`multiplier` ou `guaranteed`).

Vara e repelente são itens com uma chave a mais:

```json
"rod": { "encounter": "fishing_old", "biteChance": 60 }
"repel": { "steps": 100 }
```

Um item **segurado** tem um objeto `held`:

| `held` | O que faz |
|---|---|
| `{ "trigger": "hpBelow", "percent": 50, "consume": true }` | usa os seus `effects` quando os HP caem |
| `{ "trigger": "status", "consume": true }` | usa os seus `effects` quando chega um status |
| `{ "trigger": "hpBelow", "percent": 25, "consume": true, "stageBoost": { "stat": "attack", "stages": 1 } }` | aumenta uma estatística |
| `{ "trigger": "endOfTurn", "healPercent": 6 }` | cura no fim do turno |
| `{ "boost": { "type": "fire", "multiplier": 1.2 } }` | fortalece um tipo |
| `{ "categoryBoost": { "category": "physical", "multiplier": 1.5 } }` | fortalece os golpes físicos ou especiais |
| `{ "damageMultiplier": 1.3, "recoilPercent": 10 }` | mais dano, mas com recuo |
| `{ "contactDamagePercent": 17 }` | fere quem o toca |
| `{ "surviveAtFull": true }` | resiste a um golpe com HP cheios |
| `{ "shareExperience": 50 }` | experiência mesmo sem lutar |

## Treinadores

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
      "nickname": "Asa"
    }
  ],
  "bag": { "potion": 2 },
  "dialogue": {
    "intro": "trainer.dialogue.rival_blue.intro"
  }
}
```

Cada membro da equipe aceita `species`, `level`, `nature`, `ivs`, `nickname`, `moves`, `ability`, `gender`, `heldItem`. `activePerSide: 2` torna a batalha dele em dupla. Um líder de ginásio ou o campeão também tem `"obedienceLevel": 20`: o nível até o qual os Pokémon obedecem quando o jogador obtém a insígnia dele (de 1 a `maxLevel`).

## Mapas, prédios, lojas, missões

São explicados onde são usados: [mapas e prédios](10-world.md), [lojas](11-places-and-people.md#lojas), [missões](11-places-and-people.md#missões), [novo jogo](12-game-loop.md#o-novo-jogo).

## A pasta config

| Arquivo | Contém |
|---|---|
| `types.json` | os tipos e as eficácias: `"fire": { "grass": 2, "water": 0.5 }`; o que falta vale 1, 0 é imunidade |
| `natures.json` | `{ "id": "adamant", "increase": "attack", "decrease": "spAttack" }` |
| `growth_rates.json` | a experiência total exigida para cada nível |
| `game.json` | equipe, golpes, boxes, pilhas, IV, EV, afeto inicial, `maxLevel`, `shinyOdds`, ovos |
| `battle.json` | dano, críticos, status, captura, IA, batalhas em dupla, clima, terrenos, imunidade a status |
| `world.json` | tiles, horas do dia, flags, pontos de voo, derrota, relógio, preço de venda |
| `newgame.json` | com o que o jogador começa |

`shinyOdds` é 0 por padrão (nada de shinies): coloque 4096 para tê-los.

### game.json

Todos são opcionais.

| Campo | Base | O que ajusta |
|---|---|---|
| `maxPartySize`, `maxMoves` | 6, 4 | equipe e golpes por Pokémon |
| `maxItemStack` | 99 | quantos itens iguais na mochila |
| `pcBoxCount`, `pcBoxSize` | 8, 30 | boxes do PC |
| `maxLevel` | 100 | nível máximo |
| `maxIv`, `maxEvPerStat`, `maxEvTotal` | 31, 252, 510 | IVs e EVs |
| `natureIncreasePercent`, `natureDecreasePercent` | 110, 90 | peso da natureza |
| `baseFriendship` | 70 | afeto inicial |
| `shinyOdds` | 0 | um shiny a cada N |
| `defaultHatchSteps` | 1280 | passos para um ovo, se a espécie não disser |
| `eggCheckSteps` | 256 | a cada quantos passos a creche tenta gerar um ovo |
| `eggSameSpeciesPercent`, `eggDifferentSpeciesPercent` | 70, 50 | probabilidade do ovo |
| `eggInheritedIvs` | 3 | IVs herdados dos pais |
| `friendshipOnLevelUp` | `[{below:100,gain:5},{below:200,gain:4}]` | afeto ganho ao subir de nível: vale a primeira faixa cujo `below` esteja acima do afeto atual |
| `friendshipOnLevelUpOtherwise` | 3 | afeto ganho se nenhuma faixa valer |
| `friendshipOnFaint`, `friendshipOnHatch` | -1, 120 | afeto quando é nocauteado; afeto mínimo de um Pokémon recém-chocado |
| `hallOfFameMoney`, `hallOfFameBadge` | 20000, `champion` | prêmio e insígnia do Hall da Fama |
| `dayCareCapacity` | 2 | quantos Pokémon a creche guarda |
| `baseObedienceLevel` | 10 | nível de obediência no início da partida |
| `statBaseMultiplier`, `statEvDivisor`, `statLevelDivisor` | 2, 4, 100 | fórmula das estatísticas: `(multiplicador·base + IV + EV/divisor)·nível/divisor de nível` |
| `hpLevelBonus`, `statFlatBonus` | 10, 5 | bônus dos HP (mais o nível) e das outras estatísticas |

### battle.json

| Campos | O que ajustam |
|---|---|
| `stabMultiplier`, `criticalMultiplier`, `criticalStageDenominators` | bônus de tipo e acertos críticos |
| `randomDamageMinPercent`, `randomDamageMaxPercent` | variação aleatória do dano |
| `statStageLimit`, `burnAttackMultiplier` | limite dos aumentos, penalidade da queimadura |
| `paralysisFullParalysisPercent`, `thawPercent`, `sleepMinTurns`, `sleepMaxTurns` | paralisia, congelamento, sono |
| `burnDamageDenominator`, `poisonDamageDenominator`, `badPoisonDamageDenominator`, `trapDamageDenominator` | dano no fim do turno: HP máximos divididos pelo número |
| `confusionMinTurns`, `confusionMaxTurns`, `confusionSelfHitPercent`, `confusionSelfHitPower` | confusão |
| `infatuationImmobilizePercent` | atração |
| `catchSleepFreezeBonus`, `catchOtherStatusBonus` | captura: bônus dos status |
| `catchShakes`, `catchGuaranteedAbove`, `catchShakeNumerator`, `catchShakeDenominator`, `catchRollRange` | fórmula da captura: balanços necessários, valor acima do qual é garantida e constantes da probabilidade de cada balanço |
| `escapeSpeedFactor`, `escapeAttemptBonus`, `escapeRollRange` | fórmula da fuga |
| `experienceDivisor`, `trainerExperiencePercent` | experiência: `baseExp·nível/divisor`, e porcentagem contra um treinador (150 = ×1,5) |
| `customStatuses` | ids de status novos, cujo comportamento você escreve em código ([explicação](06-battles.md#os-status)) |
| `aiSwitchThreatMultiplier`, `aiSwitchChancePercent`, `aiHealBelowPercent` | comportamento do `smart` |
| `activePerSide`, `spreadDamageMultiplier` | batalhas em dupla |
| `struggleMove` | o golpe usado quando os PP acabam |
| `weathers` | por id: `turns`, `damageMultipliers`, `residualDenominator`, `immuneTypes` |
| `terrains` | por id: `turns`, `damageMultipliers`, `healDenominator`, `blockedStatuses` |
| `groundedExceptType` | o tipo que não toca o chão e ignora os terrenos |
| `statusImmunities` | quais tipos não recebem cada status |

## Idiomas

```json
{
  "name": "Italiano",
  "texts": {
    "move": { "ember": "Braciere" }
  }
}
```

O aninhamento vira a chave `move.ember`; os marcadores se escrevem `{nome}`. Para um idioma novo, acrescente `locales/<código>.json`. O inglês é o idioma de reserva.

## Lista de verificação

| Ao adicionar... | Lembre-se de... |
|---|---|
| uma espécie | `species.<id>`, `species_description.<id>` e um `egg_group.<id>` para cada grupo de ovo novo |
| um golpe | `move.<id>` |
| uma habilidade | nome, descrição, e atribuí-la a uma espécie |
| um item | `item.<id>` |
| um treinador | nome, classe, falas, e colocá-lo em um mapa |
| um mapa ou um prédio | nome, e conectá-lo com uma saída |

Se algo estiver inconsistente (um golpe que não existe, uma porta fora do prédio), a inicialização falha indicando o arquivo e o problema.

Exemplo: `data_repository_example`.

A seguir: [10. O mundo](10-world.md)
