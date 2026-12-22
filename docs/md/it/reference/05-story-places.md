# 5. Storia e posti

[← Reference](00-index.md)

Capitolo della guida: [Persone, posti e storia](../guide/11-places-and-people.md).

**In questa pagina**

| Voce | A cosa serve |
|---|---|
| [IStoryService: `story()`](#istoryservice-story) | I flag della storia |
| [IQuestService: `quests()`](#iquestservice-quests) | Missioni e premi |
| [IEventService: `events()`](#ieventservice-events) | Registra, sostituisce ed esegue eventi |
| [IDescriptiveEventService: `descriptiveEvents()`](#idescriptiveeventservice-descriptiveevents) | Scene che fermano il mondo |
| [IShopService: `shops()`](#ishopservice-shops) | Comprare e vendere |
| [ICenterService: `center()`](#icenterservice-center) | Centro Pokémon e PC |
| [IDefeatService: `defeat()`](#idefeatservice-defeat) | Cosa succede se perdi |
| [ITrainerEncounterService: `trainerEncounters()`](#itrainerencounterservice-trainerencounters) | Gli allenatori sulla mappa |

## IStoryService: `story()`

### Metodi

| Metodo | Fa |
|---|---|
| `has`, `set`, `clear` | un flag |
| `satisfied(player, requisiti)` | tutti veri; `!flag` significa "non ancora" |
| `defeatedFlag(idAllenatore)` | il nome del flag di vittoria |

`set` e `clear` accettano solo flag dichiarati in `config/world.json`. Un flag nuovo esegue `story_flag_set`.

### Dichiarazione

```cpp
class IStoryService {
public:
    bool has(const Player& player, std::string_view flag) const;
    void set(Player& player, std::string_view flag) const;
    void clear(Player& player, std::string_view flag) const;

    bool satisfied(const Player& player, const std::vector<std::string>& requirements) const;

    std::string defeatedFlag(std::string_view trainerId) const;
};
```

### Esempio

```cpp
if (!game.story().satisfied(player, {"!hall_of_fame"}))
    std::cout << "Sei il campione\n";
```

### Cosa puoi farci

Strade bloccate, porte chiuse, dialoghi che cambiano.

### Sostituire

No.

### Usato dalla libreria da

Mondo, interazioni, eventi, quest, allenatori.

## IQuestService: `quests()`

### Metodi

| Metodo | Fa |
|---|---|
| `status(player, id)` | `Unavailable`, `Available`, `Active`, `Completable`, `Completed` |
| `objectives(player, id)` | gli obiettivi e se sono fatti |
| `start`, `complete` | a mano: controllano, poi fanno partire l'evento |
| `markStarted`, `grantRewards` | azioni pure, usate dagli eventi `quest_started` e `quest_completed`: segnano la quest e consegnano i premi (soldi, strumenti, flag) |
| `available`, `active`, `completed` | elenchi |
| `advance(player)` | avvia e completa tutto il possibile |

Esegue `quest_started` e `quest_completed`. Un premio che non sta nello zaino finisce in `notGiven`.

### Dichiarazione

```cpp
enum class QuestStatus { Unavailable, Available, Active, Completable, Completed };

struct ObjectiveState {
    std::string id;
    std::string textKey;
    bool done = false;
};

struct QuestReward {
    int money = 0;
    std::vector<QuestItemReward> items;
    std::vector<QuestItemReward> notGiven;
};

struct CompletedQuest {
    std::string id;
    QuestReward reward;
};

struct QuestProgress {
    std::vector<std::string> started;
    std::vector<CompletedQuest> completed;

    bool empty() const noexcept {
        return started.empty() && completed.empty();
    }
};

class IQuestService {
public:
    QuestStatus status(const Player& player, std::string_view questId) const;
    std::vector<ObjectiveState> objectives(const Player& player,
                                           std::string_view questId) const;

    void start(Player& player, std::string_view questId) const;
    QuestReward complete(Player& player, std::string_view questId) const;
    void markStarted(Player& player, std::string_view questId) const;
    void grantRewards(Player& player, std::string_view questId) const;

    std::vector<std::string> available(const Player& player) const;
    std::vector<std::string> active(const Player& player) const;
    std::vector<std::string> completed(const Player& player) const;

    QuestProgress advance(Player& player) const;
};
```

### Esempio

```cpp
QuestProgress progress = game.quests().advance(player);
for (const std::string& id : game.quests().active(player))
    for (const ObjectiveState& objective : game.quests().objectives(player, id))
        std::cout << (objective.done ? "[x] " : "[ ] ")
                  << game.localization().text(objective.textKey) << "\n";
```

### Cosa puoi farci

Diario delle missioni, notifiche. Senza `advance` puoi farle accettare a mano da un NPC.

### Sostituire

Le quest stanno in `quests/*.json`. `complete` controlla che si possa, poi i premi li consegna l'evento `quest_completed`: sostituiscilo per premi diversi. Se lo sostituisci e vuoi tenere i premi standard, chiama `quests().grantRewards(player, id)`: consegna i premi e imposta il flag `quest:<id>:completed`.

### Usato dalla libreria da

Nessuno. Un involucro basta.

## IEventService: `events()`

### Metodi

| Metodo | Fa |
|---|---|
| `add(evento)` | registra; errore se l'id c'è già |
| `replace(evento)` | registra o sostituisce |
| `has`, `missing()` | `missing` elenca gli eventi usati dalle mappe e non registrati |
| `run(player, id, soggetto, indice)` o `run(player, id, EventPayload)` | esegue; errore se l'id non esiste |
| `onStep`, `onInteract` | quale evento di mappa scatta |
| `hasRun`, `textKey` | se è già successo, e la chiave del testo |
| `addObserver(funzione)`, `removeObserver(voce)` | ascolta **ogni** evento, anche quelli vuoti. La funzione riceve un `EventNotice` (`id`, `subject`, `index`, `amount`) e il giocatore, **dopo** che l'evento ha fatto la sua parte. Gira sul thread che ha lanciato l'evento |

### Dichiarazione

```cpp
struct EventNotice {
    std::string id;
    std::string subject;
    std::size_t index = kNoPartyIndex;
    int amount = 0;
};

using EventObserver = std::function<void(const EventNotice&, const Player&)>;

class IEventService {
public:
    void add(std::unique_ptr<IGameEvent> event);
    void replace(std::unique_ptr<IGameEvent> event);
    bool has(std::string_view eventId) const;
    std::vector<std::string> missing() const;

    std::optional<std::string> onStep(const Player& player) const;
    std::optional<std::string> onInteract(const Player& player, Direction direction) const;

    std::optional<std::string> onInteract(const Player& player) const;

    void run(Player& player, std::string_view eventId, EventPayload payload);
    void run(Player& player, std::string_view eventId);
    void run(Player& player, std::string_view eventId, std::string subject);
    void run(Player& player, std::string_view eventId, std::string subject, std::size_t index);
    std::string textKey(std::string_view eventId) const;
    int addObserver(EventObserver observer);
    void removeObserver(int handle);
    bool hasRun(const Player& player, std::string_view eventId) const;
};
```

### Sostituire

**Sostituire un evento:** `replace`. Vedi [eventi](07-events.md).

```cpp
for (const std::string& id : game.events().missing())
    std::cout << "Manca l'evento " << id << "\n";
```

### Usato dalla libreria da

Quasi tutti i servizi. Il servizio non si sostituisce, i singoli eventi sì.

## IDescriptiveEventService: `descriptiveEvents()`

Scene che fermano il mondo, in due tempi.

### Metodi

| Metodo | Fa |
|---|---|
| `add(scena)` | registra; non si può sostituire |
| `start(player, id)` | chiama `prepare` |
| `execute(player)` | chiama `run` poi `finish` |
| `then(id)`, `hasNext`, `startNext` | catena di scene |
| `cancel()` | annulla tutto |
| `active()`, `phase()`, `frozen()`, `hasRun` | stato |

### Dichiarazione

```cpp
enum class DescriptivePhase { Idle, Prepared };

class IDescriptiveEventService {
public:
    void add(std::unique_ptr<IDescriptiveEvent> event);
    bool has(std::string_view eventId) const;

    void start(Player& player, std::string_view eventId);
    void execute(Player& player);
    void cancel();

    void then(std::string_view eventId);
    bool hasNext() const;
    void startNext(Player& player);

    DescriptivePhase phase() const;
    std::optional<std::string> active() const;
    bool frozen() const;

    bool hasRun(const Player& player, std::string_view eventId) const;
};
```

### Esempio

```cpp
class Intro final : public IDescriptiveEvent {
public:
    std::string id() const override {
        return "intro";
    }

    void run(DescriptiveContext& context) override {
        context.player.addMoney(100);
    }
};
```

```cpp
game.descriptiveEvents().add(std::make_unique<Intro>());
game.descriptiveEvents().start(player, "intro");
game.descriptiveEvents().execute(player);
```

Tra `start` ed `execute` il mondo è fermo: mostri la scena con calma.

### Usato dalla libreria da

`world()`, per bloccare il movimento.

## IShopService: `shops()`

### Metodi

| Metodo | Fa |
|---|---|
| `shopHere(player)` | il negozio dell'edificio in cui sei |
| `sellPrice(strumento)` | prezzo di vendita |
| `canBuy`, `buy`, `canSell`, `sell` | restituiscono un `TradeResult` |
| `settlePurchase`, `settleSale` | azioni pure: muovono soldi e strumenti, senza controlli né eventi |

`buy` e `sell` controllano, poi lo scambio di soldi e oggetti lo fanno gli eventi `shop_bought` e `shop_sold`, che chiamano `settlePurchase` e `settleSale`. Quindi un tuo evento può fare «il lavoro standard e poi altro» chiamando proprio quelle.

### Dichiarazione

```cpp
enum class TradeResult {
    Ok,
    NotHere,
    NotInStock,
    NotEnoughMoney,
    BagFull,
    NotSellable,
    NotInBag,
    InvalidQuantity
};

class IShopService {
public:
    OptionalRef<const ShopData> shopHere(const Player& player) const;

    int sellPrice(std::string_view itemId) const;

    TradeResult canBuy(const Player& player, std::string_view itemId, int quantity) const;
    TradeResult buy(Player& player, std::string_view itemId, int quantity) const;

    TradeResult canSell(const Player& player, std::string_view itemId, int quantity) const;
    TradeResult sell(Player& player, std::string_view itemId, int quantity) const;
    void settlePurchase(Player& player, std::string_view itemId, int quantity) const;
    void settleSale(Player& player, std::string_view itemId, int quantity) const;
};
```

### Esempio

```cpp
if (auto shop = game.shops().shopHere(player))
    for (const ShopEntry& entry : shop->get().stock)
        std::cout << entry.itemId << " " << entry.price << "\n";
if (game.shops().buy(player, "potion", 3) == TradeResult::NotEnoughMoney)
    std::cout << "Pochi soldi\n";
```

### Sostituire

Merce e prezzi in `shops/*.json`, percentuale di vendita in `config/world.json`. Lo scambio si cambia sostituendo `shop_bought` e `shop_sold`. Per vietare un'azione usa l'[involucro](00-index.md#linvolucro).

Per esempio, metà prezzo il giorno 0 di gioco, salvato in un flag:

```cpp
class Discount final : public IGameEvent {
public:
    std::string id() const override {
        return ShopBoughtEvent::kId;
    }

    void run(EventContext& context) override {
        const auto shop = context.game.shops().shopHere(context.player);
        if (!shop)
            return;
        for (const ShopEntry& entry : shop->get().stock)
            if (entry.itemId == context.subject) {
                const int price = entry.price * context.amount;
                context.player.spendMoney(context.player.hasFlag("sale") ? price / 2 : price);
                context.player.bag().add(context.subject, context.amount);
            }
    }
};
```

```cpp
game.events().replace(std::make_unique<Discount>());
player.setFlag("sale");
```

### Usato dalla libreria da

Nessuno. Un involucro basta.

## ICenterService: `center()`

Ha **tre livelli** di metodi, come ogni servizio ([spiegazione](../guide/00-concepts.md#3-i-servizi-due-livelli)).

### Metodi

| Livello | Metodi | Fanno |
|---|---|---|
| controlli | `canHeal`, `canUsePc` | dicono se sei in un edificio con quel servizio |
| punti d'ingresso | `heal`, `openPc`, `deposit`, `withdraw` | controllano e **fanno partire l'evento** |
| azioni pure | `restore`, `store`, `fetch`, `openStorage`, `selectBox` | agiscono, senza controlli né eventi |
| letture | `currentBox`, `boxContents` | nessun cambiamento |
| oggetti | `receiveItem` | mette uno strumento nello zaino o nel PC |

| Punto d'ingresso | Evento | Azione che esegue |
|---|---|---|
| `heal` | `center_healed` | `restore`: cura la squadra e ricorda il Centro |
| `openPc` | `pc_opened` | `openStorage`: sceglie il box con posto (quello attuale, poi il successivo) |
| `deposit(player, indiceSquadra)` | `pc_deposit` | `store`: sposta il Pokémon in un box |
| `withdraw(player, box, casella)` | `pc_withdraw` | `fetch`: sposta il Pokémon dal box alla squadra |

`receiveItem(player, strumento, quantità)` ritorna un `ItemDestination`: `Bag` (nello zaino), `Pc` (nel deposito `player.pcItems()`, perché lo zaino era pieno) oppure `None` (non c'entrava da nessuna parte). È ciò che fa l'evento `item_found`.

Per disegnare il PC: `boxContents(player, box)` dà un `std::vector<PcSlotView>` con `slot`, `speciesId`, `nickname` e `level` di ogni casella occupata; `currentBox` dice quale box è aperto e `selectBox` lo cambia (`std::out_of_range` se non esiste).

### Dichiarazione

```cpp
class ICenterService {
public:
    bool canHeal(const Player& player) const;
    void heal(Player& player) const;

    bool canUsePc(const Player& player) const;
    void openPc(Player& player) const;
    bool deposit(Player& player, std::size_t partyIndex) const;
    bool withdraw(Player& player, std::size_t box, std::size_t slot) const;

    void restore(Player& player) const;
    bool store(Player& player, std::size_t partyIndex) const;
    bool fetch(Player& player, std::size_t box, std::size_t slot) const;
    std::size_t currentBox(const Player& player) const;
    void selectBox(Player& player, std::size_t box) const;
    std::vector<PcSlotView> boxContents(const Player& player, std::size_t box) const;
    void openStorage(Player& player) const;
    ItemDestination receiveItem(Player& player, std::string_view itemId, int quantity) const;
};
```

### Esempio

```cpp
if (game.center().canHeal(player))
    game.center().heal(player);
if (game.center().canUsePc(player)) {
    game.center().openPc(player);
    const std::size_t box = game.center().currentBox(player);
    for (const PcSlotView& slot : game.center().boxContents(player, box))
        std::cout << slot.slot << ": " << slot.nickname << " Lv." << slot.level << "\n";
    game.center().withdraw(player, box, 0);
}
```

### Sostituire

`heal`, `deposit` e `withdraw` controllano il posto, poi agisce l'evento. Sostituisci `center_healed` per una cura a pagamento, `pc_deposit` o `pc_withdraw` per regole sul PC, `pc_opened` per scegliere un altro box all'apertura, `item_found` per un altro destino degli oggetti. In `pc_withdraw`, `index` è il box e `amount` la casella. Quali edifici curano si decide in `buildings/*.json`.

### Usato dalla libreria da

Esplorazione (`view().canHeal`) e dall'evento `item_found`.

## IDefeatService: `defeat()`

`resolve(player, esito)` agisce solo se hai perso. `handleDefeat(player)` agisce sempre. Entrambi eseguono l'evento `defeat` e dicono quanto hai perso e dove sei.

### Dichiarazione

```cpp
struct DefeatResult {
    int moneyLost = 0;
    Location destination;
    bool atLastCenter = false;
};

class IDefeatService {
public:
    DefeatResult handleDefeat(Player& player) const;
    std::optional<DefeatResult> resolve(Player& player, BattleOutcome outcome) const;
};
```

### Esempio

```cpp
if (auto defeat = game.defeat().resolve(player, BattleOutcome::Lost))
    std::cout << defeat->moneyLost << "\n";
```

### Sostituire

Percentuale, massimo e destinazione in `config/world.json`. Per altre regole sostituisci l'evento `defeat`.

### Usato dalla libreria da

Nessuno. Un involucro basta.

## ITrainerEncounterService: `trainerEncounters()`

### Metodi

| Metodo | Fa |
|---|---|
| `spotter(player)` | chi ti vede |
| `isActive`, `defeated`, `canChallenge` | stato |
| `challenge(player, id, controller, observer)` | lotta, con `trainer_challenged` e `victory` |

### Dichiarazione

```cpp
class ITrainerEncounterService {
public:
    bool isActive(const Player& player, const TrainerPlacement& placement) const;
    bool defeated(const Player& player, std::string_view trainerId) const;

    std::optional<std::string> spotter(const Player& player) const;

    bool canChallenge(const Player& player, std::string_view trainerId) const;
    BattleOutcome challenge(Player& player, std::string_view trainerId,
                            IBattleController& controller, IBattleObserver& observer) const;
    BattleOutcome challenge(Player& player, std::string_view trainerId,
                            IBattleController& controller) const;
};
```

### Esempio

```cpp
auto automatic = createAiController(game.battleAis().create("greedy"));
if (auto id = game.trainerEncounters().spotter(player))
    game.trainerEncounters().challenge(player, *id, *automatic);
```

### Sostituire

Posizione, vista, medaglia e flag stanno nella mappa. Per cambiare cosa succede dopo la vittoria sostituisci `victory`.

### Usato dalla libreria da

Esplorazione e sessioni di lotta.
