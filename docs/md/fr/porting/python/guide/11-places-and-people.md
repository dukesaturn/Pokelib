# 11. Personnages, lieux et histoire

[Italiano](../../../../it/porting/python/guide/11-places-and-people.md) · [English](../../../../en/porting/python/guide/11-places-and-people.md) · [Index](../00-index.md)

Ici la carte prend vie. Tout s'accroche aux cartes et aux bâtiments ; ton jeu montre les menus.

## En bref

| Je veux... | J'utilise |
|---|---|
| acheter | `shops.buy(player, "potion", 3)` |
| soigner | `center.heal(player)` |
| savoir qui te voit | `trainer_encounters.spotter(player)` |
| noter un fait | `story.set(player, "has_starter")` |
| gérer les quêtes | `quests.advance(player)` |
| parler et ramasser | `interactions.interact(player)` |

- **Événements qui partent :** `shop_bought`, `center_healed`, `pc_deposit`, `trainer_challenged`, `victory`, `badge_earned`, `quest_started`, `quest_completed`, `story_flag_set`
- **Tu peux changer :** les règles avec les [événements](02-events.md) ; marchandises, dresseurs et quêtes dans les données
- **Tous les détails :** [histoire et lieux](../reference/05-story-places.md)

## Boutiques

Un bâtiment indique sa boutique (`"shop": "marlow_mart"`), et la boutique dit ce qu'elle vend :

```json
{
  "id": "marlow_mart",
  "nameKey": "shop.name.marlow_mart",
  "stock": [
    { "item": "potion" },
    { "item": "ether", "price": 1500 }
  ]
}
```

```python
shops = game.shops
boutique = shops.shop_here(player)

if boutique:
    for abonnement in boutique.stock:
        ...    # abonnement.itemId, abonnement.price

    resultat = shops.buy(player, "potion", 3)
    shops.sell(player, "potion", 1)
```

`buy` et `sell` répondent `Ok` ou le motif du refus : `NotHere`, `NotInStock`, `NotEnoughMoney`, `BagFull`, `NotSellable`, `NotInBag`, `InvalidQuantity`. `can_buy`, `can_sell` et `sell_price` servent au menu. On vend à `sell_percent` du prix (50 %).

## Centre Pokémon et PC

Un bâtiment offre des services : `"services": ["heal", "pc"]`.

```python
center = game.center
if center.can_heal(player):
    center.heal(player)
if center.can_use_pc(player):
    center.deposit(player, 1)  # de l'équipe au PC
    center.withdraw(player, 0, 0)  # boîte, case
```

Qui se soigne ici se souviendra de ce Centre en cas de défaite.

### Ouvrir le PC et feuilleter les boîtes

Pour le menu du PC, pas besoin de toucher au modèle : le service a déjà les opérations.

```python
center.open_pc(player)                  # événement pc_opened : choisit la boîte avec de la place
boite = center.current_box(player)      # quelle boîte est ouverte

for view in center.box_contents(player, boite):
    print(f"{view.slot} : {view.nickname} ({view.species_id}) Niv.{view.level}")

center.select_box(player, 2)            # change de boîte (IndexError s'il n'y en a pas)
center.withdraw(player, boite, 0)       # retire la case 0
```

`open_pc` choisit la boîte actuelle si elle a de la place, sinon la première après elle qui en a (en faisant le tour, en revenant au début). Si tu veux un autre critère, remplace l'événement `pc_opened`.

### Les objets dans le PC

Quand tu ramasses un objet et que le sac est plein, il n'est pas perdu : il va dans le **dépôt d'objets du PC** (`player.pc_items`, un `Bag` qui se sauvegarde avec la partie).

```python
where = center.receive_item(player, "potion", 3)

if where == pokelib.ItemDestination.BAG:
    ...    # dans le sac
elif where == pokelib.ItemDestination.PC:
    ...    # sac plein : dans le PC
else:
    ...    # ne rentre nulle part

if player.pc_items.count("potion") > 0:
    ...    # montre-le dans le menu du PC
```

Pour ramener un objet dans le sac, utilise les méthodes de `Bag` (`pc_items.remove`, `bag.add`).

## Drapeaux d'histoire

Un drapeau est un « c'est arrivé oui/non » sauvegardé avec la partie. On les déclare d'abord dans `flags` de `world.json`, puis :

```python
game.story.set(player, "has_starter")
game.story.has(player, "has_starter")
game.story.clear(player, "has_starter")
```

