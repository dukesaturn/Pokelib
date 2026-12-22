# 6. Lotte

[English version](../../../../en/porting/python/guide/06-battles.md) · [Indice](../00-index.md)

Il ciclo della lotta è già scritto. Tu rispondi a due domande: **cosa fa il giocatore?** e **come mostro quello che succede?**

```mermaid
sequenceDiagram
    participant G as Il tuo gioco
    participant M as Motore di lotta
    G->>M: run(setup, controller, observer)
    loop ogni turno
        M->>G: choose_action (controller)
        M->>G: on_event, on_event... (observer)
    end
    M-->>G: esito: vinta, persa, catturato, fuggito
```

## In breve

| Voglio... | Uso |
|---|---|
| lotta da terminale o test | `battle_engine.run(setup, controller, observer)` |
| lotta in un gioco a fotogrammi | `battle_sessions.wild(player, selvatici)` |
| allenatore sulla mappa | `trainer_encounters.challenge(player, id, controller, observer)` |
| un giocatore automatico | `battle_ais.create_controller("smart")` |

- **Eventi che partono:** `level_up`, `pokemon_fainted`, `move_learn_requested`; alla fine `victory`, `wild_victory`, `caught` o `fled`
- **Puoi cambiare:** controller, observer e IA con classi tue; numeri e meteo in `battle.json`
- **Tutti i dettagli:** [lotta](../reference/03-battle.md)

## La lotta più semplice

Le decisioni stanno nel **controller**, la presentazione nell'**observer**:

```python
import pokelib


class PrimaMossa(pokelib.BattleController):
    def choose_action(self, battle):
        return pokelib.BattleAction.fight(0)

    def choose_switch(self, battle):
        return battle.first_able_index(0)


class Stampa(pokelib.BattleObserver):
    def __init__(self, text):
        self.text = text

    def on_event(self, event):
        print(pokelib.describe_battle_event(event, self.text))


game = pokelib.create_game_context()
state = game.new_game("player", "Rosso")
state.player.receive_pokemon(game.pokemon_factory.create("charmander", 8))

wild = game.pokemon_factory.create("pidgey", 4)
setup = pokelib.BattleSetup.against_wild(state.player, wild)
outcome = game.battle_engine.run(setup, PrimaMossa(), Stampa(game.localization))

# se hai perso, applica le conseguenze
game.defeat.resolve(state.player, outcome)
```

Questo è il controllo più basso: `run` esegue la lotta e basta. Dopo una lotta selvatica chiama `finish_wild`, che fa scattare `wild_victory`, `caught` o `fled` (e quindi le evoluzioni):

```python
nemici = [game.pokemon_factory.create("pidgey", 4)]

risultato = game.battle_engine.run(
    pokelib.BattleSetup.against_wild(player, nemici),
    controller,
    observer,
)

game.exploration.finish_wild(player, risultato, nemici)
game.defeat.resolve(player, risultato)
```

`battle_sessions.wild` lo fa già da solo.

Contro un allenatore cambia solo la preparazione:

```python
rivale = game.trainer_factory.create_npc("rival_blue")
game.battle_engine.run(pokelib.BattleSetup.against_trainer(player, rivale), controller, observer)
```

