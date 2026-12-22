# 5. História e lugares

[← Referência](00-index.md)

Capítulo do guia: [Pessoas, lugares e história](../guide/11-places-and-people.md).

**Nesta página**

| Item | Para que serve |
|---|---|
| [IStoryService: `story()`](#istoryservice-story) | As flags da história |
| [IQuestService: `quests()`](#iquestservice-quests) | Missões e prêmios |
| [IEventService: `events()`](#ieventservice-events) | Registra, substitui e executa eventos |
| [IDescriptiveEventService: `descriptiveEvents()`](#idescriptiveeventservice-descriptiveevents) | Cenas que param o mundo |
| [IShopService: `shops()`](#ishopservice-shops) | Comprar e vender |
| [ICenterService: `center()`](#icenterservice-center) | Centro Pokémon e PC |
| [IDefeatService: `defeat()`](#idefeatservice-defeat) | O que acontece se você perde |
| [ITrainerEncounterService: `trainerEncounters()`](#itrainerencounterservice-trainerencounters) | Os treinadores no mapa |

## IStoryService: `story()`

### Métodos

| Método | Faz |
|---|---|
| `has`, `set`, `clear` | uma flag |
| `satisfied(player, requisitos)` | todos verdadeiros; `!flag` significa “ainda não” |
| `defeatedFlag(idTreinador)` | o nome da flag de vitória |

`set` e `clear` aceitam apenas flags declaradas em `config/world.json`. Uma flag nova executa `story_flag_set`.

### Declaração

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

### Exemplo

```cpp
if (!game.story().satisfied(player, {"!hall_of_fame"}))
    std::cout << "Você é o campeão\n";
```

### O que você pode fazer com ele

Caminhos bloqueados, portas fechadas, diálogos que mudam.

### Substituir

Não.

### Usado pela biblioteca por

Mundo, interações, eventos, missões, treinadores.

## IQuestService: `quests()`

### Métodos

| Método | Faz |
|---|---|
| `status(player, id)` | `Unavailable`, `Available`, `Active`, `Completable`, `Completed` |
| `objectives(player, id)` | os objetivos e se foram cumpridos |
| `start`, `complete` | à mão: verificam, depois disparam o evento |
| `markStarted`, `grantRewards` | ações puras, usadas pelos eventos `quest_started` e `quest_completed`: marcam a missão e entregam os prêmios (dinheiro, itens, flags) |
| `available`, `active`, `completed` | listas |
| `advance(player)` | inicia e completa tudo o que for possível |

Executa `quest_started` e `quest_completed`. Um prêmio que não cabe na mochila vai para `notGiven`.

### Declaração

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

### Exemplo

```cpp
QuestProgress progress = game.quests().advance(player);
for (const std::string& id : game.quests().active(player))
    for (const ObjectiveState& objective : game.quests().objectives(player, id))
        std::cout << (objective.done ? "[x] " : "[ ] ")
                  << game.localization().text(objective.textKey) << "\n";
```

### O que você pode fazer com ele

Diário de missões, notificações. Sem `advance`, você pode fazer um NPC entregá-las para aceitar à mão.

### Substituir

As missões ficam em `quests/*.json`. `complete` verifica se pode; os prêmios quem entrega é o evento `quest_completed`: substitua-o para prêmios diferentes. Se você o substituir e quiser manter os prêmios padrão, chame `quests().grantRewards(player, id)`: entrega os prêmios e define a flag `quest:<id>:completed`.

### Usado pela biblioteca por

Ninguém. Um envoltório basta.

## IEventService: `events()`

### Métodos

| Método | Faz |
|---|---|
| `add(evento)` | registra; erro se o id já existir |
| `replace(evento)` | registra ou substitui |
| `has`, `missing()` | `missing` lista os eventos usados pelos mapas e não registrados |
| `run(player, id, assunto, indice)` ou `run(player, id, EventPayload)` | executa; erro se o id não existir |
| `onStep`, `onInteract` | qual evento de mapa dispara |
| `hasRun`, `textKey` | se já aconteceu, e a chave do texto |
| `addObserver(funcao)`, `removeObserver(inscricao)` | escuta **todo** evento, inclusive os vazios. A função recebe um `EventNotice` (`id`, `subject`, `index`, `amount`) e o jogador, **depois** que o evento fez a sua parte. Roda na thread que disparou o evento |

### Declaração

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

### Substituir

**Substituir um evento:** `replace`. Veja [eventos](07-events.md).

```cpp
for (const std::string& id : game.events().missing())
    std::cout << "Falta o evento " << id << "\n";
```

### Usado pela biblioteca por

Quase todos os serviços. O serviço não se substitui, os eventos individuais sim.

## IDescriptiveEventService: `descriptiveEvents()`

Cenas que param o mundo, em dois tempos.

### Métodos

| Método | Faz |
|---|---|
| `add(cena)` | registra; não pode ser substituída |
| `start(player, id)` | chama `prepare` |
| `execute(player)` | chama `run` e depois `finish` |
| `then(id)`, `hasNext`, `startNext` | cadeia de cenas |
| `cancel()` | cancela tudo |
| `active()`, `phase()`, `frozen()`, `hasRun` | estado |

### Declaração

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

### Exemplo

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

Entre `start` e `execute` o mundo está parado: mostre a cena com calma.

### Usado pela biblioteca por

`world()`, para bloquear o movimento.

## IShopService: `shops()`

### Métodos

| Método | Faz |
|---|---|
| `shopHere(player)` | a loja do prédio em que você está |
| `sellPrice(item)` | preço de venda |
| `canBuy`, `buy`, `canSell`, `sell` | retornam um `TradeResult` |
| `settlePurchase`, `settleSale` | ações puras: movem dinheiro e itens, sem verificações nem eventos |

`buy` e `sell` verificam, e a troca de dinheiro e itens quem faz são os eventos `shop_bought` e `shop_sold`, que chamam `settlePurchase` e `settleSale`. Assim, um evento seu pode fazer “o trabalho padrão e depois mais” chamando exatamente essas funções.

### Declaração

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

### Exemplo

```cpp
if (auto shop = game.shops().shopHere(player))
    for (const ShopEntry& entry : shop->get().stock)
        std::cout << entry.itemId << " " << entry.price << "\n";
if (game.shops().buy(player, "potion", 3) == TradeResult::NotEnoughMoney)
    std::cout << "Pouco dinheiro\n";
```

### Substituir

Mercadoria e preços em `shops/*.json`, porcentagem de venda em `config/world.json`. A troca se muda substituindo `shop_bought` e `shop_sold`. Para proibir uma ação, use o [envoltório](00-index.md#o-envoltório).

Por exemplo, metade do preço com uma flag salva:

```cpp
class Desconto final : public IGameEvent {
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
game.events().replace(std::make_unique<Desconto>());
player.setFlag("sale");
```

### Usado pela biblioteca por

Ninguém. Um envoltório basta.

## ICenterService: `center()`

Tem **três níveis** de métodos, como todo serviço ([explicação](../guide/00-concepts.md#3-os-serviços-dois-níveis)).

### Métodos

| Nível | Métodos | Fazem |
|---|---|---|
| verificações | `canHeal`, `canUsePc` | dizem se você está em um prédio com esse serviço |
| pontos de entrada | `heal`, `openPc`, `deposit`, `withdraw` | verificam e **disparam o evento** |
| ações puras | `restore`, `store`, `fetch`, `openStorage`, `selectBox` | agem, sem verificações nem eventos |
| leituras | `currentBox`, `boxContents` | nenhuma alteração |
| itens | `receiveItem` | coloca um item na mochila ou no PC |

| Ponto de entrada | Evento | Ação que executa |
|---|---|---|
| `heal` | `center_healed` | `restore`: cura a equipe e lembra o Centro |
| `openPc` | `pc_opened` | `openStorage`: escolhe o box com lugar (o atual, depois o seguinte) |
| `deposit(player, indiceEquipe)` | `pc_deposit` | `store`: move o Pokémon para um box |
| `withdraw(player, box, espaco)` | `pc_withdraw` | `fetch`: move o Pokémon do box para a equipe |

`receiveItem(player, item, quantidade)` retorna um `ItemDestination`: `Bag` (na mochila), `Pc` (no depósito `player.pcItems()`, porque a mochila estava cheia) ou `None` (não coube em lugar nenhum). É o que o evento `item_found` faz.

Para desenhar o PC: `boxContents(player, box)` dá um `std::vector<PcSlotView>` com `slot`, `speciesId`, `nickname` e `level` de cada espaço ocupado; `currentBox` diz qual box está aberto e `selectBox` o troca (`std::out_of_range` se não existir).

### Declaração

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

### Exemplo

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

### Substituir

`heal`, `deposit` e `withdraw` verificam o lugar, depois o evento age. Substitua `center_healed` para uma cura paga, `pc_deposit` ou `pc_withdraw` para regras sobre o PC, `pc_opened` para escolher outro box na abertura, `item_found` para outro destino dos itens. Em `pc_withdraw`, `index` é o box e `amount` o espaço. Quais prédios curam se decide em `buildings/*.json`.

### Usado pela biblioteca por

Exploração (`view().canHeal`) e pelo evento `item_found`.

## IDefeatService: `defeat()`

`resolve(player, resultado)` só age se você perdeu. `handleDefeat(player)` age sempre. Ambos executam o evento `defeat` e dizem quanto você perdeu e onde está.

### Declaração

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

### Exemplo

```cpp
if (auto defeat = game.defeat().resolve(player, BattleOutcome::Lost))
    std::cout << defeat->moneyLost << "\n";
```

### Substituir

Porcentagem, máximo e destino em `config/world.json`. Para outras regras, substitua o evento `defeat`.

### Usado pela biblioteca por

Ninguém. Um envoltório basta.

## ITrainerEncounterService: `trainerEncounters()`

### Métodos

| Método | Faz |
|---|---|
| `spotter(player)` | quem vê você |
| `isActive`, `defeated`, `canChallenge` | estado |
| `challenge(player, id, controller, observer)` | batalha, com `trainer_challenged` e `victory` |

### Declaração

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

### Exemplo

```cpp
auto automatic = createAiController(game.battleAis().create("greedy"));
if (auto id = game.trainerEncounters().spotter(player))
    game.trainerEncounters().challenge(player, *id, *automatic);
```

### Substituir

Posição, visão, insígnia e flags ficam no mapa. Para mudar o que acontece depois da vitória, substitua `victory`.

### Usado pela biblioteca por

Exploração e sessões de batalha.