Leur force est dans les données : `requires` ferme portes, sorties, dresseurs, événements et quêtes tant que les conditions ne sont pas remplies. `!` veut dire « pas encore ».

```json
{
  "building": "marlow_hall",
  "x": 22,
  "y": 3,
  "requires": ["beat_flint"]
}
{
  "x": 0,
  "y": 15,
  "toMap": "route_1",
  "toX": 46,
  "toY": 8,
  "requires": ["has_starter", "!met_rival"]
}
```

La bibliothèque en crée quelques-uns toute seule, utilisables dans chaque `requires` : `defeated:<dresseur>`, `event:<événement>`, `descriptive:<scène>`.

## Personnages et objets au sol

Dans un fichier de carte :

```json
"talkers": [
  {
    "id": "hiker",
    "text": "talk.route_1.hiker",
    "x": 4,
    "y": 8,
    "setsFlags": []
  }
],
"pickups": [
  {
    "id": "potion_1",
    "item": "potion",
    "quantity": 1,
    "x": 2,
    "y": 2
  }
]
```

Quand le joueur appuie sur « action » :

```python
trouve = game.interactions.interact(player)

if trouve.kind == pokelib.InteractionKind.TALK:
    game.localization.text(trouve.text_key)
elif trouve.kind == pokelib.InteractionKind.PICKUP:
    ...    # il est déjà dans le sac
elif trouve.kind == pokelib.InteractionKind.PICKUP_TO_PC:
    ...    # sac plein : il est parti dans le PC
elif trouve.kind == pokelib.InteractionKind.PICKUP_BAG_FULL:
    ...    # sac plein, il reste là
elif trouve.kind == pokelib.InteractionKind.EVENT:
    game.events.run(player, trouve.event_id)
else:
    ...
```

## Dresseurs sur la carte

```json
"trainers": [
  {
    "trainer": "leader_flint",
    "x": 8,
    "y": 3,
    "facing": "down",
    "sight": 6,
    "setsFlags": ["beat_flint"],
    "badge": "boulder"
  }
]
```

Le dresseur regarde devant lui jusqu'à `sight` cases ; murs et autres obstacles coupent la vue.

```python
defis = game.trainer_encounters
trainer_id = defis.spotter(player)    # quelqu'un t'a vu

if trainer_id:
    outcome = defis.challenge(player, trainer_id, controller, observer)
    game.defeat.resolve(player, outcome)
```

