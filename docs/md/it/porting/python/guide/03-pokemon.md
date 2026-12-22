# 3. Pokémon

[English version](../../../../en/porting/python/guide/03-pokemon.md) · [Indice](../00-index.md)

Un `Pokemon` è un oggetto completo: ha statistiche, mosse, esperienza, uno stato di salute. Lo crea la fabbrica, poi ci parli direttamente.

## In breve

| Voglio... | Uso |
|---|---|
| creare un Pokémon | `pokemon_factory.create("pikachu", 12)` |
| deciderne i dettagli | `pokemon_factory.create(spec)` |
| farlo evolvere | `evolutions.evolve(player, 0)` |
| alzare l'amicizia | `friendship.change(player, 0, 5)` |
| curarlo | `pokemon.restore_fully()` |

- **Eventi che partono:** `level_up`, `evolution`, `friendship_changed`
- **Puoi cambiare:** gli effetti di livelli ed evoluzioni con gli [eventi](02-events.md); i limiti in `game.json`
- **Tutti i dettagli:** [servizi](../reference/02-pokemon-trainers.md), [modello `Pokemon`](../reference/06-models.md)

## Crearne uno

```python
factory = game.pokemon_factory
semplice = factory.create("charmander", 5)
```

Se vuoi decidere i dettagli (un leggendario, un regalo, lo starter del rivale), compila una `PokemonSpec`. Tutto ciò che non scrivi viene scelto per te.

```python
spec = pokelib.PokemonSpec()
spec.species_id = "pikachu"
spec.level = 12
spec.nickname = "Scintilla"
spec.nature_id = "jolly"
spec.gender = pokelib.Gender.FEMALE
spec.shiny = True
spec.held_item_id = "oran_berry"
spec.moves = ["thunder_shock", "quick_attack"]
scintilla = game.pokemon_factory.create(spec)
```

Puoi fissare anche `ivs` e `ability_id`. Senza `moves`, conosce le ultime quattro mosse che la specie impara fino a quel livello.

## Leggerlo (per le schermate)

| Vuoi mostrare | Chiama |
|---|---|
| nome e specie | `nickname`, `species.id` |
| livello ed esperienza | `level`, `experience`, `experience_for_next_level` |
| salute | `hp`, `max_hp`, `is_fainted`, `status` |
| statistiche | `stat(pokelib.Stat.ATTACK)`, `ivs`, `evs` |
| carattere | `nature`, `gender`, `ability_id`, `shiny` |
| mosse | `moves` (id, PP attuali e massimi) |
| il resto | `held_item_id`, `friendship`, `original_trainer_id` |

Ricorda che sono **id**: il testo lo ottieni dalla [localizzazione](07-text-and-random.md).

## Salute e stato

```python
pokemon.take_damage(10)  # restituisce il danno davvero inflitto
pokemon.heal(20)
pokemon.set_status(pokelib.Status.POISON)  # False se non può riceverlo
pokemon.restore_fully()  # PS, stato e PP
```

- Un Pokémon ha un solo stato alla volta: scottatura, congelamento, paralisi, veleno, iperveleno o sonno.
- Alcuni tipi sono immuni (un tipo Fuoco non si scotta). L'elenco è nei dati.
- A 0 PS è esausto; `revive(ps)` lo rianima.

## Esperienza, livelli e mosse nuove

In lotta l'esperienza arriva da sola. Fuori, la dai tu:

```python
su = pokemon.gain_experience(5000)
for mossa in su.learned_moves:
    ...  # annuncia: ha imparato...
```

Se le quattro caselle sono piene, la mossa nuova resta **in attesa**: chiedi al giocatore cosa fare.

```python
while pokemon.pending_moves:
    mossa = pokemon.pending_moves[0]
    if pokemon.can_forget_move(0):
        pokemon.learn_pending_move(mossa, 0)  # al posto della prima
    else:
        pokemon.discard_pending_move(mossa)  # oppure rinuncia
```

Le mosse MN non si possono dimenticare: per questo c'è `can_forget_move`.

**Ricorda-mosse:** `relearnable_moves()` elenca le mosse che il Pokémon potrebbe riavere. Fanne un personaggio nel tuo gioco, poi usa `learn_move` (casella libera) o `replace_move(casella, mossa)`.

## Evoluzione

Per i Pokémon della squadra usa il servizio `evolutions`: fa evolvere, segna la specie nel Pokédex ed esegue l'evento `evolution`.

```python
evoluzioni = game.evolutions
nuova = evoluzioni.pending(player, 0)  # può evolversi per livello?
if nuova:
    # mostra l'animazione, lascia annullare
    evoluzioni.evolve(player, 0)
evoluzioni.evolve_to(player, 0, "raichu")  # la specie la decidi tu
```

Per le pietre usa lo [strumento](05-items.md). Con il Pokémon in mano puoi chiedere anche gli altri inneschi: `item_evolution("fire_stone")` e `friendship_evolution("night")`. L'evoluzione per scambio la applica il [servizio scambi](04-trainers.md#scambi).

**Attenzione:** dopo una lotta finita bene (allenatore, selvatico, cattura, fuga) gli eventi standard fanno evolvere da soli chi è pronto. Se vuoi chiedere conferma al giocatore, sostituisci `victory`, `wild_victory`, `caught` e `fled` ([come si fa](11-places-and-people.md#gli-eventi-già-pronti)).

## Affetto

`friendship` va da 0 a 255. Sale da solo a ogni livello guadagnato, scende di 1 quando il Pokémon va KO e un Pokémon appena nato parte da almeno 120. Sono [eventi standard](11-places-and-people.md#gli-eventi-già-pronti): puoi sostituirli.

Per aumentarlo con le tue cose (massaggi, bacche, passeggiate) passa dal servizio:

```python
game.friendship.change(player, 0, 5)
```

## Forme diverse

Una forma regionale o alternativa è semplicemente un'altra specie con il suo file. Le forme che compaiono solo in lotta (con la pioggia, con una megapietra, a pochi PS) sono spiegate [qui](09-your-content.md#forme-in-lotta).

Esempi: `pokemon_factory_example`, `collection_example`.

Avanti: [4. Allenatori](04-trainers.md)
