# 5. Objets et sac

[Italiano](../../../../it/porting/python/guide/05-items.md) · [English](../../../../en/porting/python/guide/05-items.md) · [Index](../00-index.md)

## En bref

| Je veux... | J'utilise |
|---|---|
| ajouter au sac | `player.bag.add("potion", 3)` |
| savoir si ça sert à quelque chose | `item_service.can_use(item, pokemon)` |
| l'utiliser sur un membre | `item_service.use_on_party(player, "potion", 0)` |
| le faire tenir | `pokemon.set_held_item("leftovers")` |

- **Événements qui partent :** `item_used`, et si besoin `level_up` et `evolution`
- **Tu peux changer :** de nouveaux objets dans `items/*.json`
- **Tous les détails :** [`item_service`](../reference/02-pokemon-trainers.md)

## Le sac

```python
player.bag.add("potion", 3)  # dit combien sont vraiment entrées
player.bag.remove("potion")  # False si tu n'en as pas assez
player.bag.count("potion")
player.bag.has("town_map")  # pratique pour les objets clés
```

Pour le menu du sac, demande une **poche** à la fois :

```python
for entree in player.bag.pocket(pokelib.ItemCategory.MEDICINE):
    name = game.localization.text("item." + entree.item_id)

    print(f"{name} x{entree.quantity}")
```

Les poches sont : `Medicine`, `Ball`, `Machine` (CT), `HiddenMachine` (CS), `Evolution`, `Battle`, `Berry`, `Key`, `Misc`.

## Utiliser un objet

```python
items = game.item_service
potion = game.data.item("potion")

if items.can_use(potion, pokemon):
    resultat = items.use_from_bag(player.bag, "potion", pokemon)
    for phrase in resultat.messages:
        print(phrase)
```

- `can_use` ne change rien : utilise-le pour griser les entrées inutiles.
- `use_from_bag` consomme l'objet **seulement s'il a fait quelque chose**.
- Les messages sont déjà traduits.
- `resultat.level_up` et `resultat.evolved_into` te disent si tu dois montrer une animation.

Pour un Pokémon de l'équipe, pendant le jeu, préfère `use_on_party` : il fait les mêmes choses et exécute aussi les événements (`item_used`, `level_up`, `evolution`).

```python
resultat = game.item_service.use_on_party(player, "rare_candy", 0)
```

**CT et CS seulement pour qui peut :** une CT ou une CS ne peut être utilisée sur un Pokémon que si son espèce liste la capacité dans `machines` (voir [Tes contenus](09-your-content.md#espèces)). Vérifie d'abord avec `pokemon.can_learn_by_machine("thunderbolt")` ou avec `item_service.can_use` : il te dit `false` si l'espèce ne peut pas l'apprendre, si elle la connaît déjà ou si elle n'a pas de place et que tu n'as pas choisi de capacité à oublier.

Certains objets demandent de choisir une capacité (Éther, PP Plus, une CT sur un Pokémon à quatre capacités) :

```python
choix = pokelib.ItemUseContext()
choix.move_slot = 1  # quelle capacité recharger
choix.replace_move_slot = 3  # quelle capacité oublier
game.item_service.use_from_bag(player.bag, "ether", pokemon, choix)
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

```python
pokemon.set_held_item("leftovers")  # Restes
pokemon.set_held_item("")  # retire
```

Ils agissent tout seuls en combat : baies qu'on mange au bon moment, Restes, Charbon, Bandeau Choix, Orbe Vie, Ceinture Force, Multi Exp et ainsi de suite. Déplacer un objet entre le sac et le Pokémon est l'affaire de ton menu (`remove` puis `set_held_item`).

Acheter et vendre : [boutiques](11-places-and-people.md#boutiques).

Exemple : `item_service_example`.

Suite : [6. Combats](06-battles.md)
