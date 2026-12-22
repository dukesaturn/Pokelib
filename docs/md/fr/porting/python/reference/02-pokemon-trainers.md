# 2. Pokémon et dresseurs

[← Référence](00-index.md)

Chapitres du guide : [Pokémon](../guide/03-pokemon.md), [Dresseurs](../guide/04-trainers.md), [Objets](../guide/05-items.md).

**Dans cette page**

| Entrée | À quoi elle sert |
|---|---|
| [PokemonFactory : `pokemon_factory`](#pokemonfactory--pokemon_factory) | Crée et reconstruit des Pokémon |
| [TrainerFactory : `trainer_factory`](#trainerfactory--trainer_factory) | Crée joueurs et dresseurs |
| [EvolutionService : `evolutions`](#evolutionservice--evolutions) | Fait évoluer |
| [FriendshipService : `friendship`](#friendshipservice--friendship) | Change l'amitié |
| [GiftService : `gifts`](#giftservice--gifts) | Donne un Pokémon au joueur |
| [ItemService : `item_service`](#itemservice--item_service) | Utilise les objets |
| [PokedexService : `pokedex`](#pokedexservice--pokedex) | Enregistre espèces vues et capturées |
| [ObedienceService : `obedience`](#obedienceservice--obedience) | Le niveau jusqu'auquel ils t'obéissent |
| [BreedingService : `breeding`](#breedingservice--breeding) | Pension et œufs |
| [PokemonTradeService : `pokemon_trade`](#pokemontradeservice--pokemon_trade) | Échanges entre dresseurs |

## PokemonFactory : `pokemon_factory`

### Méthodes

| Méthode | Fait |
|---|---|
| `create(espece, niveau)` | un Pokémon avec nature, IV, sexe et talent au hasard |
| `create(PokemonSpec)` | un Pokémon avec ce que tu décides |
| `restore(PokemonState)` | reconstruit un Pokémon depuis `snapshot()` |

Si tu n'indiques pas les capacités, il reçoit les dernières apprises à son niveau.

### Exemple

```python
spec = pokelib.PokemonSpec()
spec.species_id = "pikachu"
spec.level = 20
spec.shiny = True
spec.moves = ["thunder_shock", "quick_attack"]
special = game.pokemon_factory.create(spec)
copy = game.pokemon_factory.restore(special.snapshot())
```

### Ce que tu peux en faire

Starters, légendaires avec IV fixes, chromatiques d'un événement, œufs cadeaux, copies d'un Pokémon.

### Remplacer

Non. Des règles comme les IV maximum et la probabilité de chromatique sont dans `config/game.json`. Pour forcer quelque chose, utilise `PokemonSpec`.

### Utilisé par la bibliothèque dans

Dresseurs, rencontres sauvages, pension, sauvegardes. Une enveloppe ne change pas les Pokémon créés là.

## TrainerFactory : `trainer_factory`

### Méthodes

| Méthode | Fait |
|---|---|
| `create_player(id, nom)` | un joueur vide, sans événement `new_game` |
| `create_npc(idDresseur)` | le dresseur des JSON, avec équipe et sac |

### Exemple

```python
friend_player = game.trainer_factory.create_player("friend", "Blue")
leader = game.trainer_factory.create_npc("leader_flint")
for pokemon in leader.party:
    print(pokemon.species.id)
```

Pour commencer une partie, utilise `game.new_game`.

### Ce que tu peux en faire

Un deuxième joueur pour échanges et combats locaux, l'aperçu de l'équipe d'un champion d'arène.

### Remplacer

Non. Les équipes sont dans `trainers/*.json`. Pour changer le début de partie, change `config/newgame.json` ou remplace l'événement `new_game`.

### Utilisé par la bibliothèque dans

`new_game`, dresseurs sur la carte, sessions de combat, sauvegardes.

## EvolutionService : `evolutions`

### Méthodes

| Méthode | Fait |
|---|---|
| `pending(player, index)` | l'espèce en laquelle il peut évoluer par niveau, s'il y en a une |
| `evolve(player, index)` | le fait évoluer |
| `evolve_to(player, index, espece)` | évolution que tu décides |

Exécute l'événement `evolution`.

### Exemple

```python
target = game.evolutions.pending(player, 0)
if target:
    game.evolutions.evolve(player, 0)
```

Attention : les événements `victory`, `wild_victory`, `caught` et `fled` font évoluer tout seuls ceux qui sont prêts. Pour demander confirmation, tu dois les remplacer.

### Ce que tu peux en faire

Demander confirmation avant d'évoluer, évolutions spéciales dans un lieu.

### Remplacer

Les conditions sont dans les JSON des espèces.

### Utilisé par la bibliothèque dans

Les événements de fin de combat.

## FriendshipService : `friendship`

`change(player, index, delta)` change l'amitié et renvoie la nouvelle valeur. Exécute `friendship_changed` (un événement vide : à remplir ou à observer).

### Exemple

```python
game.friendship.change(player, 0, 10)
```

### Ce que tu peux en faire

Massages, baies, pénalités.

### Remplacer

Les augmentations automatiques sont dans les événements `level_up` et `pokemon_fainted` : remplace ceux-là.

### Utilisé par la bibliothèque dans

`level_up`, `pokemon_fainted`.

## GiftService : `gifts`

### Méthodes

| Méthode | Fait | Événements |
|---|---|---|
| `give(player, pokemon)` | dans l'équipe, ou dans le PC si elle est pleine | `pokemon_received` |
| `choose_starter(player, pokemon)` | comme ci-dessus | aussi `starter_chosen` |

Renvoie `Party`, `Pc` ou `None` (pas de place).

### Exemple

```python
where = game.gifts.choose_starter(player, game.pokemon_factory.create("squirtle", 5))
if where == pokelib.ReceiveDestination.NONE:
    "Il n'y a pas de place\n"
```

### Remplacer

Où finit le Pokémon, non. Ce qui se passe après, oui : `pokemon_received` le note dans le Pokédex, `starter_chosen` pose le drapeau `has_starter`.

### Utilisé par la bibliothèque dans

Aucun. Une enveloppe suffit.

## ItemService : `item_service`

### Méthodes

| Méthode | Fait |
|---|---|
| `can_use(item, pokemon)` | dit s'il aurait un effet |
| `use(item, pokemon)` | applique, sans toucher au sac |
| `use_from_bag(bag, id, pokemon)` | applique et consomme |
| `use_on_party(player, id, index)` | comme ci-dessus, et exécute les événements |

`ItemUseContext` porte `move_slot` (pour les éthers) et `replace_move_slot` (pour les CT avec quatre capacités). `ItemUseResult` dit s'il a été utilisé, avec les messages déjà traduits. Les CS ne se consomment pas.

### Exemple

```python
result = game.item_service.use_on_party(player, "potion", 0)
for message in result.messages:
    print(message)
```

Dans le jeu, utilise `use_on_party` : c'est le seul qui exécute `item_used`, `level_up` et `evolution`.

### Ce que tu peux en faire

Menu du sac, éteindre les entrées inutiles, CT, pierres d'évolution.

### Remplacer

Le service non. Un nouvel objet se fait en JSON en combinant les effets existants. Un effet vraiment nouveau demande du C++ dans la bibliothèque.

### Utilisé par la bibliothèque dans

Moteur de combat et menu de combat.

## PokedexService : `pokedex`

Enregistre les espèces vues et capturées. Le modèle `Pokedex` ne sait que compter ; le service sait comment on enregistre une espèce : il l'enregistre avec sa forme de base.

### Méthodes

| Méthode | Fait |
|---|---|
| `register_seen(player, espece)` | marque une espèce comme vue |
| `register_caught(player, espece)` | marque une espèce comme capturée (et vue) |
| `seen_count(player)`, `caught_count(player)` | combien d'espèces de base |

### Exemple

```python
print(f"{game.pokedex.caught_count(player)} capturés\n")
```

### Ce que tu peux en faire

Écran du Pokédex, récompenses pour les objectifs (par exemple dans un observateur de `caught`).

### Remplacer

Les événements qui l'appellent.

### Utilisé par la bibliothèque dans

Les événements `evolution`, `pokemon_received`, `trade_completed` et `egg_hatched` (`register_caught`).

## ObedienceService : `obedience`

Il tient le **niveau jusqu'auquel les Pokémon t'obéissent**. Il part de 10 (`baseObedienceLevel` dans `game.json`) et monte avec les badges.

### Méthodes

| Méthode | Fait |
|---|---|
| `level(player)` | le niveau actuel |
| `raise(player, niveau)` | le relève (jamais ne le baisse) jusqu'à `maxLevel` |
| `obeys(player, pokemon)` | `true` si le Pokémon obéit : c'est toi qui l'as entraîné (tu es son dresseur d'origine) ou son niveau ne dépasse pas celui d'obéissance |

Le niveau vient de `badge_earned` : qui donne le badge a `"obedienceLevel"` dans son JSON (de 1 à `maxLevel` ; `VictoryEvent` le passe comme `amount`, la Ligue passe le maximum). **Le moteur de combat n'applique pas encore la désobéissance** : `obeys` te sert à le faire dans ton controller.

### Exemple

```python
if not game.obedience.obeys(player, pokemon):
    montrer_desobeit(pokemon)
```

## BreedingService : `breeding`

### Méthodes

| Méthode | Fait |
|---|---|
| `compatible(a, b)`, `egg_chance_percent(a, b)` | pour dire au joueur si le couple convient |
| `deposit(player, index)`, `withdraw(player, place)` | la pension |
| `step(player, pas)` | fait avancer la pension |
| `has_egg(player)`, `collect_egg(player)` | l'œuf prêt |
| `step_eggs(player, pas)` | fait avancer les œufs de l'équipe, renvoie ceux qui ont éclos |
| `make_egg(player, a, b)` | un œuf tout de suite |

Exécute `egg_hatched`, qui note l'espèce dans le Pokédex et porte l'amitié à au moins 120. Les pas avancent déjà tout seuls avec `exploration.step`.

### Exemple

```python
game.breeding.deposit(player, 1)
game.breeding.deposit(player, 1)
game.breeding.step(player, 1000)
if game.breeding.has_egg(player):
    game.breeding.collect_egg(player)
```

### Remplacer

Probabilités et pas sont dans `config/game.json`. Pour changer ce qui se passe à chaque pas, remplace `step_taken`.

### Utilisé par la bibliothèque dans

`step_taken`.

## PokemonTradeService : `pokemon_trade`

`can_trade(a, i, b, j)` et `trade(a, i, b, j)`. Il fait évoluer ceux qui évoluent par échange. Exécute `trade_completed` pour les deux.

### Exemple

```python
other = game.trainer_factory.create_player("friend", "Blue")
other.receive_pokemon(game.pokemon_factory.create("kadabra", 30))
if game.pokemon_trade.can_trade(player, 0, other, 0):
    game.pokemon_trade.trade(player, 0, other, 0)
```

### Ce que tu peux en faire

Échanges avec un PNJ ou entre deux sauvegardes.

### Remplacer

Non.

### Utilisé par la bibliothèque dans

Aucun. Une enveloppe suffit.
