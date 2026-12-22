# 2. Événements : les règles du jeu

[Italiano](../../../../it/porting/python/guide/02-events.md) · [English](../../../../en/porting/python/guide/02-events.md) · [Index](../00-index.md) · [Référence des événements](../reference/07-events.md)

Un événement est une petite classe qui dit **ce qui se passe à un certain moment** : quand tu gagnes, quand tu achètes, quand tu entres dans une carte. La bibliothèque en enregistre 46 déjà prêts. Tu peux les remplacer, les étendre ou leur en ajouter à côté.

C'est la façon principale de faire ton jeu à toi sans toucher à la bibliothèque.

## Comment ça marche

```mermaid
flowchart LR
    tu["Ton jeu : shops.buy"] --> servizio["Le service vérifie que c'est possible"]
    servizio --> evento["Événement shop_bought"]
    evento --> effetto["Argent et objets bougent"]
```

Le service vérifie. L'événement agit. Si tu changes l'événement, tu changes la règle.

## Ton premier événement

Trois étapes : écris la classe, enregistre-la au démarrage, laisse-la partir.

```python
import pokelib


class DefaiteDouce(pokelib.GameEvent):
    def id(self):
        return "defeat"

    def run(self, context):
        context.player.heal_all()
```

```python
game.events.replace(DefaiteDouce())
```

Désormais perdre ne coûte pas d'argent et ne te déplace pas.

| Méthode | Quand l'utiliser |
|---|---|
| `replace` | pour un id qui existe déjà (tous les standard) |
| `add` | pour un nouvel id, à toi. Erreur s'il existe déjà |
| `run(player, id, sujet)` | pour le déclencher à la main. Erreur si l'id n'existe pas |

Enregistre tes événements **juste après `create_game_context`**, avant `new_game` et avant de charger une partie.

## Ce qui t'arrive dans `run`

| Champ | Ce que c'est |
|---|---|
| `c.game` | tous les services |
| `c.player` | le joueur |
| `c.subject` | de quoi on parle : espèce, objet, carte, dresseur |
| `c.index` | la place dans l'équipe, quand il le faut |
| `c.amount` | une quantité, par exemple combien tu en as acheté |

## Ajouter sans perdre la règle de base

`replace` jette la règle de série. Pour la garder, appelle-la depuis ton événement :

```python
class MusiqueDeCarte(pokelib.GameEvent):
    def __init__(self):
        self.base = pokelib.StandardEvent("map_enter")

    def id(self):
        return "map_enter"

    def run(self, context):
        self.base.run(context)
        print("musique de", context.subject)
```

```python
game.events.replace(MusiqueDeCarte())
```

Chaque id a **un seul événement**. Si tu veux deux réactions, mets-les dans la même classe.

## Donner à ton événement ce dont il a besoin

Ton événement est un objet à toi : passe-lui dans son `__init__` ton système audio, les menus, ce que tu veux.

```python
class Sons:
    def joue(self, name):
        print("son", name)


class FanfareBadge(pokelib.GameEvent):
    def __init__(self, sons):
        self.sons = sons
        self.base = pokelib.StandardEvent("badge_earned")

    def id(self):
        return "badge_earned"

    def run(self, context):
        self.base.run(context)
        self.sons.joue("badge_" + context.subject)
```

```python
sons = Sons()
game.events.replace(FanfareBadge(sons))
```

`sons` doit vivre aussi longtemps que `game`.

## Quels moments existent

Chaque id est aussi disponible comme règle standard : `pokelib.StandardEvent("shop_bought")` la construit et son `run(context)` fait ce que fait la bibliothèque. Cela vaut pour tous.

### Ceux qui contiennent une règle

Si tu les remplaces, **cette chose, c'est à toi de la faire**.

| Id | Part quand | Règle de série |
|---|---|---|
| `new_game` | `new_game` | dotation de `newgame.json` |
| `defeat` | `defeat.resolve` | retire de l'argent, soigne, te ramène en arrière |
| `victory` | tu bats un dresseur | évolutions, drapeaux, badge |
| `wild_victory`, `caught`, `fled` | un combat sauvage se termine | évolutions |
| `level_up` | un niveau est gagné | amitié en plus |
| `pokemon_fainted` | l'un des tiens est K.O. | amitié -1 |
| `evolution` | une évolution | Pokédex |
| `step_taken` | un pas | pension et œufs |
| `egg_hatched` | un œuf éclôt | Pokédex, amitié 120 |
| `shop_bought`, `shop_sold` | `shops.buy`, `sell` | argent et objets bougent |
| `center_healed` | `center.heal` | soigne et mémorise le Centre |
| `pc_deposit`, `pc_withdraw` | `center.deposit`, `withdraw` | déplace le Pokémon |
| `quest_started`, `quest_completed` | `quests` | démarre, récompense et clôt |
| `pokemon_received`, `trade_completed` | cadeaux et échanges | Pokédex |
| `starter_chosen` | `gifts.choose_starter` | drapeau `has_starter` |
| `map_enter` | tu arrives sur une carte | carte visitée, utile pour Vol |
| `building_enter`, `building_exit`, `fly_to` | bâtiments et Vol | oriente le joueur ; `fly_to` le déplace aussi à destination |
| `game_loaded` | tu charges une partie | si la carte n'existe plus, retour au début |
| `item_found` | tu ramasses un objet par terre | le met dans le sac ou, s'il est plein, dans le PC |
| `badge_earned` | nouveau badge | augmente l'obéissance (le niveau vient du champion d'arène) |
| `pc_opened` | `center.open_pc` | ouvre le PC sur la boîte qui a de la place |
| `heal_party`, `hall_of_fame` | tu les places sur une carte | soin ; récompenses de la Ligue |

