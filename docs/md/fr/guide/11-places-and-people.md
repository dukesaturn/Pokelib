# 11. Personnages, lieux et histoire

[Italiano](../../it/guide/11-places-and-people.md) · [English](../../en/guide/11-places-and-people.md) · [Index](../00-index.md)

Ici la carte prend vie. Tout s'accroche aux cartes et aux bâtiments ; ton jeu montre les menus.

## En bref

| Je veux... | J'utilise |
|---|---|
| acheter | `shops().buy(player, "potion", 3)` |
| soigner | `center().heal(player)` |
| savoir qui te voit | `trainerEncounters().spotter(player)` |
| noter un fait | `story().set(player, "has_starter")` |
| gérer les quêtes | `quests().advance(player)` |
| parler et ramasser | `interactions().interact(player)` |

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

```cpp
auto& shops = game->shops();
if (auto boutique = shops.shopHere(player)) {
    for (const auto& entree : boutique->get().stock) {
        /* entree.itemId, entree.price */
    }
    const pokelib::TradeResult issue = shops.buy(player, "potion", 3);
    shops.sell(player, "potion", 1);
}
```

`buy` et `sell` répondent `Ok` ou la raison du non : `NotHere`, `NotInStock`, `NotEnoughMoney`, `BagFull`, `NotSellable`, `NotInBag`, `InvalidQuantity`. `canBuy`, `canSell` et `sellPrice` servent au menu. On vend à `sellPercent` du prix (50 %).

## Centre Pokémon et PC

Un bâtiment offre des services : `"services": ["heal", "pc"]`.

```cpp
auto& center = game->center();
if (center.canHeal(player))
    center.heal(player);
if (center.canUsePc(player)) {
    center.deposit(player, 1);       // de l'équipe au PC
    center.withdraw(player, 0, 0);   // boîte, case
}
```

Qui se soigne ici se souviendra de ce Centre en cas de défaite.

### Ouvrir le PC et feuilleter les boîtes

Pour le menu du PC, pas besoin de toucher au modèle : le service a déjà les opérations.

```cpp
center.openPc(player);   // événement pc_opened : choisit la boîte avec de la place
const std::size_t box = center.currentBox(player);   // quelle boîte est ouverte
for (const pokelib::PcSlotView& emplacement : center.boxContents(player, box))
    std::cout << emplacement.slot << " : " << emplacement.nickname << " (" << emplacement.speciesId
              << ") Niv." << emplacement.level << '\n';
center.selectBox(player, 2);       // change de boîte (std::out_of_range s'il n'y en a pas)
center.withdraw(player, box, 0);   // retire la case 0
```

`openPc` choisit la boîte actuelle si elle a de la place, sinon la première après elle qui en a (en tournant, en revenant au début). Si tu veux un autre critère, remplace l'événement `pc_opened`.

### Les objets dans le PC

Quand tu ramasses un objet et que le sac est plein, il n'est pas perdu : il va dans le **dépôt d'objets du PC** (`player.pcItems()`, un `Bag` qui se sauvegarde avec la partie).

```cpp
switch (center.receiveItem(player, "potion", 3)) {
    case pokelib::ItemDestination::Bag:
        break;   // dans le sac
    case pokelib::ItemDestination::Pc:
        break;   // sac plein : dans le PC
    case pokelib::ItemDestination::None:
        break;   // ne rentre nulle part
}

if (player.pcItems().count("potion") > 0) {
    /* montre-le dans le menu du PC */
}
```

Pour remettre un objet dans le sac, utilise les méthodes de `Bag` (`pcItems().remove`, `bag().add`).

## Drapeaux d'histoire

Un drapeau est un « c'est arrivé oui/non » sauvegardé avec la partie. On les déclare d'abord dans `flags` de `world.json`, puis :

```cpp
game->story().set(player, "has_starter");
game->story().has(player, "has_starter");
game->story().clear(player, "has_starter");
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

La bibliothèque en crée certains toute seule, utilisables dans chaque `requires` : `defeated:<dresseur>`, `event:<événement>`, `descriptive:<scène>`.

## Personnages et objets par terre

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

```cpp
const auto trouve = game->interactions().interact(player);

switch (trouve.kind) {
    case pokelib::InteractionKind::Talk:
        game->localization().text(trouve.textKey);
        break;
    case pokelib::InteractionKind::Pickup:
        break;   // il est déjà dans le sac
    case pokelib::InteractionKind::PickupToPc:
        break;   // sac plein : il est allé dans le PC
    case pokelib::InteractionKind::PickupBagFull:
        break;   // sac plein, il reste là
    case pokelib::InteractionKind::Event:
        game->events().run(player, trouve.eventId);
        break;
    case pokelib::InteractionKind::Nothing:
        break;
}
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

Le dresseur regarde devant lui jusqu'à `sight` cases ; murs et autres obstacles bouchent la vue.

```cpp
auto& defis = game->trainerEncounters();
if (auto id = defis.spotter(player)) {   // quelqu'un t'a vu
    const auto issue = defis.challenge(player, *id, controller, observer);
    game->defeat().resolve(player, issue);
}
```

