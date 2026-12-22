# 4. Allenatori, PC, Pokédex, scambi e uova

[English version](../../../../en/porting/python/guide/04-trainers.md) · [Indice](../00-index.md)

Ci sono due tipi di allenatore: il `Player` (chi gioca) e l'`Npc` (gli altri). Entrambi hanno **squadra, zaino e soldi**.

```python
io = game.trainer_factory.create_player("player", "Rosso")
rivale = game.trainer_factory.create_npc("rival_blue")  # da data/trainers/
```

Il giocatore ha due identificativi. `id` è la chiave testuale che scegli tu (qui `"player"`): serve per i Pokémon (`owner_id`) e per il salvataggio. `trainer_number` è l'**ID allenatore**: 16 cifre decimali casuali, generate quando il `Player` viene creato e scritte nel file di salvataggio (`trainer_number`), così non cambiano a ogni caricamento. Un salvataggio vecchio senza il campo ne riceve uno nuovo; un valore che non è di 16 cifre fa lanciare `SaveError`. Gli `Npc` non lo hanno; i Pokémon ricordano nome e numero del loro primo allenatore.

Di solito il giocatore non lo crei così: usi `game.new_game(...)`, che gli dà anche la [dotazione iniziale](12-game-loop.md#la-nuova-partita).

## In breve

| Voglio... | Uso |
|---|---|
| dare un Pokémon | `gifts.give(player, pokemon)` |
| lo starter | `gifts.choose_starter(player, pokemon)` |
| un allenatore dei dati | `trainer_factory.create_npc("rival_blue")` |
| scambiare | `pokemon_trade.trade(a, 0, b, 0)` |
| usare la pensione | `breeding.deposit(player, 0)` |

- **Eventi che partono:** `pokemon_received`, `starter_chosen`, `trade_completed`, `egg_hatched`
- **Puoi cambiare:** cosa succede dopo, con gli [eventi](02-events.md); uova in `game.json`
- **Tutti i dettagli:** [servizi](../reference/02-pokemon-trainers.md), [modelli](../reference/06-models.md)

## La squadra

```python
player.party  # fino a 6 Pokémon
player.swap_party(0, 1)  # cambia l'ordine
player.party_member(0).heal(10)  # modifica un Pokémon
player.able_count  # quanti possono combattere
player.heal_all()  # cura tutti
```

## Dare un Pokémon al giocatore

Starter, cattura, regalo: la chiamata è sempre una.

```python
dove = player.receive_pokemon(game.pokemon_factory.create("pidgey", 4))
if dove == pokelib.ReceiveDestination.PC:
    ...  # "è stato mandato al PC"
if dove == pokelib.ReceiveDestination.NONE:
    ...  # non c'è posto
```

Riempie la squadra, poi il PC, e segna la specie nel Pokédex.

Se è un momento del gioco (un regalo, lo starter) passa da `gifts`: fa la stessa cosa ed esegue l'evento, così puoi reagire.

```python
game.gifts.give(player, game.pokemon_factory.create("eevee", 10))
# imposta has_starter
game.gifts.choose_starter(player, game.pokemon_factory.create("squirtle", 5))
```

## Il PC

```python
player.deposit_to_pc(1)  # False se sarebbe l'ultimo in grado di lottare
player.withdraw_from_pc(0, 0)  # box 0, casella 0
p = player.pc.at(0, 0)
if p:
    ...  # p->get() è il Pokémon in quella casella
```

Nel PC ci sono anche gli strumenti (`player.pc_items`). Numero e grandezza dei box sono nei dati. Se il PC deve funzionare solo nei Centri, usa il [servizio Centro](11-places-and-people.md#centro-pokémon-e-pc).

## Il Pokédex

Ogni specie è non vista, vista o catturata. Le lotte lo aggiornano da sole.

```python
player.pokedex.mark_seen("mew")  # per esempio dopo un filmato
player.pokedex.caught_count
for voce in player.pokedex.entries():
    ...  # dexNumber, speciesId, status
```

La scheda di una specie (altezza, peso, abilità, sesso, gruppi uova, cattura e descrizione) si legge dai dati, senza servizi in più:

```python
species = game.data.species("bulbasaur")

species.height_dm       # decimetri: 7 = 0,7 m
species.weight_hg       # ettogrammi: 69 = 6,9 kg
species.abilities       # id; il nome è ability.<id>
species.male_percent    # vuoto = senza sesso
species.egg_groups      # id; il nome è egg_group.<id>
species.catch_rate

game.localization.text("species_description." + species.id)
```

## Soldi, medaglie e passi

```python
player.add_money(500)
if player.spend_money(200):
    ...  # pagato
player.add_badge("boulder")
player.has_badge("boulder")
```

## Gli allenatori NPC

Sono scritti nei dati. Un `Npc` ti dice anche come presentarlo:

```python
testo = game.localization
testo.text(rivale.name_key)  # il nome
rivale.trainer_class  # la classe, per scegliere lo sprite
riga = rivale.dialogue_key("intro")
if riga:
    testo.text(riga)
```

Per metterli sulla mappa e farti sfidare, vedi il [capitolo 11](11-places-and-people.md#allenatori-sulla-mappa).

## Scambi

Lo scambio avviene tra due giocatori (due partite, o un PNG che hai costruito come `Player`).

```python
amico = game.trainer_factory.create_player("amico", "Verde")
amico.receive_pokemon(game.pokemon_factory.create("kadabra", 20))

scambi = game.pokemon_trade
if scambi.can_trade(player, 0, amico, 0):
    esito = scambi.trade(player, 0, amico, 0)
    if esito.first_evolved_into:
        ...  # il Pokémon ricevuto da player si è evoluto
```

Il Pokémon ricorda il suo primo allenatore: `original_trainer_id` (la chiave testuale), `original_trainer_name` (il nome) e `original_trainer_number` (l'ID allenatore a 16 cifre, vuoto per gli `Npc`), e le evoluzioni per scambio scattano qui. Portare i dati da una macchina all'altra (rete, file) è compito tuo.

## Pensione e uova

Decidi tu dove sta la pensione; la libreria gestisce cosa succede dentro.

```python
pensione = game.breeding
pensione.deposit(player, 0)  # lascia il primo Pokémon (massimo due)
pensione.deposit(player, 0)
pensione.step(player, 1)  # fa avanzare la pensione di un passo
if pensione.has_egg(player):
    pensione.collect_egg(player)

for i in pensione.step_eggs(player, 1):
    ...  # l'uovo nel posto i si è schiuso
pensione.withdraw(player, 0)
```

- Due Pokémon fanno uova se sono maschio e femmina e hanno un gruppo uova in comune (`compatible`).
- Il piccolo è la prima evoluzione della madre ed eredita alcuni IV.
- Un uovo (`is_egg`) non combatte e non si cura.
- Probabilità e passi necessari si regolano in `config/game.json`.

Se muovi il giocatore con [`exploration.step`](12-game-loop.md), pensione e uova avanzano già da sole (evento `step_taken`): **non** chiamare `step` e `step_eggs`, conteresti ogni passo due volte.

Esempi: `trainer_factory_example`, `trade_example`, `breeding_example`.

Avanti: [5. Strumenti](05-items.md)
