# 5. Geschichte und Orte

[← Referenz](00-index.md)

Kapitel des Leitfadens: [Menschen, Orte und Geschichte](../guide/11-places-and-people.md).

**Auf dieser Seite**

| Eintrag | Wofür |
|---|---|
| [IStoryService: `story()`](#istoryservice-story) | Die Flags der Geschichte |
| [IQuestService: `quests()`](#iquestservice-quests) | Aufträge und Belohnungen |
| [IEventService: `events()`](#ieventservice-events) | Registriert, ersetzt und führt Events aus |
| [IDescriptiveEventService: `descriptiveEvents()`](#idescriptiveeventservice-descriptiveevents) | Szenen, die die Welt anhalten |
| [IShopService: `shops()`](#ishopservice-shops) | Kaufen und verkaufen |
| [ICenterService: `center()`](#icenterservice-center) | Pokémon-Center und PC |
| [IDefeatService: `defeat()`](#idefeatservice-defeat) | Was passiert, wenn du verlierst |
| [ITrainerEncounterService: `trainerEncounters()`](#itrainerencounterservice-trainerencounters) | Die Trainer auf der Karte |

## IStoryService: `story()`

### Methoden

| Methode | Tut |
|---|---|
| `has`, `set`, `clear` | ein Flag |
| `satisfied(player, voraussetzungen)` | alle wahr; `!flag` bedeutet „noch nicht“ |
| `defeatedFlag(trainerId)` | der Name des Sieg-Flags |

`set` und `clear` akzeptieren nur Flags, die in `config/world.json` deklariert sind. Ein neues Flag führt `story_flag_set` aus.

### Deklaration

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

### Beispiel

```cpp
if (!game.story().satisfied(player, {"!hall_of_fame"}))
    std::cout << "Du bist der Champion\n";
```

### Was du damit tun kannst

Gesperrte Straßen, verschlossene Türen, Dialoge, die sich ändern.

### Ersetzen

Nein.

### Von der Bibliothek benutzt in

Welt, Interaktionen, Events, Quests, Trainern.

## IQuestService: `quests()`

### Methoden

| Methode | Tut |
|---|---|
| `status(player, id)` | `Unavailable`, `Available`, `Active`, `Completable`, `Completed` |
| `objectives(player, id)` | die Ziele und ob sie erledigt sind |
| `start`, `complete` | von Hand: prüfen, dann das Event auslösen |
| `markStarted`, `grantRewards` | reine Aktionen, von den Events `quest_started` und `quest_completed` benutzt: markieren die Quest und übergeben die Belohnungen (Geld, Items, Flags) |
| `available`, `active`, `completed` | Listen |
| `advance(player)` | startet und schließt alles Mögliche ab |

Führt `quest_started` und `quest_completed` aus. Eine Belohnung, die nicht in den Beutel passt, landet in `notGiven`.

### Deklaration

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

### Beispiel

```cpp
QuestProgress progress = game.quests().advance(player);
for (const std::string& id : game.quests().active(player))
    for (const ObjectiveState& objective : game.quests().objectives(player, id))
        std::cout << (objective.done ? "[x] " : "[ ] ")
                  << game.localization().text(objective.textKey) << "\n";
```

### Was du damit tun kannst

Questtagebuch, Benachrichtigungen. Ohne `advance` kannst du sie von einem NPC von Hand annehmen lassen.

### Ersetzen

Die Quests stehen in `quests/*.json`. `complete` prüft, ob es möglich ist, dann übergibt das Event `quest_completed` die Belohnungen: Ersetze es für andere Belohnungen. Wenn du es ersetzt und die Standardbelohnungen behalten willst, rufe `quests().grantRewards(player, id)` auf: Es übergibt die Belohnungen und setzt das Flag `quest:<id>:completed`.

### Von der Bibliothek benutzt in

Keinem. Eine Hülle genügt.

## IEventService: `events()`

### Methoden

| Methode | Tut |
|---|---|
| `add(event)` | registriert; Fehler, wenn die Id schon existiert |
| `replace(event)` | registriert oder ersetzt |
| `has`, `missing()` | `missing` listet die von den Karten benutzten, nicht registrierten Events auf |
| `run(player, id, subject, index)` oder `run(player, id, EventPayload)` | führt aus; Fehler, wenn die Id nicht existiert |
| `onStep`, `onInteract` | welches Karten-Event ausgelöst wird |
| `hasRun`, `textKey` | ob es schon passiert ist, und der Schlüssel des Textes |
| `addObserver(funktion)`, `removeObserver(eintrag)` | hört **jedes** Event ab, auch die leeren. Die Funktion bekommt eine `EventNotice` (`id`, `subject`, `index`, `amount`) und den Spieler, **nachdem** das Event seinen Teil getan hat. Läuft auf dem Thread, der das Event ausgelöst hat |

### Deklaration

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

### Ersetzen

**Ein Event ersetzen:** `replace`. Siehe [Events](07-events.md).

```cpp
for (const std::string& id : game.events().missing())
    std::cout << "Es fehlt das Event " << id << "\n";
```

### Von der Bibliothek benutzt in

Fast allen Services. Der Service lässt sich nicht ersetzen, die einzelnen Events schon.

## IDescriptiveEventService: `descriptiveEvents()`

Szenen, die die Welt anhalten, in zwei Schritten.

### Methoden

| Methode | Tut |
|---|---|
| `add(szene)` | registriert; lässt sich nicht ersetzen |
| `start(player, id)` | ruft `prepare` auf |
| `execute(player)` | ruft `run` und dann `finish` auf |
| `then(id)`, `hasNext`, `startNext` | Kette von Szenen |
| `cancel()` | bricht alles ab |
| `active()`, `phase()`, `frozen()`, `hasRun` | Zustand |

### Deklaration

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

### Beispiel

```cpp
class Einleitung final : public IDescriptiveEvent {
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
game.descriptiveEvents().add(std::make_unique<Einleitung>());
game.descriptiveEvents().start(player, "intro");
game.descriptiveEvents().execute(player);
```

Zwischen `start` und `execute` steht die Welt still: Du zeigst die Szene in aller Ruhe.

### Von der Bibliothek benutzt in

`world()`, um die Bewegung zu sperren.

## IShopService: `shops()`

### Methoden

| Methode | Tut |
|---|---|
| `shopHere(player)` | der Laden des Gebäudes, in dem du bist |
| `sellPrice(item)` | Verkaufspreis |
| `canBuy`, `buy`, `canSell`, `sell` | geben ein `TradeResult` zurück |
| `settlePurchase`, `settleSale` | reine Aktionen: bewegen Geld und Items, ohne Prüfungen und ohne Events |

`buy` und `sell` prüfen, dann übernehmen die Events `shop_bought` und `shop_sold` den Austausch von Geld und Gegenständen, die `settlePurchase` und `settleSale` aufrufen. Ein eigenes Event kann also „die Standardarbeit und dann noch mehr“ tun, indem es genau diese aufruft.

### Deklaration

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

### Beispiel

```cpp
if (auto shop = game.shops().shopHere(player))
    for (const ShopEntry& entry : shop->get().stock)
        std::cout << entry.itemId << " " << entry.price << "\n";
if (game.shops().buy(player, "potion", 3) == TradeResult::NotEnoughMoney)
    std::cout << "Zu wenig Geld\n";
```

### Ersetzen

Waren und Preise in `shops/*.json`, Verkaufsprozentsatz in `config/world.json`. Der Austausch wird geändert, indem du `shop_bought` und `shop_sold` ersetzt. Um eine Aktion zu verbieten, benutze die [Hülle](00-index.md#die-hülle).

Zum Beispiel halber Preis, gespeichert in einem Flag:

```cpp
class Rabatt final : public IGameEvent {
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
game.events().replace(std::make_unique<Rabatt>());
player.setFlag("sale");
```

### Von der Bibliothek benutzt in

Keinem. Eine Hülle genügt.

## ICenterService: `center()`

Hat **drei Ebenen** von Methoden, wie jeder Service ([Erklärung](../guide/00-concepts.md#3-die-services-zwei-ebenen)).

### Methoden

| Ebene | Methoden | Tun |
|---|---|---|
| Prüfungen | `canHeal`, `canUsePc` | sagen, ob du in einem Gebäude mit diesem Dienst bist |
| Einstiegspunkte | `heal`, `openPc`, `deposit`, `withdraw` | prüfen und **lösen das Event aus** |
| reine Aktionen | `restore`, `store`, `fetch`, `openStorage`, `selectBox` | handeln, ohne Prüfungen und ohne Events |
| Lesezugriffe | `currentBox`, `boxContents` | keine Änderung |
| Gegenstände | `receiveItem` | legt ein Item in den Beutel oder den PC |

| Einstiegspunkt | Event | Aktion, die es ausführt |
|---|---|---|
| `heal` | `center_healed` | `restore`: heilt das Team und merkt sich das Center |
| `openPc` | `pc_opened` | `openStorage`: wählt die Box mit Platz (die aktuelle, dann die nächste) |
| `deposit(player, teamIndex)` | `pc_deposit` | `store`: verschiebt das Pokémon in eine Box |
| `withdraw(player, box, feld)` | `pc_withdraw` | `fetch`: verschiebt das Pokémon aus der Box ins Team |

`receiveItem(player, item, menge)` gibt ein `ItemDestination` zurück: `Bag` (in den Beutel), `Pc` (in das Lager `player.pcItems()`, weil der Beutel voll war) oder `None` (passte nirgends hinein). Das ist es, was das Event `item_found` tut.

Um den PC zu zeichnen: `boxContents(player, box)` liefert einen `std::vector<PcSlotView>` mit `slot`, `speciesId`, `nickname` und `level` jedes belegten Feldes; `currentBox` sagt, welche Box offen ist, und `selectBox` wechselt sie (`std::out_of_range`, wenn sie nicht existiert).

### Deklaration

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

### Beispiel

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

### Ersetzen

`heal`, `deposit` und `withdraw` prüfen den Platz, dann handelt das Event. Ersetze `center_healed` für eine kostenpflichtige Heilung, `pc_deposit` oder `pc_withdraw` für Regeln zum PC, `pc_opened`, um beim Öffnen eine andere Box zu wählen, `item_found` für ein anderes Schicksal der Gegenstände. In `pc_withdraw` ist `index` die Box und `amount` das Feld. Welche Gebäude heilen, wird in `buildings/*.json` entschieden.

### Von der Bibliothek benutzt in

Erkundung (`view().canHeal`) und dem Event `item_found`.

## IDefeatService: `defeat()`

`resolve(player, ergebnis)` handelt nur, wenn du verloren hast. `handleDefeat(player)` handelt immer. Beide führen das Event `defeat` aus und sagen, wie viel du verloren hast und wo du bist.

### Deklaration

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

### Beispiel

```cpp
if (auto defeat = game.defeat().resolve(player, BattleOutcome::Lost))
    std::cout << defeat->moneyLost << "\n";
```

### Ersetzen

Prozentsatz, Maximum und Ziel in `config/world.json`. Für andere Regeln ersetze das Event `defeat`.

### Von der Bibliothek benutzt in

Keinem. Eine Hülle genügt.

## ITrainerEncounterService: `trainerEncounters()`

### Methoden

| Methode | Tut |
|---|---|
| `spotter(player)` | wer dich sieht |
| `isActive`, `defeated`, `canChallenge` | Zustand |
| `challenge(player, id, controller, observer)` | Kampf, mit `trainer_challenged` und `victory` |

### Deklaration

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

### Beispiel

```cpp
auto automatic = createAiController(game.battleAis().create("greedy"));
if (auto id = game.trainerEncounters().spotter(player))
    game.trainerEncounters().challenge(player, *id, *automatic);
```

### Ersetzen

Position, Sicht, Orden und Flags stehen auf der Karte. Um zu ändern, was nach dem Sieg passiert, ersetze `victory`.

### Von der Bibliothek benutzt in

Erkundung und Kampfsitzungen.
