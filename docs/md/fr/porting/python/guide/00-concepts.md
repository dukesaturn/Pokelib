# 0. Comment raisonne la bibliothèque

[Italiano](../../../../it/porting/python/guide/00-concepts.md) · [English](../../../../en/porting/python/guide/00-concepts.md) · [Index](../00-index.md) · [Premiers pas](01-first-steps.md)

Ce chapitre ne t'apprend pas une fonction : il t'explique **comment la bibliothèque est faite**, quelles sont ses pièces et comment elles se parlent. Si tu le lis une fois, tous les autres chapitres deviennent évidents. Si tu sautes tout et que tu te demandes ensuite « mais cette donnée, elle vit où ? » ou « mais qui exécute cette règle ? », la réponse est ici.

Il est volontairement long. Chaque section peut se lire seule.

## La carte en une page

Pokélib est faite de **cinq familles de choses**. Tout le reste est un cas particulier de l'une d'elles.

| Famille | Exemples | À quoi elle sert | Qui la crée |
|---|---|---|---|
| **Contexte** | `GameContext` | l'unique point d'entrée : c'est de lui que tu obtiens tout le reste | toi, avec `create_game_context()` |
| **Données** | `DataRepository`, les fichiers JSON | décrivent le *monde possible* : quelles espèces, capacités, cartes existent | la bibliothèque, en lisant `data/` |
| **Modèles** | `Pokemon`, `Player`, `Bag`, `PcStorage`, `Pokedex`, `GameState` | décrivent le *monde réel de la partie* : ce Pokémon, ce sac | les services (parfois toi) |
| **Services** | `ShopService`, `CenterService`, `BattleEngine`... | **savent faire les choses** : vérifient si c'est possible et ont les actions pures | le contexte |
| **Événements** | `GameEvent` et les 46 classes standard | **décident de ce qui se passe** quand quelque chose arrive, en appelant les services | la bibliothèque (et toi, si tu les remplaces) |

```mermaid
flowchart TD
    tu["Ton jeu"] -->|"appelle"| ctx["GameContext"]
    ctx --> srv["Services<br/>(vérifications + actions)"]
    srv -->|"lit"| dati["Données JSON<br/>(lecture seule)"]
    srv -->|"modifie"| mod["Modèles<br/>(Player, Pokemon, GameState...)"]
    srv -->|"déclenche"| ev["Événements<br/>(la règle)"]
    ev -->|"appelle les actions des"| srv
    ev -.->|"prévient"| oss["Observateurs<br/>(ton jeu)"]
```

La phrase à retenir est celle-ci :

> **Les services exposent la logique. Les événements l'exécutent, quand le moment arrive.**

Le reste du chapitre la développe.

## 1. Données et partie sont deux mondes différents

C'est la distinction la plus importante et la plus oubliée.

- Les **données** sont tout ce qui est écrit dans les fichiers JSON : « l'espèce Salamèche existe, elle a ces statistiques de base, elle apprend Flammèche au niveau 7 ». Elles sont les mêmes pour tous les joueurs, ne changent pas pendant qu'on joue, se lisent avec `game.data` et **ne se sauvegardent pas** (elles sont déjà dans les fichiers du jeu).
- La **partie** est tout ce qui appartient à *ce* joueur : « il a un Salamèche de niveau 12 qui s'appelle Flamme, il a 3 potions, il a battu Flint ». Elle change à chaque pas, se crée avec `new_game`, et **se sauvegarde**.

```python
# donnée : toujours la même
espece = game.data.species("charmander")
# partie : c'est TON Salamèche
flamme = game.pokemon_factory.create("charmander", 12)
```

Conséquences pratiques :

