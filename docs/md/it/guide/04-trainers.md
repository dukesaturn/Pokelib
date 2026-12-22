# 4. Allenatori, PC, Pokédex, scambi e uova

[English version](../../en/guide/04-trainers.md) · [Indice](../00-index.md)

Ci sono due tipi di allenatore: il `Player` (chi gioca) e l'`Npc` (gli altri). Entrambi hanno **squadra, zaino e soldi**.

```cpp
pokelib::Player io = game->trainerFactory().createPlayer("player", "Rosso");
pokelib::Npc rivale = game->trainerFactory().createNpc("rival_blue");   // da data/trainers/
```

Il giocatore ha due identificativi. `id()` è la chiave testuale che scegli tu (qui `"player"`): serve per i Pokémon (`ownerId`) e per il salvataggio. `trainerNumber()` è l'**ID allenatore**: 16 cifre decimali casuali, generate quando il `Player` viene creato e scritte nel file di salvataggio (`trainerNumber`), così non cambiano a ogni caricamento. Un salvataggio vecchio senza il campo ne riceve uno nuovo; un valore che non è di 16 cifre fa lanciare `SaveError`. Gli `Npc` non lo hanno; i Pokémon ricordano nome e numero del loro primo allenatore.

Di solito il giocatore non lo crei così: usi `game->newGame(...)`, che gli dà anche la [dotazione iniziale](12-game-loop.md#la-nuova-partita).

## In breve

| Voglio... | Uso |
|---|---|
| dare un Pokémon | `gifts().give(player, pokemon)` |
| lo starter | `gifts().chooseStarter(player, pokemon)` |
| un allenatore dei dati | `trainerFactory().createNpc("rival_blue")` |
| scambiare | `pokemonTrade().trade(a, 0, b, 0)` |
| usare la pensione | `breeding().deposit(player, 0)` |

- **Eventi che partono:** `pokemon_received`, `starter_chosen`, `trade_completed`, `egg_hatched`
- **Puoi cambiare:** cosa succede dopo, con gli [eventi](02-events.md); uova in `game.json`
- **Tutti i dettagli:** [servizi](../reference/02-pokemon-trainers.md), [modelli](../reference/06-models.md)

## La squadra

```cpp
player.party();                   // fino a 6 Pokémon
player.swapParty(0, 1);           // cambia l'ordine
player.partyMember(0).heal(10);   // modifica un Pokémon
player.ableCount();               // quanti possono combattere
player.healAll();                 // cura tutti
```

## Dare un Pokémon al giocatore

Starter, cattura, regalo: la chiamata è sempre una.

```cpp
const auto dove = player.receivePokemon(game->pokemonFactory().create("pidgey", 4));
if (dove == pokelib::ReceiveDestination::Pc) {
    /* "è stato mandato al PC" */
}
if (dove == pokelib::ReceiveDestination::None) {
    /* non c'è posto */
}
```

Riempie la squadra, poi il PC, e segna la specie nel Pokédex.

Se è un momento del gioco (un regalo, lo starter) passa da `gifts()`: fa la stessa cosa ed esegue l'evento, così puoi reagire.

```cpp
game->gifts().give(player, game->pokemonFactory().create("eevee", 10));
// imposta has_starter
game->gifts().chooseStarter(player, game->pokemonFactory().create("squirtle", 5));
```

## Il PC

```cpp
player.depositToPc(1);               // false se sarebbe l'ultimo in grado di lottare
player.withdrawFromPc(0, 0);         // box 0, casella 0
if (auto p = player.pc().at(0, 0)) {
    /* p->get() è il Pokémon in quella casella */
}
```

Nel PC ci sono anche gli strumenti (`player.pcItems()`). Numero e grandezza dei box sono nei dati. Se il PC deve funzionare solo nei Centri, usa il [servizio Centro](11-places-and-people.md#centro-pokémon-e-pc).

## Il Pokédex

Ogni specie è non vista, vista o catturata. Le lotte lo aggiornano da sole.

```cpp
player.pokedex().markSeen("mew");   // per esempio dopo un filmato
player.pokedex().caughtCount();
for (const auto& voce : player.pokedex().entries()) {
    /* dexNumber, speciesId, status */
}
```

La scheda di una specie (altezza, peso, abilità, sesso, gruppi uova, cattura e descrizione) si legge dai dati, senza servizi in più:

```cpp
const auto& specie = context.data().species("bulbasaur");
specie.heightDm;      // decimetri: 7 = 0,7 m
specie.weightHg;      // ettogrammi: 69 = 6,9 kg
specie.abilities;     // id; il nome è ability.<id>
specie.malePercent;   // vuoto = senza sesso
specie.eggGroups;     // id; il nome è egg_group.<id>
specie.catchRate;
context.localization().text("species_description." + specie.id);
```

## Soldi, medaglie e passi

```cpp
player.addMoney(500);
if (player.spendMoney(200)) {
    /* pagato */
}
player.addBadge("boulder");
player.hasBadge("boulder");
```

## Gli allenatori NPC

Sono scritti nei dati. Un `Npc` ti dice anche come presentarlo:

```cpp
auto& testo = game->localization();
testo.text(rival.nameKey());   // il nome
rival.trainerClass();          // la classe, per scegliere lo sprite
if (auto riga = rival.dialogueKey("intro"))
    testo.text(*riga);
```

Per metterli sulla mappa e farti sfidare, vedi il [capitolo 11](11-places-and-people.md#allenatori-sulla-mappa).

## Scambi

Lo scambio avviene tra due giocatori (due partite, o un PNG che hai costruito come `Player`).

```cpp
pokelib::Player amico = game->trainerFactory().createPlayer("amico", "Verde");
amico.receivePokemon(game->pokemonFactory().create("kadabra", 20));

auto& scambi = game->pokemonTrade();
if (scambi.canTrade(player, 0, amico, 0)) {
    const auto esito = scambi.trade(player, 0, amico, 0);
    if (esito.firstEvolvedInto) {
        /* il Pokémon ricevuto da player si è evoluto */
    }
}
```

Il Pokémon ricorda il suo primo allenatore: `originalTrainerId()` (la chiave testuale), `originalTrainerName()` (il nome) e `originalTrainerNumber()` (l'ID allenatore a 16 cifre, vuoto per gli `Npc`), e le evoluzioni per scambio scattano qui. Portare i dati da una macchina all'altra (rete, file) è compito tuo.

## Pensione e uova

Decidi tu dove sta la pensione; la libreria gestisce cosa succede dentro.

```cpp
auto& pensione = game->breeding();
pensione.deposit(player, 0);   // lascia il primo Pokémon (massimo due)
pensione.deposit(player, 0);
pensione.step(player, 1);   // fa avanzare la pensione di un passo
if (pensione.hasEgg(player))
    pensione.collectEgg(player);

for (std::size_t i : pensione.stepEggs(player, 1)) {
    /* l'uovo nel posto i si è schiuso */
}
pensione.withdraw(player, 0);
```

- Due Pokémon fanno uova se sono maschio e femmina e hanno un gruppo uova in comune (`compatible`).
- Il piccolo è la prima evoluzione della madre ed eredita alcuni IV.
- Un uovo (`isEgg()`) non combatte e non si cura.
- Probabilità e passi necessari si regolano in `config/game.json`.

Se muovi il giocatore con [`exploration().step`](12-game-loop.md), pensione e uova avanzano già da sole (evento `step_taken`): **non** chiamare `step` e `stepEggs`, conteresti ogni passo due volte.

Esempi: `trainer_factory_example`, `trade_example`, `breeding_example`.

Avanti: [5. Strumenti](05-items.md)
