# 2. Pokémon und Trainer

[← Referenz](00-index.md)

Kapitel des Leitfadens: [Pokémon](../guide/03-pokemon.md), [Trainer](../guide/04-trainers.md), [Items](../guide/05-items.md).

**Auf dieser Seite**

| Eintrag | Wofür |
|---|---|
| [PokemonFactory: `pokemon_factory`](#pokemonfactory-pokemon_factory) | Erzeugt und rekonstruiert Pokémon |
| [TrainerFactory: `trainer_factory`](#trainerfactory-trainer_factory) | Erzeugt Spieler und Trainer |
| [EvolutionService: `evolutions`](#evolutionservice-evolutions) | Lässt entwickeln |
| [FriendshipService: `friendship`](#friendshipservice-friendship) | Ändert die Freundschaft |
| [GiftService: `gifts`](#giftservice-gifts) | Gibt dem Spieler ein Pokémon |
| [ItemService: `item_service`](#itemservice-item_service) | Benutzt die Items |
| [PokedexService: `pokedex`](#pokedexservice-pokedex) | Registriert gesehene und gefangene Arten |
| [ObedienceService: `obedience`](#obedienceservice-obedience) | Das Level, bis zu dem sie dir gehorchen |
| [BreedingService: `breeding`](#breedingservice-breeding) | Pension und Eier |
| [PokemonTradeService: `pokemon_trade`](#pokemontradeservice-pokemon_trade) | Tausch zwischen Trainern |

## PokemonFactory: `pokemon_factory`

### Methoden

| Methode | Tut |
|---|---|
| `create(art, level)` | ein Pokémon mit zufälligem Wesen, zufälligen IVs, Geschlecht und Fähigkeit |
| `create(PokemonSpec)` | ein Pokémon mit dem, was du festlegst |
| `restore(PokemonState)` | rekonstruiert ein Pokémon aus `snapshot()` |

Wenn du keine Attacken angibst, bekommt es die letzten, die es auf seinem Level gelernt hat.

### Beispiel

```python
spec = pokelib.PokemonSpec()
spec.species_id = "pikachu"
spec.level = 20
spec.shiny = True
spec.moves = ["thunder_shock", "quick_attack"]
special = game.pokemon_factory.create(spec)
copy = game.pokemon_factory.restore(special.snapshot())
```

### Was du damit tun kannst

Starter, legendäre Pokémon mit festen IVs, schillernde Pokémon eines Events, Geschenk-Eier, Kopien eines Pokémon.

### Ersetzen

Nein. Regeln wie maximale IVs und Wahrscheinlichkeit für schillernde Pokémon stehen in `config/game.json`. Um etwas zu erzwingen, benutze `PokemonSpec`.

### Von der Bibliothek benutzt in

Trainer, wilde Begegnungen, Pension, Spielstände. Eine Hülle ändert die Pokémon nicht, die dort erzeugt werden.

## TrainerFactory: `trainer_factory`

### Methoden

| Methode | Tut |
|---|---|
| `create_player(id, name)` | einen leeren Spieler, ohne das Event `new_game` |
| `create_npc(trainerId)` | den Trainer aus den JSONs, mit Team und Beutel |

### Beispiel

```python
friend_player = game.trainer_factory.create_player("friend", "Blue")
leader = game.trainer_factory.create_npc("leader_flint")
for pokemon in leader.party:
    print(pokemon.species.id)
```

Um ein Spiel zu beginnen, benutze `game.new_game`.

### Was du damit tun kannst

Einen zweiten Spieler für Tausch und lokale Kämpfe, die Vorschau des Teams eines Arenaleiters.

### Ersetzen

Nein. Die Teams stehen in `trainers/*.json`. Um den Spielbeginn zu ändern, ändere `config/newgame.json` oder ersetze das Event `new_game`.

### Von der Bibliothek benutzt in

`new_game`, Trainer auf der Karte, Kampfsitzungen, Spielstände.

## EvolutionService: `evolutions`

### Methoden

| Methode | Tut |
|---|---|
| `pending(player, index)` | die Art, in die es sich per Level entwickeln kann, falls es eine gibt |
| `evolve(player, index)` | lässt es sich entwickeln |
| `evolve_to(player, index, art)` | eine Entwicklung, die du bestimmst |

Er führt das Event `evolution` aus.

### Beispiel

```python
target = game.evolutions.pending(player, 0)
if target:
    game.evolutions.evolve(player, 0)
```

Achtung: Die Events `victory`, `wild_victory`, `caught` und `fled` entwickeln von selbst, wer bereit ist. Um nach einer Bestätigung zu fragen, musst du sie ersetzen.

### Was du damit tun kannst

Vor der Entwicklung um Bestätigung bitten, besondere Entwicklungen an einem Ort.

### Ersetzen

Die Bedingungen stehen in den JSONs der Arten.

### Von der Bibliothek benutzt in

Den Events am Kampfende.

## FriendshipService: `friendship`

`change(player, index, delta)` ändert die Freundschaft und gibt den neuen Wert zurück. Er führt `friendship_changed` aus (ein leeres Event: zum Füllen oder Beobachten).

### Beispiel

```python
game.friendship.change(player, 0, 10)
```

### Was du damit tun kannst

Massagen, Beeren, Abzüge.

### Ersetzen

Die automatischen Erhöhungen stehen in den Events `level_up` und `pokemon_fainted`: Ersetze diese.

### Von der Bibliothek benutzt in

`level_up`, `pokemon_fainted`.

## GiftService: `gifts`

### Methoden

| Methode | Tut | Events |
|---|---|---|
| `give(player, pokemon)` | ins Team, oder in den PC, wenn es voll ist | `pokemon_received` |
| `choose_starter(player, pokemon)` | wie oben | auch `starter_chosen` |

Er gibt `Party`, `Pc` oder `None` (kein Platz) zurück.

### Beispiel

```python
where = game.gifts.choose_starter(player, game.pokemon_factory.create("squirtle", 5))
if where == pokelib.ReceiveDestination.NONE:
    "Kein Platz\n"
```

### Ersetzen

Wo das Pokémon landet, nein. Was danach geschieht, ja: `pokemon_received` trägt es im Pokédex ein, `starter_chosen` setzt das Flag `has_starter`.

### Von der Bibliothek benutzt in

Keinem. Eine Hülle genügt.

## ItemService: `item_service`

### Methoden

| Methode | Tut |
|---|---|
| `can_use(item, pokemon)` | sagt, ob es eine Wirkung hätte |
| `use(item, pokemon)` | wendet an, ohne den Beutel anzufassen |
| `use_from_bag(bag, id, pokemon)` | wendet an und verbraucht |
| `use_on_party(player, id, index)` | wie oben, und führt die Events aus |

`ItemUseContext` trägt `move_slot` (für die Äther) und `replace_move_slot` (für TMs bei vier Attacken). `ItemUseResult` sagt, ob es benutzt wurde, mit den schon übersetzten Meldungen. VMs werden nicht verbraucht.

### Beispiel

```python
result = game.item_service.use_on_party(player, "potion", 0)
for message in result.messages:
    print(message)
```

Benutze im Spiel `use_on_party`: Es ist das Einzige, das `item_used`, `level_up` und `evolution` ausführt.

### Was du damit tun kannst

Beutelmenü, nutzlose Einträge ausschalten, TMs, Entwicklungssteine.

### Ersetzen

Den Service nicht. Ein neues Item entsteht in JSON, indem du die vorhandenen Effekte kombinierst. Ein wirklich neuer Effekt erfordert C++ in der Bibliothek.

### Von der Bibliothek benutzt in

Kampf-Engine und Kampfmenü.

## PokedexService: `pokedex`

Er registriert die gesehenen und gefangenen Arten. Das Modell `Pokedex` kann nur zählen; der Service weiß, wie man eine Art registriert: Er registriert sie zusammen mit ihrer Basisform.

### Methoden

| Methode | Tut |
|---|---|
| `register_seen(player, art)` | markiert eine Art als gesehen |
| `register_caught(player, art)` | markiert eine Art als gefangen (und gesehen) |
| `seen_count(player)`, `caught_count(player)` | wie viele Basisarten |

### Beispiel

```python
print(f"{game.pokedex.caught_count(player)} gefangen\n")
```

### Was du damit tun kannst

Pokédex-Bildschirm, Belohnungen für Meilensteine (zum Beispiel in einem Observer von `caught`).

### Ersetzen

Die Events, die ihn aufrufen.

### Von der Bibliothek benutzt in

Den Events `evolution`, `pokemon_received`, `trade_completed` und `egg_hatched` (`register_caught`).

## ObedienceService: `obedience`

Er führt das **Level, bis zu dem die Pokémon dir gehorchen**. Es beginnt bei 10 (`baseObedienceLevel` in `game.json`) und steigt mit den Orden.

### Methoden

| Methode | Tut |
|---|---|
| `level(player)` | das aktuelle Level |
| `raise(player, level)` | hebt es an (senkt es nie) bis `maxLevel` |
| `obeys(player, pokemon)` | `true`, wenn das Pokémon gehorcht: Du hast es trainiert (du bist sein ursprünglicher Trainer) oder sein Level übersteigt das Gehorsamslevel nicht |

Das Level kommt von `badge_earned`: Wer den Orden gibt, hat `"obedienceLevel"` in seinem JSON (von 1 bis `maxLevel`; `VictoryEvent` übergibt es als `amount`, die Liga übergibt das Maximum). **Die Kampf-Engine wendet den Ungehorsam noch nicht an**: Du brauchst `obeys`, um das in deinem Controller zu tun.

### Beispiel

```python
if not game.obedience.obeys(player, pokemon):
    zeige_ungehorsam(pokemon)
```

## BreedingService: `breeding`

### Methoden

| Methode | Tut |
|---|---|
| `compatible(a, b)`, `egg_chance_percent(a, b)` | um dem Spieler zu sagen, ob das Paar passt |
| `deposit(player, index)`, `withdraw(player, platz)` | die Pension |
| `step(player, schritte)` | lässt die Pension voranschreiten |
| `has_egg(player)`, `collect_egg(player)` | das fertige Ei |
| `step_eggs(player, schritte)` | lässt die Eier im Team voranschreiten, gibt zurück, wer geschlüpft ist |
| `make_egg(player, a, b)` | sofort ein Ei |

Er führt `egg_hatched` aus, das die Art im Pokédex einträgt und die Freundschaft auf mindestens 120 bringt. Die Schritte schreiten schon von selbst mit `exploration.step` voran.

### Beispiel

```python
game.breeding.deposit(player, 1)
game.breeding.deposit(player, 1)
game.breeding.step(player, 1000)
if game.breeding.has_egg(player):
    game.breeding.collect_egg(player)
```

### Ersetzen

Wahrscheinlichkeiten und Schritte stehen in `config/game.json`. Um zu ändern, was bei jedem Schritt passiert, ersetze `step_taken`.

### Von der Bibliothek benutzt in

`step_taken`.

## PokemonTradeService: `pokemon_trade`

`can_trade(a, i, b, j)` und `trade(a, i, b, j)`. Er lässt entwickeln, wer sich durch Tausch entwickelt. Er führt `trade_completed` für beide aus.

### Beispiel

```python
other = game.trainer_factory.create_player("friend", "Blue")
other.receive_pokemon(game.pokemon_factory.create("kadabra", 30))
if game.pokemon_trade.can_trade(player, 0, other, 0):
    game.pokemon_trade.trade(player, 0, other, 0)
```

### Was du damit tun kannst

Tausch mit einem NPC oder zwischen zwei Spielständen.

### Ersetzen

Nein.

### Von der Bibliothek benutzt in

Keinem. Eine Hülle genügt.
