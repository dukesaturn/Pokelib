# 3. Lotta

[← Reference](00-index.md)

Capitolo della guida: [Lotte](../guide/06-battles.md). Gli oggetti `Battle` e `BattleAction` sono nei [modelli](06-models.md#lotta).

**In questa pagina**

| Voce | A cosa serve |
|---|---|
| [BattleEngine: `battle_engine`](#battleengine-battle_engine) | Esegue una lotta intera |
| [StatusRegistry: `status_effects`](#statusregistry-status_effects) | Registra gli stati alterati |
| [StatusEffect](#statuseffect) | Il comportamento di uno stato |
| [BattleController](#battlecontroller) | Le scelte del giocatore in lotta (lo scrivi tu) |
| [BattleObserver](#battleobserver) | Riceve ciò che succede in lotta (lo scrivi tu) |
| [BattleAI](#battleai) | Le scelte dell'avversario |
| [BattleAIRegistry: `battle_ais`](#battleairegistry-battle_ais) | Registra le IA |
| [BattleSessionService: `battle_sessions`](#battlesessionservice-battle_sessions) | Lotte dentro un ciclo a fotogrammi |

## BattleEngine: `battle_engine`

`run(setup, controller, observer)` esegue tutta la lotta e restituisce l'esito: `Won`, `Lost`, `Caught`, `Escaped`. L'observer si può omettere.

### Metodi

| `BattleSetup` | Fa |
|---|---|
| `against_wild(player, pokemon)` | lotta selvatica, anche con un vettore |
| `against_trainer(player, npc)` | lotta con un allenatore |
| `.with_active_per_side(n)` | doppie, triple... |
| `.with_weather(id)`, `.with_terrain(id)` | meteo o campo iniziale |

### Esempio

```python
automatic = game.battle_ais.create_controller("smart")
setup = pokelib.BattleSetup.against_wild(
    player,
    game.pokemon_factory.create("zubat", 10),
    active_per_side=1,
    weather="rain",
)

outcome = game.battle_engine.run(setup, automatic)
```

`run` non esegue gli eventi di fine lotta. Dopo una lotta selvatica chiama `exploration.finish_wild`. Dopo una sconfitta chiama `defeat.resolve`. Per gli allenatori sulla mappa usa `trainer_encounters.challenge`, che pensa anche alla vittoria.

### Cosa puoi farci

Arene, lotte di prova, simulazioni IA contro IA, lotte doppie con la pioggia.

### Sostituire

Il motore no. Lo cambi con `config/battle.json` (numeri, meteo, campi), con mosse, abilità e strumenti in JSON, e con le IA.

### Usato dalla libreria da

Allenatori sulla mappa e sessioni di lotta.

## StatusRegistry: `status_effects`

Tiene il comportamento di ogni stato alterato. Le sei classi standard sono già registrate. La spiegazione, le tabelle e gli esempi stanno in [Lotte: gli stati alterati](../guide/06-battles.md#gli-stati-alterati).

### Metodi

| Metodo | Fa |
|---|---|
| `add(effetto)` | registra un comportamento; `ValueError` se l'id è già registrato o non è dichiarato |
| `replace(effetto)` | registra o sostituisce |
| `has(id)` | c'è un comportamento per quell'id? |
| `effect(stato)` | il comportamento di uno stato (uno che non fa niente se manca) |
| `missing()` | gli stati dichiarati senza comportamento |

### Sostituire

`replace`. Gli stati nuovi si dichiarano in `custom_statuses` di `battle.json`.

### Usato dalla libreria da

Il motore di lotta, il calcolo del danno, gli strumenti che curano e il salvataggio (per riconoscere gli id).

## StatusEffect

Il comportamento di **uno** stato alterato. **Lo scrivi tu** se vuoi uno stato nuovo o diverso, poi lo registri in `status_effects`.

Solo `id` è obbligatorio: ogni altro metodo ha un comportamento predefinito che non cambia niente.

### Metodi

| Metodo | Decide |
|---|---|
| `id` | a quale stato si riferisce |
| `initial_counter` | il contatore iniziale (per esempio i turni di sonno) |
| `phase` | se agisce prima o dopo il tentennamento |
| `before_action` | se il Pokémon agisce, e se guarisce |
| `residual_damage` | il danno a fine turno |
| `modify_speed`, `physical_attack_multiplier` | i modificatori alle statistiche |
| `catch_bonus` | quanto aiuta la cattura |
| `cured_by(cura)` | se una certa cura lo toglie |

Gli esempi completi sono in [Lotte: gli stati alterati](../guide/06-battles.md#gli-stati-alterati).

## BattleController

Decide cosa fa il giocatore. **Lo scrivi tu.**

### Metodi

| Metodo | Quando |
|---|---|
| `choose_action(battle)` | a ogni turno, una volta per posto attivo (`battle.acting_slot`) |
| `choose_switch(battle)` | quando devi mandare un altro Pokémon |

Se l'azione non è valida viene richiesta di nuovo. Dopo 8 tentativi sbagliati di fila il motore lancia un errore.

### Cosa puoi farci

Menu, comandi da rete, replay, giocatore automatico nei test.

### Sostituire

È fatto per questo. `create_ai_controller(ia)` trasforma un'IA in controller.

## BattleObserver

`on_event(event)` riceve tutto ciò che succede. **Lo scrivi tu.**

### Esempio

```python
class Sounds(pokelib.BattleObserver):
    def on_event(self, event):
        if event.key == "critical":
            print("BAM")
```

### Cosa puoi farci

Testo, animazioni, suoni, log, statistiche. L'elenco delle chiavi è in [eventi di lotta](07-events.md#eventi-di-lotta).

## BattleAI

Decide per l'avversario.

### Metodi

| Metodo | Fa |
|---|---|
| `choose_action(battle, lato, posto)` | la mossa |
| `choose_switch(battle, lato)` | il sostituto |

Sono incluse `random`, `greedy` e `smart`.

## BattleAIRegistry: `battle_ais`

### Metodi

| Metodo | Fa |
|---|---|
| `add(id, fabbrica)` | registra, e **sostituisce** se l'id esiste |
| `has(id)`, `ids` | per sapere cosa c'è |
| `create(id)` | una nuova IA |

### Sostituire

**Sostituire un'IA:** scrivi la classe e registrala. Un allenatore la usa con `"ai": "first_move"` nel suo JSON. Se registri `"smart"`, cambi l'IA di tutti quelli che la usano.

```python
class FirstMoveAi(pokelib.BattleAI):
    def choose_action(self, battle, side, slot):
        moves = battle.active(side, slot).moves

        for index, move in enumerate(moves):
            if move.pp > 0:
                return pokelib.BattleAction.fight(index)

        return pokelib.BattleAction.fight(0)

    def choose_switch(self, battle, side):
        return battle.first_able_index(side)
```

```python
game.battle_ais.add("first_move", FirstMoveAi)
```

Registrala subito dopo `create_game_context()`.

## BattleSessionService: `battle_sessions`

Serve quando il tuo gioco ha un ciclo a fotogrammi e non può restare fermo dentro `run`.

### Metodi

| Metodo | Fa |
|---|---|
| `wild(player, pokemon)` | lotta selvatica, con eventi di fine lotta |
| `trainer(player, id)` | allenatore sulla mappa, con `victory` |
| `start(player, avversari, fight)` | una lotta che costruisci tu |
| `menu(battle, posto, forzato)` | le scelte lecite, utile anche nel tuo controller |

La `BattleSession` ha due metodi: `poll()` e `answer(azione)`. `poll` restituisce `BattleStep` (una frase e un cambiamento da animare), `BattlePrompt` (tocca a te) o `BattleFinished`.

### Esempio

```python
session = game.battle_sessions.wild(player, [game.pokemon_factory.create("pidgey", 4)])
over = False

while not over:
    update = session.poll()

    if update is None:
        continue

    if isinstance(update, pokelib.BattleStep):
        print(update.message)

    if isinstance(update, pokelib.BattlePrompt):
        session.answer(pokelib.BattleAction.run())

    over = isinstance(update, pokelib.BattleFinished)
```

La lotta gira su un altro thread. Anche i tuoi eventi eseguiti durante la lotta girano lì. Mentre la sessione è aperta non modificare il giocatore dal tuo thread, se non per rispondere. Distruggere la sessione interrompe la lotta.

### Sostituire

Con `start` passi la tua funzione di lotta, per esempio per aggiungere il meteo:

```python
foes = [game.pokemon_factory.create("geodude", 12)]


def fight(controller, observer):
    setup = pokelib.BattleSetup.against_wild(player, foes, weather="rain")

    return game.battle_engine.run(setup, controller, observer)


rainy = game.battle_sessions.start(player, foes, fight)
```

### Usato dalla libreria da

Nessuno. Un involucro basta.