### Ceux prêts à remplir

De série, ils ne font rien. Ce sont les emplacements pour textes, sons, scènes et objectifs, et on peut les [observer](#observer-les-événements-depuis-le-jeu).

| Id | Part quand |
|---|---|
| `map_exit` | tu quittes une carte |
| `talk` | tu parles à quelqu'un |
| `status_applied`, `status_cured` | un de tes Pokémon reçoit ou perd un statut en combat (`subject` est l'id du statut) |
| `shiny_found` | un chromatique apparaît |
| `trainer_challenged` | un défi commence |
| `game_won` | Ligue gagnée |
| `level_cap_reached`, `move_learn_requested` | niveau maximum, capacité en attente |
| `friendship_changed`, `item_used` | amitié, objet utilisé |
| `field_move_used` | Surf et similaires |
| `time_of_day_changed` | la plage horaire change |
| `story_flag_set`, `game_saved` | nouveau drapeau, sauvegarde |

## Observer les événements depuis le jeu

Les événements vides aussi peuvent être observés : le jeu s'abonne et reçoit une notification **après** chaque événement, quel qu'il soit, avec id, `subject`, `index` et `amount`.

```python
def on_notice(notice, player):
    if notice.id == "badge_earned":
        afficher_badge(notice.subject)

    if notice.id == "map_enter":
        changer_musique(notice.subject)


handle = game.events.add_observer(on_notice)
```

`remove_observer(handle)` la retire. La fonction tourne sur le thread qui a lancé l'événement : avec `battle_sessions`, ceux du combat partent du thread du combat, donc mets les messages en file au lieu de dessiner là.

## Pourquoi mon événement ne part pas ?

Les événements partent des **services**. En appelant les modèles ou les niveaux bas, tu les contournes.

| Si tu appelles | Ne part pas | Appelle plutôt |
|---|---|---|
| `pokemon.evolve_to` | `evolution` | `evolutions.evolve` |
| `pokemon.change_friendship` | `friendship_changed` | `friendship.change` |
| `player.receive_pokemon` | `pokemon_received` | `gifts.give` |
| `player.deposit_to_pc` | `pc_deposit` | `center.deposit` |
| `player.set_flag` | `story_flag_set` | `story.set` |
| `world.move` | `step_taken`, `map_enter` | `exploration.step` |
| `item_service.use_from_bag` | `item_used` | `item_service.use_on_party` |
| `battle_engine.run` contre des sauvages | `wild_victory`, `caught`, `fled` | ajoute `exploration.finish_wild` |
| `save_service.save` | `game_saved` | `save_service.save_game` |

Avec `battle_sessions`, le combat tourne sur un autre thread, et donc aussi les événements qui partent pendant le combat.

## Événements sur la carte

Ce sont des événements avec un id à toi, écrit dans le fichier de la carte : un panneau, une rencontre d'histoire, le starter. Vois [Personnages, lieux et histoire](11-places-and-people.md#événements).

## Les deux autres « événements »

| Nom | Ce que c'est | Où |
|---|---|---|
| `BattleEvent` | un message du combat (« a utilisé Flammèche ») à afficher | [Combats](06-battles.md#montrer-les-événements) |
| `DescriptiveEvent` | une scène à monde figé (introduction, cérémonie) | [Scènes](11-places-and-people.md#scènes-qui-figent-le-monde) |

## Changer le reste

Les événements couvrent les règles. Pour tout le reste :

| Je veux changer | Comment |
|---|---|
| chiffres, espèces, cartes, textes | les [données JSON](09-your-content.md) |
| les choix en combat | ton `BattleController` |
| l'IA adverse | `battle_ais.add`, [ici](06-battles.md#ladversaire--lia) |
| quand une action est permise | une classe à toi qui garde le service, contrôle d'abord puis l'appelle |

Les services ne peuvent pas être remplacés à l'intérieur de la bibliothèque : `create_game_context` les crée lui-même.

Suite : [3. Pokémon](03-pokemon.md)
