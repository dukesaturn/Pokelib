# 0. Come ragiona la libreria

[Indice](../00-index.md) · [Primi passi](01-first-steps.md)

Questo capitolo non ti insegna una funzione: ti spiega **come è fatta la libreria**, quali sono i suoi pezzi e come parlano tra loro. Se lo leggi una volta, tutti gli altri capitoli diventano ovvi. Se salti tutto e poi ti trovi a chiederti «ma questo dato dove vive?» oppure «ma chi esegue questa regola?», la risposta è qui.

È volutamente lungo. Ogni sezione si può leggere da sola.

## La mappa in una pagina

Pokélib è fatta di **cinque famiglie di cose**. Tutto il resto è un caso particolare di una di queste.

| Famiglia | Esempi | A cosa serve | Chi la crea |
|---|---|---|---|
| **Contesto** | `GameContext` | l'unico punto d'ingresso: da lui ottieni tutto il resto | tu, con `create_game_context()` |
| **Dati** | `DataRepository`, i file JSON | descrivono il *mondo possibile*: quali specie, mosse, mappe esistono | la libreria, leggendo `data/` |
| **Modelli** | `Pokemon`, `Player`, `Bag`, `PcStorage`, `Pokedex`, `GameState` | descrivono il *mondo reale della partita*: questo Pokémon, questo zaino | i servizi (a volte tu) |
| **Servizi** | `ShopService`, `CenterService`, `BattleEngine`... | **sanno fare le cose**: controllano se si può e hanno le azioni pure | il contesto |
| **Eventi** | `GameEvent` e le 46 classi standard | **decidono cosa succede** quando qualcosa accade, chiamando i servizi | la libreria (e tu, se li sostituisci) |

```mermaid
flowchart TD
    tu["Il tuo gioco"] -->|"chiama"| ctx["GameContext"]
    ctx --> srv["Servizi<br/>(controlli + azioni)"]
    srv -->|"legge"| dati["Dati JSON<br/>(sola lettura)"]
    srv -->|"modifica"| mod["Modelli<br/>(Player, Pokemon, GameState...)"]
    srv -->|"fa partire"| ev["Eventi<br/>(la regola)"]
    ev -->|"chiama le azioni dei"| srv
    ev -.->|"avvisa"| oss["Osservatori<br/>(il tuo gioco)"]
```

La frase da ricordare è questa:

> **I servizi espongono la logica. Gli eventi la eseguono, quando il momento arriva.**

Il resto del capitolo la sviluppa.

## 1. Dati e partita sono due mondi diversi

Questa è la distinzione più importante e la più dimenticata.

- I **dati** sono tutto ciò che è scritto nei file JSON: «esiste la specie Charmander, ha queste statistiche base, impara Braciere al livello 7». Sono uguali per tutti i giocatori, non cambiano mentre si gioca, si leggono con `game.data` e **non si salvano** (sono già nei file del gioco).
- La **partita** è tutto ciò che appartiene a *questo* giocatore: «ha un Charmander di livello 12 che si chiama Fiamma, ha 3 pozioni, ha battuto Flint». Cambia a ogni passo, si crea con `new_game`, e **si salva**.

```python
# dato: sempre uguale
specie = game.data.species("charmander")
# partita: è il TUO Charmander
fiamma = game.pokemon_factory.create("charmander", 12)
```

Conseguenze pratiche:

- Aggiungere una specie = scrivere un JSON. Non serve ricompilare né toccare il salvataggio.
- Un salvataggio non contiene le statistiche di Charmander: contiene solo «un Charmander di livello 12 con questi IV». Per questo, se **togli** una specie dai dati dopo aver pubblicato il gioco, i vecchi salvataggi che la contengono vengono rifiutati (vedi [Salvare e caricare](08-saving.md)).
- Tutti i modelli di partita conservano un riferimento ai dati. Per questo il contesto deve **vivere più a lungo** di ogni `Pokemon`, `Player` o `GameState` che ha prodotto. In pratica: crea il contesto all'inizio del programma e distruggilo alla fine.

## 2. `GameContext`: la porta d'ingresso

```python
game = pokelib.create_game_context()
```

`create_game_context()` fa tre cose, tutte in un colpo:

