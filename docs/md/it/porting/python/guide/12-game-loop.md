# 12. Il ciclo di gioco

[English version](../../../../en/porting/python/guide/12-game-loop.md) · [Indice](../00-index.md)

Hai visto i pezzi. Ora li mettiamo insieme. Un gioco Pokémon fa sempre la stessa cosa:

```mermaid
flowchart TD
    input["Comando del giocatore"] --> tipo{"Freccia o azione?"}
    tipo -- freccia --> step["exploration.step"]
    tipo -- azione --> confirm["exploration.confirm"]
    step --> lotta{"Allenatore o selvatici?"}
    lotta -- sì --> sessione["sessione di lotta"]
    lotta -- no --> disegna["exploration.view e disegna"]
    confirm --> disegna
    sessione --> disegna
```

## In breve

| Voglio... | Uso |
|---|---|
| una freccia | `exploration.step(state, direzione)` |
| il tasto azione | `exploration.confirm(state)` |
| cosa disegnare | `exploration.view(player)` |
| iniziare | `new_game("player", "Rosso")` |

- **Eventi che partono:** quelli di mondo, lotta e posti; `new_game` all'inizio
- **Puoi cambiare:** ogni regola con gli [eventi](02-events.md)
- **Tutti i dettagli:** [`exploration`](../reference/04-world.md)

## Due chiamate per l'esplorazione

Con `exploration` non devi combinare a mano movimento, porte, eventi, allenatori e selvatici.

**Freccia premuta:**

```python
step = game.exploration.step(state, pokelib.Direction.UP)

if step.outcome == pokelib.StepOutcome.NEEDS_MOVE:
    ...    # "serve " + passo.requiredMove

if step.event:
    game.localization.text(step.event.text_key)    # evento già eseguito

if step.trainer_id:
    lotta = game.battle_sessions.trainer(state.player, step.trainer_id)
elif step.wild_encounter:
    lotta = game.battle_sessions.wild(state.player, step.wild)
```

(La sessione va conservata finché la lotta dura: nell'esempio tienila in una variabile del tuo gioco.)

`step` entra nelle case quando arrivi sulla porta, esce quando vai giù dall'ingresso, esegue gli eventi, controlla se ti hanno visto e tira gli incontri. Per gli allenatori non avvia la lotta: te lo dice e basta.

**Tasto azione:**

```python
azione = game.exploration.confirm(state)

if azione.outcome == pokelib.ConfirmOutcome.TALK:
    game.localization.text(azione.text_key)
elif azione.outcome == pokelib.ConfirmOutcome.PICKUP:
    ...    # azione.itemId, azione.quantity
elif azione.outcome == pokelib.ConfirmOutcome.PICKUP_TO_PC:
    ...    # zaino pieno: è finito nel PC
elif azione.outcome == pokelib.ConfirmOutcome.PICKUP_BAG_FULL:
    ...    # non c'entra da nessuna parte: resta a terra
elif azione.outcome == pokelib.ConfirmOutcome.EVENT:
    game.localization.text(azione.text_key)
else:
    ...    # porta, o niente
```

## Una chiamata per disegnare

```python
vista = game.exploration.view(state.player)
vista.tiles  # id dei tile, riga per riga: tiles[y * width + x]
vista.buildings  # posizione, grandezza, porta, facciata
vista.trainers  # chi e dove guarda (anche talkers e pickups)
vista.player  # dove sei
vista.can_enter  # e canLeave, canHeal: per i suggerimenti a schermo
```

Dentro un interno `vista.interior` è vero e `vista.room_kind` dice che stanza è. La vista è una fotografia: chiedila di nuovo dopo ogni cambiamento.

## La nuova partita

`game.new_game("player", nome)` esegue l'evento `new_game`, che legge `config/newgame.json`:

```json
{
  "party": [
    { "species": "charmander", "level": 5 }
  ],
  "bag": { "potion": 5, "poke_ball": 10 },
  "money": 3000,
  "flags": ["has_starter"],
  "map": "dawnbrook",
  "x": 16,
  "y": 12,
  "facing": "down"
}
```

Tutto è facoltativo. Senza `map` si parte dalla posizione iniziale del mondo.

## Un gioco intero, in piccolo

```python
import pokelib

KEYS = {
    "w": pokelib.Direction.UP,
    "s": pokelib.Direction.DOWN,
    "a": pokelib.Direction.LEFT,
    "d": pokelib.Direction.RIGHT,
}

game = pokelib.create_game_context()
state = game.new_game("player", "Rosso")
state.player.receive_pokemon(game.pokemon_factory.create("charmander", 8))
pilota = game.battle_ais.create_controller("greedy")

while (key := input("> ")) != "q":
    step = game.exploration.step(state, KEYS.get(key, pokelib.Direction.RIGHT))
    outcome = None

    if step.trainer_id:
        outcome = game.trainer_encounters.challenge(state.player, step.trainer_id, pilota)
    elif step.wild_encounter:
        setup = game.exploration.wild_battle(state.player, step.wild)
        outcome = game.battle_engine.run(setup, pilota)
        game.exploration.finish_wild(state.player, outcome, step.wild)

    if outcome is not None:
        game.defeat.resolve(state.player, outcome)

    game.clock.advance(state, 1)
    view = game.exploration.view(state.player)

    print(view.map_id, view.player.at.x, view.player.at.y)

game.save_service.save(state, "save.json")
```

Sostituisci la tastiera con il tuo input, `pilota` con i tuoi menu e la stampa con la tua grafica: la struttura resta questa.

## Cambiare le regole standard

Come inizia una partita, cosa succede quando vinci o perdi: sono [eventi](02-events.md). Sostituiscili **prima** di chiamare `new_game`.

```python
class PartenzaConEevee(pokelib.GameEvent):
    def id(self):
        return "new_game"

    def run(self, context):
        context.player.add_money(1000)
        context.player.receive_pokemon(context.game.pokemon_factory.create("eevee", 5))


game.events.replace(PartenzaConEevee())
partita = game.new_game("player", "Rosso")
```

## Il gioco di esempio

`game_template/` è un gioco 3D completo su raylib: `game_template/logic/` usa Pokélib e prepara ciò che va mostrato, `game_template/engine/` disegna soltanto. È un buon modello da copiare.

Esempi: `exploration_example`, `standard_rules_example`, `battle_session_example`.

Avanti: [13. L'editor dei dati](13-data-editor.md)
