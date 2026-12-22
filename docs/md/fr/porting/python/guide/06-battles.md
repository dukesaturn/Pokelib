# 6. Combats

[Italiano](../../../../it/porting/python/guide/06-battles.md) · [English](../../../../en/porting/python/guide/06-battles.md) · [Index](../00-index.md)

La boucle du combat est déjà écrite. Tu réponds à deux questions : **que fait le joueur ?** et **comment je montre ce qui se passe ?**

```mermaid
sequenceDiagram
    participant G as Ton jeu
    participant M as Moteur de combat
    G->>M: run(setup, controller, observer)
    loop chaque tour
        M->>G: choose_action (controller)
        M->>G: on_event, on_event... (observer)
    end
    M-->>G: issue : gagné, perdu, capturé, fui
```

## En bref

| Je veux... | J'utilise |
|---|---|
| combat depuis le terminal ou test | `battle_engine.run(setup, controller, observer)` |
| combat dans un jeu à images | `battle_sessions.wild(player, sauvages)` |
| dresseur sur la carte | `trainer_encounters.challenge(player, id, controller, observer)` |
| un joueur automatique | `battle_ais.create_controller("smart")` |

- **Événements qui partent :** `level_up`, `pokemon_fainted`, `move_learn_requested` ; à la fin `victory`, `wild_victory`, `caught` ou `fled`
- **Tu peux changer :** controller, observer et IA avec des classes à toi ; chiffres et météo dans `battle.json`
- **Tous les détails :** [combat](../reference/03-battle.md)

## Le combat le plus simple

Les décisions sont dans le **controller**, la présentation dans l'**observer** :

```python
import pokelib


class PremiereCapacite(pokelib.BattleController):
    def choose_action(self, battle):
        return pokelib.BattleAction.fight(0)

    def choose_switch(self, battle):
        return battle.first_able_index(0)


class Affiche(pokelib.BattleObserver):
    def __init__(self, text):
        self.text = text

    def on_event(self, event):
        print(pokelib.describe_battle_event(event, self.text))


game = pokelib.create_game_context()
state = game.new_game("player", "Rouge")
state.player.receive_pokemon(game.pokemon_factory.create("charmander", 8))

wild = game.pokemon_factory.create("pidgey", 4)
setup = pokelib.BattleSetup.against_wild(state.player, wild)
outcome = game.battle_engine.run(setup, PremiereCapacite(), Affiche(game.localization))

# si tu as perdu, applique les conséquences
game.defeat.resolve(state.player, outcome)
```

C'est le contrôle le plus bas : `run` exécute le combat et c'est tout. Après un combat sauvage, appelle `finish_wild`, qui déclenche `wild_victory`, `caught` ou `fled` (et donc les évolutions) :

```python
ennemis = [game.pokemon_factory.create("pidgey", 4)]

resultat = game.battle_engine.run(
    pokelib.BattleSetup.against_wild(player, ennemis),
    controller,
    observer,
)

game.exploration.finish_wild(player, resultat, ennemis)
game.defeat.resolve(player, resultat)
```

`battle_sessions.wild` le fait déjà tout seul.

Contre un dresseur, seule la préparation change :

```python
rival = game.trainer_factory.create_npc("rival_blue")
game.battle_engine.run(pokelib.BattleSetup.against_trainer(player, rival), controller, observer)
```

