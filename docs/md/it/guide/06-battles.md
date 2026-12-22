# 6. Lotte

[English version](../../en/guide/06-battles.md) · [Indice](../00-index.md)

Il ciclo della lotta è già scritto. Tu rispondi a due domande: **cosa fa il giocatore?** e **come mostro quello che succede?**

```mermaid
sequenceDiagram
    participant G as Il tuo gioco
    participant M as Motore di lotta
    G->>M: run(setup, controller, observer)
    loop ogni turno
        M->>G: chooseAction (controller)
        M->>G: onEvent, onEvent... (observer)
    end
    M-->>G: esito: vinta, persa, catturato, fuggito
```

## In breve

| Voglio... | Uso |
|---|---|
| lotta da terminale o test | `battleEngine().run(setup, controller, observer)` |
| lotta in un gioco a fotogrammi | `battleSessions().wild(player, selvatici)` |
| allenatore sulla mappa | `trainerEncounters().challenge(player, id, controller, observer)` |
| un giocatore automatico | `createAiController(battleAis().create("smart"))` |

- **Eventi che partono:** `level_up`, `pokemon_fainted`, `move_learn_requested`; alla fine `victory`, `wild_victory`, `caught` o `fled`
- **Puoi cambiare:** controller, observer e IA con classi tue; numeri e meteo in `battle.json`
- **Tutti i dettagli:** [lotta](../reference/03-battle.md)

## La lotta più semplice

Le decisioni stanno nel **controller**, la presentazione nell'**observer**:

```cpp
#include <iostream>
#include "pokelib/Services.hpp"
using namespace pokelib;

struct PrimaMossa : IBattleController {
    BattleAction chooseAction(const Battle&) override {
        return BattleAction::fight(0);
    }

    std::size_t chooseSwitch(const Battle& b) override {
        return *b.trainer(0).firstAbleIndex();
    }
};

struct Stampa : IBattleObserver {
    const ILocalizationService& testo;

    explicit Stampa(const ILocalizationService& t) : testo(t) {}

    void onEvent(const BattleEvent& e) override {
        std::cout << describeBattleEvent(e, testo) << '\n';
    }
};

int main() {
    auto game = createGameContext();
    GameState state = game->newGame("player", "Rosso");
    state.player().receivePokemon(game->pokemonFactory().create("charmander", 8));

    PrimaMossa controller;
    Stampa observer(game->localization());
    const BattleOutcome esito = game->battleEngine().run(
        BattleSetup::againstWild(state.player(), game->pokemonFactory().create("pidgey", 4)),
        controller, observer);

    game->defeat().resolve(state.player(), esito);   // se hai perso, applica le conseguenze
}
```

Questo è il controllo più basso: `run` esegue la lotta e basta. Dopo una lotta selvatica chiama `finishWild`, che fa scattare `wild_victory`, `caught` o `fled` (e quindi le evoluzioni):

```cpp
const std::vector<pokelib::Pokemon> nemici{game->pokemonFactory().create("pidgey", 4)};
const auto risultato = game->battleEngine().run(
    pokelib::BattleSetup::againstWild(player, nemici), controller, observer);
game->exploration().finishWild(player, risultato, nemici);
game->defeat().resolve(player, risultato);
```

`battleSessions().wild` lo fa già da solo.

Contro un allenatore cambia solo la preparazione:

```cpp
pokelib::Npc rivale = game->trainerFactory().createNpc("rival_blue");
game->battleEngine().run(pokelib::BattleSetup::againstTrainer(player, rivale), controller,
                         observer);
```