1. trova i dati (quelli incorporati nella libreria, oppure una tua cartella di override: vedi [I tuoi contenuti](09-your-content.md));
2. li **legge e li valida tutti**: se un file è sbagliato (una mossa che non esiste, un livello negativo) la creazione fallisce subito con un `DataError` che dice il file e il campo. Un gioco in esecuzione non incontra mai dati validi a metà;
3. costruisce tutti i servizi e registra i 46 eventi standard.

Puoi passare delle opzioni:

```python
game = pokelib.create_game_context(
    language="it",
    random_seed=12345,
    data_override_directory="mio_gioco/data",
)
```

`GameContext` è solo una **lista di accessori**: `data`, `localization`, `random`, `pokemon_factory`, `item_service`, `trainer_factory`, `battle_engine`, `battle_sessions`, `clock`, `world`, `exploration`, `events`, `shops`, `center`, `quests`, `save_service`, `pokedex`, `obedience`, `friendship`, `evolutions`, `gifts` e così via. Non contiene regole: le regole stanno nei servizi e negli eventi.

Perché non puoi costruire i servizi da solo? Perché li crea la libreria e li tiene coerenti tra loro, e può cambiare come funzionano dentro senza che il tuo codice se ne accorga. Per questo **non puoi sostituire un servizio dentro la libreria**: `create_game_context` li crea da sé. Quello che puoi sostituire sono gli **eventi**, che sono il posto giusto per cambiare le regole (vedi [Eventi](02-events.md)).

## 3. I servizi: due livelli

Ogni servizio (`ShopService`, `CenterService`, `FriendshipService`...) è un oggetto con metodi su **due livelli**:

| Livello | Cosa fa | Esempio | Parte un evento? |
|---|---|---|---|
| **Controlli** | risponde «si può?» senza cambiare niente | `shops.can_buy(...)`, `center.can_heal(...)`, `center.can_use_pc(...)` | no |
| **Azioni pure** | cambia i modelli, senza controllare né avvisare | `shops.settle_purchase(...)`, `center.restore(...)`, `center.fetch(...)` | no |
| **Punto d'ingresso** | controlla, poi **fa partire l'evento** | `shops.buy(...)`, `center.heal(...)`, `center.withdraw(...)` | **sì** |

Il punto d'ingresso è quello che chiama di solito il tuo gioco. Fa sempre la stessa cosa in tre passi:

```mermaid
flowchart LR
    a["buy(player, 'potion', 3)"] --> b{"can_buy?"}
    b -- no --> c["ritorna un esito che dice perché no<br/>non succede niente"]
    b -- sì --> d["fa partire l'evento<br/>shop_bought"]
    d --> e["l'evento chiama<br/>shops.settle_purchase"]
    e --> f["soldi e zaino cambiano"]
```

Perché tutta questa struttura invece di una funzione sola che fa tutto? Per tre ragioni:

1. **Cambiare una regola senza riscrivere i controlli.** Vuoi che comprare dia uno sconto del 10%? Sostituisci l'evento `shop_bought`: i controlli («hai abbastanza soldi?») restano quelli della libreria.
2. **Riusare le azioni.** Il tuo evento può chiamare `settle_purchase` per fare il lavoro standard e poi aggiungere altro (un suono, una statistica).
3. **Osservare.** Siccome ogni cosa importante passa da un evento, il tuo gioco può accorgersi di tutto con un solo punto di ascolto (sezione 6).

