# 5. Historia y lugares

[← Referencia](00-index.md)

Capítulo de la guía: [Personas, lugares e historia](../guide/11-places-and-people.md).

**En esta página**

| Entrada | Para qué sirve |
|---|---|
| [IStoryService: `story()`](#istoryservice-story) | Los flags de la historia |
| [IQuestService: `quests()`](#iquestservice-quests) | Misiones y premios |
| [IEventService: `events()`](#ieventservice-events) | Registra, sustituye y ejecuta eventos |
| [IDescriptiveEventService: `descriptiveEvents()`](#idescriptiveeventservice-descriptiveevents) | Escenas que detienen el mundo |
| [IShopService: `shops()`](#ishopservice-shops) | Comprar y vender |
| [ICenterService: `center()`](#icenterservice-center) | Centro Pokémon y PC |
| [IDefeatService: `defeat()`](#idefeatservice-defeat) | Qué ocurre si pierdes |
| [ITrainerEncounterService: `trainerEncounters()`](#itrainerencounterservice-trainerencounters) | Los entrenadores en el mapa |

## IStoryService: `story()`

### Métodos

| Método | Hace |
|---|---|
| `has`, `set`, `clear` | un flag |
| `satisfied(player, requisitos)` | todos verdaderos; `!flag` significa «todavía no» |
| `defeatedFlag(idEntrenador)` | el nombre del flag de victoria |

`set` y `clear` aceptan solo flags declarados en `config/world.json`. Un flag nuevo ejecuta `story_flag_set`.

### Declaración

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

### Ejemplo

```cpp
if (!game.story().satisfied(player, {"!hall_of_fame"}))
    std::cout << "Eres el campeón\n";
```

### Qué puedes hacer

Caminos bloqueados, puertas cerradas, diálogos que cambian.

### Sustituir

No.

### Usado por la biblioteca en

Mundo, interacciones, eventos, misiones, entrenadores.

## IQuestService: `quests()`

### Métodos

| Método | Hace |
|---|---|
| `status(player, id)` | `Unavailable`, `Available`, `Active`, `Completable`, `Completed` |
| `objectives(player, id)` | los objetivos y si están hechos |
| `start`, `complete` | a mano: comprueban, después lanzan el evento |
| `markStarted`, `grantRewards` | acciones puras, usadas por los eventos `quest_started` y `quest_completed`: marcan la misión y entregan los premios (dinero, objetos, flags) |
| `available`, `active`, `completed` | listas |
| `advance(player)` | inicia y completa todo lo posible |

Ejecuta `quest_started` y `quest_completed`. Un premio que no cabe en la mochila acaba en `notGiven`.

### Declaración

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

### Ejemplo

```cpp
QuestProgress progress = game.quests().advance(player);
for (const std::string& id : game.quests().active(player))
    for (const ObjectiveState& objective : game.quests().objectives(player, id))
        std::cout << (objective.done ? "[x] " : "[ ] ")
                  << game.localization().text(objective.textKey) << "\n";
```

### Qué puedes hacer

Diario de misiones, notificaciones. Sin `advance` puedes hacer que las acepte a mano un NPC.

### Sustituir

Las misiones están en `quests/*.json`. `complete` comprueba que se pueda, y después los premios los entrega el evento `quest_completed`: sustitúyelo para premios distintos. Si lo sustituyes y quieres conservar los premios estándar, llama a `quests().grantRewards(player, id)`: entrega los premios y establece el flag `quest:<id>:completed`.

### Usado por la biblioteca en

Nadie. Un envoltorio basta.

## IEventService: `events()`

### Métodos

| Método | Hace |
|---|---|
| `add(evento)` | registra; error si el id ya existe |
| `replace(evento)` | registra o sustituye |
| `has`, `missing()` | `missing` enumera los eventos usados por los mapas y no registrados |
| `run(player, id, sujeto, índice)` o `run(player, id, EventPayload)` | ejecuta; error si el id no existe |
| `onStep`, `onInteract` | qué evento de mapa se activa |
| `hasRun`, `textKey` | si ya ha ocurrido, y la clave del texto |
| `addObserver(función)`, `removeObserver(entrada)` | escucha **cada** evento, también los vacíos. La función recibe un `EventNotice` (`id`, `subject`, `index`, `amount`) y el jugador, **después** de que el evento haya hecho su parte. Corre en el hilo que lanzó el evento |

### Declaración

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

### Sustituir

**Sustituir un evento:** `replace`. Mira [eventos](07-events.md).

```cpp
for (const std::string& id : game.events().missing())
    std::cout << "Falta el evento " << id << "\n";
```

### Usado por la biblioteca en

Casi todos los servicios. El servicio no se sustituye, los eventos individuales sí.

## IDescriptiveEventService: `descriptiveEvents()`

Escenas que detienen el mundo, en dos tiempos.

### Métodos

| Método | Hace |
|---|---|
| `add(escena)` | registra; no se puede sustituir |
| `start(player, id)` | llama a `prepare` |
| `execute(player)` | llama a `run` y luego a `finish` |
| `then(id)`, `hasNext`, `startNext` | cadena de escenas |
| `cancel()` | lo anula todo |
| `active()`, `phase()`, `frozen()`, `hasRun` | estado |

### Declaración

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

### Ejemplo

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

Entre `start` y `execute` el mundo está detenido: muestras la escena con calma.

### Usado por la biblioteca en

`world()`, para bloquear el movimiento.

## IShopService: `shops()`

### Métodos

| Método | Hace |
|---|---|
| `shopHere(player)` | la tienda del edificio en el que estás |
| `sellPrice(objeto)` | precio de venta |
| `canBuy`, `buy`, `canSell`, `sell` | devuelven un `TradeResult` |
| `settlePurchase`, `settleSale` | acciones puras: mueven dinero y objetos, sin comprobaciones ni eventos |

`buy` y `sell` comprueban, y después el intercambio de dinero y objetos lo hacen los eventos `shop_bought` y `shop_sold`, que llaman a `settlePurchase` y `settleSale`. Así un evento tuyo puede hacer «el trabajo estándar y después otra cosa» llamando precisamente a esos.

### Declaración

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

### Ejemplo

```cpp
if (auto shop = game.shops().shopHere(player))
    for (const ShopEntry& entry : shop->get().stock)
        std::cout << entry.itemId << " " << entry.price << "\n";
if (game.shops().buy(player, "potion", 3) == TradeResult::NotEnoughMoney)
    std::cout << "Poco dinero\n";
```

### Sustituir

Mercancía y precios en `shops/*.json`, porcentaje de venta en `config/world.json`. El intercambio se cambia sustituyendo `shop_bought` y `shop_sold`. Para prohibir una acción usa el [envoltorio](00-index.md#el-envoltorio).

Por ejemplo, mitad de precio mientras haya un flag guardado:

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

### Usado por la biblioteca en

Nadie. Un envoltorio basta.

## ICenterService: `center()`

Tiene **tres niveles** de métodos, como cada servicio ([explicación](../guide/00-concepts.md#3-los-servicios-dos-niveles)).

### Métodos

| Nivel | Métodos | Hacen |
|---|---|---|
| comprobaciones | `canHeal`, `canUsePc` | dicen si estás en un edificio con ese servicio |
| puntos de entrada | `heal`, `openPc`, `deposit`, `withdraw` | comprueban y **lanzan el evento** |
| acciones puras | `restore`, `store`, `fetch`, `openStorage`, `selectBox` | actúan, sin comprobaciones ni eventos |
| lecturas | `currentBox`, `boxContents` | ningún cambio |
| objetos | `receiveItem` | mete un objeto en la mochila o en el PC |

| Punto de entrada | Evento | Acción que ejecuta |
|---|---|---|
| `heal` | `center_healed` | `restore`: cura al equipo y recuerda el Centro |
| `openPc` | `pc_opened` | `openStorage`: elige la caja con sitio (la actual, luego la siguiente) |
| `deposit(player, índiceEquipo)` | `pc_deposit` | `store`: mueve el Pokémon a una caja |
| `withdraw(player, caja, casilla)` | `pc_withdraw` | `fetch`: mueve el Pokémon de la caja al equipo |

`receiveItem(player, objeto, cantidad)` devuelve un `ItemDestination`: `Bag` (en la mochila), `Pc` (en el depósito `player.pcItems()`, porque la mochila estaba llena) o `None` (no cabía en ningún sitio). Es lo que hace el evento `item_found`.

Para dibujar el PC: `boxContents(player, caja)` da un `std::vector<PcSlotView>` con `slot`, `speciesId`, `nickname` y `level` de cada casilla ocupada; `currentBox` dice qué caja está abierta y `selectBox` la cambia (`std::out_of_range` si no existe).

### Declaración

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

### Ejemplo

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

### Sustituir

`heal`, `deposit` y `withdraw` comprueban el sitio, y después actúa el evento. Sustituye `center_healed` para una cura de pago, `pc_deposit` o `pc_withdraw` para reglas sobre el PC, `pc_opened` para elegir otra caja al abrir, `item_found` para otro destino de los objetos. En `pc_withdraw`, `index` es la caja y `amount` la casilla. Qué edificios curan se decide en `buildings/*.json`.

### Usado por la biblioteca en

Exploración (`view().canHeal`) y el evento `item_found`.

## IDefeatService: `defeat()`

`resolve(player, resultado)` actúa solo si has perdido. `handleDefeat(player)` actúa siempre. Ambos ejecutan el evento `defeat` y dicen cuánto has perdido y dónde estás.

### Declaración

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

### Ejemplo

```cpp
if (auto defeat = game.defeat().resolve(player, BattleOutcome::Lost))
    std::cout << defeat->moneyLost << "\n";
```

### Sustituir

Porcentaje, máximo y destino en `config/world.json`. Para otras reglas sustituye el evento `defeat`.

### Usado por la biblioteca en

Nadie. Un envoltorio basta.

## ITrainerEncounterService: `trainerEncounters()`

### Métodos

| Método | Hace |
|---|---|
| `spotter(player)` | quién te ve |
| `isActive`, `defeated`, `canChallenge` | estado |
| `challenge(player, id, controller, observer)` | combate, con `trainer_challenged` y `victory` |

### Declaración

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

### Ejemplo

```cpp
auto automatic = createAiController(game.battleAis().create("greedy"));
if (auto id = game.trainerEncounters().spotter(player))
    game.trainerEncounters().challenge(player, *id, *automatic);
```

### Sustituir

Posición, vista, medalla y flag están en el mapa. Para cambiar lo que ocurre tras la victoria sustituye `victory`.

### Usado por la biblioteca en

Exploración y sesiones de combate.
