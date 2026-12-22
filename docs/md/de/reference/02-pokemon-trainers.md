# 2. Pokémon und Trainer

[← Referenz](00-index.md)

Kapitel des Leitfadens: [Pokémon](../guide/03-pokemon.md), [Trainer](../guide/04-trainers.md), [Items](../guide/05-items.md).

**Auf dieser Seite**

| Eintrag | Wofür |
|---|---|
| [IPokemonFactory: `pokemonFactory()`](#ipokemonfactory-pokemonfactory) | Erzeugt und rekonstruiert Pokémon |
| [ITrainerFactory: `trainerFactory()`](#itrainerfactory-trainerfactory) | Erzeugt Spieler und Trainer |
| [IEvolutionService: `evolutions()`](#ievolutionservice-evolutions) | Lässt entwickeln |
| [IFriendshipService: `friendship()`](#ifriendshipservice-friendship) | Ändert die Freundschaft |
| [IGiftService: `gifts()`](#igiftservice-gifts) | Gibt dem Spieler ein Pokémon |
| [IItemService: `itemService()`](#iitemservice-itemservice) | Benutzt Items |
| [IPokedexService: `pokedex()`](#ipokedexservice-pokedex) | Registriert gesehene und gefangene Arten |
| [IObedienceService: `obedience()`](#iobedienceservice-obedience) | Das Level, bis zu dem sie dir gehorchen |
| [IBreedingService: `breeding()`](#ibreedingservice-breeding) | Pension und Eier |
| [IPokemonTradeService: `pokemonTrade()`](#ipokemontradeservice-pokemontrade) | Tausch zwischen Trainern |

## IPokemonFactory: `pokemonFactory()`

### Methoden

| Methode | Tut |
|---|---|
| `create(art, level)` | ein Pokémon mit zufälligem Wesen, IVs, Geschlecht und Fähigkeit |
| `create(PokemonSpec)` | ein Pokémon mit dem, was du festlegst |
| `restore(PokemonState)` | rekonstruiert ein Pokémon aus `snapshot()` |

Wenn du keine Attacken angibst, bekommt es die zuletzt gelernten auf seinem Level.

### Deklaration

```cpp
class IPokemonFactory {
public:
    Pokemon create(const PokemonSpec& spec) const;
    Pokemon restore(const PokemonState& state) const;

    Pokemon create(std::string speciesId, int level) const;
};
```

### Beispiel

```cpp
PokemonSpec spec;
spec.speciesId = "pikachu";
spec.level = 20;
spec.shiny = true;
spec.moves = std::vector<std::string>{"thunder_shock", "quick_attack"};
Pokemon special = game.pokemonFactory().create(spec);
Pokemon copy = game.pokemonFactory().restore(special.snapshot());
```

### Was du damit tun kannst

Starter, Legendäre mit festen IVs, schillernde Pokémon aus einem Event, Geschenk-Eier, Kopien eines Pokémon.

### Ersetzen

Nein. Regeln wie maximale IVs und die Wahrscheinlichkeit für schillernde Pokémon stehen in `config/game.json`. Um etwas zu erzwingen, benutze `PokemonSpec`.

### Von der Bibliothek benutzt in

Trainern, wilden Begegnungen, Pension, Spielständen. Eine Hülle ändert die dort erzeugten Pokémon nicht.

## ITrainerFactory: `trainerFactory()`

### Methoden

| Methode | Tut |
|---|---|
| `createPlayer(id, name)` | einen leeren Spieler, ohne das Event `new_game` |
| `createNpc(trainerId)` | den Trainer aus den JSONs, mit Team und Beutel |

### Deklaration

```cpp
class ITrainerFactory {
public:
    Player createPlayer(TrainerId id, std::string name) const;
    Npc createNpc(std::string_view trainerId) const;
};
```

### Beispiel

```cpp
Player friendPlayer = game.trainerFactory().createPlayer("friend", "Blue");
Npc leader = game.trainerFactory().createNpc("leader_flint");
for (const Pokemon& pokemon : leader.party())
    std::cout << pokemon.species().id << "\n";
```

Um ein Spiel zu beginnen, benutze `game.newGame`.

### Was du damit tun kannst

Ein zweiter Spieler für Tausch und lokale Kämpfe, die Vorschau auf das Team eines Arenaleiters.

### Ersetzen

Nein. Die Teams stehen in `trainers/*.json`. Um den Spielbeginn zu ändern, ändere `config/newgame.json` oder ersetze das Event `new_game`.

### Von der Bibliothek benutzt in

`newGame`, Trainern auf der Karte, Kampfsitzungen, Spielständen.

## IEvolutionService: `evolutions()`

### Methoden

| Methode | Tut |
|---|---|
| `pending(player, index)` | die Art, in die es sich per Level entwickeln kann, falls vorhanden |
| `evolve(player, index)` | lässt es sich entwickeln |
| `evolveTo(player, index, art)` | eine Entwicklung, die du bestimmst |

Führt das Event `evolution` aus.

### Deklaration

```cpp
class IEvolutionService {
public:
    std::optional<std::string> pending(const Player& player, std::size_t partyIndex) const;
    std::optional<std::string> evolve(Player& player, std::size_t partyIndex) const;
    void evolveTo(Player& player, std::size_t partyIndex, std::string_view speciesId) const;
};
```

### Beispiel

```cpp
if (auto target = game.evolutions().pending(player, 0))
    game.evolutions().evolve(player, 0);
```

Achtung: Die Events `victory`, `wild_victory`, `caught` und `fled` lassen alle, die bereit sind, von selbst sich entwickeln. Um eine Bestätigung zu verlangen, musst du sie ersetzen.

### Was du damit tun kannst

Vor der Entwicklung um Bestätigung bitten, besondere Entwicklungen an einem Ort.

### Ersetzen

Die Bedingungen stehen in den JSONs der Arten.

### Von der Bibliothek benutzt in

Den Events am Kampfende.

## IFriendshipService: `friendship()`

`change(player, index, delta)` ändert die Freundschaft und gibt den neuen Wert zurück. Führt `friendship_changed` aus (ein leeres Event: zum Füllen oder Beobachten).

### Deklaration

```cpp
class IFriendshipService {
public:
    int change(Player& player, std::size_t partyIndex, int delta) const;
};
```

### Beispiel

```cpp
game.friendship().change(player, 0, 10);
```

### Was du damit tun kannst

Massagen, Beeren, Abzüge.

### Ersetzen

Die automatischen Erhöhungen liegen in den Events `level_up` und `pokemon_fainted`: Ersetze diese.

### Von der Bibliothek benutzt in

`level_up`, `pokemon_fainted`.

## IGiftService: `gifts()`

### Methoden

| Methode | Tut | Events |
|---|---|---|
| `give(player, pokemon)` | ins Team, oder in den PC, wenn es voll ist | `pokemon_received` |
| `chooseStarter(player, pokemon)` | wie oben | auch `starter_chosen` |

Gibt `Party`, `Pc` oder `None` zurück (kein Platz).

### Deklaration

```cpp
class IGiftService {
public:
    ReceiveDestination give(Player& player, Pokemon pokemon) const;
    ReceiveDestination chooseStarter(Player& player, Pokemon pokemon) const;
};
```

### Beispiel

```cpp
auto where = game.gifts().chooseStarter(player, game.pokemonFactory().create("squirtle", 5));
if (where == ReceiveDestination::None)
    std::cout << "Kein Platz\n";
```

### Ersetzen

Wohin das Pokémon kommt, nein. Was danach passiert, ja: `pokemon_received` trägt es im Pokédex ein, `starter_chosen` setzt das Flag `has_starter`.

### Von der Bibliothek benutzt in

Keinem. Eine Hülle genügt.

## IItemService: `itemService()`

### Methoden

| Methode | Tut |
|---|---|
| `canUse(item, pokemon)` | sagt, ob es eine Wirkung hätte |
| `use(item, pokemon)` | wendet es an, ohne den Beutel anzufassen |
| `useFromBag(bag, id, pokemon)` | wendet es an und verbraucht es |
| `useOnParty(player, id, index)` | wie oben, und führt die Events aus |

`ItemUseContext` trägt `moveSlot` (für Äther) und `replaceMoveSlot` (für TMs bei vier Attacken). `ItemUseResult` sagt, ob es benutzt wurde, mit den schon übersetzten Meldungen. VMs werden nicht verbraucht.

### Deklaration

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

### Beispiel

```cpp
ItemUseResult result = game.itemService().useOnParty(player, "potion", 0);
for (const std::string& message : result.messages)
    std::cout << message << "\n";
```

Benutze im Spiel `useOnParty`: Es ist das einzige, das `item_used`, `level_up` und `evolution` ausführt.

### Was du damit tun kannst

Beutelmenü, nutzlose Einträge ausschalten, TMs, Entwicklungssteine.

### Ersetzen

Den Service nein. Ein neues Item entsteht in JSON durch Kombination der vorhandenen Effekte. Ein wirklich neuer Effekt erfordert C++ in der Bibliothek.

### Von der Bibliothek benutzt in

Kampf-Engine und Kampfmenü.

## IPokedexService: `pokedex()`

Registriert die gesehenen und gefangenen Arten. Das Modell `Pokedex` kann nur zählen; der Service weiß, wie eine Art registriert wird: Er registriert sie zusammen mit ihrer Grundform.

### Methoden

| Methode | Tut |
|---|---|
| `registerSeen(player, art)` | markiert eine Art als gesehen |
| `registerCaught(player, art)` | markiert eine Art als gefangen (und gesehen) |
| `seenCount(player)`, `caughtCount(player)` | wie viele Grundarten |

### Deklaration

```cpp
class IPokedexService {
public:
    void registerSeen(Player& player, std::string_view speciesId) const;
    void registerCaught(Player& player, std::string_view speciesId) const;
    int seenCount(const Player& player) const;
    int caughtCount(const Player& player) const;
};
```

### Beispiel

```cpp
std::cout << game.pokedex().caughtCount(player) << " gefangen\n";
```

### Was du damit tun kannst

Pokédex-Bildschirm, Belohnungen für Meilensteine (zum Beispiel in einem Observer von `caught`).

### Ersetzen

Die Events, die ihn aufrufen.

### Von der Bibliothek benutzt in

Den Events `evolution`, `pokemon_received`, `trade_completed` und `egg_hatched` (`registerCaught`).

## IObedienceService: `obedience()`

Hält das **Level, bis zu dem dir die Pokémon gehorchen**. Es beginnt bei 10 (`kBaseObedienceLevel`) und steigt mit den Orden.

### Methoden

| Methode | Tut |
|---|---|
| `level(player)` | das aktuelle Level |
| `raise(player, level)` | erhöht es (senkt es nie) bis `maxLevel` |
| `obeys(player, pokemon)` | `true`, wenn das Pokémon gehorcht: Du hast es trainiert (du bist sein ursprünglicher Trainer) oder sein Level übersteigt das Gehorsamslevel nicht |

Das Level kommt von `badge_earned`: Wer den Orden gibt, hat `"obedienceLevel"` in seinem JSON (von 1 bis `maxLevel`; `VictoryEvent` übergibt es als `amount`, die Liga übergibt das Maximum). **Die Kampf-Engine wendet den Ungehorsam noch nicht an**: Du brauchst `obeys`, um das in deinem Controller zu tun.

### Deklaration

```cpp
class IObedienceService {
public:
    int level(const Player& player) const;
    void raise(Player& player, int level) const;
    bool obeys(const Player& player, const Pokemon& pokemon) const;
};
```

### Beispiel

```cpp
if (!game.obedience().obeys(player, pokemon))
    zeigeUngehorsam(pokemon);
```

## IBreedingService: `breeding()`

### Methoden

| Methode | Tut |
|---|---|
| `compatible(a, b)`, `eggChancePercent(a, b)` | um dem Spieler zu sagen, ob das Paar passt |
| `deposit(player, index)`, `withdraw(player, platz)` | die Pension |
| `step(player, schritte)` | lässt die Pension voranschreiten |
| `hasEgg(player)`, `collectEgg(player)` | das fertige Ei |
| `stepEggs(player, schritte)` | lässt die Eier im Team voranschreiten, gibt zurück, wer geschlüpft ist |
| `makeEgg(player, a, b)` | sofort ein Ei |

Führt `egg_hatched` aus, das die Art im Pokédex einträgt und die Freundschaft auf mindestens 120 bringt. Die Schritte schreiten mit `exploration().step` schon von selbst voran.

### Deklaration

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

### Beispiel

```cpp
game.breeding().deposit(player, 1);
game.breeding().deposit(player, 1);
game.breeding().step(player, 1000);
if (game.breeding().hasEgg(player))
    game.breeding().collectEgg(player);
```

### Ersetzen

Wahrscheinlichkeiten und Schritte stehen in `config/game.json`. Um zu ändern, was bei jedem Schritt passiert, ersetze `step_taken`.

### Von der Bibliothek benutzt in

`step_taken`.

## IPokemonTradeService: `pokemonTrade()`

`canTrade(a, i, b, j)` und `trade(a, i, b, j)`. Lässt alle, die sich durch Tausch entwickeln, sich entwickeln. Führt `trade_completed` für beide aus.

### Deklaration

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

### Beispiel

```cpp
Player other = game.trainerFactory().createPlayer("friend", "Blue");
other.receivePokemon(game.pokemonFactory().create("kadabra", 30));
if (game.pokemonTrade().canTrade(player, 0, other, 0))
    game.pokemonTrade().trade(player, 0, other, 0);
```

### Was du damit tun kannst

Tausch mit einem NPC oder zwischen zwei Spielständen.

### Ersetzen

Nein.

### Von der Bibliothek benutzt in

Keinem. Eine Hülle genügt.