Si tu gagnes, `challenge` enregistre la victoire, positionne les drapeaux et remet le badge : l'arène est faite. Le badge fait partir `badge_earned`, qui augmente aussi le **niveau d'obéissance** du joueur : la valeur est `"obedienceLevel"` dans le JSON du champion d'arène (par exemple 20 pour Flint). Pour défier quelqu'un en lui parlant, utilise `canChallenge(player, id)`. Dans les jeux à images, utilise [`battleSessions().trainer`](06-battles.md#combats-dans-un-jeu-à-images).

### Arènes et Ligue Pokémon

Le monde d'essai dans `tests/data/` (pas `data/`, qui est sans contenus de jeu) a un circuit complet, tout en JSON que tu peux copier et changer :

| Où | Quoi |
|---|---|
| Marlow | Flint (roche, `boulder`) et Vera (psy, `mind`) |
| Ville du Port | Marina (eau, `cascade`) et Volt (électrik, `spark`) |
| Cendrebourg | Braise (feu, `flame`) et Venin (poison, `toxin`) |
| Verdalia | Flora (plante, `leaf`) et Rafale (vol, `feather`), et la **Ligue Pokémon** |

Une arène est un bâtiment avec une carte intérieure et son champion placé avec `setsFlags` (`beat_<nom>`) et `badge`, comme Flint ci-dessus. Les noms des badges sont des textes sous `badge.<id>`.

La Ligue est un bâtiment qui exige les huit drapeaux `beat_*` (`requires` sur son placement dans `verdant`). Dedans, `league_inside` est une salle haute faite de cinq chambres : quatre membres du Conseil des 4 (`elite_nyx`, `elite_brann`, `elite_selene`, `elite_ignis`) et le Maître `champion_aurelio`. Chaque chambre est fermée par des `exits` qui exigent le drapeau du dresseur qui s'y trouve, on ne peut donc éviter aucun affrontement :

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

Battre le Maître positionne `league_champion` et ouvre la dernière salle, où un événement au passage exécute `hall_of_fame` (le badge `champion`, 20000 pièces, le drapeau `hall_of_fame`). Remplace cet événement pour faire ta propre cérémonie.

## Événements

Un événement est « quelque chose qui se passe ». On le place sur la carte :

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

```cpp
class ChoisirStarter final : public pokelib::IGameEvent {
public:
    std::string id() const override {
        return "choose_starter";
    }

    void run(pokelib::EventContext& c) override {
        c.player.receivePokemon(c.game.pokemonFactory().create("charmander", 5));
        c.game.story().set(c.player, "has_starter");
    }
};

game->events().add(std::make_unique<ChoisirStarter>());   // une fois, au démarrage
```

Dans `run` tu as tout le jeu (`c.game`) et le joueur (`c.player`). La façon d'écrire, remplacer et combiner les événements est expliquée dans le [chapitre 2](02-events.md).

```cpp
auto& evenements = game->events();
if (auto id = evenements.onStep(player))
    evenements.run(player, *id);
if (auto id = evenements.onInteract(player))
    evenements.run(player, *id);
for (const std::string& id : evenements.missing()) {
    /* la carte l'utilise mais tu ne l'as pas écrit */
}
```

La phrase à montrer est la clé `event.<id>`, que tu obtiens avec `evenements.textKey(id)`.

### Les événements déjà prêts

En plus des tiens, il y a les 46 standard, pour victoires, achats, soins, pas et autres : la liste est dans le [chapitre 2](02-events.md#quels-moments-existent).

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

```cpp
auto& quests = game->quests();
quests.start(player, "first_steps");
for (const auto& t : quests.objectives(player, "first_steps")) {
    /* t.textKey, t.done */
}
if (quests.status(player, "first_steps") == pokelib::QuestStatus::Completable)
    quests.complete(player, "first_steps");   // remet les récompenses
```

`available`, `active` et `completed` remplissent le journal. `advance(player)` démarre et termine tout seul tout ce qu'il peut, et te dit ce qui s'est passé.

## Scènes qui figent le monde

Pour l'introduction, la Salle d'Honneur, une cinématique : un `IDescriptiveEvent`. Tant qu'il est actif, le joueur ne bouge pas, et **tu décides quand faire tourner le code** (après un fondu, par exemple).

```cpp
class Introduction final : public pokelib::IDescriptiveEvent {
public:
    std::string id() const override {
        return "intro";
    }

    // la suite
    void prepare(pokelib::DescriptiveContext& c) override {
        c.events.then("premier_cadeau");
    }

    void run(pokelib::DescriptiveContext&) override { /* ta scène */ }
};

auto& scenes = game->descriptiveEvents();
scenes.add(std::make_unique<Introduction>());
scenes.start(player, "intro");   // prepare() : monde figé
scenes.execute(player);          // run() et finish()
if (scenes.hasNext())
    scenes.startNext(player);
```

L'événement mis en file (`premier_cadeau`) doit lui aussi être ajouté avec `add`. `frozen()` te dit s'il faut bloquer les commandes, `hasRun` si la scène a déjà eu lieu, `cancel()` annule tout.

Exemples : `shop_service_example`, `center_service_example`, `story_service_example`, `interaction_example`, `trainer_encounter_example`, `event_service_example`, `quest_example`, `descriptive_event_example`.

Suite : [12. La boucle de jeu](12-game-loop.md)