- Ajouter une espèce = écrire un JSON. Pas besoin de recompiler ni de toucher à la sauvegarde.
- Une sauvegarde ne contient pas les statistiques de Salamèche : elle contient seulement « un Salamèche de niveau 12 avec ces IV ». C'est pourquoi, si tu **retires** une espèce des données après avoir publié le jeu, les anciennes sauvegardes qui la contiennent sont refusées (voir [Sauvegarder et charger](08-saving.md)).
- Tous les modèles de partie conservent une référence aux données. C'est pourquoi le contexte doit **vivre plus longtemps** que chaque `Pokemon`, `Player` ou `GameState` qu'il a produit. En pratique : crée le contexte au début du programme et détruis-le à la fin.

## 2. `GameContext` : la porte d'entrée

```python
game = pokelib.create_game_context()
```

`create_game_context()` fait trois choses, toutes d'un coup :

1. il trouve les données (celles incorporées dans la bibliothèque, ou un dossier d'override à toi : voir [Tes contenus](09-your-content.md)) ;
2. il les **lit et les valide toutes** : si un fichier est faux (une capacité qui n'existe pas, un niveau négatif), la création échoue tout de suite avec une `DataError` qui dit le fichier et le champ. Un jeu en cours d'exécution ne rencontre jamais de données à moitié valides ;
3. il construit tous les services et enregistre les 46 événements standard.

Tu peux passer des options :

```python
game = pokelib.create_game_context(
    language="fr",
    random_seed=12345,
    data_override_directory="mon_jeu/data",
)
```

`GameContext` n'est qu'une **liste d'accesseurs** : `data`, `localization`, `random`, `pokemon_factory`, `item_service`, `trainer_factory`, `battle_engine`, `battle_sessions`, `clock`, `world`, `exploration`, `events`, `shops`, `center`, `quests`, `save_service`, `pokedex`, `obedience`, `friendship`, `evolutions`, `gifts` et ainsi de suite. Il ne contient pas de règles : les règles sont dans les services et dans les événements.

Pourquoi ne peux-tu pas construire les services toi-même ? Parce que c'est la bibliothèque qui les crée et qui les garde cohérents entre eux, et qu'elle peut changer leur fonctionnement interne sans que ton code s'en aperçoive. C'est pour cela que **tu ne peux pas remplacer un service à l'intérieur de la bibliothèque** : `create_game_context` les crée lui-même. Ce que tu peux remplacer, ce sont les **événements**, qui sont le bon endroit pour changer les règles (voir [Événements](02-events.md)).

## 3. Les services : deux niveaux

Chaque service (`ShopService`, `CenterService`, `FriendshipService`...) est un objet avec des méthodes sur **deux niveaux** :

| Niveau | Ce qu'il fait | Exemple | Un événement part ? |
|---|---|---|---|
| **Vérifications** | répond « est-ce possible ? » sans rien changer | `shops.can_buy(...)`, `center.can_heal(...)`, `center.can_use_pc(...)` | non |
| **Actions pures** | change les modèles, sans vérifier ni prévenir | `shops.settle_purchase(...)`, `center.restore(...)`, `center.fetch(...)` | non |
| **Point d'entrée** | vérifie, puis **déclenche l'événement** | `shops.buy(...)`, `center.heal(...)`, `center.withdraw(...)` | **oui** |

Le point d'entrée est ce que ton jeu appelle d'ordinaire. Il fait toujours la même chose en trois temps :

```mermaid
flowchart LR
    a["buy(player, 'potion', 3)"] --> b{"can_buy ?"}
    b -- non --> c["renvoie un résultat qui dit pourquoi non<br/>il ne se passe rien"]
    b -- oui --> d["déclenche l'événement<br/>shop_bought"]
    d --> e["l'événement appelle<br/>shops.settle_purchase"]
    e --> f["argent et sac changent"]
```

Pourquoi toute cette structure plutôt qu'une seule fonction qui fait tout ? Pour trois raisons :

1. **Changer une règle sans réécrire les vérifications.** Tu veux qu'acheter donne une remise de 10 % ? Remplace l'événement `shop_bought` : les vérifications (« as-tu assez d'argent ? ») restent celles de la bibliothèque.
2. **Réutiliser les actions.** Ton événement peut appeler `settle_purchase` pour faire le travail standard puis ajouter autre chose (un son, une statistique).
3. **Observer.** Comme tout ce qui est important passe par un événement, ton jeu peut tout remarquer avec un seul point d'écoute (section 6).

Si en revanche tu appelles directement les actions pures, ou les méthodes des modèles (`player.deposit_to_pc(...)`, `pokemon.evolve_to(...)`), **l'événement ne part pas**. C'est utile quand tu veux faire quelque chose « en cachette », et c'est la cause la plus courante de « pourquoi mon événement ne part pas ? » : la liste est [ici](02-events.md#pourquoi-mon-événement-ne-part-pas-).

### Les familles de services

| Service | Accesseur | S'occupe de |
|---|---|---|
| données | `data` | lire espèces, capacités, objets, cartes, dresseurs |
| textes | `localization` | traduire les clés dans la langue choisie |
| hasard | `random` | l'unique source de nombres aléatoires (reproductible avec un seed) |
| fabriques | `pokemon_factory`, `trainer_factory` | créer Pokémon, joueurs, adversaires |
| objets | `item_service` | utiliser des objets sur les Pokémon |
| combat | `battle_engine`, `battle_sessions`, `battle_ais`, `status_effects` | faire combattre, par blocs ou à images ; ce que font les statuts |
| monde | `world`, `exploration`, `encounters`, `interactions` | se déplacer, portes, rencontres, parler, ramasser |
| temps | `clock`, `time_of_day` | heure du monde et plages horaires |
| lieux et personnages | `shops`, `center`, `quests`, `trainer_encounters` | boutiques, Centres et PC, quêtes, défis |
| créatures | `evolutions`, `friendship`, `breeding`, `pokemon_trade`, `gifts`, `pokedex`, `obedience` | évolutions, amitié, œufs, échanges, cadeaux, Pokédex, obéissance |
| histoire | `story`, `events`, `descriptive_events` | drapeaux, événements, scènes |
| défaite et sauvegarde | `defeat`, `save_service`, `save_slots(...)` | ce qui se passe si tu perds, écriture sur fichier |

## 4. Les modèles : les objets de la partie

Les modèles sont des **objets avec des données et un peu de comportement** ; ils n'ont pas de règles de jeu complexes. `Pokemon` sait calculer ses statistiques et apprendre une capacité, mais il ne sait pas *quand* évoluer : cela, c'est `evolutions` qui le décide.

```mermaid
flowchart TD
    gs["GameState<br/>la partie entière"] --> pl["Player<br/>le joueur"]
    gs --> tempo["temps de jeu<br/>heure du monde"]
    gs --> imp["tes réglages"]
    pl --> party["équipe : Pokemon (max 6)"]
    pl --> bag["Bag : sac"]
    pl --> pc["PcStorage : les boîtes"]
    pl --> pci["pc_items : objets dans le PC"]
    pl --> dex["Pokedex"]
    pl --> dc["DayCare : pension"]
    pl --> misc["argent, badges, drapeaux,<br/>position, obéissance..."]
```

### `Player` et `Trainer`

`Trainer` est la base : un id, de l'argent, un sac, une équipe. `Player` ajoute ce qui ne sert qu'au protagoniste : nom, PC, Pokédex, pension, badges, drapeaux d'histoire, position sur la carte, cartes visitées, dernier Centre Pokémon, repousses, tuiles modifiées (les buissons coupés), niveau d'obéissance et objets dans le PC. Les adversaires (`Npc`) sont un `Trainer` plus les données de leur JSON.

Le joueur a aussi un **id** (`player.id`), qui est la chaîne passée à `new_game`. Il sert à reconnaître qui est le dresseur d'origine d'un Pokémon (`pokemon.original_trainer_id`), ce qui compte pour les échanges et l'obéissance.

### Le sac, le PC et les objets dans le PC

Il y a **deux** endroits où se trouvent les objets :

| Où | Ce que c'est | Limite | Comment y arriver |
|---|---|---|---|
| `player.bag` | le sac que tu utilises tous les jours | un maximum par pile (`max_stack`), selon les données | `bag.add`, `bag.can_add` |
| `player.pc_items` | le dépôt d'objets du PC | même limite par pile | `center.receive_item` quand le sac est plein |

Quand tu ramasses un objet par terre, l'événement `item_found` appelle `center.receive_item`, qui te dit où il est allé (`pokelib.ItemDestination.BAG`, `Pc` ou `None`) : d'abord dans le sac, et seulement s'il n'y rentre pas dans le PC. S'il ne rentre nulle part, l'objet **reste sur la carte**.

Les **Pokémon**, eux, vont dans l'équipe (maximum `max_party_size`) puis dans les boîtes du PC. `center.box_contents(player, box)` te donne une vue prête à dessiner ; `center.current_box`, `select_box` et `open_storage` gèrent quelle boîte est ouverte. Ouvrir le PC (`pc_opened`) choisit la boîte qui a de la place.

### `GameState` : la partie entière

`GameState` est **la chose qui se sauvegarde et se charge**. C'est un conteneur qui rassemble tout ce qui définit « cette partie, maintenant » :

| Contient | Comment l'utiliser | Notes |
|---|---|---|
| le **joueur** | `state.player` | équipe, sac, PC, argent, badges, drapeaux, position, Pokédex... |
| le **temps de jeu** | `state.play_time_seconds` | secondes réelles ; c'est `clock.advance` qui l'augmente |
| l'**heure du monde** | `state.game_seconds` | secondes de jeu depuis le début ; on en tire jour, heure, minute et plage horaire |
| **tes réglages** | `state.set_setting`, `state.setting`, `state.clear_setting` | un petit dictionnaire texte → texte, sauvegardé avec le reste |

Pourquoi existe-t-il, s'il y a déjà `Player` ? Parce que le joueur **ne suffit pas** à décrire une partie : le temps de jeu et l'heure du monde n'appartiennent pas au personnage mais au monde, et les réglages (vitesse du texte, difficulté, langue) n'appartiennent ni à l'un ni à l'autre. Tout garder dans un seul objet signifie que **sauvegarder tient en une ligne** et que tu ne peux pas oublier un morceau.

Comment le créer :

```python
state = game.new_game("player", "Rouge")
```

`new_game` crée un `Player`, exécute l'événement `new_game` (qui lui donne équipe, sac, argent et position de départ depuis `config/newgame.json`) et l'enveloppe dans un `GameState`. Ne le construis pas à la main, sauf si tu écris un test.

Qui l'utilise, et qui non :

| Si tu appelles... | Il te faut... |
|---|---|
| `exploration.step`, `confirm` | `GameState&` (parce que parfois ça avance l'horloge et que les pas comptent) |
| `clock.advance`, `skip_minutes`, `set_time`, `day`, `hour`, `period` | `GameState&` |
| `save_service.save_game`, `load_state`, `serialize`, `deserialize_state` | `GameState` |
| `shops`, `center`, `quests`, `battle_engine`, `evolutions`... | seulement `Player&` : tu l'obtiens avec `state.player` |

La règle pratique : **si une fonction a besoin du temps du monde ou de sauvegarder, elle veut `GameState` ; sinon elle veut `Player`.**

L'horloge fonctionne ainsi : tu appelles `clock.advance(state, secondesReelles)` à chaque image ou à chaque pas. Cela augmente le temps de jeu et fait défiler l'heure du monde (aussi vite que le dit `gameSecondsPerSecond` dans `world.json`). Quand la plage horaire change (aube, jour, soir, nuit), l'événement `time_of_day_changed` part.

```python
game.clock.advance(state, 1)  # une seconde s'est écoulée
print(f"{game.clock.hour(state)}:{game.clock.minute(state)}")
print(game.clock.period(state).id)  # "dawn", "day", "evening", "night"
state.set_setting("vitesse_texte", "haute")  # donnée à toi, se sauvegarde toute seule
```

Les réglages sont **uniquement du texte** : si tu as besoin d'un nombre, convertis-le toi-même. La clé ne peut pas être vide.

### Un modèle n'exécute pas d'événements

Répétons-le parce que c'est source de confusion : les méthodes des modèles (`add_money`, `receive_pokemon`, `evolve_to`, `set_flag`...) font **seulement** ce que dit leur nom. Aucun événement, aucune vérification de règles. Pour avoir aussi les règles, passe par les services. Exemple :

| Si tu fais directement | Il se passe | Si tu passes par le service | Il se passe en plus |
|---|---|---|---|
| `player.receive_pokemon(p)` | le Pokémon est dans l'équipe | `gifts.give(player, pokemon)` | événement `pokemon_received`, Pokédex |
| `pokemon.evolve_to("charmeleon")` | change d'espèce | `evolutions.evolve(player, i)` | événement `evolution`, Pokédex |
| `player.set_flag("x")` | le drapeau est là | `story.set(player, "x")` | événement `story_flag_set` |

## 5. Les événements : où vivent les règles

Un **événement** est une classe avec un id et une méthode `run`. Par exemple la défaite, la victoire, acheter, se soigner, entrer dans une carte.

```python
class GameEvent(ABC):
    @abstractmethod
    def id(self):
        ...

    @abstractmethod
    def run(self, context):
        ...
```

`EventContext` te donne tout ce qu'il faut : `game` (le contexte, pour appeler les services), `player`, et trois informations sur *ce qui* s'est passé :

| Champ | Ce qu'il contient | Exemple |
|---|---|---|
| `subject` | le protagoniste de l'événement, sous forme de texte | l'id de l'objet acheté, de la carte, de l'espèce |
| `index` | une position, d'ordinaire dans l'équipe (`None` si inutile) | quel Pokémon a gagné un niveau |
| `amount` | un nombre | combien d'objets, le niveau d'obéissance, la case du PC |

La bibliothèque enregistre **46 événements standard**, tous enregistrés à la création du contexte (tu peux en construire un avec `pokelib.StandardEvent(id)`). Ils sont divisés en deux groupes :

- **avec une règle standard** (31) : ils font ce que ferait un jeu Pokémon. `shop_bought` paie et livre ; `defeat` retire de l'argent, soigne et te ramène au Centre ; `item_found` met l'objet dans le sac ou, s'il est plein, dans le PC ; `badge_earned` augmente le niveau d'obéissance ; `pc_opened` ouvre la boîte qui a de la place.
- **vides** (15) : ils existent pour être remplis par toi. `talk`, `shiny_found`, `map_exit`, `game_saved`... il n'y a pas de « règle standard » Pokémon pour ceux-là, donc de série ils **ne font rien**, mais ils sont enregistrés et observables.

Un événement standard **ne touche pas directement aux modèles : il appelle les actions du service**. Par exemple `ShopBoughtEvent` tient en une ligne : `shops.settle_purchase(...)`. C'est ce qui permet d'écrire un événement à toi qui *ajoute* quelque chose en gardant la règle de base, ou qui *remplace* tout.

Vois le chapitre [2. Événements](02-events.md) pour des exemples complets de remplacement.

### Les statuts sont des services, pas des événements

Poison, brûlure, sommeil et les autres ont un comportement qui **doit répondre à des questions** pendant le tour : « peut-il bouger ? », « quelle vitesse a-t-il ? », « combien de PV perd-il en fin de tour ? ». Un événement ne renvoie rien, donc ici la règle se trouve dans une classe `StatusEffect` enregistrée par id, qu'on obtient avec `game.status_effects`. Les six standard (`BurnStatusEffect`, `FreezeStatusEffect`, `ParalysisStatusEffect`, `PoisonStatusEffect`, `BadPoisonStatusEffect`, `SleepStatusEffect`) sont dans `include/pokelib/status/` et tu peux les remplacer avec `replace`, ou en ajouter de nouvelles. Les chiffres (fractions de dégâts, probabilités, durées) restent dans le JSON. Les événements `status_applied` et `status_cured` ne servent qu'à **observer**. Le chapitre [Combats](06-battles.md#les-statuts) explique comment écrire le tien.

## 6. Observer : comment ton jeu remarque tout

Ton jeu a besoin de réagir : changer de musique si tu entres dans une grotte, afficher un message quand tu obtiens un badge, lancer un son quand un Pokémon gagne un niveau. Tu n'as pas à remplacer les événements pour cela : **tu t'abonnes**.

```python
def on_notice(notification, player):
    if notification.id == "map_enter":
        changer_musique(notification.subject)

    if notification.id == "badge_earned":
        afficher_badge(notification.subject)

    if notification.id == "level_up":
        son("level")


abonnement = game.events.add_observer(on_notice)

game.events.remove_observer(abonnement)
```

`EventNotice` a `id`, `subject`, `index` et `amount` : les mêmes données que l'événement. Ta fonction est appelée **après** que l'événement a exécuté sa logique, donc les modèles sont déjà à jour.

Trois choses à savoir :

1. Cela vaut pour **tous** les événements, même les 15 vides. C'est pour cela qu'ils existent : ils ne font rien, mais ils te préviennent.
2. Un observateur **ne change pas** l'issue : il regarde seulement. Si tu veux changer ce qui se passe, remplace l'événement.
3. La fonction tourne **sur le thread qui a lancé l'événement**. Si tu utilises `battle_sessions`, le combat tourne sur un thread à lui et les événements du combat (`level_up`, `pokemon_fainted`, `victory`...) arrivent de là. Dans un jeu à images, donc, **ne dessine pas dans l'observateur** : mets le message dans une file et vide-la dans la boucle principale.

## 7. Comment un pas devient un jeu

Assemblons les pièces avec un exemple concret : le joueur appuie sur la flèche haut et arrive sur une tuile de hautes herbes.

```mermaid
sequenceDiagram
    participant G as Ton jeu
    participant E as exploration
    participant W as world
    participant V as events
    participant B as breeding
    G->>E: step(state, Up)
    E->>W: move(player, Up)
    W-->>E: le joueur s'est déplacé
    E->>V: run "step_taken"
    V->>B: pension et œufs avancent
    E->>E: vérifie les dresseurs qui te voient
    E->>E: tire les rencontres sauvages
    E-->>G: StepResult { wild: [...] }
    G->>G: lance le combat
```

Qui fait quoi :

- **`exploration.step`** est un *coordinateur* : il n'a pas de règles à lui, il met en file mouvement, événements, dresseurs et rencontres.
- **`world.move`** est un service : il sait si la tuile est praticable (et dit `NeedsMove` s'il faut Surf), mais ne prévient personne.
- **`step_taken`** est un événement : il contient la règle « chaque pas fait avancer pension et œufs » et l'exécute en appelant `breeding`.
- **Ton jeu** décide quoi faire du résultat : dessiner, lancer le combat, afficher un message.

Le même schéma vaut pour tout ce qui se passe. Quand tu cherches où se trouve une règle, demande-toi : *est-ce une vérification (service), une action (service) ou une décision sur quand la faire (événement) ?*

## 8. Les combats : par blocs ou à images

Un combat peut être piloté de deux façons :

| Mode | Comment | Quand |
|---|---|---|
| **par blocs** | `battle_engine.run(combat, controller)` : revient quand le combat est fini | jeux en texte, tests, outils en ligne de commande |
| **à images** | `battle_sessions.trainer(...)` ou `.wild(...)` : le combat tourne sur un thread interne et tu l'écoutes | jeux avec graphismes qui ne peuvent pas se bloquer |

Dans les deux cas, le choix des capacités est fait par un `BattleController` : ce peut être une IA (`create_ai_controller`), une classe à toi qui lit les menus, un faux controller dans les tests. À la fin du combat, le résultat (`BattleOutcome`) passe par `defeat.resolve` si tu as perdu, et les événements `victory`, `wild_victory`, `caught`, `fled` attribuent récompenses, évolutions et badges. Détails dans le chapitre [6. Combats](06-battles.md).

## 9. Les données sous le capot

Par souci d'exhaustivité, voici ce qui arrive aux fichiers JSON :

1. quand on compile la bibliothèque, CMake lit tous les `data/**/*.json` et les **incorpore dans le module natif** : pas besoin de distribuer des dossiers ;
2. `data/` est la **base** : espèces, capacités, talents, objets, types, règles et textes. Il ne contient pas de contenus de jeu (cartes, boutiques, quêtes, dresseurs, starters) à part une carte vide `start` que le chargement exige ; ceux-là, tu les ajoutes toi dans le dossier d'override. Un monde complet à prendre pour exemple se trouve dans `tests/data/` ;
3. à l'exécution, si tu as indiqué un dossier d'override, la bibliothèque regarde d'abord là, puis parmi les données incorporées. Tu peux donc **remplacer un seul fichier** (une espèce, une carte) et hériter de tout le reste ;
4. `DataRepository` lit, **valide** et transforme les JSON en objets typés.

La validation est sévère exprès. Chaque référence doit exister (une espèce qui cite une capacité, une carte qui cite un dresseur, une boutique qui vend un objet), chaque nombre doit rester dans les limites. Une erreur te dit toujours **le fichier et le champ**. Un exemple tiré du guide des contenus : une espèce ne peut avoir `"machines": ["thunderbolt"]` que s'il existe une CT ou CS qui enseigne `thunderbolt`.

Les textes ne sont pas dans les JSON de contenus : chaque nom ou dialogue est une **clé** (`species.name.charmander`) qui se traduit avec `localization` selon la langue. Ainsi, une nouvelle langue est un fichier de plus, pas une modification du code.

## 10. Erreurs et règles d'or

| Situation | Ce qui se passe |
|---|---|
| un fichier de données est faux | `DataError` à la création du contexte, avec fichier et champ |
| une sauvegarde est fausse ou trafiquée | `SaveError`, et **rien n'est chargé à moitié** |
| tu passes un argument impossible à un modèle (`level` -1, indice hors équipe) | `ValueError` ou `IndexError` |
| un service ne peut pas faire l'action (argent insuffisant, équipe pleine) | la méthode renvoie un résultat (`TradeResult`, `false`...) qui dit pourquoi, **sans exception** : c'est une situation normale de jeu |

Les règles d'or :

1. **Passe par les services**, pas par les modèles, quand tu veux que les règles s'appliquent.
2. **Change les règles avec les événements**, pas en essayant de remplacer les services.
3. **Ton contexte vit plus longtemps que tout ce qu'il a créé.**
4. **Un seul thread touche à la partie à la fois.** La bibliothèque n'est pas pensée pour être appelée par plusieurs threads en même temps ; la seule exception est le combat de `battle_sessions`, qui tourne sur un thread à lui mais te dit quand tu peux lire les résultats.
5. **Pas de texte dans le code** : chaque inscription passe par `localization`.
6. **Tu sais où chercher** : « que se passe-t-il quand X » → chapitre [Événements](02-events.md) ; « comment est fait Y » → [référence](../reference/00-index.md) ; « comment je crée des contenus » → [Tes contenus](09-your-content.md).

Suite : [1. Premiers pas](01-first-steps.md)
