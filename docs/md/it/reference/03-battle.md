# 3. Lotta

[← Reference](00-index.md)

Capitolo della guida: [Lotte](../guide/06-battles.md). Gli oggetti `Battle` e `BattleAction` sono nei [modelli](06-models.md#lotta).

**In questa pagina**

| Voce | A cosa serve |
|---|---|
| [IBattleEngine: `battleEngine()`](#ibattleengine-battleengine) | Esegue una lotta intera |
| [IStatusRegistry: `statusEffects()`](#istatusregistry-statuseffects) | Registra gli stati alterati |
| [IStatusEffect](#istatuseffect) | Il comportamento di uno stato |
| [IBattleController](#ibattlecontroller) | Le scelte del giocatore in lotta (lo scrivi tu) |
| [IBattleObserver](#ibattleobserver) | Riceve ciò che succede in lotta (lo scrivi tu) |
| [IBattleAI](#ibattleai) | Le scelte dell'avversario |
| [IBattleAIRegistry: `battleAis()`](#ibattleairegistry-battleais) | Registra le IA |
| [IBattleSessionService: `battleSessions()`](#ibattlesessionservice-battlesessions) | Lotte dentro un ciclo a fotogrammi |

## IBattleEngine: `battleEngine()`

`run(setup, controller, observer)` esegue tutta la lotta e restituisce l'esito: `Won`, `Lost`, `Caught`, `Escaped`. L'observer si può omettere.

### Metodi

| `BattleSetup` | Fa |
|---|---|
| `againstWild(player, pokemon)` | lotta selvatica, anche con un vettore |
| `againstTrainer(player, npc)` | lotta con un allenatore |
| `.withActivePerSide(n)` | doppie, triple... |
| `.withWeather(id)`, `.withTerrain(id)` | meteo o campo iniziale |

### Dichiarazione

```cpp
class IBattleEngine {
public:
    BattleOutcome run(BattleSetup setup, IBattleController& controller,
                      IBattleObserver& observer) const;

    BattleOutcome run(BattleSetup setup, IBattleController& controller) const;
};
```

### Esempio

```cpp
auto automatic = createAiController(game.battleAis().create("smart"));
auto setup = BattleSetup::againstWild(player, game.pokemonFactory().create("zubat", 10))
                 .withActivePerSide(1)
                 .withWeather("rain");
BattleOutcome outcome = game.battleEngine().run(std::move(setup), *automatic);
```

`run` non esegue gli eventi di fine lotta. Dopo una lotta selvatica chiama `exploration().finishWild`. Dopo una sconfitta chiama `defeat().resolve`. Per gli allenatori sulla mappa usa `trainerEncounters().challenge`, che pensa anche alla vittoria.

### Cosa puoi farci

Arene, lotte di prova, simulazioni IA contro IA, lotte doppie con la pioggia.

### Sostituire

Il motore no. Lo cambi con `config/battle.json` (numeri, meteo, campi), con mosse, abilità e strumenti in JSON, e con le IA.

### Usato dalla libreria da

Allenatori sulla mappa e sessioni di lotta.

## IStatusRegistry: `statusEffects()`

Tiene il comportamento di ogni stato alterato. Le sei classi standard sono già registrate. La spiegazione, le tabelle e gli esempi stanno in [Lotte: gli stati alterati](../guide/06-battles.md#gli-stati-alterati).

### Metodi

| Metodo | Fa |
|---|---|
| `add(effetto)` | registra un comportamento; `std::invalid_argument` se l'id è già registrato o non è dichiarato |
| `replace(effetto)` | registra o sostituisce |
| `has(id)` | c'è un comportamento per quell'id? |
| `effect(stato)` | il comportamento di uno stato (uno che non fa niente se manca) |
| `missing()` | gli stati dichiarati senza comportamento |

### Dichiarazione

```cpp
class IStatusRegistry {
public:
    void add(std::unique_ptr<IStatusEffect> effect);
    void replace(std::unique_ptr<IStatusEffect> effect);
    bool has(std::string_view id) const;
    const IStatusEffect& effect(const Status& status) const;
    std::vector<std::string> missing() const;
};
```

### Sostituire

`replace`. Gli stati nuovi si dichiarano in `customStatuses` di `battle.json`.

### Usato dalla libreria da

Il motore di lotta, il calcolo del danno, gli strumenti che curano e il salvataggio (per riconoscere gli id).

## IStatusEffect

Il comportamento di **uno** stato alterato. **Lo scrivi tu** se vuoi uno stato nuovo o diverso, poi lo registri in `statusEffects()`.

Solo `id()` è obbligatorio: ogni altro metodo ha un comportamento predefinito che non cambia niente.

### Metodi

| Metodo | Decide |
|---|---|
| `id()` | a quale stato si riferisce |
| `initialCounter` | il contatore iniziale (per esempio i turni di sonno) |
| `phase()` | se agisce prima o dopo il tentennamento |
| `beforeAction` | se il Pokémon agisce, e se guarisce |
| `residualDamage` | il danno a fine turno |
| `modifySpeed`, `physicalAttackMultiplier` | i modificatori alle statistiche |
| `catchBonus` | quanto aiuta la cattura |
| `curedBy(cura)` | se una certa cura lo toglie |

Gli esempi completi sono in [Lotte: gli stati alterati](../guide/06-battles.md#gli-stati-alterati).

### Dichiarazione

```cpp
enum class StatusPhase { BeforeFlinch, AfterFlinch };

struct StatusTurn {
    bool acts = true;
    bool cure = false;
    std::string event;
};

class IStatusEffect {
public:
    std::string id() const;

    int initialCounter(IRandom&, const BattleConfig&) const;
    StatusPhase phase() const;
    StatusTurn beforeAction(int&, IRandom&, const BattleConfig&) const;
    int residualDamage(int&, int, const BattleConfig&) const;
    int modifySpeed(int speed) const;
    double physicalAttackMultiplier(const BattleConfig&) const;
    double catchBonus(const BattleConfig& config) const;
    bool curedBy(const Status& cure) const;
};
```

## IBattleController

Decide cosa fa il giocatore. **Lo scrivi tu.**

### Metodi

| Metodo | Quando |
|---|---|
| `chooseAction(battle)` | a ogni turno, una volta per posto attivo (`battle.actingSlot()`) |
| `chooseSwitch(battle)` | quando devi mandare un altro Pokémon |

Se l'azione non è valida viene richiesta di nuovo. Dopo 8 tentativi sbagliati di fila il motore lancia un errore.

### Dichiarazione

```cpp
class IBattleController {
public:
    BattleAction chooseAction(const Battle& battle);
    std::size_t chooseSwitch(const Battle& battle);
};

std::unique_ptr<IBattleController> createAiController(std::unique_ptr<IBattleAI> ai);
```

### Cosa puoi farci

Menu, comandi da rete, replay, giocatore automatico nei test.

### Sostituire

È fatto per questo. `createAiController(ia)` trasforma un'IA in controller.

## IBattleObserver

`onEvent(event)` riceve tutto ciò che succede. **Lo scrivi tu.**

### Dichiarazione

```cpp
class IBattleObserver {
public:
    void onEvent(const BattleEvent& event);
};
```

### Esempio

```cpp
class Sounds final : public IBattleObserver {
public:
    void onEvent(const BattleEvent& event) override {
        if (event.key() == "critical")
            std::cout << "BAM\n";
    }
};
```

### Cosa puoi farci

Testo, animazioni, suoni, log, statistiche. L'elenco delle chiavi è in [eventi di lotta](07-events.md#eventi-di-lotta).

## IBattleAI

Decide per l'avversario.

### Metodi

| Metodo | Fa |
|---|---|
| `chooseAction(battle, lato, posto)` | la mossa |
| `chooseSwitch(battle, lato)` | il sostituto |

Sono incluse `random`, `greedy` e `smart`.

### Dichiarazione

```cpp
class IBattleAI {
public:
    BattleAction chooseAction(const Battle& battle, std::size_t side, std::size_t slot);
    std::size_t chooseSwitch(const Battle& battle, std::size_t side);
};
```

## IBattleAIRegistry: `battleAis()`

### Metodi

| Metodo | Fa |
|---|---|
| `add(id, fabbrica)` | registra, e **sostituisce** se l'id esiste |
| `has(id)`, `ids()` | per sapere cosa c'è |
| `create(id)` | una nuova IA |

### Dichiarazione

```cpp
using BattleAiFactory =
    std::function<std::unique_ptr<IBattleAI>(const IDataRepository&, IRandom&)>;

class IBattleAIRegistry {
public:
    void add(std::string id, BattleAiFactory factory);
    bool has(std::string_view id) const;
    std::vector<std::string> ids() const;
    std::unique_ptr<IBattleAI> create(std::string_view id) const;
};
```

### Sostituire

**Sostituire un'IA:** scrivi la classe e registrala. Un allenatore la usa con `"ai": "first_move"` nel suo JSON. Se registri `"smart"`, cambi l'IA di tutti quelli che la usano.

```cpp
class FirstMoveAi final : public IBattleAI {
public:
    BattleAction chooseAction(const Battle& battle, std::size_t side,
                              std::size_t slot) override {
        const auto& moves = battle.active(side, slot).moves();
        for (std::size_t i = 0; i < moves.size(); ++i)
            if (moves[i].pp > 0)
                return BattleAction::fight(i);
        return BattleAction::fight(0);
    }

    std::size_t chooseSwitch(const Battle& battle, std::size_t side) override {
        return *battle.trainer(side).firstAbleIndex();
    }
};
```

```cpp
game.battleAis().add("first_move", [](const IDataRepository&, IRandom&) {
    return std::make_unique<FirstMoveAi>();
});
```

Registrala subito dopo `createGameContext()`.

## IBattleSessionService: `battleSessions()`

Serve quando il tuo gioco ha un ciclo a fotogrammi e non può restare fermo dentro `run`.

### Metodi

| Metodo | Fa |
|---|---|
| `wild(player, pokemon)` | lotta selvatica, con eventi di fine lotta |
| `trainer(player, id)` | allenatore sulla mappa, con `victory` |
| `start(player, avversari, fight)` | una lotta che costruisci tu |
| `menu(battle, posto, forzato)` | le scelte lecite, utile anche nel tuo controller |

La `IBattleSession` ha due metodi: `poll()` e `answer(azione)`. `poll` restituisce `BattleStep` (una frase e un cambiamento da animare), `BattlePrompt` (tocca a te) o `BattleFinished`.

### Dichiarazione

```cpp
class IBattleSessionService {
public:
    std::unique_ptr<IBattleSession>
    start(const Player& player, const std::vector<Pokemon>& foes, BattleFight fight) const;
    std::unique_ptr<IBattleSession> wild(Player& player, std::vector<Pokemon> wild) const;
    std::unique_ptr<IBattleSession> trainer(Player& player, std::string trainerId) const;

    BattleMenu menu(const Battle& battle, std::size_t slot, bool forcedSwitch) const;
};
```

### Esempio

```cpp
auto session = game.battleSessions().wild(player, {game.pokemonFactory().create("pidgey", 4)});
bool over = false;
while (!over) {
    auto update = session->poll();
    if (!update)
        continue;
    if (const auto* step = std::get_if<BattleStep>(&*update))
        std::cout << step->message << "\n";
    if (std::holds_alternative<BattlePrompt>(*update))
        session->answer(BattleAction::run());
    over = std::holds_alternative<BattleFinished>(*update);
}
```

La lotta gira su un altro thread. Anche i tuoi eventi eseguiti durante la lotta girano lì. Mentre la sessione è aperta non modificare il giocatore dal tuo thread, se non per rispondere. Distruggere la sessione interrompe la lotta.

### Sostituire

Con `start` passi la tua funzione di lotta, per esempio per aggiungere il meteo:

```cpp
std::vector<Pokemon> foes{game.pokemonFactory().create("geodude", 12)};
auto rainy = game.battleSessions().start(
    player, foes,
    [&game, &player, foes](IBattleController& controller, IBattleObserver& observer) {
        return game.battleEngine().run(
            BattleSetup::againstWild(player, foes).withWeather("rain"), controller, observer);
    });
```

### Usato dalla libreria da

Nessuno. Un involucro basta.
