# 5. Objets et sac

[Italiano](../../it/guide/05-items.md) · [English](../../en/guide/05-items.md) · [Index](../00-index.md)

## En bref

| Je veux... | J'utilise |
|---|---|
| ajouter au sac | `player.bag().add("potion", 3)` |
| savoir si ça sert à quelque chose | `itemService().canUse(item, pokemon)` |
| l'utiliser sur un membre | `itemService().useOnParty(player, "potion", 0)` |
| le faire tenir | `pokemon.setHeldItem("leftovers")` |

- **Événements qui partent :** `item_used`, et si besoin `level_up` et `evolution`
- **Tu peux changer :** de nouveaux objets dans `items/*.json`
- **Tous les détails :** [`itemService()`](../reference/02-pokemon-trainers.md)

## Le sac

```cpp
player.bag().add("potion", 3);   // dit combien sont vraiment entrées
player.bag().remove("potion");   // false si tu n'en as pas assez
player.bag().count("potion");
player.bag().has("town_map");   // pratique pour les objets clés
```

Pour le menu du sac, demande une **poche** à la fois :

```cpp
for (const auto& entree : player.bag().pocket(pokelib::ItemCategory::Medicine))
    std::cout << game->localization().text("item." + entree.itemId) << " x" << entree.quantity
              << '\n';
```

Les poches sont : `Medicine`, `Ball`, `Machine` (CT), `HiddenMachine` (CS), `Evolution`, `Battle`, `Berry`, `Key`, `Misc`.

## Utiliser un objet

```cpp
auto& items = game->itemService();
const pokelib::ItemData& potion = game->data().item("potion");

if (items.canUse(potion, pokemon)) {
    const auto resultat = items.useFromBag(player.bag(), "potion", pokemon);
    for (const std::string& phrase : resultat.messages)
        std::cout << phrase << '\n';
}
```

- `canUse` ne change rien : utilise-le pour griser les entrées inutiles.
- `useFromBag` consomme l'objet **seulement s'il a fait quelque chose**.
- Les messages sont déjà traduits.
- `resultat.levelUp` et `resultat.evolvedInto` te disent si tu dois montrer une animation.

Pour un Pokémon de l'équipe, pendant le jeu, préfère `useOnParty` : il fait les mêmes choses et exécute aussi les événements (`item_used`, `level_up`, `evolution`).

```cpp
const auto resultat = game->itemService().useOnParty(player, "rare_candy", 0);
```

**CT et CS seulement pour qui peut :** une CT ou une CS ne peut être utilisée sur un Pokémon que si son espèce liste la capacité dans `machines` (voir [Tes contenus](09-your-content.md#espèces)). Vérifie d'abord avec `pokemon.canLearnByMachine("thunderbolt")` ou avec `itemService().canUse` : il te dit `false` si l'espèce ne peut pas l'apprendre, si elle la connaît déjà ou si elle n'a pas de place et que tu n'as pas choisi de capacité à oublier.

Certains objets demandent de choisir une capacité (Éther, PP Plus, une CT sur un Pokémon à quatre capacités) :

```cpp
pokelib::ItemUseContext choix;
choix.moveSlot = 1;          // quelle capacité recharger
choix.replaceMoveSlot = 3;   // quelle capacité oublier
game->itemService().useFromBag(player.bag(), "ether", pokemon, choix);
```

## Ce que peut faire un objet

Tu le décides dans son fichier JSON, sans code :

| Effet | Exemple |
|---|---|
| rendre des PV | Potion |
| soigner un statut | Antidote, Total Soin |
| ranimer | Rappel |
| rendre des PP | Éther, Élixir |
| faire monter de niveau | Super Bonbon |
| donner des points de base | Protéine |
| augmenter les PP maximum | PP Plus |
| faire évoluer | pierres |
| enseigner une capacité | CT (se consomme), CS (reste) |
| capturer | les Balls (seulement en combat) |

D'autres objets servent à autre chose : les [cannes à pêche et les repousses](10-world.md#pêche-et-repousses), et ceux qui sont **tenus**.

## Objets tenus

```cpp
pokemon.setHeldItem("leftovers");   // Restes
pokemon.setHeldItem("");            // retire
```

Ils agissent tout seuls en combat : baies qu'on mange au bon moment, Restes, Charbon, Bandeau Choix, Orbe Vie, Ceinture Force, Multi Exp et ainsi de suite. Déplacer un objet entre le sac et le Pokémon est l'affaire de ton menu (`remove` puis `setHeldItem`).

Acheter et vendre : [boutiques](11-places-and-people.md#boutiques).

Exemple : `item_service_example`.

Suite : [6. Combats](06-battles.md)
