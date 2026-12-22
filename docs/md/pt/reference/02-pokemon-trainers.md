# 2. Pokémon e treinadores

[← Referência](00-index.md)

Capítulos do guia: [Pokémon](../guide/03-pokemon.md), [Treinadores](../guide/04-trainers.md), [Itens](../guide/05-items.md).

**Nesta página**

| Item | Para que serve |
|---|---|
| [IPokemonFactory: `pokemonFactory()`](#ipokemonfactory-pokemonfactory) | Cria e reconstrói Pokémon |
| [ITrainerFactory: `trainerFactory()`](#itrainerfactory-trainerfactory) | Cria jogadores e treinadores |
| [IEvolutionService: `evolutions()`](#ievolutionservice-evolutions) | Faz evoluir |
| [IFriendshipService: `friendship()`](#ifriendshipservice-friendship) | Muda a amizade |
| [IGiftService: `gifts()`](#igiftservice-gifts) | Dá um Pokémon ao jogador |
| [IItemService: `itemService()`](#iitemservice-itemservice) | Usa os itens |
| [IPokedexService: `pokedex()`](#ipokedexservice-pokedex) | Registra espécies vistas e capturadas |
| [IObedienceService: `obedience()`](#iobedienceservice-obedience) | O nível até o qual obedecem a você |
| [IBreedingService: `breeding()`](#ibreedingservice-breeding) | Creche e ovos |
| [IPokemonTradeService: `pokemonTrade()`](#ipokemontradeservice-pokemontrade) | Trocas entre treinadores |

## IPokemonFactory: `pokemonFactory()`

### Métodos

| Método | Faz |
|---|---|
| `create(especie, nivel)` | um Pokémon com natureza, IVs, sexo e habilidade aleatórios |
| `create(PokemonSpec)` | um Pokémon com o que você decidir |
| `restore(PokemonState)` | reconstrói um Pokémon a partir de `snapshot()` |

Se você não indicar os golpes, ele recebe os últimos aprendidos no nível dele.

### Declaração

```cpp
class IPokemonFactory {
public:
    Pokemon create(const PokemonSpec& spec) const;
    Pokemon restore(const PokemonState& state) const;

    Pokemon create(std::string speciesId, int level) const;
};
```

### Exemplo

```cpp
PokemonSpec spec;
spec.speciesId = "pikachu";
spec.level = 20;
spec.shiny = true;
spec.moves = std::vector<std::string>{"thunder_shock", "quick_attack"};
Pokemon special = game.pokemonFactory().create(spec);
Pokemon copy = game.pokemonFactory().restore(special.snapshot());
```

### O que você pode fazer com ele

Iniciais, lendários com IVs fixos, shiny de um evento, ovos de presente, cópias de um Pokémon.

### Substituir

Não. Regras como IVs máximos e probabilidade de shiny ficam em `config/game.json`. Para forçar algo, use `PokemonSpec`.

### Usado pela biblioteca por

Treinadores, encontros selvagens, creche, salvamentos. Um envoltório não muda os Pokémon criados ali.

## ITrainerFactory: `trainerFactory()`

### Métodos

| Método | Faz |
|---|---|
| `createPlayer(id, nome)` | um jogador vazio, sem o evento `new_game` |
| `createNpc(idTreinador)` | o treinador dos JSONs, com equipe e mochila |

### Declaração

```cpp
class ITrainerFactory {
public:
    Player createPlayer(TrainerId id, std::string name) const;
    Npc createNpc(std::string_view trainerId) const;
};
```

### Exemplo

```cpp
Player friendPlayer = game.trainerFactory().createPlayer("friend", "Blue");
Npc leader = game.trainerFactory().createNpc("leader_flint");
for (const Pokemon& pokemon : leader.party())
    std::cout << pokemon.species().id << "\n";
```

Para começar uma partida, use `game.newGame`.

### O que você pode fazer com ele

Um segundo jogador para trocas e batalhas locais, a prévia da equipe de um líder de ginásio.

### Substituir

Não. As equipes ficam em `trainers/*.json`. Para mudar o início da partida, altere `config/newgame.json` ou substitua o evento `new_game`.

### Usado pela biblioteca por

`newGame`, treinadores no mapa, sessões de batalha, salvamentos.

## IEvolutionService: `evolutions()`

### Métodos

| Método | Faz |
|---|---|
| `pending(player, indice)` | a espécie em que pode evoluir por nível, se houver |
| `evolve(player, indice)` | faz evoluir |
| `evolveTo(player, indice, especie)` | evolução que você decide |

Executa o evento `evolution`.

### Declaração

```cpp
class IEvolutionService {
public:
    std::optional<std::string> pending(const Player& player, std::size_t partyIndex) const;
    std::optional<std::string> evolve(Player& player, std::size_t partyIndex) const;
    void evolveTo(Player& player, std::size_t partyIndex, std::string_view speciesId) const;
};
```

### Exemplo

```cpp
if (auto target = game.evolutions().pending(player, 0))
    game.evolutions().evolve(player, 0);
```

Atenção: os eventos `victory`, `wild_victory`, `caught` e `fled` fazem evoluir sozinhos os que estiverem prontos. Para pedir confirmação, é preciso substituí-los.

### O que você pode fazer com ele

Pedir confirmação antes de evoluir, evoluções especiais em um lugar.

### Substituir

As condições ficam nos JSONs das espécies.

### Usado pela biblioteca por

Os eventos de fim de batalha.

## IFriendshipService: `friendship()`

`change(player, indice, delta)` muda a amizade e retorna o novo valor. Executa `friendship_changed` (um evento vazio: para preencher ou observar).

### Declaração

```cpp
class IFriendshipService {
public:
    int change(Player& player, std::size_t partyIndex, int delta) const;
};
```

### Exemplo

```cpp
game.friendship().change(player, 0, 10);
```

### O que você pode fazer com ele

Massagens, berries, penalidades.

### Substituir

Os aumentos automáticos estão nos eventos `level_up` e `pokemon_fainted`: substitua esses.

### Usado pela biblioteca por

`level_up`, `pokemon_fainted`.

## IGiftService: `gifts()`

### Métodos

| Método | Faz | Eventos |
|---|---|---|
| `give(player, pokemon)` | na equipe, ou no PC se estiver cheia | `pokemon_received` |
| `chooseStarter(player, pokemon)` | como acima | também `starter_chosen` |

Retorna `Party`, `Pc` ou `None` (sem lugar).

### Declaração

```cpp
class IGiftService {
public:
    ReceiveDestination give(Player& player, Pokemon pokemon) const;
    ReceiveDestination chooseStarter(Player& player, Pokemon pokemon) const;
};
```

### Exemplo

```cpp
auto where = game.gifts().chooseStarter(player, game.pokemonFactory().create("squirtle", 5));
if (where == ReceiveDestination::None)
    std::cout << "Não há lugar\n";
```

### Substituir

Onde o Pokémon vai parar, não. O que acontece depois, sim: `pokemon_received` o registra na Pokédex, `starter_chosen` define a flag `has_starter`.

### Usado pela biblioteca por

Ninguém. Um envoltório basta.

## IItemService: `itemService()`

### Métodos

| Método | Faz |
|---|---|
| `canUse(item, pokemon)` | diz se teria efeito |
| `use(item, pokemon)` | aplica, sem mexer na mochila |
| `useFromBag(bag, id, pokemon)` | aplica e consome |
| `useOnParty(player, id, indice)` | como acima, e executa os eventos |

`ItemUseContext` leva `moveSlot` (para os éteres) e `replaceMoveSlot` (para as TMs com quatro golpes). `ItemUseResult` diz se foi usado, com as mensagens já traduzidas. As HMs não são consumidas.

### Declaração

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

### Exemplo

```cpp
ItemUseResult result = game.itemService().useOnParty(player, "potion", 0);
for (const std::string& message : result.messages)
    std::cout << message << "\n";
```

No jogo, use `useOnParty`: é o único que executa `item_used`, `level_up` e `evolution`.

### O que você pode fazer com ele

Menu da mochila, desligar as opções inúteis, TMs, pedras evolutivas.

### Substituir

O serviço, não. Um item novo se faz em JSON combinando os efeitos existentes. Um efeito realmente novo exige C++ na biblioteca.

### Usado pela biblioteca por

Motor de batalha e menus de batalha.

## IPokedexService: `pokedex()`

Registra as espécies vistas e capturadas. O modelo `Pokedex` só sabe contar; o serviço sabe como se registra uma espécie: registra junto com a forma base.

### Métodos

| Método | Faz |
|---|---|
| `registerSeen(player, especie)` | marca uma espécie como vista |
| `registerCaught(player, especie)` | marca uma espécie como capturada (e vista) |
| `seenCount(player)`, `caughtCount(player)` | quantas espécies base |

### Declaração

```cpp
class IPokedexService {
public:
    void registerSeen(Player& player, std::string_view speciesId) const;
    void registerCaught(Player& player, std::string_view speciesId) const;
    int seenCount(const Player& player) const;
    int caughtCount(const Player& player) const;
};
```

### Exemplo

```cpp
std::cout << game.pokedex().caughtCount(player) << " capturados\n";
```

### O que você pode fazer com ele

Tela da Pokédex, prêmios por metas (por exemplo em um observador de `caught`).

### Substituir

Os eventos que o chamam.

### Usado pela biblioteca por

Os eventos `evolution`, `pokemon_received`, `trade_completed` e `egg_hatched` (`registerCaught`).

## IObedienceService: `obedience()`

Guarda o **nível até o qual os Pokémon obedecem a você**. Começa em 10 (`kBaseObedienceLevel`) e sobe com as insígnias.

### Métodos

| Método | Faz |
|---|---|
| `level(player)` | o nível atual |
| `raise(player, nivel)` | aumenta (nunca diminui) até `maxLevel` |
| `obeys(player, pokemon)` | `true` se o Pokémon obedece: foi você quem o treinou (é o seu treinador original) ou o nível dele não passa do de obediência |

O nível vem de `badge_earned`: quem dá a insígnia tem `"obedienceLevel"` no JSON (de 1 a `maxLevel`; `VictoryEvent` o passa como `amount`, a Liga passa o máximo). **O motor de batalha ainda não aplica a desobediência**: `obeys` serve para você fazer isso no seu controller.

### Declaração

```cpp
class IObedienceService {
public:
    int level(const Player& player) const;
    void raise(Player& player, int level) const;
    bool obeys(const Player& player, const Pokemon& pokemon) const;
};
```

### Exemplo

```cpp
if (!game.obedience().obeys(player, pokemon))
    mostrarDesobediencia(pokemon);
```

## IBreedingService: `breeding()`

### Métodos

| Método | Faz |
|---|---|
| `compatible(a, b)`, `eggChancePercent(a, b)` | para dizer ao jogador se o casal serve |
| `deposit(player, indice)`, `withdraw(player, posicao)` | a creche |
| `step(player, passos)` | avança a creche |
| `hasEgg(player)`, `collectEgg(player)` | o ovo pronto |
| `stepEggs(player, passos)` | avança os ovos da equipe, retorna quem chocou |
| `makeEgg(player, a, b)` | um ovo na hora |

Executa `egg_hatched`, que registra a espécie na Pokédex e leva a amizade a pelo menos 120. Os passos já avançam sozinhos com `exploration().step`.

### Declaração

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

### Exemplo

```cpp
game.breeding().deposit(player, 1);
game.breeding().deposit(player, 1);
game.breeding().step(player, 1000);
if (game.breeding().hasEgg(player))
    game.breeding().collectEgg(player);
```

### Substituir

Probabilidade e passos ficam em `config/game.json`. Para mudar o que acontece a cada passo, substitua `step_taken`.

### Usado pela biblioteca por

`step_taken`.

## IPokemonTradeService: `pokemonTrade()`

`canTrade(a, i, b, j)` e `trade(a, i, b, j)`. Faz evoluir quem evolui por troca. Executa `trade_completed` para ambos.

### Declaração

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

### Exemplo

```cpp
Player other = game.trainerFactory().createPlayer("friend", "Blue");
other.receivePokemon(game.pokemonFactory().create("kadabra", 30));
if (game.pokemonTrade().canTrade(player, 0, other, 0))
    game.pokemonTrade().trade(player, 0, other, 0);
```

### O que você pode fazer com ele

Trocas com um NPC ou entre dois salvamentos.

### Substituir

Não.

### Usado pela biblioteca por

Ninguém. Um envoltório basta.