Se invece chiami direttamente le azioni pure, o i metodi dei modelli (`player.deposit_to_pc(...)`, `pokemon.evolve_to(...)`), **l'evento non parte**. È utile quando vuoi fare qualcosa «di nascosto», ed è la causa più comune di «perché il mio evento non parte?»: l'elenco è [qui](02-events.md#perché-il-mio-evento-non-parte).

### Le famiglie di servizi

| Servizio | Accessore | Si occupa di |
|---|---|---|
| dati | `data` | leggere specie, mosse, strumenti, mappe, allenatori |
| testi | `localization` | tradurre le chiavi nella lingua scelta |
| casualità | `random` | l'unica fonte di numeri casuali (ripetibile con un seed) |
| fabbriche | `pokemon_factory`, `trainer_factory` | creare Pokémon, giocatori, avversari |
| strumenti | `item_service` | usare strumenti sui Pokémon |
| lotta | `battle_engine`, `battle_sessions`, `battle_ais`, `status_effects` | far combattere, a blocchi o a fotogrammi; cosa fanno gli stati alterati |
| mondo | `world`, `exploration`, `encounters`, `interactions` | muoversi, porte, incontri, parlare, raccogliere |
| tempo | `clock`, `time_of_day` | ora del mondo e fasce orarie |
| luoghi e persone | `shops`, `center`, `quests`, `trainer_encounters` | negozi, Centri e PC, quest, sfide |
| creature | `evolutions`, `friendship`, `breeding`, `pokemon_trade`, `gifts`, `pokedex`, `obedience` | evoluzioni, amicizia, uova, scambi, regali, Pokédex, obbedienza |
| storia | `story`, `events`, `descriptive_events` | flag, eventi, scene |
| sconfitta e salvataggio | `defeat`, `save_service`, `save_slots(...)` | cosa succede se perdi, scrittura su file |

## 4. I modelli: gli oggetti della partita

I modelli sono **oggetti con dati e un po' di comportamento**, non hanno regole di gioco complesse. `Pokemon` sa calcolare le sue statistiche e imparare una mossa, ma non sa *quando* evolvere: quello lo decide `evolutions`.

```mermaid
flowchart TD
    gs["GameState<br/>la partita intera"] --> pl["Player<br/>il giocatore"]
    gs --> tempo["tempo giocato<br/>ora del mondo"]
    gs --> imp["impostazioni tue"]
    pl --> party["squadra: Pokemon (max 6)"]
    pl --> bag["Bag: zaino"]
    pl --> pc["PcStorage: i box"]
    pl --> pci["pc_items: strumenti nel PC"]
    pl --> dex["Pokedex"]
    pl --> dc["DayCare: pensione"]
    pl --> misc["soldi, medaglie, flag,<br/>posizione, obbedienza..."]
```

### `Player` e `Trainer`

`Trainer` è la base: un id, dei soldi, uno zaino, una squadra. `Player` aggiunge ciò che serve solo al protagonista: nome, PC, Pokédex, pensione, medaglie, flag di storia, posizione sulla mappa, mappe visitate, ultimo Centro Pokémon, repellenti, tile modificati (i cespugli tagliati), livello di obbedienza e strumenti nel PC. Gli avversari (`Npc`) sono un `Trainer` più i dati dal loro JSON.

Il giocatore ha anche un **id** (`player.id`), che è la stringa passata a `new_game`. Serve a riconoscere chi è l'allenatore originale di un Pokémon (`pokemon.original_trainer_id`), cosa che conta per scambi e obbedienza.

### Lo zaino, il PC e gli strumenti nel PC

Ci sono **due** posti dove stanno gli strumenti:

| Dove | Che cos'è | Limite | Come ci arrivi |
|---|---|---|---|
| `player.bag` | lo zaino che usi ogni giorno | un massimo per pila (`max_stack`), come da dati | `bag.add`, `bag.can_add` |
| `player.pc_items` | il deposito strumenti del PC | stesso limite per pila | `center.receive_item` quando lo zaino è pieno |

Quando raccogli uno strumento da terra, l'evento `item_found` chiama `center.receive_item`, che ti dice dove è finito (`pokelib.ItemDestination.BAG`, `Pc` oppure `None`): prima nello zaino, e solo se non c'entra nel PC. Se non c'entra da nessuna parte lo strumento **resta sulla mappa**.

I **Pokémon** invece vanno in squadra (massimo `max_party_size`) e poi nei box del PC. `center.box_contents(player, box)` ti dà una vista pronta da disegnare; `center.current_box`, `select_box` e `open_storage` gestiscono quale box è aperto. Aprire il PC (`pc_opened`) sceglie il box con posto libero.

### `GameState`: la partita intera

`GameState` è la **cosa che si salva e si carica**. È un contenitore che raccoglie tutto ciò che definisce «questa partita, adesso»:

| Contiene | Come lo usi | Note |
|---|---|---|
| il **giocatore** | `state.player` | squadra, zaino, PC, soldi, medaglie, flag, posizione, Pokédex... |
| il **tempo giocato** | `state.play_time_seconds` | secondi reali; ci pensa `clock.advance` ad aumentarlo |
| l'**ora del mondo** | `state.game_seconds` | secondi di gioco dall'inizio; da qui si ricavano giorno, ora, minuto e fascia oraria |
| le **tue impostazioni** | `state.set_setting`, `state.setting`, `state.clear_setting` | un piccolo dizionario testo → testo, salvato insieme al resto |

Perché esiste, se c'è già `Player`? Perché il giocatore **non basta** a descrivere una partita: il tempo giocato e l'ora del mondo non appartengono al personaggio ma al mondo, e le impostazioni (velocità del testo, difficoltà, lingua) non appartengono né all'uno né all'altro. Tenere tutto in un solo oggetto significa che **salvare è una riga** e che non puoi dimenticare un pezzo.

Come si crea:

```python
state = game.new_game("player", "Rosso")
```

`new_game` crea un `Player`, esegue l'evento `new_game` (che gli dà squadra, zaino, soldi e posizione iniziale da `config/newgame.json`) e lo avvolge in un `GameState`. Non costruirlo a mano a meno che tu non stia scrivendo un test.

Chi lo usa, e chi no:

| Se chiami... | Ti serve... |
|---|---|
| `exploration.step`, `confirm` | `GameState&` (perché a volte avanza l'orologio e i passi contano) |
| `clock.advance`, `skip_minutes`, `set_time`, `day`, `hour`, `period` | `GameState&` |
| `save_service.save_game`, `load_state`, `serialize`, `deserialize_state` | `GameState` |
| `shops`, `center`, `quests`, `battle_engine`, `evolutions`... | solo `Player&`: li ottieni con `state.player` |

La regola pratica: **se una funzione ha bisogno del tempo del mondo o di salvare, vuole `GameState`; altrimenti vuole `Player`.**

L'orologio funziona così: tu chiami `clock.advance(state, secondiReali)` a ogni fotogramma o a ogni passo. Questo aumenta il tempo giocato e fa scorrere l'ora del mondo (veloce quanto dice `gameSecondsPerSecond` in `world.json`). Quando si cambia fascia oraria (alba, giorno, sera, notte) parte l'evento `time_of_day_changed`.

```python
game.clock.advance(state, 1)  # è passato un secondo
print(f"{game.clock.hour(state)}:{game.clock.minute(state)}")
print(game.clock.period(state).id)  # "dawn", "day", "evening", "night"
state.set_setting("velocita_testo", "alta")  # dato tuo, si salva da solo
```

Le impostazioni sono **solo testo**: se ti serve un numero, convertilo tu. La chiave non può essere vuota.

### Un modello non esegue eventi

Ripetiamolo perché è fonte di confusione: i metodi dei modelli (`add_money`, `receive_pokemon`, `evolve_to`, `set_flag`...) fanno **solo** quello che dice il loro nome. Nessun evento, nessun controllo di regole. Per avere anche le regole passa dai servizi. Esempio:

| Se fai direttamente | Succede | Se passi dal servizio | Succede in più |
|---|---|---|---|
| `player.receive_pokemon(p)` | il Pokémon è in squadra | `gifts.give(player, pokemon)` | evento `pokemon_received`, Pokédex |
| `pokemon.evolve_to("charmeleon")` | cambia specie | `evolutions.evolve(player, i)` | evento `evolution`, Pokédex |
| `player.set_flag("x")` | il flag c'è | `story.set(player, "x")` | evento `story_flag_set` |

## 5. Gli eventi: dove vivono le regole

Un **evento** è una classe con un id e un metodo `run`. Per esempio la sconfitta, la vittoria, comprare, curarsi, entrare in una mappa.

```python
class GameEvent(ABC):
    @abstractmethod
    def id(self):
        ...

    @abstractmethod
    def run(self, context):
        ...
```

`EventContext` ti dà tutto quello che serve: `game` (il contesto, per chiamare i servizi), `player`, e tre informazioni su *cosa* è successo:

| Campo | Cosa contiene | Esempio |
|---|---|---|
| `subject` | il protagonista dell'evento, come testo | l'id dello strumento comprato, della mappa, della specie |
| `index` | una posizione, di solito nella squadra (`None` se non serve) | quale Pokémon è salito di livello |
| `amount` | un numero | quanti strumenti, il livello di obbedienza, la casella del PC |

La libreria registra **46 eventi standard**, tutti registrati alla creazione del contesto (puoi costruirne uno con `pokelib.StandardEvent(id)`). Sono divisi in due gruppi:

- **con una regola standard** (31): fanno quello che farebbe un gioco Pokémon. `shop_bought` paga e consegna; `defeat` toglie soldi, cura e ti riporta al Centro; `item_found` mette lo strumento nello zaino o, se è pieno, nel PC; `badge_earned` alza il livello di obbedienza; `pc_opened` apre il box che ha posto.
- **vuoti** (15): esistono per essere riempiti da te. `talk`, `shiny_found`, `map_exit`, `game_saved`... non c'è una «regola standard» di Pokémon per questi, quindi di serie **non fanno niente**, ma sono registrati e osservabili.

Un evento standard **non tocca i modelli direttamente: chiama le azioni del servizio**. Per esempio `ShopBoughtEvent` è una riga: `shops.settle_purchase(...)`. Questo è ciò che permette di scrivere un evento tuo che *aggiunge* qualcosa mantenendo la regola di base, oppure che *sostituisce* tutto.

Vedi il capitolo [2. Eventi](02-events.md) per esempi completi di sostituzione.

### Gli stati alterati sono servizi, non eventi

Veleno, scottatura, sonno e gli altri hanno un comportamento che **deve rispondere a domande** durante il turno: «può muoversi?», «quanta velocità ha?», «quanti PS perde a fine turno?». Un evento non restituisce niente, quindi qui la regola sta in una classe `StatusEffect` registrata per id, che si ottiene con `game.status_effects`. Le sei standard (`BurnStatusEffect`, `FreezeStatusEffect`, `ParalysisStatusEffect`, `PoisonStatusEffect`, `BadPoisonStatusEffect`, `SleepStatusEffect`) stanno in `include/pokelib/status/` e puoi sostituirle con `replace`, oppure aggiungerne di nuove. I numeri (frazioni di danno, probabilità, durate) restano nel JSON. Gli eventi `status_applied` e `status_cured` servono solo a **osservare**. Il capitolo [Lotte](06-battles.md#gli-stati-alterati) spiega come scrivere il tuo.

## 6. Osservare: come il tuo gioco si accorge di tutto

Il tuo gioco ha bisogno di reagire: cambiare musica se entri in una grotta, mostrare un messaggio quando ottieni una medaglia, far partire un suono quando un Pokémon sale di livello. Non devi sostituire gli eventi per farlo: **ti iscrivi**.

```python
def on_notice(avviso, player):
    if avviso.id == "map_enter":
        change_music(avviso.subject)

    if avviso.id == "badge_earned":
        show_badge(avviso.subject)

    if avviso.id == "level_up":
        suono("level")


voce = game.events.add_observer(on_notice)

game.events.remove_observer(voce)
```

`EventNotice` ha `id`, `subject`, `index` e `amount`: gli stessi dati dell'evento. La tua funzione viene chiamata **dopo** che l'evento ha eseguito la sua logica, quindi i modelli sono già aggiornati.

Tre cose da sapere:

1. Vale per **tutti** gli eventi, anche i 15 vuoti. Ecco perché esistono: non fanno niente, ma ti avvisano.
2. Un osservatore **non cambia** l'esito: guarda soltanto. Se vuoi cambiare cosa succede, sostituisci l'evento.
3. La funzione gira **sul thread che ha lanciato l'evento**. Se usi `battle_sessions`, la lotta gira su un thread proprio e gli eventi della lotta (`level_up`, `pokemon_fainted`, `victory`...) arrivano da lì. In un gioco a fotogrammi, quindi, **non disegnare dentro l'osservatore**: metti il messaggio in una coda e svuotala nel ciclo principale.

## 7. Come un passo diventa un gioco

Mettiamo insieme i pezzi con un esempio concreto: il giocatore preme la freccia su e arriva su una tile d'erba alta.

```mermaid
sequenceDiagram
    participant G as Il tuo gioco
    participant E as exploration
    participant W as world
    participant V as events
    participant B as breeding
    G->>E: step(state, Up)
    E->>W: move(player, Up)
    W-->>E: il giocatore si è spostato
    E->>V: run "step_taken"
    V->>B: pensione e uova avanzano
    E->>E: controlla gli allenatori che ti vedono
    E->>E: tira gli incontri selvatici
    E-->>G: StepResult { wild: [...] }
    G->>G: avvia la lotta
```

Chi fa cosa:

- **`exploration.step`** è un *coordinatore*: non ha regole sue, mette in fila movimento, eventi, allenatori e incontri.
- **`world.move`** è un servizio: sa se la tile è percorribile (e dice `NeedsMove` se serve Surf), ma non avvisa nessuno.
- **`step_taken`** è un evento: contiene la regola «ogni passo fa avanzare pensione e uova» e la esegue chiamando `breeding`.
- **Il tuo gioco** decide cosa fare del risultato: disegnare, far partire la lotta, mostrare un messaggio.

Lo stesso schema vale per ogni cosa che succede. Quando cerchi dove sta una regola, chiediti: *è un controllo (servizio), un'azione (servizio) o una decisione su quando farla (evento)?*

## 8. Le lotte: a blocchi o a fotogrammi

Una lotta ha due modi di essere guidata:

| Modo | Come | Quando |
|---|---|---|
| **a blocchi** | `battle_engine.run(battaglia, controller)`: ritorna quando la lotta è finita | giochi a testo, test, strumenti da riga di comando |
| **a fotogrammi** | `battle_sessions.trainer(...)` o `.wild(...)`: la lotta gira su un thread interno e tu la ascolti | giochi con grafica che non possono bloccarsi |

In entrambi i casi la scelta delle mosse la fa un `BattleController`: può essere un'IA (`create_ai_controller`), una tua classe che legge i menu, un finto controller nei test. Alla fine della lotta il risultato (`BattleOutcome`) passa da `defeat.resolve` se hai perso, e gli eventi `victory`, `wild_victory`, `caught`, `fled` assegnano premi, evoluzioni e medaglie. Dettagli nel capitolo [6. Lotte](06-battles.md).

## 9. I dati sotto il cofano

Per completezza, ecco cosa succede ai file JSON:

1. quando si compila la libreria, CMake legge tutti i `data/**/*.json` e li **incorpora nel modulo nativo**: non serve distribuire cartelle;
2. `data/` è la **base**: specie, mosse, abilità, strumenti, tipi, regole e testi. Non contiene contenuti di gioco (mappe, negozi, quest, allenatori, starter) a parte una mappa vuota `start` che il caricamento richiede; quelli li aggiungi tu nella cartella di override. Un mondo completo da prendere ad esempio è in `tests/data/`;
3. a runtime, se hai indicato una cartella di override, la libreria guarda prima lì e poi tra i dati incorporati. Puoi quindi **sostituire un solo file** (una specie, una mappa) e ereditare tutto il resto;
4. `DataRepository` legge, **valida** e trasforma i JSON in oggetti tipizzati.

La validazione è severa di proposito. Ogni riferimento deve esistere (una specie che cita una mossa, una mappa che cita un allenatore, un negozio che vende un oggetto), ogni numero deve stare nei limiti. Un errore ti dice sempre **il file e il campo**. Un esempio dalla guida dei contenuti: una specie può avere `"machines": ["thunderbolt"]` solo se esiste una MT o MN che insegna `thunderbolt`.

I testi non stanno nei JSON dei contenuti: ogni nome o dialogo è una **chiave** (`species.name.charmander`) che si traduce con `localization` in base alla lingua. Così una nuova lingua è un file in più, non una modifica al codice.

## 10. Errori e regole d'oro

| Situazione | Cosa succede |
|---|---|
| un file di dati è sbagliato | `DataError` alla creazione del contesto, con file e campo |
| un salvataggio è sbagliato o manomesso | `SaveError`, e **niente viene caricato a metà** |
| passi un argomento impossibile a un modello (`level` -1, indice fuori squadra) | `ValueError` o `IndexError` |
| un servizio non può fare l'azione (soldi insufficienti, squadra piena) | il metodo ritorna un esito (`TradeResult`, `false`...) che dice perché, **senza eccezione**: è una situazione normale di gioco |

Le regole d'oro:

1. **Passa dai servizi**, non dai modelli, quando vuoi che le regole valgano.
2. **Cambia le regole con gli eventi**, non cercando di sostituire i servizi.
3. **Il tuo contesto vive più a lungo di tutto ciò che ha creato.**
4. **Un solo thread tocca la partita alla volta.** La libreria non è pensata per essere chiamata da più thread insieme; l'unica eccezione è la lotta di `battle_sessions`, che gira su un thread proprio ma ti dice quando puoi leggere i risultati.
5. **Niente testo nel codice**: ogni scritta passa da `localization`.
6. **Sai dove cercare**: «cosa succede quando X» → capitolo [Eventi](02-events.md); «come è fatto Y» → [reference](../reference/00-index.md); «come creo contenuti» → [I tuoi contenuti](09-your-content.md).

Avanti: [1. Primi passi](01-first-steps.md)
