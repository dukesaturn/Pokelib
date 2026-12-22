# 2. Pokémon e treinadores

[← Referência](00-index.md)

Capítulos do guia: [Pokémon](../guide/03-pokemon.md), [Treinadores](../guide/04-trainers.md), [Itens](../guide/05-items.md).

**Nesta página**

| Item | Para que serve |
|---|---|
| [PokemonFactory: `pokemon_factory`](#pokemonfactory-pokemon_factory) | Cria e reconstrói Pokémon |
| [TrainerFactory: `trainer_factory`](#trainerfactory-trainer_factory) | Cria jogadores e treinadores |
| [EvolutionService: `evolutions`](#evolutionservice-evolutions) | Faz evoluir |
| [FriendshipService: `friendship`](#friendshipservice-friendship) | Muda a amizade |
| [GiftService: `gifts`](#giftservice-gifts) | Dá um Pokémon ao jogador |
| [ItemService: `item_service`](#itemservice-item_service) | Usa os itens |
| [PokedexService: `pokedex`](#pokedexservice-pokedex) | Registra espécies vistas e capturadas |
| [ObedienceService: `obedience`](#obedienceservice-obedience) | O nível até o qual obedecem a você |
| [BreedingService: `breeding`](#breedingservice-breeding) | Creche e ovos |
| [PokemonTradeService: `pokemon_trade`](#pokemontradeservice-pokemon_trade) | Trocas entre treinadores |

## PokemonFactory: `pokemon_factory`

### Métodos

| Método | Faz |
|---|---|
| `create(especie, nivel)` | um Pokémon com natureza, IVs, sexo e habilidade aleatórios |
| `create(PokemonSpec)` | um Pokémon com o que você decidir |
| `restore(PokemonState)` | reconstrói um Pokémon a partir de `snapshot()` |

Se você não indicar os golpes, ele recebe os últimos aprendidos no nível dele.

### Exemplo

```python
spec = pokelib.PokemonSpec()
spec.species_id = "pikachu"
spec.level = 20
spec.shiny = True
spec.moves = ["thunder_shock", "quick_attack"]
special = game.pokemon_factory.create(spec)
copy = game.pokemon_factory.restore(special.snapshot())
```

### O que você pode fazer com ele

Iniciais, lendários com IVs fixos, shiny de um evento, ovos de presente, cópias de um Pokémon.

### Substituir

Não. Regras como IVs máximos e probabilidade de shiny ficam em `config/game.json`. Para forçar algo, use `PokemonSpec`.

### Usado pela biblioteca por

Treinadores, encontros selvagens, creche, salvamentos. Um envoltório não muda os Pokémon criados ali.

## TrainerFactory: `trainer_factory`

### Métodos

| Método | Faz |
|---|---|
| `create_player(id, nome)` | um jogador vazio, sem o evento `new_game` |
| `create_npc(idTreinador)` | o treinador dos JSONs, com equipe e mochila |

### Exemplo

```python
friend_player = game.trainer_factory.create_player("friend", "Blue")
leader = game.trainer_factory.create_npc("leader_flint")
for pokemon in leader.party:
    print(pokemon.species.id)
```

Para começar uma partida, use `game.new_game`.

### O que você pode fazer com ele

Um segundo jogador para trocas e batalhas locais, a prévia da equipe de um líder de ginásio.

### Substituir

Não. As equipes ficam em `trainers/*.json`. Para mudar o início da partida, altere `config/newgame.json` ou substitua o evento `new_game`.

### Usado pela biblioteca por

`new_game`, treinadores no mapa, sessões de batalha, salvamentos.

## EvolutionService: `evolutions`

### Métodos

| Método | Faz |
|---|---|
| `pending(player, indice)` | a espécie em que pode evoluir por nível, se houver |
| `evolve(player, indice)` | faz evoluir |
| `evolve_to(player, indice, especie)` | evolução que você decide |

Executa o evento `evolution`.

### Exemplo

```python
target = game.evolutions.pending(player, 0)
if target:
    game.evolutions.evolve(player, 0)
```

Atenção: os eventos `victory`, `wild_victory`, `caught` e `fled` fazem evoluir sozinhos os que estiverem prontos. Para pedir confirmação, é preciso substituí-los.

### O que você pode fazer com ele

Pedir confirmação antes de evoluir, evoluções especiais em um lugar.

### Substituir

As condições ficam nos JSONs das espécies.

### Usado pela biblioteca por

Os eventos de fim de batalha.

## FriendshipService: `friendship`

`change(player, indice, delta)` muda a amizade e retorna o novo valor. Executa `friendship_changed` (um evento vazio: para preencher ou observar).

### Exemplo

```python
game.friendship.change(player, 0, 10)
```

### O que você pode fazer com ele

Massagens, berries, penalidades.

### Substituir

Os aumentos automáticos estão nos eventos `level_up` e `pokemon_fainted`: substitua esses.

### Usado pela biblioteca por

`level_up`, `pokemon_fainted`.

## GiftService: `gifts`

### Métodos

| Método | Faz | Eventos |
|---|---|---|
| `give(player, pokemon)` | na equipe, ou no PC se estiver cheia | `pokemon_received` |
| `choose_starter(player, pokemon)` | como acima | também `starter_chosen` |

Retorna `Party`, `Pc` ou `None` (sem lugar).

### Exemplo

```python
where = game.gifts.choose_starter(player, game.pokemon_factory.create("squirtle", 5))
if where == pokelib.ReceiveDestination.NONE:
    "Não há lugar\n"
```

### Substituir

Onde o Pokémon vai parar, não. O que acontece depois, sim: `pokemon_received` o registra na Pokédex, `starter_chosen` define a flag `has_starter`.

### Usado pela biblioteca por

Ninguém. Um envoltório basta.

## ItemService: `item_service`

### Métodos

| Método | Faz |
|---|---|
| `can_use(item, pokemon)` | diz se teria efeito |
| `use(item, pokemon)` | aplica, sem mexer na mochila |
| `use_from_bag(bag, id, pokemon)` | aplica e consome |
| `use_on_party(player, id, indice)` | como acima, e executa os eventos |

`ItemUseContext` leva `move_slot` (para os éteres) e `replace_move_slot` (para as TMs com quatro golpes). `ItemUseResult` diz se foi usado, com as mensagens já traduzidas. As HMs não são consumidas.

### Exemplo

```python
result = game.item_service.use_on_party(player, "potion", 0)
for message in result.messages:
    print(message)
```

No jogo, use `use_on_party`: é o único que executa `item_used`, `level_up` e `evolution`.

### O que você pode fazer com ele

Menu da mochila, desligar as opções inúteis, TMs, pedras evolutivas.

### Substituir

O serviço, não. Um item novo se faz em JSON combinando os efeitos existentes. Um efeito realmente novo exige C++ na biblioteca.

### Usado pela biblioteca por

Motor de batalha e menus de batalha.

## PokedexService: `pokedex`

Registra as espécies vistas e capturadas. O modelo `Pokedex` só sabe contar; o serviço sabe como se registra uma espécie: registra junto com a forma base.

### Métodos

| Método | Faz |
|---|---|
| `register_seen(player, especie)` | marca uma espécie como vista |
| `register_caught(player, especie)` | marca uma espécie como capturada (e vista) |
| `seen_count(player)`, `caught_count(player)` | quantas espécies base |

### Exemplo

```python
print(f"{game.pokedex.caught_count(player)} capturados\n")
```

### O que você pode fazer com ele

Tela da Pokédex, prêmios por metas (por exemplo em um observador de `caught`).

### Substituir

Os eventos que o chamam.

### Usado pela biblioteca por

Os eventos `evolution`, `pokemon_received`, `trade_completed` e `egg_hatched` (`register_caught`).

## ObedienceService: `obedience`

Guarda o **nível até o qual os Pokémon obedecem a você**. Começa em 10 (`baseObedienceLevel` em `game.json`) e sobe com as insígnias.

### Métodos

| Método | Faz |
|---|---|
| `level(player)` | o nível atual |
| `raise(player, nivel)` | aumenta (nunca diminui) até `maxLevel` |
| `obeys(player, pokemon)` | `true` se o Pokémon obedece: foi você quem o treinou (é o seu treinador original) ou o nível dele não passa do de obediência |

O nível vem de `badge_earned`: quem dá a insígnia tem `"obedienceLevel"` no JSON (de 1 a `maxLevel`; `VictoryEvent` o passa como `amount`, a Liga passa o máximo). **O motor de batalha ainda não aplica a desobediência**: `obeys` serve para você fazer isso no seu controller.

### Exemplo

```python
if not game.obedience.obeys(player, pokemon):
    mostra_disobbedisce(pokemon)
```

## BreedingService: `breeding`

### Métodos

| Método | Faz |
|---|---|
| `compatible(a, b)`, `egg_chance_percent(a, b)` | para dizer ao jogador se o casal serve |
| `deposit(player, indice)`, `withdraw(player, posicao)` | a creche |
| `step(player, passos)` | avança a creche |
| `has_egg(player)`, `collect_egg(player)` | o ovo pronto |
| `step_eggs(player, passos)` | avança os ovos da equipe, retorna quem chocou |
| `make_egg(player, a, b)` | um ovo na hora |

Executa `egg_hatched`, que registra a espécie na Pokédex e leva a amizade a pelo menos 120. Os passos já avançam sozinhos com `exploration.step`.

### Exemplo

```python
game.breeding.deposit(player, 1)
game.breeding.deposit(player, 1)
game.breeding.step(player, 1000)
if game.breeding.has_egg(player):
    game.breeding.collect_egg(player)
```

### Substituir

Probabilidade e passos ficam em `config/game.json`. Para mudar o que acontece a cada passo, substitua `step_taken`.

### Usado pela biblioteca por

`step_taken`.

## PokemonTradeService: `pokemon_trade`

`can_trade(a, i, b, j)` e `trade(a, i, b, j)`. Faz evoluir quem evolui por troca. Executa `trade_completed` para ambos.

### Exemplo

```python
other = game.trainer_factory.create_player("friend", "Blue")
other.receive_pokemon(game.pokemon_factory.create("kadabra", 30))
if game.pokemon_trade.can_trade(player, 0, other, 0):
    game.pokemon_trade.trade(player, 0, other, 0)
```

### O que você pode fazer com ele

Trocas com um NPC ou entre dois salvamentos.

### Substituir

Não.

### Usado pela biblioteca por

Ninguém. Um envoltório basta.
