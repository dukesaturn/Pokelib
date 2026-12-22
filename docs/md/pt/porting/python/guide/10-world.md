# 10. O mundo

[Italiano](../../../../it/porting/python/guide/10-world.md) · [English](../../../../en/porting/python/guide/10-world.md) · [Français](../../../../fr/porting/python/guide/10-world.md) · [Español](../../../../es/porting/python/guide/10-world.md) · [Deutsch](../../../../de/porting/python/guide/10-world.md) · [日本語](../../../../ja/porting/python/guide/10-world.md) · [简体中文](../../../../zh/porting/python/guide/10-world.md)

Um mapa é uma **grade**: cada casa é um passo. O jogador está em uma casa, olha em uma direção (`Up`, `Down`, `Left`, `Right`) e se move uma casa. A biblioteca decide o que ele pode fazer; você desenha.

`x` cresce para a direita, `y` para baixo, a partir de `(0, 0)` no canto superior esquerdo.

## Em resumo

| Quero... | Uso |
|---|---|
| um passo completo | `exploration.step(state, pokelib.Direction.UP)` |
| só mover | `world.move(player, pokelib.Direction.UP)` |
| um encontro | `encounters.on_step(state)` |
| pescar | `encounters.fish(state, "old_rod")` |
| fazer o tempo passar | `clock.advance(state, 1)` |
| depois de uma derrota | `defeat.resolve(player, resultado)` |

- **Eventos que disparam:** `step_taken`, `map_enter`, `map_exit`, `building_enter`, `building_exit`, `fly_to`, `time_of_day_changed`, `defeat`
- **Você pode mudar:** mapas e tiles nos dados; o que acontece a cada passo com os [eventos](02-events.md)
- **Todos os detalhes:** [mundo](../reference/04-world.md)

## Andar

```python
world = game.world
step = world.move(player, pokelib.Direction.RIGHT)

if step.outcome == pokelib.MoveOutcome.MOVED:
    ...    # um passo adiante
elif step.outcome == pokelib.MoveOutcome.WARPED:
    ...    # saída: agora você está em outro mapa
elif step.outcome == pokelib.MoveOutcome.BLOCKED:
    ...    # parede: som de batida
elif step.outcome == pokelib.MoveOutcome.NEEDS_MOVE:
    ...    # passo.requiredMove, por exemplo "surf"
```

O jogador se vira mesmo que o passo esteja bloqueado. `check` responde sem mover.

> Se você quer que portas, selvagens, eventos e treinadores disparem sozinhos, use [`exploration.step`](12-game-loop.md).

## Desenhar o mapa

```python
map = game.world.current_map(player)

for y in range(map.height):
    for x in range(map.width):
        # tile.id escolhe o gráfico
        tile = game.world.tile_at(player, pokelib.Position(x=x, y=y))
```

`tile_at` já leva em conta os arbustos que o jogador cortou.

## Os tiles

Os tipos de tile estão em `config/world.json`; acrescente quantos quiser.

```json
{ "id": "ground", "symbol": ".", "kind": "walkable" },
{
  "id": "grass",
  "symbol": ",",
  "kind": "walkable",
  "encounter": "grass",
  "encounterChance": 15
},
{
  "id": "water",
  "symbol": "~",
  "kind": "water",
  "requiresMove": "surf"
},
{
  "id": "bush",
  "symbol": "b",
  "kind": "breakable",
  "breakWith": "cut",
  "becomes": "ground"
}
```

| `kind` | Comportamento |
|---|---|
| `walkable` | você anda sobre ele |
| `blocked` | você não passa |
| `water` | você passa se um Pokémon em condições conhecer o golpe exigido |
| `air` | como acima, para os abismos |
| `breakable` | bloqueia até você destruí-lo |

```python
if game.world.can_destroy(player):
    game.world.destroy(player)  # o tile à frente
```

A alteração vale para aquela partida e é salva.

## Escrever um mapa

```json
{
  "id": "dawnbrook",
  "nameKey": "map.name.dawnbrook",
  "width": 6,
  "height": 3,
  "rows": ["TTTTTT", "T..,,.", "TTTTTT"],
  "buildings": [
    { "building": "professor_lab", "x": 1, "y": 0 }
  ],
  "exits": [
    {
      "x": 5,
      "y": 1,
      "toMap": "route_1",
      "toX": 1,
      "toY": 8
    }
  ]
}
```

Cada caractere de `rows` é o `symbol` de um tile. O trecho mostra a forma: nos mapas reais os prédios precisam caber dentro. O mapa e a casa de partida são `startMap`, `startX`, `startY` em `world.json`.

Uma **saída** leva da borda de um mapa a uma casa de outro: coloque uma por direção.