(Pour les dresseurs sur la carte il est plus commode d'utiliser [`challenge`](11-places-and-people.md#dresseurs-sur-la-carte), qui enregistre aussi la victoire.)

## Les actions du joueur

| Action | Ce qu'elle fait | Notes |
|---|---|---|
| `BattleAction.fight(case)` | utilise une capacité | il faut au moins 1 PP |
| `BattleAction.switch_to(place)` | change de Pokémon | pas s'il est piégé |
| `BattleAction.use_item(id, place)` | utilise un objet | sur un membre de l'équipe |
| `BattleAction.throw_ball(id)` | lance une Ball | seulement les sauvages |
| `BattleAction.run()` | fuit | seulement les sauvages |

Quand tous les PP sont épuisés, le Pokémon utilise tout seul Lutte.

Une action impossible ne fait pas perdre le tour : le moteur la redemande. Après 8 mauvaises réponses de suite il lève `RuntimeError`, donc contrôle bien le menu.

## Ce que le controller peut lire

```python
battle.active(0)  # ton Pokémon sur le terrain
battle.active(1)  # l'adversaire
battle.stage(0, pokelib.StageStat.ATTACK)  # améliorations
battle.weather
battle.terrain
battle.turn
battle.kind  # sauvage ou dresseur
battle.history.last_move()  # ce qui s'est passé avant
```

Le côté 0 est le joueur, le côté 1 l'adversaire.

## Montrer les événements

Tout ce qui arrive parvient sous forme de `BattleEvent` : une clé plus des paramètres. Pour un texte prêt, il y a `describe_battle_event`. Pour les animations, tu regardes la clé :

```python
def animer(e):
    if e.key == "damage":
        cote = e.number("side")
        pv = e.number("hp")
        maximum = e.number("maxHp")
        # fais descendre la barre
```

Les clés les plus utiles : `send_out`, `switch_out`, `move_used`, `missed`, `damage`, `critical`, `super_effective`, `fainted`, `status_inflicted`, `stat_rose`, `stat_fell`, `ball_thrown`, `ball_shakes`, `caught`, `exp_gained`, `level_up`, `wants_to_learn`, `money_gained`, `battle_won`, `battle_lost`. La liste complète, ce sont les entrées `battle.*` de `data/locales/it.json`.

## Combats dans un jeu à images

`run` ne revient pas tant que le combat n'est pas fini : parfait depuis un terminal, gênant si tu dois dessiner 60 fois par seconde. Utilise une **session** : le combat tourne de son côté et tu l'interroges à chaque image.

```python
# ou wild(player, sauvages)
session = game.battle_sessions.trainer(player, "youngster_joey")

# dans ta boucle de dessin :
nouveaute = session.poll()

if isinstance(nouveaute, pokelib.BattleStep):
    # etape.message : la phrase
    # etape.change : quoi animer (entre, sort, perd des PV, K.O., attaque)
    ...
elif isinstance(nouveaute, pokelib.BattlePrompt):
    # choix.menu : capacités, réservistes, objets, si on peut fuir
    # choix.fighters : qui est sur le terrain
    # quand le joueur a choisi
    session.answer(pokelib.BattleAction.fight(0))
elif isinstance(nouveaute, pokelib.BattleFinished):
    # fin.outcome ; fin.error si quelque chose s'est mal passé
    ...
```

- `poll()` n'attend jamais : il renvoie la prochaine nouveauté, ou rien.
- Le menu est déjà prêt : noms traduits, seulement les objets qui ont du sens, seulement les changements possibles.
- Tant que le combat est en cours, **ne modifie pas le joueur** : le moteur est en train d'y travailler. Attends `BattleFinished`.
- Détruire la session interrompt le combat.

## L'adversaire : l'IA

Chaque dresseur choisit la sienne dans le fichier (`"ai": "smart"`).

| Id | Comment elle joue |
|---|---|
| `random` | au hasard (les sauvages) |
| `greedy` | la capacité qui fait le plus de dégâts |
| `smart` | comme `greedy`, mais change de Pokémon et utilise les soins |

Tu veux la tienne ? Implémente `BattleAI` et enregistre-la au démarrage :

```python
class Tetue(pokelib.BattleAI):
    def choose_action(self, battle, side, slot):
        return pokelib.BattleAction.fight(0)

    def choose_switch(self, battle, side):
        return battle.first_able_index(side)


game.battle_ais.add("tetue", Tetue)
```

Une IA peut aussi jouer **à la place du joueur** (démo, tests, combats automatiques) :

```python
pilote = game.battle_ais.create_controller("greedy")

game.battle_engine.run(pokelib.BattleSetup.against_wild(player, wild_pokemon), pilote)
```

## Combats en double et au-delà

Combien de Pokémon par côté est une donnée : dans `config/battle.json`, dans le fichier du dresseur, ou pour le combat en question.

```python
setup = pokelib.BattleSetup.against_trainer(player, rival, active_per_side=2)

game.battle_engine.run(setup, controller, observer)
```

- `chooseAction` est appelée une fois pour chacun de tes Pokémon sur le terrain ; `battle.acting_slot` dit lequel.
- La cible se choisit ainsi : `BattleAction.fight(0).at(1, 1)` (côté 1, place 1).
- Certaines capacités touchent tout le monde, et font moins de dégâts à chacun.
- Pour un combat double entre sauvages, passe une liste de `Pokemon` à `against_wild`.

## Les statuts

Brûlure, gel, paralysie, poison, poison grave et sommeil sont des **comportements en code**, un par classe, enregistrés par id. À chaque tour, le moteur demande au statut que le Pokémon porte ce qu'il faut faire.

```mermaid
flowchart TD
    turno["Début du tour d'un Pokémon"] --> early{"Statut de la phase<br/>BeforeFlinch ?"}
    early -- "oui (sommeil, gel)" --> a1["beforeAction : peut-il agir ?"]
    early -- non --> flinch
    a1 -- oui --> flinch["Apeurement"]
    a1 -- non --> fine["Saute le tour"]
    flinch --> late{"Statut de la phase<br/>AfterFlinch ?"}
    late -- "oui (paralysie)" --> a2["beforeAction : peut-il agir ?"]
    a2 -- oui --> mossa["Utilise la capacité"]
    a2 -- non --> fine
    late -- non --> mossa
    mossa --> res["En fin de tour : residualDamage"]
```

Les six standard (brûlure, gel, paralysie, poison, poison grave, sommeil) sont déjà enregistrés. **Les chiffres** (pourcentages, durées, fractions de dégâts) restent dans le JSON : ce sont ceux de `battle.json`, et la classe les lit de là.

Un comportement (`StatusEffect`) peut définir, tous facultatifs :

| Méthode | Quand le moteur l'appelle | Base |
|---|---|---|
| `initial_counter(random, config)` | quand le statut est appliqué : durée ou compteur initial | 0 |
| `phase` | si le contrôle de début de tour passe avant ou après l'apeurement | `AfterFlinch` |
| `before_action(counter, random, config)` | en début de tour : renvoie `StatusTurn{acts, cure, event}` : peut agir, doit être soigné, quel message montrer | agit |
| `residual_damage(counter, maxHp, config)` | en fin de tour : les PV à retirer (0 = rien) | 0 |
| `modify_speed(speed)` | quand on calcule l'ordre des tours | inchangée |
| `physical_attack_multiplier(config)` | quand un physique attaque | 1 |
| `catch_bonus(config)` | quand tu lances une Poké Ball | `catchOtherStatusBonus` |
| `cured_by(statut)` | quand un objet soigne : l'Antidote soigne aussi le poison grave | ne soigne que le sien |

### Remplacer un statut standard

```python
class BrulureLourde(pokelib.StatusEffect):
    def id(self):
        return "burn"

    def physical_attack_multiplier(self, config):
        return 0.25

    def residual_damage(self, counter, max_hp, config):
        return max(1, max_hp // 4)


game.status_effects.replace(BrulureLourde())
```

Désormais la brûlure retire un quart des PV et ramène l'attaque physique à 25 %. Si tu veux garder la règle de base et ajouter quelque chose, garde une `BurnStatusEffect` dans ta classe et appelle-la, comme pour les événements.

### Ajouter un nouveau statut

Il faut trois choses : **déclarer l'id** dans les données, **écrire le comportement** et **l'utiliser**.

1. Dans `config/battle.json`, la liste `"customStatuses": ["drowsy"]`. Les id ne peuvent pas être vides, répétés ou égaux à un standard. Ajoute aussi le texte `status.drowsy` dans les langues, pour le voir dans les écrans.
2. Écris la classe et enregistre-la. L'id doit avoir été déclaré, sinon `add` lève `ValueError` :

```python
class Somnolence(pokelib.StatusEffect):
    def id(self):
        return "drowsy"

    def phase(self):
        return pokelib.StatusPhase.BEFORE_FLINCH

    def before_action(self, counter, random, config):
        if random.chance(50):
            return pokelib.StatusTurn(False, False, "dozing")
        return pokelib.StatusTurn()

    def modify_speed(self, speed):
        return speed * 3 // 4


game.status_effects.add(Somnolence())
```

3. Dans une capacité, un objet ou un talent, utilise `"status": "drowsy"` comme pour les standard.

`dozing` est la clé de l'événement de combat qui apparaît quand le Pokémon saute son tour : ton interface peut l'afficher (la liste de celles de série est dans [Montrer les événements](#montrer-les-événements)).

Si tu déclares un statut et oublies d'en enregistrer le comportement, **il ne se passe rien de grave** : le statut s'applique, se sauvegarde et se charge, mais ne fait rien. `game.status_effects.missing()` te liste ceux sans comportement : contrôle-le au démarrage.

La sauvegarde se souvient du statut sous forme de texte, donc les nouveaux statuts se sauvegardent et se chargent tout seuls. Rappelle-toi cependant qu'une sauvegarde contenant `drowsy` est **refusée** si tu retires ensuite `drowsy` de `customStatuses`.

Depuis le jeu tu peux écouter `status_applied` et `status_cured` (événements vides, voir [Événements](02-events.md#observer-les-événements-depuis-le-jeu)) : le `subject` est l'id du statut et `index` le Pokémon dans l'équipe. Ils ne partent que pour **tes** Pokémon, sur le thread du combat.

Exemple complet : `status_effects_example`.

## Météo et terrains

Un combat peut commencer avec une atmosphère, par exemple dans un désert :

```python
setup = pokelib.BattleSetup.against_wild(
    player,
    wild_pokemon,
    weather="sandstorm",    # rain, sun, sandstorm, hail
    terrain="grassy",       # grassy, electric, misty
)
```

Pendant le combat, ce sont les capacités qui les changent. Tu peux en inventer de nouveaux dans les données.

## Ce que gère le moteur

Priorité et vitesse, coups critiques, types, statuts, améliorations, météo, terrains, talents, objets tenus, capacités à plusieurs coups, en deux tours, qui piègent, confusion, attraction, protection, écrans, Morphing, Copie, Copie-Conforme, formes en combat, capture, fuite, expérience, points de base et gain d'argent.

Ce que `run` **ne** fait **pas** tout seul : les événements de fin de combat (`finish_wild` pour les sauvages, `challenge` pour les dresseurs) et les conséquences de la défaite ([`defeat`](10-world.md#défaite)).

Exemples : `battle_engine_example`, `battle_session_example`, `battle_mechanics_example`.

Suite : [7. Texte et hasard](07-text-and-random.md)
