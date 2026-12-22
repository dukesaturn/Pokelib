# 5. Strumenti e zaino

[English version](../../en/guide/05-items.md) · [Indice](../00-index.md)

## In breve

| Voglio... | Uso |
|---|---|
| aggiungere allo zaino | `player.bag().add("potion", 3)` |
| sapere se serve a qualcosa | `itemService().canUse(item, pokemon)` |
| usarlo su un membro | `itemService().useOnParty(player, "potion", 0)` |
| farlo tenere | `pokemon.setHeldItem("leftovers")` |

- **Eventi che partono:** `item_used`, e se serve `level_up` ed `evolution`
- **Puoi cambiare:** strumenti nuovi in `items/*.json`
- **Tutti i dettagli:** [`itemService()`](../reference/02-pokemon-trainers.md)

## Lo zaino

```cpp
player.bag().add("potion", 3);   // dice quante ne sono entrate davvero
player.bag().remove("potion");   // false se non ne hai abbastanza
player.bag().count("potion");
player.bag().has("town_map");   // comodo per gli strumenti chiave
```

Per il menu dello zaino, chiedi una **tasca** alla volta:

```cpp
for (const auto& voce : player.bag().pocket(pokelib::ItemCategory::Medicine))
    std::cout << game->localization().text("item." + voce.itemId) << " x" << voce.quantity
              << '\n';
```

Le tasche sono: `Medicine`, `Ball`, `Machine` (MT), `HiddenMachine` (MN), `Evolution`, `Battle`, `Berry`, `Key`, `Misc`.

## Usare uno strumento

```cpp
auto& items = game->itemService();
const pokelib::ItemData& pozione = game->data().item("potion");

if (items.canUse(pozione, pokemon)) {
    const auto esito = items.useFromBag(player.bag(), "potion", pokemon);
    for (const std::string& frase : esito.messages)
        std::cout << frase << '\n';
}
```

- `canUse` non cambia nulla: usalo per ingrigire le voci inutili.
- `useFromBag` consuma lo strumento **solo se ha fatto qualcosa**.
- I messaggi sono già tradotti.
- `esito.levelUp` ed `esito.evolvedInto` ti dicono se devi mostrare un'animazione.

Per un Pokémon della squadra, durante il gioco, preferisci `useOnParty`: fa le stesse cose ed esegue anche gli eventi (`item_used`, `level_up`, `evolution`).

```cpp
const auto esito = game->itemService().useOnParty(player, "rare_candy", 0);
```

**MT e MN solo per chi può:** una MT o una MN si può usare su un Pokémon solo se la sua specie elenca la mossa in `machines` (vedi [I tuoi contenuti](09-your-content.md#specie)). Controlla prima con `pokemon.canLearnByMachine("thunderbolt")` oppure con `itemService().canUse`: ti dice `false` se la specie non la può imparare, se la sa già o se non ha posto e non hai scelto una mossa da dimenticare.

Alcuni strumenti richiedono di scegliere una mossa (Etere, PP-Su, una MT su un Pokémon con quattro mosse):

```cpp
pokelib::ItemUseContext scelta;
scelta.moveSlot = 1;          // quale mossa ricaricare
scelta.replaceMoveSlot = 3;   // quale mossa dimenticare
game->itemService().useFromBag(player.bag(), "ether", pokemon, scelta);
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

```cpp
pokemon.setHeldItem("leftovers");   // Avanzi
pokemon.setHeldItem("");            // togli
```

Agiscono da soli in lotta: bacche che si mangiano al momento giusto, Avanzi, Carbonella, Bandascelta, Assorbisfera, Focalnastro, Condividi Esperienza e così via. Spostare uno strumento tra zaino e Pokémon è compito del tuo menu (`remove` e poi `setHeldItem`).

Comprare e vendere: [negozi](11-places-and-people.md#negozi).

Esempio: `item_service_example`.

Avanti: [6. Lotte](06-battles.md)