(Per gli allenatori sulla mappa è più comodo [`challenge`](11-places-and-people.md#allenatori-sulla-mappa), che registra anche la vittoria.)

## Le azioni del giocatore

| Azione | Cosa fa | Note |
|---|---|---|
| `BattleAction::fight(casella)` | usa una mossa | serve almeno 1 PP |
| `BattleAction::switchTo(posto)` | cambia Pokémon | non se è intrappolato |
| `BattleAction::useItem(id, posto)` | usa uno strumento | su un membro della squadra |
| `BattleAction::throwBall(id)` | lancia una Ball | solo selvatici |
| `BattleAction::run()` | fugge | solo selvatici |

Finiti tutti i PP, il Pokémon usa da solo Scontro.

Un'azione impossibile non fa perdere il turno: il motore la richiede. Dopo 8 risposte sbagliate di fila lancia `std::runtime_error`, quindi controlla bene il menu.

## Cosa può leggere il controller

```cpp
battle.active(0);                              // il tuo Pokémon in campo
battle.active(1);                              // l'avversario
battle.stage(0, pokelib::StageStat::Attack);   // potenziamenti
battle.weather();
battle.terrain();
battle.turn();
battle.kind();                 // selvatica o allenatore
battle.history().lastMove();   // cosa è successo prima
```

Il lato 0 è il giocatore, il lato 1 l'avversario.

## Mostrare gli eventi

Ogni cosa che accade arriva come `BattleEvent`: una chiave più dei parametri. Per un testo pronto c'è `describeBattleEvent`. Per le animazioni guardi la chiave:

```cpp
void animate(const pokelib::BattleEvent& e) {
    if (e.key() == "damage") {
        const int lato = e.number("side");
        const int ps = e.number("hp");
        const int massimo = e.number("maxHp");
        // fai scendere la barra
    }
}
```

Le chiavi più utili: `send_out`, `switch_out`, `move_used`, `missed`, `damage`, `critical`, `super_effective`, `fainted`, `status_inflicted`, `stat_rose`, `stat_fell`, `ball_thrown`, `ball_shakes`, `caught`, `exp_gained`, `level_up`, `wants_to_learn`, `money_gained`, `battle_won`, `battle_lost`. L'elenco completo sono le voci `battle.*` di `data/locales/it.json`.

## Lotte in un gioco a fotogrammi

`run` non ritorna finché la lotta non è finita: perfetto da terminale, scomodo se devi disegnare 60 volte al secondo. Usa una **sessione**: la lotta gira per conto suo e tu la interroghi a ogni fotogramma.

```cpp
// oppure wild(player, selvatici)
auto sessione = game->battleSessions().trainer(player, "youngster_joey");

// dentro il tuo ciclo di disegno:
if (auto novita = sessione->poll()) {
    if (auto* passo = std::get_if<pokelib::BattleStep>(&*novita)) {
        // passo->message: la frase
        // passo->change: cosa animare (entra, esce, perde PS, KO, attacca)
    } else if (auto* scelta = std::get_if<pokelib::BattlePrompt>(&*novita)) {
        // scelta->menu: mosse, riserve, strumenti, se si può fuggire
        // scelta->fighters: chi è in campo
        sessione->answer(pokelib::BattleAction::fight(0));   // quando il giocatore ha scelto
    } else if (auto* fine = std::get_if<pokelib::BattleFinished>(&*novita)) {
        // fine->outcome; fine->error se qualcosa è andato storto
    }
}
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

Vuoi la tua? Implementa `IBattleAI` e registrala all'avvio:

```cpp
struct Testarda : pokelib::IBattleAI {
    pokelib::BattleAction chooseAction(const pokelib::Battle&, std::size_t,
                                       std::size_t) override {
        return pokelib::BattleAction::fight(0);
    }

    std::size_t chooseSwitch(const pokelib::Battle& b, std::size_t lato) override {
        return *b.trainer(lato).firstAbleIndex();
    }
};

game->battleAis().add("testarda", [](const pokelib::IDataRepository&, pokelib::IRandom&) {
    return std::make_unique<Testarda>();
});
```

Un'IA può anche giocare **al posto del giocatore** (demo, test, lotte automatiche):

```cpp
auto pilota = pokelib::createAiController(game->battleAis().create("greedy"));
game->battleEngine().run(pokelib::BattleSetup::againstWild(player, selvatico), *pilota);
```

## Lotte in doppio e oltre

Quanti Pokémon per lato è un dato: in `config/battle.json`, nel file dell'allenatore, oppure per la singola lotta.

```cpp
game->battleEngine().run(
    pokelib::BattleSetup::againstTrainer(player, rivale).withActivePerSide(2), controller,
    observer);
```

- `chooseAction` viene chiamata una volta per ogni tuo Pokémon in campo; `battle.actingSlot()` dice quale.
- Il bersaglio si sceglie così: `BattleAction::fight(0).at(1, 1)` (lato 1, posto 1).
- Alcune mosse colpiscono tutti, e a ciascuno fanno meno danno.
- Per una lotta doppia tra selvatici passa un `std::vector<Pokemon>` ad `againstWild`.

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

Le sei classi standard stanno in `include/pokelib/status/` (`BurnStatusEffect`, `FreezeStatusEffect`, `ParalysisStatusEffect`, `PoisonStatusEffect`, `BadPoisonStatusEffect`, `SleepStatusEffect`) e sono registrate da sole. **I numeri** (percentuali, durate, frazioni di danno) restano nel JSON: sono quelli di `battle.json`, e la classe li legge da lì.

Un comportamento (`IStatusEffect`) può definire, tutti facoltativi:

| Metodo | Quando lo chiama il motore | Base |
|---|---|---|
| `initialCounter(random, config)` | quando lo stato viene applicato: durata o contatore iniziale | 0 |
| `phase()` | se il controllo di inizio turno va prima o dopo il tentennamento | `AfterFlinch` |
| `beforeAction(counter, random, config)` | a inizio turno: ritorna `StatusTurn{acts, cure, event}`: può agire, va curato, che messaggio mostrare | agisce |
| `residualDamage(counter, maxHp, config)` | a fine turno: i PS da togliere (0 = niente) | 0 |
| `modifySpeed(speed)` | quando si calcola l'ordine di turno | invariata |
| `physicalAttackMultiplier(config)` | quando un fisico attacca | 1 |
| `catchBonus(config)` | quando lo lanci una Poké Ball | `catchOtherStatusBonus` |
| `curedBy(stato)` | quando uno strumento cura: l'Antidoto cura anche il veleno grave | cura solo il proprio |

### Sostituire uno stato standard

```cpp
#include "pokelib/status/StandardStatuses.hpp"

class ScottaturaPesante final : public pokelib::IStatusEffect {
public:
    std::string id() const override {
        return pokelib::BurnStatusEffect::kId;
    }

    double physicalAttackMultiplier(const pokelib::BattleConfig&) const override {
        return 0.25;
    }

    int residualDamage(int&, int maxHp, const pokelib::BattleConfig&) const override {
        return std::max(1, maxHp / 4);
    }
};

game->statusEffects().replace(std::make_unique<ScottaturaPesante>());
```

Da ora la scottatura toglie un quarto dei PS e porta l'attacco fisico al 25%. Se vuoi tenere la regola base e aggiungere qualcosa, tieni una `BurnStatusEffect` dentro la tua classe e chiamala, come per gli eventi.

### Aggiungere uno stato nuovo

Servono tre cose: **dichiarare l'id** nei dati, **scrivere il comportamento** e **usarlo**.

1. In `config/battle.json`, l'elenco `"customStatuses": ["drowsy"]`. Gli id non possono essere vuoti, ripetuti o uguali a uno standard. Aggiungi anche il testo `status.drowsy` nelle lingue, così lo vedi nelle schermate.
2. Scrivi la classe e registrala. L'id deve essere stato dichiarato, altrimenti `add` lancia `std::invalid_argument`:

```cpp
class Sonnolenza final : public pokelib::IStatusEffect {
public:
    std::string id() const override {
        return "drowsy";
    }

    pokelib::StatusPhase phase() const override {
        return pokelib::StatusPhase::BeforeFlinch;
    }

    pokelib::StatusTurn beforeAction(int&, pokelib::IRandom& random,
                                     const pokelib::BattleConfig&) const override {
        if (random.chance(50))
            return {false, false, "dozing"};
        return {};
    }

    int modifySpeed(int speed) const override {
        return speed * 3 / 4;
    }
};

game->statusEffects().add(std::make_unique<Sonnolenza>());
```

3. In una mossa, uno strumento o un'abilità usa `"status": "drowsy"` come per quelli standard.

`dozing` è la chiave dell'evento di lotta che compare quando il Pokémon salta il turno: la tua interfaccia può mostrarla (la lista di quelle di serie è in [Mostrare gli eventi](#mostrare-gli-eventi)).

Se dichiari uno stato e dimentichi di registrarne il comportamento, **non succede niente di grave**: lo stato si applica, si salva e si carica, ma non fa nulla. `game->statusEffects().missing()` ti elenca quelli senza comportamento: controllalo all'avvio.

Il salvataggio ricorda lo stato come testo, quindi gli stati nuovi si salvano e si caricano da soli. Ricorda però che un salvataggio con `drowsy` si **rifiuta** se poi togli `drowsy` da `customStatuses`.

Dal gioco puoi ascoltare `status_applied` e `status_cured` (eventi vuoti, vedi [Eventi](02-events.md#osservare-gli-eventi-dal-gioco)): il `subject` è l'id dello stato e `index` il Pokémon in squadra. Partono solo per i **tuoi** Pokémon, sul thread della lotta.

Esempio completo: `status_effects_example`.

## Meteo e campi

Una lotta può iniziare con un'atmosfera, per esempio in un deserto:

```cpp
auto setup = pokelib::BattleSetup::againstWild(player, selvatico)
                 .withWeather("sandstorm")   // rain, sun, sandstorm, hail
                 .withTerrain("grassy");     // grassy, electric, misty
```

Durante la lotta sono le mosse a cambiarli. Ne puoi inventare di nuovi nei dati.

## Cosa gestisce il motore

Priorità e velocità, colpi critici, tipi, stati, potenziamenti, meteo, campi, abilità, strumenti tenuti, mosse a più colpi, a due turni, che intrappolano, confusione, attrazione, protezione, schermi, Trasformazione, Mimica, Copione, forme in lotta, cattura, fuga, esperienza, punti base e premio in denaro.

Cosa **non** fa `run` da solo: gli eventi di fine lotta (`finishWild` per i selvatici, `challenge` per gli allenatori) e le conseguenze della sconfitta ([`defeat()`](10-world.md#sconfitta)).

Esempi: `battle_engine_example`, `battle_session_example`, `battle_mechanics_example`.

Avanti: [7. Testo e casualità](07-text-and-random.md)
