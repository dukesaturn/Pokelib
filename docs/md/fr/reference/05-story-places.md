# 5. Histoire et lieux

[← Référence](00-index.md)

Chapitre du guide : [Personnages, lieux et histoire](../guide/11-places-and-people.md).

**Dans cette page**

| Entrée | À quoi elle sert |
|---|---|
| [IStoryService : `story()`](#istoryservice--story) | Les drapeaux de l'histoire |
| [IQuestService : `quests()`](#iquestservice--quests) | Missions et récompenses |
| [IEventService : `events()`](#ieventservice--events) | Enregistre, remplace et exécute des événements |
| [IDescriptiveEventService : `descriptiveEvents()`](#idescriptiveeventservice--descriptiveevents) | Scènes qui figent le monde |
| [IShopService : `shops()`](#ishopservice--shops) | Acheter et vendre |
| [ICenterService : `center()`](#icenterservice--center) | Centre Pokémon et PC |
| [IDefeatService : `defeat()`](#idefeatservice--defeat) | Ce qui se passe si tu perds |
| [ITrainerEncounterService : `trainerEncounters()`](#itrainerencounterservice--trainerencounters) | Les dresseurs sur la carte |

## IStoryService : `story()`

### Méthodes

| Méthode | Fait |
|---|---|
| `has`, `set`, `clear` | un drapeau |
| `satisfied(player, conditions)` | tous vrais ; `!flag` signifie « pas encore » |
| `defeatedFlag(idDresseur)` | le nom du drapeau de victoire |

`set` et `clear` n'acceptent que des drapeaux déclarés dans `config/world.json`. Un nouveau drapeau exécute `story_flag_set`.

### Déclaration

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

### Exemple

```cpp
if (!game.story().satisfied(player, {"!hall_of_fame"}))
    std::cout << "Tu es le champion\n";
```

### Ce que tu peux en faire

Routes bloquées, portes fermées, dialogues qui changent.

### Remplacer

Non.

### Utilisé par la bibliothèque dans

Monde, interactions, événements, quêtes, dresseurs.

## IQuestService : `quests()`

### Méthodes

| Méthode | Fait |
|---|---|
| `status(player, id)` | `Unavailable`, `Available`, `Active`, `Completable`, `Completed` |
| `objectives(player, id)` | les objectifs et s'ils sont faits |
| `start`, `complete` | à la main : ils vérifient, puis font partir l'événement |
| `markStarted`, `grantRewards` | actions pures, utilisées par les événements `quest_started` et `quest_completed` : marquent la quête et remettent les récompenses (argent, objets, drapeaux) |
| `available`, `active`, `completed` | listes |
| `advance(player)` | démarre et termine tout ce qui est possible |

Exécute `quest_started` et `quest_completed`. Une récompense qui ne tient pas dans le sac finit dans `notGiven`.

### Déclaration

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

### Exemple

```cpp
QuestProgress progress = game.quests().advance(player);
for (const std::string& id : game.quests().active(player))
    for (const ObjectiveState& objective : game.quests().objectives(player, id))
        std::cout << (objective.done ? "[x] " : "[ ] ")
                  << game.localization().text(objective.textKey) << "\n";
```

### Ce que tu peux en faire

Journal des missions, notifications. Sans `advance`, tu peux les faire accepter à la main par un PNJ.

### Remplacer

Les quêtes sont dans `quests/*.json`. `complete` vérifie que c'est possible, puis les récompenses sont remises par l'événement `quest_completed` : remplace-le pour d'autres récompenses. Si tu le remplaces et que tu veux garder les récompenses standard, appelle `quests().grantRewards(player, id)` : il remet les récompenses et positionne le drapeau `quest:<id>:completed`.

### Utilisé par la bibliothèque dans

Personne. Une enveloppe suffit.

## IEventService : `events()`

### Méthodes

| Méthode | Fait |
|---|---|
| `add(événement)` | enregistre ; erreur si l'id existe déjà |
| `replace(événement)` | enregistre ou remplace |
| `has`, `missing()` | `missing` liste les événements utilisés par les cartes et non enregistrés |
| `run(player, id, sujet, indice)` ou `run(player, id, EventPayload)` | exécute ; erreur si l'id n'existe pas |
| `onStep`, `onInteract` | quel événement de carte se déclenche |
| `hasRun`, `textKey` | si c'est déjà arrivé, et la clé du texte |
| `addObserver(fonction)`, `removeObserver(abonnement)` | écoute **chaque** événement, même les vides. La fonction reçoit un `EventNotice` (`id`, `subject`, `index`, `amount`) et le joueur, **après** que l'événement a fait sa part. Tourne sur le thread qui a lancé l'événement |

### Déclaration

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

### Remplacer

**Remplacer un événement :** `replace`. Vois [événements](07-events.md).

```cpp
for (const std::string& id : game.events().missing())
    std::cout << "Il manque l'événement " << id << "\n";
```

### Utilisé par la bibliothèque dans

Presque tous les services. Le service ne se remplace pas, les événements un par un si.

## IDescriptiveEventService : `descriptiveEvents()`

Scènes qui figent le monde, en deux temps.

### Méthodes

| Méthode | Fait |
|---|---|
| `add(scène)` | enregistre ; on ne peut pas remplacer |
| `start(player, id)` | appelle `prepare` |
| `execute(player)` | appelle `run` puis `finish` |
| `then(id)`, `hasNext`, `startNext` | chaîne de scènes |
| `cancel()` | annule tout |
| `active()`, `phase()`, `frozen()`, `hasRun` | état |

### Déclaration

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

### Exemple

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

Entre `start` et `execute` le monde est figé : tu montres la scène tranquillement.

### Utilisé par la bibliothèque dans

`world()`, pour bloquer le mouvement.

## IShopService : `shops()`

### Méthodes

| Méthode | Fait |
|---|---|
| `shopHere(player)` | la boutique du bâtiment où tu es |
| `sellPrice(objet)` | prix de vente |
| `canBuy`, `buy`, `canSell`, `sell` | renvoient un `TradeResult` |
| `settlePurchase`, `settleSale` | actions pures : déplacent argent et objets, sans vérifications ni événements |

`buy` et `sell` vérifient, puis l'échange d'argent et d'objets est fait par les événements `shop_bought` et `shop_sold`, qui appellent `settlePurchase` et `settleSale`. Donc un événement à toi peut faire « le travail standard puis autre chose » en appelant justement celles-là.

### Déclaration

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

### Exemple

```cpp
if (auto shop = game.shops().shopHere(player))
    for (const ShopEntry& entry : shop->get().stock)
        std::cout << entry.itemId << " " << entry.price << "\n";
if (game.shops().buy(player, "potion", 3) == TradeResult::NotEnoughMoney)
    std::cout << "Pas assez d'argent\n";
```

### Remplacer

Marchandises et prix dans `shops/*.json`, pourcentage de vente dans `config/world.json`. L'échange se change en remplaçant `shop_bought` et `shop_sold`. Pour interdire une action, utilise l'[enveloppe](00-index.md#lenveloppe).

Par exemple, moitié prix le jour 0 du jeu, noté dans un drapeau :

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

### Utilisé par la bibliothèque dans

Personne. Une enveloppe suffit.

## ICenterService : `center()`

Il a **trois niveaux** de méthodes, comme chaque service ([explication](../guide/00-concepts.md#3-les-services--deux-niveaux)).

### Méthodes

| Niveau | Méthodes | Font |
|---|---|---|
| vérifications | `canHeal`, `canUsePc` | disent si tu es dans un bâtiment avec ce service |
| points d'entrée | `heal`, `openPc`, `deposit`, `withdraw` | vérifient et **font partir l'événement** |
| actions pures | `restore`, `store`, `fetch`, `openStorage`, `selectBox` | agissent, sans vérifications ni événements |
| lectures | `currentBox`, `boxContents` | aucun changement |
| objets | `receiveItem` | met un objet dans le sac ou dans le PC |

| Point d'entrée | Événement | Action qu'il exécute |
|---|---|---|
| `heal` | `center_healed` | `restore` : soigne l'équipe et mémorise le Centre |
| `openPc` | `pc_opened` | `openStorage` : choisit la boîte avec de la place (l'actuelle, puis la suivante) |
| `deposit(player, indiceÉquipe)` | `pc_deposit` | `store` : déplace le Pokémon dans une boîte |
| `withdraw(player, boîte, case)` | `pc_withdraw` | `fetch` : déplace le Pokémon de la boîte vers l'équipe |

`receiveItem(player, objet, quantité)` renvoie un `ItemDestination` : `Bag` (dans le sac), `Pc` (dans le dépôt `player.pcItems()`, parce que le sac était plein) ou `None` (ne rentrait nulle part). C'est ce que fait l'événement `item_found`.

Pour dessiner le PC : `boxContents(player, box)` donne un `std::vector<PcSlotView>` avec `slot`, `speciesId`, `nickname` et `level` de chaque case occupée ; `currentBox` dit quelle boîte est ouverte et `selectBox` la change (`std::out_of_range` si elle n'existe pas).

### Déclaration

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

### Exemple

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

### Remplacer

`heal`, `deposit` et `withdraw` vérifient la place, puis l'événement agit. Remplace `center_healed` pour des soins payants, `pc_deposit` ou `pc_withdraw` pour des règles sur le PC, `pc_opened` pour choisir une autre boîte à l'ouverture, `item_found` pour une autre destination des objets. Dans `pc_withdraw`, `index` est la boîte et `amount` la case. Quels bâtiments soignent se décide dans `buildings/*.json`.

### Utilisé par la bibliothèque dans

Exploration (`view().canHeal`) et par l'événement `item_found`.

## IDefeatService : `defeat()`

`resolve(player, issue)` n'agit que si tu as perdu. `handleDefeat(player)` agit toujours. Les deux exécutent l'événement `defeat` et disent combien tu as perdu et où tu es.

### Déclaration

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

### Exemple

```cpp
if (auto defeat = game.defeat().resolve(player, BattleOutcome::Lost))
    std::cout << defeat->moneyLost << "\n";
```

### Remplacer

Pourcentage, maximum et destination dans `config/world.json`. Pour d'autres règles, remplace l'événement `defeat`.

### Utilisé par la bibliothèque dans

Personne. Une enveloppe suffit.

## ITrainerEncounterService : `trainerEncounters()`

### Méthodes

| Méthode | Fait |
|---|---|
| `spotter(player)` | qui te voit |
| `isActive`, `defeated`, `canChallenge` | état |
| `challenge(player, id, controller, observer)` | combat, avec `trainer_challenged` et `victory` |

### Déclaration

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

### Exemple

```cpp
auto automatic = createAiController(game.battleAis().create("greedy"));
if (auto id = game.trainerEncounters().spotter(player))
    game.trainerEncounters().challenge(player, *id, *automatic);
```

### Remplacer

Position, vue, badge et drapeaux sont dans la carte. Pour changer ce qui se passe après la victoire, remplace `victory`.

### Utilisé par la bibliothèque dans

Exploration et sessions de combat.
