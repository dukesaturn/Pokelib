# 5. Strumenti e zaino

[English version](../../../../en/porting/python/guide/05-items.md) · [Indice](../00-index.md)

## In breve

| Voglio... | Uso |
|---|---|
| aggiungere allo zaino | `player.bag.add("potion", 3)` |
| sapere se serve a qualcosa | `item_service.can_use(item, pokemon)` |
| usarlo su un membro | `item_service.use_on_party(player, "potion", 0)` |
| farlo tenere | `pokemon.set_held_item("leftovers")` |

- **Eventi che partono:** `item_used`, e se serve `level_up` ed `evolution`
- **Puoi cambiare:** strumenti nuovi in `items/*.json`
- **Tutti i dettagli:** [`item_service`](../reference/02-pokemon-trainers.md)

## Lo zaino

```python
player.bag.add("potion", 3)  # dice quante ne sono entrate davvero
player.bag.remove("potion")  # False se non ne hai abbastanza
player.bag.count("potion")
player.bag.has("town_map")  # comodo per gli strumenti chiave
```

Per il menu dello zaino, chiedi una **tasca** alla volta:

```python
for voce in player.bag.pocket(pokelib.ItemCategory.MEDICINE):
    name = game.localization.text("item." + voce.item_id)

    print(f"{name} x{voce.quantity}")
```

Le tasche sono: `Medicine`, `Ball`, `Machine` (MT), `HiddenMachine` (MN), `Evolution`, `Battle`, `Berry`, `Key`, `Misc`.

## Usare uno strumento

```python
items = game.item_service
pozione = game.data.item("potion")

if items.can_use(pozione, pokemon):
    esito = items.use_from_bag(player.bag, "potion", pokemon)
    for frase in esito.messages:
        print(frase)
```

- `can_use` non cambia nulla: usalo per ingrigire le voci inutili.
- `use_from_bag` consuma lo strumento **solo se ha fatto qualcosa**.
- I messaggi sono già tradotti.
- `esito.level_up` ed `esito.evolved_into` ti dicono se devi mostrare un'animazione.

Per un Pokémon della squadra, durante il gioco, preferisci `use_on_party`: fa le stesse cose ed esegue anche gli eventi (`item_used`, `level_up`, `evolution`).

```python
esito = game.item_service.use_on_party(player, "rare_candy", 0)
```

**MT e MN solo per chi può:** una MT o una MN si può usare su un Pokémon solo se la sua specie elenca la mossa in `machines` (vedi [I tuoi contenuti](09-your-content.md#specie)). Controlla prima con `pokemon.can_learn_by_machine("thunderbolt")` oppure con `item_service.can_use`: ti dice `false` se la specie non la può imparare, se la sa già o se non ha posto e non hai scelto una mossa da dimenticare.

Alcuni strumenti richiedono di scegliere una mossa (Etere, PP-Su, una MT su un Pokémon con quattro mosse):

```python
scelta = pokelib.ItemUseContext()
scelta.move_slot = 1  # quale mossa ricaricare
scelta.replace_move_slot = 3  # quale mossa dimenticare
game.item_service.use_from_bag(player.bag, "ether", pokemon, scelta)
```

## Cosa può fare uno strumento

Lo decidi nel suo file JSON, senza codice:

| Effetto | Esempio |
|---|---|
| ridare PS | Pozione |
| curare uno stato | Antidoto, Curatutto |
| rianimare | Revitalizzante |
| ridare PP | Etere, Elisir |
| far salire di livello | Caramella Rara |
| dare punti base | Proteina |
| aumentare i PP massimi | PP-Su |
| far evolvere | pietre |
| insegnare una mossa | MT (si consuma), MN (resta) |
| catturare | le Ball (solo in lotta) |

Altri strumenti servono a cose diverse: le [canne da pesca e i repellenti](10-world.md#pesca-e-repellenti), e quelli **tenuti**.

## Strumenti tenuti

```python
pokemon.set_held_item("leftovers")  # Avanzi
pokemon.set_held_item("")  # togli
```

Agiscono da soli in lotta: bacche che si mangiano al momento giusto, Avanzi, Carbonella, Bandascelta, Assorbisfera, Focalnastro, Condividi Esperienza e così via. Spostare uno strumento tra zaino e Pokémon è compito del tuo menu (`remove` e poi `set_held_item`).

Comprare e vendere: [negozi](11-places-and-people.md#negozi).

Esempio: `item_service_example`.

Avanti: [6. Lotte](06-battles.md)
