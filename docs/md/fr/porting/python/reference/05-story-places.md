# 5. Histoire et lieux

[← Référence](00-index.md)

Chapitre du guide : [Personnages, lieux et histoire](../guide/11-places-and-people.md).

**Dans cette page**

| Entrée | À quoi elle sert |
|---|---|
| [StoryService : `story`](#storyservice--story) | Les drapeaux de l'histoire |
| [QuestService : `quests`](#questservice--quests) | Missions et récompenses |
| [EventService : `events`](#eventservice--events) | Enregistre, remplace et exécute les événements |
| [DescriptiveEventService : `descriptive_events`](#descriptiveeventservice--descriptive_events) | Scènes qui figent le monde |
| [ShopService : `shops`](#shopservice--shops) | Acheter et vendre |
| [CenterService : `center`](#centerservice--center) | Centre Pokémon et PC |
| [DefeatService : `defeat`](#defeatservice--defeat) | Ce qui se passe si tu perds |
| [TrainerEncounterService : `trainer_encounters`](#trainerencounterservice--trainer_encounters) | Les dresseurs sur la carte |

## StoryService : `story`

### Méthodes

| Méthode | Fait |
|---|---|
| `has`, `set`, `clear` | un drapeau |
| `satisfied(player, conditions)` | tous vrais ; `!drapeau` signifie « pas encore » |
| `defeated_flag(idDresseur)` | le nom du drapeau de victoire |

`set` et `clear` n'acceptent que des drapeaux déclarés dans `config/world.json`. Un nouveau drapeau exécute `story_flag_set`.

### Exemple

```python
if not game.story.satisfied(player, {"!hall_of_fame"}):
    "Tu es le champion\n"
```

### Ce que tu peux en faire

Routes bloquées, portes fermées, dialogues qui changent.

### Remplacer

Non.

### Utilisé par la bibliothèque dans

Monde, interactions, événements, quêtes, dresseurs.

## QuestService : `quests`

### Méthodes

| Méthode | Fait |
|---|---|
| `status(player, id)` | `Unavailable`, `Available`, `Active`, `Completable`, `Completed` |
| `objectives(player, id)` | les objectifs et s'ils sont faits |
| `start`, `complete` | à la main : contrôlent, puis font partir l'événement |
| `mark_started`, `grant_rewards` | actions pures, utilisées par les événements `quest_started` et `quest_completed` : marquent la quête et remettent les récompenses (argent, objets, drapeaux) |
| `available`, `active`, `completed` | listes |
| `advance(player)` | démarre et complète tout ce qui est possible |

Exécute `quest_started` et `quest_completed`. Une récompense qui ne rentre pas dans le sac finit dans `not_given`.

### Exemple

```python
progress = game.quests.advance(player)

for quest_id in game.quests.active(player):
    for objective in game.quests.objectives(player, quest_id):
        mark = "[x] " if objective.done else "[ ] "

        print(mark + game.localization.text(objective.text_key))
```

### Ce que tu peux en faire

Journal des missions, notifications. Sans `advance`, tu peux les faire accepter à la main par un PNJ.

### Remplacer

Les quêtes sont dans `quests/*.json`. `complete` contrôle que c'est possible, puis les récompenses sont remises par l'événement `quest_completed` : remplace-le pour des récompenses différentes. Si tu le remplaces et veux garder les récompenses standard, appelle `quests.grant_rewards(player, id)` : il remet les récompenses et pose le drapeau `quest:<id>:completed`.

### Utilisé par la bibliothèque dans

Aucun. Une enveloppe suffit.

## EventService : `events`

### Méthodes

| Méthode | Fait |
|---|---|
| `add(evenement)` | enregistre ; erreur si l'id existe déjà |
| `replace(evenement)` | enregistre ou remplace |
| `has`, `missing()` | `missing` liste les événements utilisés par les cartes et non enregistrés |
| `run(player, id, sujet, index)` ou `run(player, id, EventPayload)` | exécute ; erreur si l'id n'existe pas |
| `on_step`, `on_interact` | quel événement de carte se déclenche |
| `has_run`, `text_key` | si c'est déjà arrivé, et la clé du texte |
| `add_observer(fonction)`, `remove_observer(abonnement)` | écoute **chaque** événement, même les vides. La fonction reçoit un `EventNotice` (`id`, `subject`, `index`, `amount`) et le joueur, **après** que l'événement a fait sa part. Elle tourne sur le thread qui a lancé l'événement |

### Remplacer

**Remplacer un événement :** `replace`. Vois [événements](07-events.md).

```python
for id in game.events.missing():
    print(f"Il manque l'événement {id}")
```

### Utilisé par la bibliothèque dans

Presque tous les services. Le service ne se remplace pas, les événements un par un oui.

## DescriptiveEventService : `descriptive_events`

Scènes qui figent le monde, en deux temps.

### Méthodes

| Méthode | Fait |
|---|---|
| `add(scene)` | enregistre ; ne peut pas être remplacée |
| `start(player, id)` | appelle `prepare` |
| `execute(player)` | appelle `run` puis `finish` |
| `then(id)`, `has_next`, `start_next` | chaîne de scènes |
| `cancel()` | annule tout |
| `active`, `phase`, `frozen`, `has_run` | état |

### Exemple

```python
class Intro(pokelib.DescriptiveEvent):
    def id(self):
        return "intro"

    def run(self, context):
        context.player.add_money(100)
```

```python
game.descriptive_events.add(Intro())
game.descriptive_events.start(player, "intro")
game.descriptive_events.execute(player)
```

Entre `start` et `execute` le monde est figé : tu montres la scène tranquillement.

### Utilisé par la bibliothèque dans

`world`, pour bloquer le déplacement.

## ShopService : `shops`

### Méthodes

| Méthode | Fait |
|---|---|
| `shop_here(player)` | la boutique du bâtiment où tu es |
| `sell_price(objet)` | prix de vente |
| `can_buy`, `buy`, `can_sell`, `sell` | renvoient un `TradeResult` |
| `settle_purchase`, `settle_sale` | actions pures : bougent argent et objets, sans contrôles ni événements |

`buy` et `sell` contrôlent, puis l'échange d'argent et d'objets est fait par les événements `shop_bought` et `shop_sold`, qui appellent `settle_purchase` et `settle_sale`. Donc un événement à toi peut faire « le travail standard puis autre chose » en appelant justement celles-là.

### Exemple

```python
shop = game.shops.shop_here(player)

if shop:
    for entry in shop.stock:
        print(entry.item_id, entry.price)

if game.shops.buy(player, "potion", 3) == pokelib.TradeResult.NOT_ENOUGH_MONEY:
    print("Not enough money")
```

### Remplacer

Marchandises et prix dans `shops/*.json`, pourcentage de vente dans `config/world.json`. L'échange se change en remplaçant `shop_bought` et `shop_sold`. Pour interdire une action, utilise l'[enveloppe](00-index.md#lenveloppe).

Par exemple, moitié prix le jour 0 de jeu, mémorisé dans un drapeau :

```python
class Discount(pokelib.GameEvent):
    def id(self):
        return "shop_bought"

    def run(self, context):
        shop = context.game.shops.shop_here(context.player)

        if not shop:
            return

        for entry in shop.stock:
            if entry.item_id == context.subject:
                price = entry.price * context.amount

                if context.player.has_flag("sale"):
                    price //= 2

                context.player.spend_money(price)
                context.player.bag.add(context.subject, context.amount)
```

```python
game.events.replace(Discount())
player.set_flag("sale")
```

### Utilisé par la bibliothèque dans

Aucun. Une enveloppe suffit.

## CenterService : `center`

Il a **trois niveaux** de méthodes, comme chaque service ([explication](../guide/00-concepts.md#3-les-services--deux-niveaux)).

### Méthodes

| Niveau | Méthodes | Font |
|---|---|---|
| contrôles | `can_heal`, `can_use_pc` | disent si tu es dans un bâtiment avec ce service |
| points d'entrée | `heal`, `open_pc`, `deposit`, `withdraw` | contrôlent et **font partir l'événement** |
| actions pures | `restore`, `store`, `fetch`, `open_storage`, `select_box` | agissent, sans contrôles ni événements |
| lectures | `current_box`, `box_contents` | aucun changement |
| objets | `receive_item` | met un objet dans le sac ou dans le PC |

| Point d'entrée | Événement | Action qu'il exécute |
|---|---|---|
| `heal` | `center_healed` | `restore` : soigne l'équipe et mémorise le Centre |
| `open_pc` | `pc_opened` | `open_storage` : choisit la boîte avec de la place (l'actuelle, puis la suivante) |
| `deposit(player, indiceEquipe)` | `pc_deposit` | `store` : déplace le Pokémon dans une boîte |
| `withdraw(player, boite, case)` | `pc_withdraw` | `fetch` : déplace le Pokémon de la boîte à l'équipe |

`receive_item(player, objet, quantité)` renvoie un `ItemDestination` : `Bag` (dans le sac), `Pc` (dans le dépôt `player.pc_items`, parce que le sac était plein) ou `None` (ne rentrait nulle part). C'est ce que fait l'événement `item_found`.

Pour dessiner le PC : `box_contents(player, boite)` donne un `list[PcSlotView]` avec `slot`, `species_id`, `nickname` et `level` de chaque case occupée ; `current_box` dit quelle boîte est ouverte et `select_box` la change (`IndexError` si elle n'existe pas).

### Exemple

```python
if game.center.can_heal(player):
    game.center.heal(player)
if game.center.can_use_pc(player):
    game.center.open_pc(player)
    box = game.center.current_box(player)
    for slot in game.center.box_contents(player, box):
        print(f"{slot.slot} : {slot.nickname} Niv.{slot.level}")
    game.center.withdraw(player, box, 0)
```

### Remplacer

`heal`, `deposit` et `withdraw` contrôlent la place, puis l'événement agit. Remplace `center_healed` pour un soin payant, `pc_deposit` ou `pc_withdraw` pour des règles sur le PC, `pc_opened` pour choisir une autre boîte à l'ouverture, `item_found` pour une autre destination des objets. Dans `pc_withdraw`, `index` est la boîte et `amount` la case. Quels bâtiments soignent se décide dans `buildings/*.json`.

### Utilisé par la bibliothèque dans

Exploration (`view().can_heal`) et l'événement `item_found`.

## DefeatService : `defeat`

`resolve(player, issue)` n'agit que si tu as perdu. `handle_defeat(player)` agit toujours. Les deux exécutent l'événement `defeat` et disent combien tu as perdu et où tu es.

### Exemple

```python
defeat = game.defeat.resolve(player, pokelib.BattleOutcome.LOST)
if defeat:
    print(defeat.money_lost)
```

### Remplacer

Pourcentage, maximum et destination dans `config/world.json`. Pour d'autres règles, remplace l'événement `defeat`.

### Utilisé par la bibliothèque dans

Aucun. Une enveloppe suffit.

## TrainerEncounterService : `trainer_encounters`

### Méthodes

| Méthode | Fait |
|---|---|
| `spotter(player)` | qui te voit |
| `is_active`, `defeated`, `can_challenge` | état |
| `challenge(player, id, controller, observer)` | combat, avec `trainer_challenged` et `victory` |

### Exemple

```python
automatic = game.battle_ais.create_controller("greedy")
id = game.trainer_encounters.spotter(player)
if id:
    game.trainer_encounters.challenge(player, id, automatic)
```

### Remplacer

Position, vue, badge et drapeaux sont dans la carte. Pour changer ce qui se passe après la victoire, remplace `victory`.

### Utilisé par la bibliothèque dans

Exploration et sessions de combat.
