# 10. Il mondo

[English version](../../../../en/porting/python/guide/10-world.md) · [Indice](../00-index.md)

Una mappa è una **griglia**: ogni casella è un passo. Il giocatore sta su una casella, guarda in una direzione (`Up`, `Down`, `Left`, `Right`) e si muove di uno. La libreria decide cosa può fare; tu disegni.

`x` cresce verso destra, `y` verso il basso, da `(0, 0)` in alto a sinistra.

## In breve

| Voglio... | Uso |
|---|---|
| un passo completo | `exploration.step(state, pokelib.Direction.UP)` |
| solo muovere | `world.move(player, pokelib.Direction.UP)` |
| un incontro | `encounters.on_step(state)` |
| pescare | `encounters.fish(state, "old_rod")` |
| far passare il tempo | `clock.advance(state, 1)` |
| dopo una sconfitta | `defeat.resolve(player, esito)` |

- **Eventi che partono:** `step_taken`, `map_enter`, `map_exit`, `building_enter`, `building_exit`, `fly_to`, `time_of_day_changed`, `defeat`
- **Puoi cambiare:** mappe e tile nei dati; cosa succede a ogni passo con gli [eventi](02-events.md)
- **Tutti i dettagli:** [mondo](../reference/04-world.md)

## Camminare

```python
world = game.world
step = world.move(player, pokelib.Direction.RIGHT)

if step.outcome == pokelib.MoveOutcome.MOVED:
    ...    # un passo avanti
elif step.outcome == pokelib.MoveOutcome.WARPED:
    ...    # uscita: ora sei in un'altra mappa
elif step.outcome == pokelib.MoveOutcome.BLOCKED:
    ...    # muro: suono di botta
elif step.outcome == pokelib.MoveOutcome.NEEDS_MOVE:
    ...    # passo.requiredMove, per esempio "surf"
```

Il giocatore si gira anche se il passo è bloccato. `check` risponde senza muovere.

> Se vuoi che porte, selvatici, eventi e allenatori scattino da soli, usa [`exploration.step`](12-game-loop.md).

## Disegnare la mappa

```python
map = game.world.current_map(player)

for y in range(map.height):
    for x in range(map.width):
        # tile.id sceglie la grafica
        tile = game.world.tile_at(player, pokelib.Position(x=x, y=y))
```

`tile_at` tiene già conto dei cespugli che il giocatore ha tagliato.

## I tile

I tipi di tile sono in `config/world.json`; aggiungine quanti vuoi.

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
| `walkable` | ci cammini |
| `blocked` | non passi |
| `water` | passi se un Pokémon in forze conosce la mossa richiesta |
| `air` | come sopra, per le voragini |
| `breakable` | blocca finché non lo distruggi |

```python
if game.world.can_destroy(player):
    game.world.destroy(player)  # il tile davanti
```

La modifica vale per quella partita ed è salvata.

## Scrivere una mappa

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

Ogni carattere di `rows` è il `symbol` di un tile. Il frammento mostra la forma: nelle mappe vere gli edifici devono starci dentro. La mappa e la casella di partenza sono `startMap`, `startX`, `startY` in `world.json`.

Un'**uscita** porta dal bordo di una mappa a una casella di un'altra: mettine una per direzione.

## Edifici e interni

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

L'edificio occupa un rettangolo; si entra solo dalla porta. L'interno è una mappa normale. `facade` (facoltativa) è un disegno a tile dell'esterno, solo per il tuo renderer.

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

Senza `interior` il giocatore resta sulla porta e il tuo gioco decide cosa mostrare.

## Selvatici

Ogni specie dice [dove vive](09-your-content.md#specie). Il resto è automatico:

```python
game.world.move(player, pokelib.Direction.RIGHT)

wild_pokemon = game.encounters.on_step(state)

if wild_pokemon:
    setup = pokelib.BattleSetup.against_wild(player, wild_pokemon)

    game.battle_engine.run(setup, controller, observer)
```

- `on_step` tira la probabilità del tile: fuori dall'erba e dall'acqua non succede nulla.
- `roll("route_1", "grass", ora)` trova sempre qualcosa: per cespugli che si muovono o incontri di storia.
- `table("route_1", "grass", ora)` elenca chi c'è: per la pagina «dove si trova» del Pokédex.

### Gruppi

Perché a volte spuntino due o tre selvatici insieme, in `world.json`:

```json
"encounterGroups": {
  "grass": [
    { "size": 1, "weight": 9 },
    { "size": 2, "weight": 1 }
  ]
}
```

I gruppi li compone [`exploration.step`](12-game-loop.md).

## Pesca e repellenti

```python
encounters = game.encounters

encounters.use_repel(player, "repel")    # niente Pokémon più deboli del tuo primo

if encounters.can_fish(player, "old_rod"):    # hai la canna e guardi l'acqua
    fish = encounters.fish(state, "old_rod")

    if fish:
        ...    # ha abboccato
```

Per la canna, le specie usano come `kind` il nome indicato dalla canna (`fishing_old`).

## Volo

Il giocatore ricorda le mappe visitate. Le destinazioni sono i `flyPoints` di `world.json`:

```json
"flyPoints": [
  { "map": "marlow", "x": 20, "y": 12 }
]
```

```python
if game.world.can_fly(player):
    for destination in game.world.fly_destinations(player):
        ...    # la mappa del volo
```

Poi `fly_to(player, meta)`. Serve un Pokémon che conosca `fly`, e bisogna essere all'aperto.

## Il tempo

La libreria non legge l'orologio del computer: il tempo lo fai avanzare tu.

```python
game.clock.advance(state, 1)  # è passato un secondo vero
game.clock.hour(state)
game.clock.period(state).id  # "dawn", "day", "evening", "night"
game.clock.skip_minutes(state, 8 * 60)  # il giocatore dorme
game.clock.set_time(state, 22, 30)
```

In `world.json`:

```json
"clock": { "startHour": 8, "gameSecondsPerSecond": 60 },
"timeOfDay": [
  { "id": "day", "from": 6, "to": 20 },
  { "id": "night", "from": 20, "to": 6 }
]
```

Con 60, un secondo vero è un minuto di gioco. Le fasce devono coprire le 24 ore senza buchi. Se preferisci l'ora vera, passala tu alle funzioni che chiedono `ora` e usa `time_of_day.period_at(ora)`.

## Sconfitta

```python
outcome = game.battle_engine.run(
    pokelib.BattleSetup.against_wild(player, wild_pokemon),
    controller,
)

sconfitta = game.defeat.resolve(player, outcome)

if sconfitta:
    # sconfitta.moneyLost, sconfitta.atLastCenter: mostra il tuo messaggio
    ...
```

Toglie soldi, cura la squadra e riporta il giocatore indietro. La regola è in `world.json`:

```json
"defeat": {
  "moneyLossPercent": 50,
  "moneyLossMax": 5000,
  "returnTo": "lastCenter"
}
```

`returnTo`: `lastCenter`, `start`, oppure `building` (con `"building": "<id>"`). Per regole del tutto diverse, [sostituisci l'evento `defeat`](12-game-loop.md#cambiare-le-regole-standard).

Esempi: `world_service_example`, `encounter_service_example`, `encounter_modifiers_example`, `clock_example`, `time_of_day_example`, `defeat_example`.

Avanti: [11. Persone, posti e storia](11-places-and-people.md)
