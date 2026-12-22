# 2. Pokémon e allenatori

[← Reference](00-index.md)

Capitoli della guida: [Pokémon](../guide/03-pokemon.md), [Allenatori](../guide/04-trainers.md), [Strumenti](../guide/05-items.md).

**In questa pagina**

| Voce | A cosa serve |
|---|---|
| [PokemonFactory: `pokemon_factory`](#pokemonfactory-pokemon_factory) | Crea e ricostruisce Pokémon |
| [TrainerFactory: `trainer_factory`](#trainerfactory-trainer_factory) | Crea giocatori e allenatori |
| [EvolutionService: `evolutions`](#evolutionservice-evolutions) | Fa evolvere |
| [FriendshipService: `friendship`](#friendshipservice-friendship) | Cambia l'amicizia |
| [GiftService: `gifts`](#giftservice-gifts) | Dà un Pokémon al giocatore |
| [ItemService: `item_service`](#itemservice-item_service) | Usa gli strumenti |
| [PokedexService: `pokedex`](#pokedexservice-pokedex) | Registra specie viste e catturate |
| [ObedienceService: `obedience`](#obedienceservice-obedience) | Il livello fino a cui ti obbediscono |
| [BreedingService: `breeding`](#breedingservice-breeding) | Pensione e uova |
| [PokemonTradeService: `pokemon_trade`](#pokemontradeservice-pokemon_trade) | Scambi tra allenatori |

## PokemonFactory: `pokemon_factory`

### Metodi

| Metodo | Fa |
|---|---|
| `create(specie, livello)` | un Pokémon con natura, IV, sesso e abilità a caso |
| `create(PokemonSpec)` | un Pokémon con ciò che decidi tu |
| `restore(PokemonState)` | ricostruisce un Pokémon da `snapshot()` |

Se non indichi le mosse, riceve le ultime imparate al suo livello.

### Esempio

```python
spec = pokelib.PokemonSpec()
spec.species_id = "pikachu"
spec.level = 20
spec.shiny = True
spec.moves = ["thunder_shock", "quick_attack"]
special = game.pokemon_factory.create(spec)
copy = game.pokemon_factory.restore(special.snapshot())
```

### Cosa puoi farci

Starter, leggendari con IV fissi, shiny di un evento, uova regalo, copie di un Pokémon.

### Sostituire

No. Regole come IV massimi e probabilità shiny stanno in `config/game.json`. Per forzare qualcosa usa `PokemonSpec`.

### Usato dalla libreria da

Allenatori, incontri selvatici, pensione, salvataggi. Un involucro non cambia i Pokémon creati lì.

## TrainerFactory: `trainer_factory`

### Metodi

| Metodo | Fa |
|---|---|
| `create_player(id, nome)` | un giocatore vuoto, senza evento `new_game` |
| `create_npc(idAllenatore)` | l'allenatore dei JSON, con squadra e zaino |

### Esempio

```python
friend_player = game.trainer_factory.create_player("friend", "Blue")
leader = game.trainer_factory.create_npc("leader_flint")
for pokemon in leader.party:
    print(pokemon.species.id)
```

Per iniziare una partita usa `game.new_game`.

### Cosa puoi farci

Un secondo giocatore per scambi e lotte locali, l'anteprima della squadra di un capopalestra.

### Sostituire

No. Le squadre stanno in `trainers/*.json`. Per cambiare l'inizio partita cambia `config/newgame.json` o sostituisci l'evento `new_game`.

### Usato dalla libreria da

`new_game`, allenatori sulla mappa, sessioni di lotta, salvataggi.

## EvolutionService: `evolutions`

### Metodi

| Metodo | Fa |
|---|---|
| `pending(player, indice)` | la specie in cui può evolvere per livello, se c'è |
| `evolve(player, indice)` | la fa evolvere |
| `evolve_to(player, indice, specie)` | evoluzione che decidi tu |

Esegue l'evento `evolution`.

### Esempio

```python
target = game.evolutions.pending(player, 0)
if target:
    game.evolutions.evolve(player, 0)
```

Attenzione: gli eventi `victory`, `wild_victory`, `caught` e `fled` fanno evolvere da soli chi è pronto. Per chiedere conferma devi sostituirli.

### Cosa puoi farci

Chiedere conferma prima di evolvere, evoluzioni speciali in un luogo.

### Sostituire

Le condizioni stanno nei JSON delle specie.

### Usato dalla libreria da

Gli eventi di fine lotta.

## FriendshipService: `friendship`

`change(player, indice, delta)` cambia l'amicizia e restituisce il valore nuovo. Esegue `friendship_changed` (un evento vuoto: da riempire o da osservare).

### Esempio

```python
game.friendship.change(player, 0, 10)
```

### Cosa puoi farci

Massaggi, bacche, penalità.

### Sostituire

Gli aumenti automatici sono negli eventi `level_up` e `pokemon_fainted`: sostituisci quelli.

### Usato dalla libreria da

`level_up`, `pokemon_fainted`.

## GiftService: `gifts`

### Metodi

| Metodo | Fa | Eventi |
|---|---|---|
| `give(player, pokemon)` | in squadra, o nel PC se è piena | `pokemon_received` |
| `choose_starter(player, pokemon)` | come sopra | anche `starter_chosen` |

Restituisce `Party`, `Pc` o `None` (nessun posto).

### Esempio

```python
where = game.gifts.choose_starter(player, game.pokemon_factory.create("squirtle", 5))
if where == pokelib.ReceiveDestination.NONE:
    "Non c'è posto\n"
```

### Sostituire

Dove finisce il Pokémon no. Cosa succede dopo sì: `pokemon_received` lo segna nel Pokédex, `starter_chosen` imposta il flag `has_starter`.

### Usato dalla libreria da

Nessuno. Un involucro basta.

## ItemService: `item_service`

### Metodi

| Metodo | Fa |
|---|---|
| `can_use(item, pokemon)` | dice se avrebbe effetto |
| `use(item, pokemon)` | applica, senza toccare lo zaino |
| `use_from_bag(bag, id, pokemon)` | applica e consuma |
| `use_on_party(player, id, indice)` | come sopra, ed esegue gli eventi |

`ItemUseContext` porta `move_slot` (per gli eteri) e `replace_move_slot` (per le MT con quattro mosse). `ItemUseResult` dice se è stato usato, con i messaggi già tradotti. Le MN non si consumano.

### Esempio

```python
result = game.item_service.use_on_party(player, "potion", 0)
for message in result.messages:
    print(message)
```

Nel gioco usa `use_on_party`: è l'unico che esegue `item_used`, `level_up` ed `evolution`.

### Cosa puoi farci

Menu zaino, spegnere le voci inutili, MT, pietre evolutive.

### Sostituire

Il servizio no. Un nuovo strumento si fa in JSON combinando gli effetti esistenti. Un effetto davvero nuovo richiede C++ nella libreria.

### Usato dalla libreria da

Motore di lotta e menu di lotta.

## PokedexService: `pokedex`

Registra le specie viste e catturate. Il modello `Pokedex` sa solo contare; il servizio sa come si registra una specie: la registra insieme alla sua forma base.

### Metodi

| Metodo | Fa |
|---|---|
| `register_seen(player, specie)` | segna una specie come vista |
| `register_caught(player, specie)` | segna una specie come catturata (e vista) |
| `seen_count(player)`, `caught_count(player)` | quante specie base |

### Esempio

```python
print(f"{game.pokedex.caught_count(player)} catturati\n")
```

### Cosa puoi farci

Schermata del Pokédex, premi per i traguardi (per esempio in un osservatore di `caught`).

### Sostituire

Gli eventi che lo chiamano.

### Usato dalla libreria da

Gli eventi `evolution`, `pokemon_received`, `trade_completed` e `egg_hatched` (`register_caught`).

## ObedienceService: `obedience`

Tiene il **livello fino a cui i Pokémon ti obbediscono**. Parte da 10 (`baseObedienceLevel` in `game.json`) e sale con le medaglie.

### Metodi

| Metodo | Fa |
|---|---|
| `level(player)` | il livello attuale |
| `raise(player, livello)` | lo alza (mai lo abbassa) fino a `maxLevel` |
| `obeys(player, pokemon)` | `true` se il Pokémon obbedisce: l'hai allenato tu (è tuo allenatore originale) o il suo livello non supera quello di obbedienza |

Il livello viene da `badge_earned`: chi dà la medaglia ha `"obedienceLevel"` nel suo JSON (da 1 a `maxLevel`; `VictoryEvent` lo passa come `amount`, la Lega passa il massimo). **Il motore di lotta non applica ancora la disobbedienza**: `obeys` ti serve per farlo nel tuo controller.

### Esempio

```python
if not game.obedience.obeys(player, pokemon):
    mostra_disobbedisce(pokemon)
```

## BreedingService: `breeding`

### Metodi

| Metodo | Fa |
|---|---|
| `compatible(a, b)`, `egg_chance_percent(a, b)` | per dire al giocatore se la coppia va bene |
| `deposit(player, indice)`, `withdraw(player, posto)` | la pensione |
| `step(player, passi)` | fa avanzare la pensione |
| `has_egg(player)`, `collect_egg(player)` | l'uovo pronto |
| `step_eggs(player, passi)` | fa avanzare le uova in squadra, restituisce chi si è schiuso |
| `make_egg(player, a, b)` | un uovo subito |

Esegue `egg_hatched`, che segna la specie nel Pokédex e porta l'amicizia ad almeno 120. I passi avanzano già da soli con `exploration.step`.

### Esempio

```python
game.breeding.deposit(player, 1)
game.breeding.deposit(player, 1)
game.breeding.step(player, 1000)
if game.breeding.has_egg(player):
    game.breeding.collect_egg(player)
```

### Sostituire

Probabilità e passi stanno in `config/game.json`. Per cambiare cosa succede a ogni passo sostituisci `step_taken`.

### Usato dalla libreria da

`step_taken`.

## PokemonTradeService: `pokemon_trade`

`can_trade(a, i, b, j)` e `trade(a, i, b, j)`. Fa evolvere chi evolve per scambio. Esegue `trade_completed` per entrambi.

### Esempio

```python
other = game.trainer_factory.create_player("friend", "Blue")
other.receive_pokemon(game.pokemon_factory.create("kadabra", 30))
if game.pokemon_trade.can_trade(player, 0, other, 0):
    game.pokemon_trade.trade(player, 0, other, 0)
```

### Cosa puoi farci

Scambi con un NPC o tra due salvataggi.

### Sostituire

No.

### Usato dalla libreria da

Nessuno. Un involucro basta.