(Per gli allenatori sulla mappa è più comodo [`challenge`](11-places-and-people.md#allenatori-sulla-mappa), che registra anche la vittoria.)

## Le azioni del giocatore

| Azione | Cosa fa | Note |
|---|---|---|
| `BattleAction.fight(casella)` | usa una mossa | serve almeno 1 PP |
| `BattleAction.switch_to(posto)` | cambia Pokémon | non se è intrappolato |
| `BattleAction.use_item(id, posto)` | usa uno strumento | su un membro della squadra |
| `BattleAction.throw_ball(id)` | lancia una Ball | solo selvatici |
| `BattleAction.run()` | fugge | solo selvatici |

Finiti tutti i PP, il Pokémon usa da solo Scontro.

Un'azione impossibile non fa perdere il turno: il motore la richiede. Dopo 8 risposte sbagliate di fila lancia `RuntimeError`, quindi controlla bene il menu.

## Cosa può leggere il controller

```python
battle.active(0)  # il tuo Pokémon in campo
battle.active(1)  # l'avversario
battle.stage(0, pokelib.StageStat.ATTACK)  # potenziamenti
battle.weather
battle.terrain
battle.turn
battle.kind  # selvatica o allenatore
battle.history.last_move()  # cosa è successo prima
```

Il lato 0 è il giocatore, il lato 1 l'avversario.

## Mostrare gli eventi

Ogni cosa che accade arriva come `BattleEvent`: una chiave più dei parametri. Per un testo pronto c'è `describe_battle_event`. Per le animazioni guardi la chiave:

```python
def animate(e):
    if e.key == "damage":
        lato = e.number("side")
        ps = e.number("hp")
        massimo = e.number("maxHp")
        # fai scendere la barra
```

Le chiavi più utili: `send_out`, `switch_out`, `move_used`, `missed`, `damage`, `critical`, `super_effective`, `fainted`, `status_inflicted`, `stat_rose`, `stat_fell`, `ball_thrown`, `ball_shakes`, `caught`, `exp_gained`, `level_up`, `wants_to_learn`, `money_gained`, `battle_won`, `battle_lost`. L'elenco completo sono le voci `battle.*` di `data/locales/it.json`.

## Lotte in un gioco a fotogrammi

`run` non ritorna finché la lotta non è finita: perfetto da terminale, scomodo se devi disegnare 60 volte al secondo. Usa una **sessione**: la lotta gira per conto suo e tu la interroghi a ogni fotogramma.

```python
# oppure wild(player, selvatici)
sessione = game.battle_sessions.trainer(player, "youngster_joey")

# dentro il tuo ciclo di disegno:
novita = sessione.poll()

if isinstance(novita, pokelib.BattleStep):
    # passo.message: la frase
    # passo.change: cosa animare (entra, esce, perde PS, KO, attacca)
    ...
elif isinstance(novita, pokelib.BattlePrompt):
    # scelta.menu: mosse, riserve, strumenti, se si può fuggire
    # scelta.fighters: chi è in campo
    # quando il giocatore ha scelto
    sessione.answer(pokelib.BattleAction.fight(0))
elif isinstance(novita, pokelib.BattleFinished):
    # fine.outcome; fine.error se qualcosa è andato storto
    ...
```

- `poll()` non aspetta mai: restituisce la prossima novità, o nulla.
- Il menu è già pronto: nomi tradotti, solo gli strumenti che hanno senso, solo i cambi possibili.
- Mentre la lotta è in corso **non modificare il giocatore**: ci sta lavorando il motore. Aspetta `BattleFinished`.
- Distruggere la sessione interrompe la lotta.

## L'avversario: l'IA

Ogni allenatore sceglie la sua nel file (`"ai": "smart"`).

| Id | Come gioca |
|---|---|
| `random` | a caso (i selvatici) |
| `greedy` | la mossa che fa più danno |
| `smart` | come `greedy`, ma cambia Pokémon e usa le cure |

Vuoi la tua? Implementa `BattleAI` e registrala all'avvio:

```python
class Testarda(pokelib.BattleAI):
    def choose_action(self, battle, side, slot):
        return pokelib.BattleAction.fight(0)

    def choose_switch(self, battle, side):
        return battle.first_able_index(side)


game.battle_ais.add("testarda", Testarda)
```

Un'IA può anche giocare **al posto del giocatore** (demo, test, lotte automatiche):

```python
pilota = game.battle_ais.create_controller("greedy")

game.battle_engine.run(pokelib.BattleSetup.against_wild(player, wild_pokemon), pilota)
```

## Lotte in doppio e oltre

Quanti Pokémon per lato è un dato: in `config/battle.json`, nel file dell'allenatore, oppure per la singola lotta.

```python
setup = pokelib.BattleSetup.against_trainer(player, rivale, active_per_side=2)

game.battle_engine.run(setup, controller, observer)
```

- `chooseAction` viene chiamata una volta per ogni tuo Pokémon in campo; `battle.acting_slot` dice quale.
- Il bersaglio si sceglie così: `BattleAction.fight(0).at(1, 1)` (lato 1, posto 1).
- Alcune mosse colpiscono tutti, e a ciascuno fanno meno danno.
- Per una lotta doppia tra selvatici passa un list of `Pokemon` ad `againstWild`.

## Gli stati alterati

Scottatura, congelamento, paralisi, veleno, veleno grave e sonno sono **comportamenti in codice**, uno per classe, registrati per id. Il motore, a ogni turno, chiede allo stato che il Pokémon ha addosso cosa fare.

```mermaid
flowchart TD
    turno["Inizio del turno di un Pokémon"] --> early{"Stato della fase<br/>BeforeFlinch?"}
    early -- "sì (sonno, gelo)" --> a1["beforeAction: può agire?"]
    early -- no --> flinch
    a1 -- sì --> flinch["Tentennamento"]
    a1 -- no --> fine["Salta il turno"]
    flinch --> late{"Stato della fase<br/>AfterFlinch?"}
    late -- "sì (paralisi)" --> a2["beforeAction: può agire?"]
    a2 -- sì --> mossa["Usa la mossa"]
    a2 -- no --> fine
    late -- no --> mossa
    mossa --> res["A fine turno: residualDamage"]
```

I sei standard (scottatura, congelamento, paralisi, veleno, veleno grave, sonno) sono già registrati. **I numeri** (percentuali, durate, frazioni di danno) restano nel JSON: sono quelli di `battle.json`, e la classe li legge da lì.

Un comportamento (`StatusEffect`) può definire, tutti facoltativi:

| Metodo | Quando lo chiama il motore | Base |
|---|---|---|
| `initial_counter(random, config)` | quando lo stato viene applicato: durata o contatore iniziale | 0 |
| `phase` | se il controllo di inizio turno va prima o dopo il tentennamento | `AfterFlinch` |
| `before_action(counter, random, config)` | a inizio turno: ritorna `StatusTurn{acts, cure, event}`: può agire, va curato, che messaggio mostrare | agisce |
| `residual_damage(counter, maxHp, config)` | a fine turno: i PS da togliere (0 = niente) | 0 |
| `modify_speed(speed)` | quando si calcola l'ordine di turno | invariata |
| `physical_attack_multiplier(config)` | quando un fisico attacca | 1 |
| `catch_bonus(config)` | quando lo lanci una Poké Ball | `catchOtherStatusBonus` |
| `cured_by(stato)` | quando uno strumento cura: l'Antidoto cura anche il veleno grave | cura solo il proprio |

### Sostituire uno stato standard

```python
class ScottaturaPesante(pokelib.StatusEffect):
    def id(self):
        return "burn"

    def physical_attack_multiplier(self, config):
        return 0.25

    def residual_damage(self, counter, max_hp, config):
        return max(1, max_hp // 4)


game.status_effects.replace(ScottaturaPesante())
```

Da ora la scottatura toglie un quarto dei PS e porta l'attacco fisico al 25%. Se vuoi tenere la regola base e aggiungere qualcosa, tieni una `BurnStatusEffect` dentro la tua classe e chiamala, come per gli eventi.

### Aggiungere uno stato nuovo

Servono tre cose: **dichiarare l'id** nei dati, **scrivere il comportamento** e **usarlo**.

1. In `config/battle.json`, l'elenco `"customStatuses": ["drowsy"]`. Gli id non possono essere vuoti, ripetuti o uguali a uno standard. Aggiungi anche il testo `status.drowsy` nelle lingue, così lo vedi nelle schermate.
2. Scrivi la classe e registrala. L'id deve essere stato dichiarato, altrimenti `add` lancia `ValueError`:

```python
class Sonnolenza(pokelib.StatusEffect):
    def id(self):
        return "drowsy"

    def phase(self):
        return pokelib.StatusPhase.BEFORE_FLINCH

    def before_action(self, counter, random, config):
        if random.chance(50):
            return pokelib.StatusTurn(False, False, "dozing")
        return pokelib.StatusTurn()

    def modify_speed(self, speed):
        return speed * 3 // 4


game.status_effects.add(Sonnolenza())
```

3. In una mossa, uno strumento o un'abilità usa `"status": "drowsy"` come per quelli standard.

`dozing` è la chiave dell'evento di lotta che compare quando il Pokémon salta il turno: la tua interfaccia può mostrarla (la lista di quelle di serie è in [Mostrare gli eventi](#mostrare-gli-eventi)).

Se dichiari uno stato e dimentichi di registrarne il comportamento, **non succede niente di grave**: lo stato si applica, si salva e si carica, ma non fa nulla. `game.status_effects.missing()` ti elenca quelli senza comportamento: controllalo all'avvio.

Il salvataggio ricorda lo stato come testo, quindi gli stati nuovi si salvano e si caricano da soli. Ricorda però che un salvataggio con `drowsy` si **rifiuta** se poi togli `drowsy` da `customStatuses`.

Dal gioco puoi ascoltare `status_applied` e `status_cured` (eventi vuoti, vedi [Eventi](02-events.md#osservare-gli-eventi-dal-gioco)): il `subject` è l'id dello stato e `index` il Pokémon in squadra. Partono solo per i **tuoi** Pokémon, sul thread della lotta.

Esempio completo: `status_effects_example`.

## Meteo e campi

Una lotta può iniziare con un'atmosfera, per esempio in un deserto:

```python
setup = pokelib.BattleSetup.against_wild(
    player,
    wild_pokemon,
    weather="sandstorm",    # rain, sun, sandstorm, hail
    terrain="grassy",       # grassy, electric, misty
)
```

Durante la lotta sono le mosse a cambiarli. Ne puoi inventare di nuovi nei dati.

## Cosa gestisce il motore

Priorità e velocità, colpi critici, tipi, stati, potenziamenti, meteo, campi, abilità, strumenti tenuti, mosse a più colpi, a due turni, che intrappolano, confusione, attrazione, protezione, schermi, Trasformazione, Mimica, Copione, forme in lotta, cattura, fuga, esperienza, punti base e premio in denaro.

Cosa **non** fa `run` da solo: gli eventi di fine lotta (`finish_wild` per i selvatici, `challenge` per gli allenatori) e le conseguenze della sconfitta ([`defeat`](10-world.md#sconfitta)).

Esempi: `battle_engine_example`, `battle_session_example`, `battle_mechanics_example`.

Avanti: [7. Testo e casualità](07-text-and-random.md)
