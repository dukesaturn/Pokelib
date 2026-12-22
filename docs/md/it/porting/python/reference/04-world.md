# 4. Mondo

[← Reference](00-index.md)

Capitoli della guida: [Il mondo](../guide/10-world.md), [Il ciclo di gioco](../guide/12-game-loop.md).

**In questa pagina**

| Voce | A cosa serve |
|---|---|
| [ExplorationService: `exploration`](#explorationservice-exploration) | Un tasto premuto, una chiamata |
| [WorldService: `world`](#worldservice-world) | Posizione, caselle, edifici e Volo |
| [EncounterService: `encounters`](#encounterservice-encounters) | Pokémon selvatici, pesca e repellenti |
| [InteractionService: `interactions`](#interactionservice-interactions) | Parlare e raccogliere |
| [ClockService: `clock`](#clockservice-clock) | L'ora di gioco |
| [TimeOfDayService: `time_of_day`](#timeofdayservice-time_of_day) | Le fasce orarie |

## ExplorationService: `exploration`

È il servizio di alto livello: un tasto premuto, una chiamata.

### Metodi

| Metodo | Fa |
|---|---|
| `step(state, direzione)` | porte, movimento, eventi, allenatori, incontri |
| `confirm(state)` | il tasto azione: porte, dialoghi, oggetti, eventi |
| `view(player)` | una `WorldView` da disegnare |
| `fly_to(player, mappa)` | Volo, con i suoi eventi |
| `wild_battle(player, selvatici)` | il `BattleSetup` pronto |
| `finish_wild(player, esito, nemici)` | esegue `wild_victory`, `caught` o `fled` |

### Esempio

```python
result = game.exploration.step(state, pokelib.Direction.UP)
if result.outcome == pokelib.StepOutcome.NEEDS_MOVE:
    print(f"Serve {result.required_move}")
if result.wild_encounter:
    session = game.battle_sessions.wild(player, result.wild)
if result.trainer_id:
    session = game.battle_sessions.trainer(player, result.trainer_id)
view = game.exploration.view(player)
```

### Cosa puoi farci

Tutto il ciclo di un'avventura, in 2D o 3D.

### Sostituire

Se l'ordine delle regole non ti va, scrivi il tuo ciclo usando `world`, `events`, `trainer_encounters` ed `encounters`. Sappi che così `map_enter`, `talk`, `step_taken` e simili non partono da soli: li esegui tu con `events.run`.

### Usato dalla libreria da

Nessuno. Un involucro basta.

## WorldService: `world`

È il livello basso: posizione e caselle, senza eventi.

### Metodi

| Metodo | Fa |
|---|---|
| `current_map`, `current_building`, `tile_at` | dove sei |
| `check(player, direzione)` | cosa succederebbe |
| `move(player, direzione)` | si muove |
| `can_destroy`, `destroy` | Taglio, Spaccaroccia |
| `fly_destinations`, `can_fly`, `fly_to` | Volo |
| `can_enter`, `enter`, `can_leave`, `leave` | edifici |
| `mark_visited(player, mappa)` | segna la mappa visitata (utile al Volo): lo fa l'evento `map_enter` |
| `turn(player, direzione)` | gira il giocatore: lo fanno `building_enter`, `building_exit` e `fly_to` |
| `location_exists(player)`, `move_to_start(player)` | la mappa salvata esiste ancora? e rimettilo all'inizio: li usa `game_loaded` |

`MoveCheck` dice `Moved`, `Warped`, `Blocked` o `NeedsMove`. Durante una scena tutto è bloccato.

### Esempio

```python
if game.world.can_destroy(player):
    game.world.destroy(player)
if game.world.check(player, pokelib.Direction.LEFT).allowed:
    game.world.move(player, pokelib.Direction.LEFT)
```

### Cosa puoi farci

Minimappa, percorsi automatici, cursore che mostra dove si può andare.

### Sostituire

No. Caselle, mappe e punti di Volo stanno nei JSON.

### Usato dalla libreria da

Eventi, interazioni, esplorazione, incontri, negozi, Centro, allenatori.

## EncounterService: `encounters`

### Metodi

| Metodo | Fa |
|---|---|
| `table(mappa, tipo, ora)` | chi si può incontrare, con pesi |
| `roll(mappa, tipo, ora)` | ne estrae uno |
| `on_step(state)` | il tiro a ogni passo: casella, abilità, repellente |
| `can_fish`, `fish` | pesca |
| `use_repel(player, strumento)` | repellente |

### Esempio

```python
for entry in game.encounters.table("route_1", "grass", 12):
    print(f"{entry.species_id} {entry.weight}")
if game.encounters.can_fish(player, "old_rod"):
    hooked = game.encounters.fish(state, "old_rod")
```

### Cosa puoi farci

Pagina habitat del Pokédex, erba che fruscia, incontri forzati.

### Sostituire

No. Chi appare e dove si decide in `encounters` nei JSON delle specie. La probabilità nelle caselle di `config/world.json`.

### Usato dalla libreria da

Esplorazione.

## InteractionService: `interactions`

`interact(player, direzione)` guarda la casella davanti: parla, raccoglie o trova un evento. Imposta i flag e, per un oggetto da terra, fa partire l'evento `item_found`, che lo mette nello zaino o, se è pieno, nel PC (`pokelib.InteractionKind.PICKUP_TO_PC`). Se non c'entra da nessuna parte (`PickupBagFull`) resta sulla mappa. Restituisce l'id dell'evento ma **non lo esegue**: lo fa `exploration.confirm`.

### Esempio

```python
found = game.interactions.interact(player)
if found.kind == pokelib.InteractionKind.TALK:
    print(game.localization.text(found.text_key))
```

### Sostituire

No. Persone e oggetti stanno nei JSON delle mappe.

### Usato dalla libreria da

Esplorazione.

## ClockService: `clock`

### Metodi

| Metodo | Fa |
|---|---|
| `day`, `hour`, `minute`, `period` | leggono l'ora di gioco |
| `advance(state, secondiReali)` | passa il tempo, conta il tempo di gioco |
| `skip_minutes(state, minuti)` | salta avanti |
| `set_time(state, ora, minuto)` | imposta l'ora |

Esegue `time_of_day_changed`. L'orologio avanza solo se lo chiami tu.

### Esempio

```python
game.clock.advance(state, 1)
game.clock.set_time(state, 22)
print(game.clock.period(state).id)
```

### Cosa puoi farci

Luce del giorno, dormire, eventi notturni.

### Sostituire

Velocità e ora iniziale in `config/world.json`. Puoi usare l'ora del computer chiamando `set_time`.

### Usato dalla libreria da

Incontri, esplorazione.

## TimeOfDayService: `time_of_day`

`periods`, `period_at(ora)`, `matches(idPeriodi, ora)`.

### Esempio

```python
now = game.time_of_day.period_at(21)
print(now.id)
```

### Sostituire

Le fasce stanno in `config/world.json`.

### Usato dalla libreria da

Orologio, incontri.
