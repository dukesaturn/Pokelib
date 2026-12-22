# 2. Pokémon et dresseurs

[← Référence](00-index.md)

Chapitres du guide : [Pokémon](../guide/03-pokemon.md), [Dresseurs](../guide/04-trainers.md), [Objets](../guide/05-items.md).

**Dans cette page**

| Entrée | À quoi elle sert |
|---|---|
| [IPokemonFactory : `pokemonFactory()`](#ipokemonfactory--pokemonfactory) | Crée et reconstruit des Pokémon |
| [ITrainerFactory : `trainerFactory()`](#itrainerfactory--trainerfactory) | Crée joueurs et dresseurs |
| [IEvolutionService : `evolutions()`](#ievolutionservice--evolutions) | Fait évoluer |
| [IFriendshipService : `friendship()`](#ifriendshipservice--friendship) | Change l'amitié |
| [IGiftService : `gifts()`](#igiftservice--gifts) | Donne un Pokémon au joueur |
| [IItemService : `itemService()`](#iitemservice--itemservice) | Utilise les objets |
| [IPokedexService : `pokedex()`](#ipokedexservice--pokedex) | Enregistre les espèces vues et capturées |
| [IObedienceService : `obedience()`](#iobedienceservice--obedience) | Le niveau jusqu'auquel ils t'obéissent |
| [IBreedingService : `breeding()`](#ibreedingservice--breeding) | Pension et œufs |
| [IPokemonTradeService : `pokemonTrade()`](#ipokemontradeservice--pokemontrade) | Échanges entre dresseurs |

## IPokemonFactory : `pokemonFactory()`

### Méthodes

| Méthode | Fait |
|---|---|
| `create(espèce, niveau)` | un Pokémon avec nature, IV, sexe et talent au hasard |
| `create(PokemonSpec)` | un Pokémon avec ce que tu décides |
| `restore(PokemonState)` | reconstruit un Pokémon à partir de `snapshot()` |

Si tu n'indiques pas les capacités, il reçoit les dernières apprises à son niveau.

### Déclaration

```cpp
class IPokemonFactory {
public:
    Pokemon create(const PokemonSpec& spec) const;
    Pokemon restore(const PokemonState& state) const;

    Pokemon create(std::string speciesId, int level) const;
};
```

### Exemple

```cpp
PokemonSpec spec;
spec.speciesId = "pikachu";
spec.level = 20;
spec.shiny = true;
spec.moves = std::vector<std::string>{"thunder_shock", "quick_attack"};
Pokemon special = game.pokemonFactory().create(spec);
Pokemon copy = game.pokemonFactory().restore(special.snapshot());
```

### Ce que tu peux en faire

Starters, légendaires aux IV fixes, chromatiques d'un événement, œufs cadeaux, copies d'un Pokémon.

### Remplacer

Non. Des règles comme les IV maximum et la probabilité de chromatique sont dans `config/game.json`. Pour forcer quelque chose, utilise `PokemonSpec`.

### Utilisé par la bibliothèque dans

Dresseurs, rencontres sauvages, pension, sauvegardes. Une enveloppe ne change pas les Pokémon créés là.

## ITrainerFactory : `trainerFactory()`

### Méthodes

| Méthode | Fait |
|---|---|
| `createPlayer(id, nom)` | un joueur vide, sans événement `new_game` |
| `createNpc(idDresseur)` | le dresseur des JSON, avec équipe et sac |

### Déclaration

```cpp
class ITrainerFactory {
public:
    Player createPlayer(TrainerId id, std::string name) const;
    Npc createNpc(std::string_view trainerId) const;
};
```

### Exemple

```cpp
Player friendPlayer = game.trainerFactory().createPlayer("friend", "Blue");
Npc leader = game.trainerFactory().createNpc("leader_flint");
for (const Pokemon& pokemon : leader.party())
    std::cout << pokemon.species().id << "\n";
```

Pour commencer une partie, utilise `game.newGame`.

### Ce que tu peux en faire

Un deuxième joueur pour échanges et combats locaux, l'aperçu de l'équipe d'un champion d'arène.

### Remplacer

Non. Les équipes sont dans `trainers/*.json`. Pour changer le début de partie, change `config/newgame.json` ou remplace l'événement `new_game`.

### Utilisé par la bibliothèque dans

`newGame`, dresseurs sur la carte, sessions de combat, sauvegardes.

## IEvolutionService : `evolutions()`

### Méthodes

| Méthode | Fait |
|---|---|
| `pending(player, indice)` | l'espèce en laquelle il peut évoluer par niveau, s'il y en a une |
| `evolve(player, indice)` | le fait évoluer |
| `evolveTo(player, indice, espèce)` | évolution que tu décides |

Exécute l'événement `evolution`.

### Déclaration

```cpp
class IEvolutionService {
public:
    std::optional<std::string> pending(const Player& player, std::size_t partyIndex) const;
    std::optional<std::string> evolve(Player& player, std::size_t partyIndex) const;
    void evolveTo(Player& player, std::size_t partyIndex, std::string_view speciesId) const;
};
```

### Exemple

```cpp
if (auto target = game.evolutions().pending(player, 0))
    game.evolutions().evolve(player, 0);
```

Attention : les événements `victory`, `wild_victory`, `caught` et `fled` font évoluer d'eux-mêmes ceux qui sont prêts. Pour demander confirmation, tu dois les remplacer.

### Ce que tu peux en faire

Demander confirmation avant d'évoluer, évolutions spéciales en un lieu.

### Remplacer

Les conditions sont dans les JSON des espèces.

### Utilisé par la bibliothèque dans

Les événements de fin de combat.

## IFriendshipService : `friendship()`

`change(player, indice, delta)` change l'amitié et renvoie la nouvelle valeur. Exécute `friendship_changed` (un événement vide : à remplir ou à observer).

### Déclaration

```cpp
class IFriendshipService {
public:
    int change(Player& player, std::size_t partyIndex, int delta) const;
};
```

### Exemple

```cpp
game.friendship().change(player, 0, 10);
```

### Ce que tu peux en faire

Massages, baies, pénalités.

### Remplacer

Les augmentations automatiques sont dans les événements `level_up` et `pokemon_fainted` : remplace ceux-là.

### Utilisé par la bibliothèque dans

`level_up`, `pokemon_fainted`.

## IGiftService : `gifts()`

### Méthodes

| Méthode | Fait | Événements |
|---|---|---|
| `give(player, pokemon)` | dans l'équipe, ou dans le PC si elle est pleine | `pokemon_received` |
| `chooseStarter(player, pokemon)` | comme ci-dessus | aussi `starter_chosen` |

Renvoie `Party`, `Pc` ou `None` (pas de place).

### Déclaration

```cpp
class IGiftService {
public:
    ReceiveDestination give(Player& player, Pokemon pokemon) const;
    ReceiveDestination chooseStarter(Player& player, Pokemon pokemon) const;
};
```

### Exemple

```cpp
auto where = game.gifts().chooseStarter(player, game.pokemonFactory().create("squirtle", 5));
if (where == ReceiveDestination::None)
    std::cout << "Il n'y a pas de place\n";
```

### Remplacer

Où finit le Pokémon, non. Ce qui se passe après, oui : `pokemon_received` le note dans le Pokédex, `starter_chosen` positionne le drapeau `has_starter`.

### Utilisé par la bibliothèque dans

Personne. Une enveloppe suffit.

## IItemService : `itemService()`

### Méthodes

| Méthode | Fait |
|---|---|
| `canUse(item, pokemon)` | dit s'il aurait un effet |
| `use(item, pokemon)` | applique, sans toucher au sac |
| `useFromBag(bag, id, pokemon)` | applique et consomme |
| `useOnParty(player, id, indice)` | comme ci-dessus, et exécute les événements |

`ItemUseContext` porte `moveSlot` (pour les éthers) et `replaceMoveSlot` (pour les CT avec quatre capacités). `ItemUseResult` dit s'il a été utilisé, avec les messages déjà traduits. Les CS ne se consomment pas.

### Déclaration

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

### Exemple

```cpp
ItemUseResult result = game.itemService().useOnParty(player, "potion", 0);
for (const std::string& message : result.messages)
    std::cout << message << "\n";
```

Dans le jeu, utilise `useOnParty` : c'est le seul qui exécute `item_used`, `level_up` et `evolution`.

### Ce que tu peux en faire

Menu du sac, griser les entrées inutiles, CT, pierres d'évolution.

### Remplacer

Le service non. Un nouvel objet se fait en JSON en combinant les effets existants. Un effet vraiment nouveau demande du C++ dans la bibliothèque.

### Utilisé par la bibliothèque dans

Moteur de combat et menu de combat.

## IPokedexService : `pokedex()`

Enregistre les espèces vues et capturées. Le modèle `Pokedex` ne sait que compter ; le service sait comment on enregistre une espèce : il l'enregistre avec sa forme de base.

### Méthodes

| Méthode | Fait |
|---|---|
| `registerSeen(player, espèce)` | marque une espèce comme vue |
| `registerCaught(player, espèce)` | marque une espèce comme capturée (et vue) |
| `seenCount(player)`, `caughtCount(player)` | combien d'espèces de base |

### Déclaration

```cpp
class IPokedexService {
public:
    void registerSeen(Player& player, std::string_view speciesId) const;
    void registerCaught(Player& player, std::string_view speciesId) const;
    int seenCount(const Player& player) const;
    int caughtCount(const Player& player) const;
};
```

### Exemple

```cpp
std::cout << game.pokedex().caughtCount(player) << " capturés\n";
```

### Ce que tu peux en faire

Écran du Pokédex, récompenses pour les objectifs (par exemple dans un observateur de `caught`).

### Remplacer

Les événements qui l'appellent.

### Utilisé par la bibliothèque dans

Les événements `evolution`, `pokemon_received`, `trade_completed` et `egg_hatched` (`registerCaught`).

## IObedienceService : `obedience()`

Tient le **niveau jusqu'auquel les Pokémon t'obéissent**. Il part de 10 (`kBaseObedienceLevel`) et monte avec les badges.

### Méthodes

| Méthode | Fait |
|---|---|
| `level(player)` | le niveau actuel |
| `raise(player, niveau)` | l'augmente (ne le baisse jamais) jusqu'à `maxLevel` |
| `obeys(player, pokemon)` | `true` si le Pokémon obéit : tu l'as entraîné toi-même (tu es son dresseur d'origine) ou son niveau ne dépasse pas celui d'obéissance |

Le niveau vient de `badge_earned` : qui donne le badge a `"obedienceLevel"` dans son JSON (de 1 à `maxLevel` ; `VictoryEvent` le passe comme `amount`, la Ligue passe le maximum). **Le moteur de combat n'applique pas encore la désobéissance** : `obeys` te sert à le faire dans ton controller.

### Déclaration

```cpp
class IObedienceService {
public:
    int level(const Player& player) const;
    void raise(Player& player, int level) const;
    bool obeys(const Player& player, const Pokemon& pokemon) const;
};
```

### Exemple

```cpp
if (!game.obedience().obeys(player, pokemon))
    afficherDesobeissance(pokemon);
```

## IBreedingService : `breeding()`

### Méthodes

| Méthode | Fait |
|---|---|
| `compatible(a, b)`, `eggChancePercent(a, b)` | pour dire au joueur si le couple convient |
| `deposit(player, indice)`, `withdraw(player, place)` | la pension |
| `step(player, pas)` | fait avancer la pension |
| `hasEgg(player)`, `collectEgg(player)` | l'œuf prêt |
| `stepEggs(player, pas)` | fait avancer les œufs de l'équipe, renvoie ceux qui ont éclos |
| `makeEgg(player, a, b)` | un œuf tout de suite |

Exécute `egg_hatched`, qui note l'espèce dans le Pokédex et porte l'amitié à au moins 120. Les pas avancent déjà tout seuls avec `exploration().step`.

### Déclaration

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

### Exemple

```cpp
game.breeding().deposit(player, 1);
game.breeding().deposit(player, 1);
game.breeding().step(player, 1000);
if (game.breeding().hasEgg(player))
    game.breeding().collectEgg(player);
```

### Remplacer

Probabilités et pas sont dans `config/game.json`. Pour changer ce qui se passe à chaque pas, remplace `step_taken`.

### Utilisé par la bibliothèque dans

`step_taken`.

## IPokemonTradeService : `pokemonTrade()`

`canTrade(a, i, b, j)` et `trade(a, i, b, j)`. Fait évoluer ceux qui évoluent par échange. Exécute `trade_completed` pour les deux.

### Déclaration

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

### Exemple

```cpp
Player other = game.trainerFactory().createPlayer("friend", "Blue");
other.receivePokemon(game.pokemonFactory().create("kadabra", 30));
if (game.pokemonTrade().canTrade(player, 0, other, 0))
    game.pokemonTrade().trade(player, 0, other, 0);
```

### Ce que tu peux en faire

Échanges avec un PNJ ou entre deux sauvegardes.

### Remplacer

Non.

### Utilisé par la bibliothèque dans

Personne. Une enveloppe suffit.
