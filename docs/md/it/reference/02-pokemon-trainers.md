# 2. Pokémon e allenatori

[← Reference](00-index.md)

Capitoli della guida: [Pokémon](../guide/03-pokemon.md), [Allenatori](../guide/04-trainers.md), [Strumenti](../guide/05-items.md).

**In questa pagina**

| Voce | A cosa serve |
|---|---|
| [IPokemonFactory: `pokemonFactory()`](#ipokemonfactory-pokemonfactory) | Crea e ricostruisce Pokémon |
| [ITrainerFactory: `trainerFactory()`](#itrainerfactory-trainerfactory) | Crea giocatori e allenatori |
| [IEvolutionService: `evolutions()`](#ievolutionservice-evolutions) | Fa evolvere |
| [IFriendshipService: `friendship()`](#ifriendshipservice-friendship) | Cambia l'amicizia |
| [IGiftService: `gifts()`](#igiftservice-gifts) | Dà un Pokémon al giocatore |
| [IItemService: `itemService()`](#iitemservice-itemservice) | Usa gli strumenti |
| [IPokedexService: `pokedex()`](#ipokedexservice-pokedex) | Registra specie viste e catturate |
| [IObedienceService: `obedience()`](#iobedienceservice-obedience) | Il livello fino a cui ti obbediscono |
| [IBreedingService: `breeding()`](#ibreedingservice-breeding) | Pensione e uova |
| [IPokemonTradeService: `pokemonTrade()`](#ipokemontradeservice-pokemontrade) | Scambi tra allenatori |

## IPokemonFactory: `pokemonFactory()`

### Metodi

| Metodo | Fa |
|---|---|
| `create(specie, livello)` | un Pokémon con natura, IV, sesso e abilità a caso |
| `create(PokemonSpec)` | un Pokémon con ciò che decidi tu |
| `restore(PokemonState)` | ricostruisce un Pokémon da `snapshot()` |

Se non indichi le mosse, riceve le ultime imparate al suo livello.

### Dichiarazione

```cpp
class IPokemonFactory {
public:
    Pokemon create(const PokemonSpec& spec) const;
    Pokemon restore(const PokemonState& state) const;

    Pokemon create(std::string speciesId, int level) const;
};
```

### Esempio

```cpp
PokemonSpec spec;
spec.speciesId = "pikachu";
spec.level = 20;
spec.shiny = true;
spec.moves = std::vector<std::string>{"thunder_shock", "quick_attack"};
Pokemon special = game.pokemonFactory().create(spec);
Pokemon copy = game.pokemonFactory().restore(special.snapshot());
```

### Cosa puoi farci

Starter, leggendari con IV fissi, shiny di un evento, uova regalo, copie di un Pokémon.

### Sostituire

No. Regole come IV massimi e probabilità shiny stanno in `config/game.json`. Per forzare qualcosa usa `PokemonSpec`.

### Usato dalla libreria da

Allenatori, incontri selvatici, pensione, salvataggi. Un involucro non cambia i Pokémon creati lì.

## ITrainerFactory: `trainerFactory()`

### Metodi

| Metodo | Fa |
|---|---|
| `createPlayer(id, nome)` | un giocatore vuoto, senza evento `new_game` |
| `createNpc(idAllenatore)` | l'allenatore dei JSON, con squadra e zaino |

### Dichiarazione

```cpp
class ITrainerFactory {
public:
    Player createPlayer(TrainerId id, std::string name) const;
    Npc createNpc(std::string_view trainerId) const;
};
```

### Esempio

```cpp
Player friendPlayer = game.trainerFactory().createPlayer("friend", "Blue");
Npc leader = game.trainerFactory().createNpc("leader_flint");
for (const Pokemon& pokemon : leader.party())
    std::cout << pokemon.species().id << "\n";
```

Per iniziare una partita usa `game.newGame`.

### Cosa puoi farci

Un secondo giocatore per scambi e lotte locali, l'anteprima della squadra di un capopalestra.

### Sostituire

No. Le squadre stanno in `trainers/*.json`. Per cambiare l'inizio partita cambia `config/newgame.json` o sostituisci l'evento `new_game`.

### Usato dalla libreria da

`newGame`, allenatori sulla mappa, sessioni di lotta, salvataggi.

## IEvolutionService: `evolutions()`

### Metodi

| Metodo | Fa |
|---|---|
| `pending(player, indice)` | la specie in cui può evolvere per livello, se c'è |
| `evolve(player, indice)` | la fa evolvere |
| `evolveTo(player, indice, specie)` | evoluzione che decidi tu |

Esegue l'evento `evolution`.

### Dichiarazione

```cpp
class IEvolutionService {
public:
    std::optional<std::string> pending(const Player& player, std::size_t partyIndex) const;
    std::optional<std::string> evolve(Player& player, std::size_t partyIndex) const;
    void evolveTo(Player& player, std::size_t partyIndex, std::string_view speciesId) const;
};
```

### Esempio

```cpp
if (auto target = game.evolutions().pending(player, 0))
    game.evolutions().evolve(player, 0);
```

Attenzione: gli eventi `victory`, `wild_victory`, `caught` e `fled` fanno evolvere da soli chi è pronto. Per chiedere conferma devi sostituirli.

### Cosa puoi farci

Chiedere conferma prima di evolvere, evoluzioni speciali in un luogo.

### Sostituire

Le condizioni stanno nei JSON delle specie.

### Usato dalla libreria da

Gli eventi di fine lotta.

## IFriendshipService: `friendship()`

`change(player, indice, delta)` cambia l'amicizia e restituisce il valore nuovo. Esegue `friendship_changed` (un evento vuoto: da riempire o da osservare).

### Dichiarazione

```cpp
class IFriendshipService {
public:
    int change(Player& player, std::size_t partyIndex, int delta) const;
};
```

### Esempio

```cpp
game.friendship().change(player, 0, 10);
```

### Cosa puoi farci

Massaggi, bacche, penalità.

### Sostituire

Gli aumenti automatici sono negli eventi `level_up` e `pokemon_fainted`: sostituisci quelli.

### Usato dalla libreria da

`level_up`, `pokemon_fainted`.

## IGiftService: `gifts()`

### Metodi

| Metodo | Fa | Eventi |
|---|---|---|
| `give(player, pokemon)` | in squadra, o nel PC se è piena | `pokemon_received` |
| `chooseStarter(player, pokemon)` | come sopra | anche `starter_chosen` |

Restituisce `Party`, `Pc` o `None` (nessun posto).

### Dichiarazione

```cpp
class IGiftService {
public:
    ReceiveDestination give(Player& player, Pokemon pokemon) const;
    ReceiveDestination chooseStarter(Player& player, Pokemon pokemon) const;
};
```

### Esempio

```cpp
auto where = game.gifts().chooseStarter(player, game.pokemonFactory().create("squirtle", 5));
if (where == ReceiveDestination::None)
    std::cout << "Non c'è posto\n";
```

### Sostituire

Dove finisce il Pokémon no. Cosa succede dopo sì: `pokemon_received` lo segna nel Pokédex, `starter_chosen` imposta il flag `has_starter`.

### Usato dalla libreria da

Nessuno. Un involucro basta.

## IItemService: `itemService()`

### Metodi

| Metodo | Fa |
|---|---|
| `canUse(item, pokemon)` | dice se avrebbe effetto |
| `use(item, pokemon)` | applica, senza toccare lo zaino |
| `useFromBag(bag, id, pokemon)` | applica e consuma |
| `useOnParty(player, id, indice)` | come sopra, ed esegue gli eventi |

`ItemUseContext` porta `moveSlot` (per gli eteri) e `replaceMoveSlot` (per le MT con quattro mosse). `ItemUseResult` dice se è stato usato, con i messaggi già tradotti. Le MN non si consumano.

### Dichiarazione

```cpp
class IItemService {
public:
    bool canUse(const ItemData& item, const Pokemon& target,
                const ItemUseContext& context = {}) const;
    ItemUseResult use(const ItemData& item, Pokemon& target,
                      const ItemUseContext& context = {}) const;
    ItemUseResult useFromBag(Bag& bag, std::string_view itemId, Pokemon& target,
                             const ItemUseContext& context = {}) const;
    ItemUseResult useOnParty(Player& player, std::string_view itemId, std::size_t partyIndex,
                             const ItemUseContext& context = {}) const;
};
```

### Esempio

```cpp
ItemUseResult result = game.itemService().useOnParty(player, "potion", 0);
for (const std::string& message : result.messages)
    std::cout << message << "\n";
```

Nel gioco usa `useOnParty`: è l'unico che esegue `item_used`, `level_up` ed `evolution`.

### Cosa puoi farci

Menu zaino, spegnere le voci inutili, MT, pietre evolutive.

### Sostituire

Il servizio no. Un nuovo strumento si fa in JSON combinando gli effetti esistenti. Un effetto davvero nuovo richiede C++ nella libreria.

### Usato dalla libreria da

Motore di lotta e menu di lotta.

## IPokedexService: `pokedex()`

Registra le specie viste e catturate. Il modello `Pokedex` sa solo contare; il servizio sa come si registra una specie: la registra insieme alla sua forma base.

### Metodi

| Metodo | Fa |
|---|---|
| `registerSeen(player, specie)` | segna una specie come vista |
| `registerCaught(player, specie)` | segna una specie come catturata (e vista) |
| `seenCount(player)`, `caughtCount(player)` | quante specie base |

### Dichiarazione

```cpp
class IPokedexService {
public:
    void registerSeen(Player& player, std::string_view speciesId) const;
    void registerCaught(Player& player, std::string_view speciesId) const;
    int seenCount(const Player& player) const;
    int caughtCount(const Player& player) const;
};
```

### Esempio

```cpp
std::cout << game.pokedex().caughtCount(player) << " catturati\n";
```

### Cosa puoi farci

Schermata del Pokédex, premi per i traguardi (per esempio in un osservatore di `caught`).

### Sostituire

Gli eventi che lo chiamano.

### Usato dalla libreria da

Gli eventi `evolution`, `pokemon_received`, `trade_completed` e `egg_hatched` (`registerCaught`).

## IObedienceService: `obedience()`

Tiene il **livello fino a cui i Pokémon ti obbediscono**. Parte da 10 (`kBaseObedienceLevel`) e sale con le medaglie.

### Metodi

| Metodo | Fa |
|---|---|
| `level(player)` | il livello attuale |
| `raise(player, livello)` | lo alza (mai lo abbassa) fino a `maxLevel` |
| `obeys(player, pokemon)` | `true` se il Pokémon obbedisce: l'hai allenato tu (è tuo allenatore originale) o il suo livello non supera quello di obbedienza |

Il livello viene da `badge_earned`: chi dà la medaglia ha `"obedienceLevel"` nel suo JSON (da 1 a `maxLevel`; `VictoryEvent` lo passa come `amount`, la Lega passa il massimo). **Il motore di lotta non applica ancora la disobbedienza**: `obeys` ti serve per farlo nel tuo controller.

### Dichiarazione

```cpp
class IObedienceService {
public:
    int level(const Player& player) const;
    void raise(Player& player, int level) const;
    bool obeys(const Player& player, const Pokemon& pokemon) const;
};
```

### Esempio

```cpp
if (!game.obedience().obeys(player, pokemon))
    mostraDisobbedisce(pokemon);
```

## IBreedingService: `breeding()`

### Metodi

| Metodo | Fa |
|---|---|
| `compatible(a, b)`, `eggChancePercent(a, b)` | per dire al giocatore se la coppia va bene |
| `deposit(player, indice)`, `withdraw(player, posto)` | la pensione |
| `step(player, passi)` | fa avanzare la pensione |
| `hasEgg(player)`, `collectEgg(player)` | l'uovo pronto |
| `stepEggs(player, passi)` | fa avanzare le uova in squadra, restituisce chi si è schiuso |
| `makeEgg(player, a, b)` | un uovo subito |

Esegue `egg_hatched`, che segna la specie nel Pokédex e porta l'amicizia ad almeno 120. I passi avanzano già da soli con `exploration().step`.

### Dichiarazione

```cpp
class IBreedingService {
public:
    bool compatible(const Pokemon& first, const Pokemon& second) const;
    int eggChancePercent(const Pokemon& first, const Pokemon& second) const;
    Pokemon makeEgg(const Player& player, const Pokemon& first, const Pokemon& second) const;

    bool deposit(Player& player, std::size_t partyIndex) const;
    bool withdraw(Player& player, std::size_t slot) const;
    void step(Player& player, int steps) const;
    bool hasEgg(const Player& player) const;
    bool collectEgg(Player& player) const;

    std::vector<std::size_t> stepEggs(Player& player, int steps) const;
};
```

### Esempio

```cpp
game.breeding().deposit(player, 1);
game.breeding().deposit(player, 1);
game.breeding().step(player, 1000);
if (game.breeding().hasEgg(player))
    game.breeding().collectEgg(player);
```

### Sostituire

Probabilità e passi stanno in `config/game.json`. Per cambiare cosa succede a ogni passo sostituisci `step_taken`.

### Usato dalla libreria da

`step_taken`.

## IPokemonTradeService: `pokemonTrade()`

`canTrade(a, i, b, j)` e `trade(a, i, b, j)`. Fa evolvere chi evolve per scambio. Esegue `trade_completed` per entrambi.

### Dichiarazione

```cpp
struct PokemonTradeResult {
    std::optional<std::string> firstEvolvedInto;
    std::optional<std::string> secondEvolvedInto;
};

class IPokemonTradeService {
public:
    bool canTrade(const Player& first, std::size_t firstIndex, const Player& second,
                  std::size_t secondIndex) const;
    PokemonTradeResult trade(Player& first, std::size_t firstIndex, Player& second,
                             std::size_t secondIndex) const;
};
```

### Esempio

```cpp
Player other = game.trainerFactory().createPlayer("friend", "Blue");
other.receivePokemon(game.pokemonFactory().create("kadabra", 30));
if (game.pokemonTrade().canTrade(player, 0, other, 0))
    game.pokemonTrade().trade(player, 0, other, 0);
```

### Cosa puoi farci

Scambi con un NPC o tra due salvataggi.

### Sostituire

No.

### Usato dalla libreria da

Nessuno. Un involucro basta.