Si tu gagnes, `challenge` enregistre la victoire, pose les drapeaux et remet le badge : l'arène est faite. Le badge déclenche `badge_earned`, qui relève aussi le **niveau d'obéissance** du joueur : la valeur est `"obedienceLevel"` dans le JSON du champion d'arène (par exemple 20 pour Flint). Pour défier quelqu'un en lui parlant, utilise `can_challenge(player, id)`. Dans les jeux à images, utilise [`battle_sessions.trainer`](06-battles.md#combats-dans-un-jeu-à-images).

### Arènes et Ligue Pokémon

Le monde d'essai dans `tests/data/` (pas `data/`, qui est sans contenu de jeu) a un circuit complet, tout en JSON que tu peux copier et changer :

| Où | Quoi |
|---|---|
| Marlow | Flint (roche, `boulder`) et Vera (psy, `mind`) |
| Ville du Port | Marina (eau, `cascade`) et Volt (électrik, `spark`) |
| Cendrebourg | Braise (feu, `flame`) et Venin (poison, `toxin`) |
| Verdalia | Flora (plante, `leaf`) et Rafale (vol, `feather`), et la **Ligue Pokémon** |

Une arène est un bâtiment avec une carte interne et son champion placé avec `sets_flags` (`beat_<nom>`) et `badge`, comme Flint plus haut. Les noms des badges sont des textes sous `badge.<id>`.

La Ligue est un bâtiment qui demande les huit drapeaux `beat_*` (`requires` sur son placement dans `verdant`). À l'intérieur, `league_inside` est une salle haute faite de cinq chambres : quatre membres du Conseil des 4 (`elite_nyx`, `elite_brann`, `elite_selene`, `elite_ignis`) et le maître `champion_aurelio`. Chaque chambre est fermée par des `exits` qui demandent le drapeau du dresseur qui s'y trouve, donc on ne peut éviter aucun combat :

```json
"exits": [
  {
    "x": 8,
    "y": 20,
    "toMap": "league_inside",
    "toX": 8,
    "toY": 19,
    "requires": ["beat_nyx"]
  }
]
```

Battre le maître pose `league_champion` et ouvre la dernière salle, où un événement au pas exécute `hall_of_fame` (le badge `champion`, 20000 pièces, le drapeau `hall_of_fame`). Remplace cet événement pour faire ta propre cérémonie.

## Événements

Un événement est « quelque chose qui arrive ». On le met sur la carte :

```json
"events": [
  {
    "event": "choose_starter",
    "x": 5,
    "y": 6,
    "trigger": "step",
    "requires": ["!has_starter"]
  },
  {
    "event": "notice_board",
    "x": 9,
    "y": 2,
    "trigger": "interact",
    "once": false
  }
]
```

`step` se déclenche en marchant dessus, `interact` en appuyant sur action devant. `once` (normalement vrai) le fait arriver une seule fois.

### Écrire un événement

Un événement est une petite classe : un id et un `run`.

```python
class ChoisirStarter(pokelib.GameEvent):
    def id(self):
        return "choose_starter"

    def run(self, context):
        context.player.receive_pokemon(context.game.pokemon_factory.create("charmander", 5))
        context.game.story.set(context.player, "has_starter")


# une fois, au démarrage
game.events.add(ChoisirStarter())
```

Dans `run` tu as tout le jeu (`c.game`) et le joueur (`c.player`). Comment on écrit, remplace et combine les événements est expliqué au [chapitre 2](02-events.md).

```python
events = game.events

event_id = events.on_step(player)

if event_id:
    events.run(player, event_id)

event_id = events.on_interact(player)

if event_id:
    events.run(player, event_id)

for event_id in events.missing():
    ...    # la carte l'utilise mais tu ne l'as pas écrit
```

La phrase à montrer est la clé `event.<id>`, que tu obtiens avec `evenements.text_key(id)`.

### Les événements déjà prêts

En plus des tiens, il y a les 46 standard, pour victoires, achats, soins, pas et plus : la liste est au [chapitre 2](02-events.md#quels-moments-existent).

## Quêtes

```json
{
  "id": "first_steps",
  "nameKey": "quest.name.first_steps",
  "objectives": [
    {
      "id": "get_starter",
      "requires": ["has_starter"]
    },
    {
      "id": "beat_flint",
      "requires": ["beat_flint"]
    }
  ],
  "rewards": {
    "money": 500,
    "items": [
      { "item": "potion", "quantity": 3 }
    ]
  }
}
```

Les objectifs sont des drapeaux : tu n'as rien à mettre à jour à la main. Un `requires` sur la quête décide quand elle est disponible.

```python
quests = game.quests
quests.start(player, "first_steps")

for objective in quests.objectives(player, "first_steps"):
    ...    # o.textKey, o.done

if quests.status(player, "first_steps") == pokelib.QuestStatus.COMPLETABLE:
    quests.complete(player, "first_steps")    # remet les récompenses
```

`available`, `active` et `completed` remplissent le journal. `advance(player)` démarre et complète toute seule tout ce qu'elle peut, et te dit ce qui s'est passé.

## Scènes qui figent le monde

Pour l'introduction, la Salle d'Honneur, un film : un `DescriptiveEvent`. Tant qu'il est actif, le joueur ne bouge pas, et **c'est toi qui décides quand faire tourner le code** (après un fondu, par exemple).

```python
class Introduction(pokelib.DescriptiveEvent):
    def id(self):
        return "intro"

    def prepare(self, context):
        # la suite
        context.events.then("premier_cadeau")

    def run(self, context):
        ...    # ta scène


scenes = game.descriptive_events
scenes.add(Introduction())

scenes.start(player, "intro")    # prepare() : monde figé
scenes.execute(player)           # run() et finish()

if scenes.has_next():
    scenes.start_next(player)
```

L'événement mis en file (`premier_cadeau`) doit lui aussi être ajouté avec `add`. `frozen` te dit s'il faut bloquer les commandes, `has_run` si la scène a déjà eu lieu, `cancel()` annule tout.

Exemples : `shop_service_example`, `center_service_example`, `story_service_example`, `interaction_example`, `trainer_encounter_example`, `event_service_example`, `quest_example`, `descriptive_event_example`.

Suite : [12. La boucle de jeu](12-game-loop.md)