## Prédios e interiores

```json
{
  "id": "marlow_museum",
  "nameKey": "building.name.marlow_museum",
  "kind": "museum",
  "width": 14,
  "height": 9,
  "door": { "x": 7, "y": 8 },
  "interior": {
    "map": "marlow_museum_inside",
    "x": 12,
    "y": 14
  }
}
```

O prédio ocupa um retângulo; só se entra pela porta. O interior é um mapa normal. `facade` (opcional) é um desenho em tiles do exterior, só para o seu renderer.

```python
world = game.world

if world.can_enter(player):
    world.enter(player)

casa = world.current_building(player)

if casa:
    game.localization.text(casa.name_key)

if world.can_leave(player):
    world.leave(player)
```

Sem `interior`, o jogador fica na porta e o seu jogo decide o que mostrar.

## Selvagens

Cada espécie diz [onde vive](09-your-content.md#espécies). O resto é automático:

```python
game.world.move(player, pokelib.Direction.RIGHT)

wild_pokemon = game.encounters.on_step(state)

if wild_pokemon:
    setup = pokelib.BattleSetup.against_wild(player, wild_pokemon)

    game.battle_engine.run(setup, controller, observer)
```

- `on_step` sorteia a probabilidade do tile: fora da grama e da água nada acontece.
- `roll("route_1", "grass", hora)` sempre encontra algo: para arbustos que se mexem ou encontros de história.
- `table("route_1", "grass", hora)` lista quem está lá: para a página “onde se encontra” da Pokédex.

### Grupos

Para que às vezes apareçam dois ou três selvagens juntos, em `world.json`:

```json
"encounterGroups": {
  "grass": [
    { "size": 1, "weight": 9 },
    { "size": 2, "weight": 1 }
  ]
}
```

Os grupos são montados pelo [`exploration.step`](12-game-loop.md).

## Pesca e repelentes

```python
encounters = game.encounters

encounters.use_repel(player, "repel")    # nada de Pokémon mais fracos que o seu primeiro

if encounters.can_fish(player, "old_rod"):    # você tem a vara e olha para a água
    fish = encounters.fish(state, "old_rod")

    if fish:
        ...    # ha abboccato
```

Para a vara, as espécies usam como `kind` o nome indicado pela vara (`fishing_old`).

## Voo

O jogador lembra os mapas visitados. Os destinos são os `flyPoints` de `world.json`:

```json
"flyPoints": [
  { "map": "marlow", "x": 20, "y": 12 }
]
```

```python
if game.world.can_fly(player):
    for destination in game.world.fly_destinations(player):
        ...    # o mapa de voo
```

Depois, `fly_to(player, destino)`. É preciso um Pokémon que conheça `fly`, e estar ao ar livre.

## O tempo

A biblioteca não lê o relógio do computador: é você quem faz o tempo avançar.

```python
game.clock.advance(state, 1)  # passou um segundo real
game.clock.hour(state)
game.clock.period(state).id  # "dawn", "day", "evening", "night"
game.clock.skip_minutes(state, 8 * 60)  # o jogador dorme
game.clock.set_time(state, 22, 30)
```

Em `world.json`:

```json
"clock": { "startHour": 8, "gameSecondsPerSecond": 60 },
"timeOfDay": [
  { "id": "day", "from": 6, "to": 20 },
  { "id": "night", "from": 20, "to": 6 }
]
```

Com 60, um segundo real é um minuto de jogo. As faixas precisam cobrir as 24 horas sem buracos. Se preferir a hora real, passe-a você mesmo às funções que pedem `hora` e use `time_of_day.period_at(hora)`.

## Derrota

```python
outcome = game.battle_engine.run(
    pokelib.BattleSetup.against_wild(player, wild_pokemon),
    controller,
)

derrota = game.defeat.resolve(player, outcome)

if derrota:
    # derrota.moneyLost, derrota.atLastCenter: mostre a sua mensagem
    ...
```

Tira dinheiro, cura a equipe e leva o jogador de volta. A regra está em `world.json`:

```json
"defeat": {
  "moneyLossPercent": 50,
  "moneyLossMax": 5000,
  "returnTo": "lastCenter"
}
```

`returnTo`: `lastCenter`, `start`, ou `building` (com `"building": "<id>"`). Para regras totalmente diferentes, [substitua o evento `defeat`](12-game-loop.md#mudar-as-regras-padrão).

Exemplos: `world_service_example`, `encounter_service_example`, `encounter_modifiers_example`, `clock_example`, `time_of_day_example`, `defeat_example`.

A seguir: [11. Pessoas, lugares e história](11-places-and-people.md)
