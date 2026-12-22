# 3. Combat

[← Référence](00-index.md)

Chapitre du guide : [Combats](../guide/06-battles.md). Les objets `Battle` et `BattleAction` sont dans les [modèles](06-models.md#combat).

**Dans cette page**

| Entrée | À quoi elle sert |
|---|---|
| [BattleEngine : `battle_engine`](#battleengine--battle_engine) | Exécute un combat entier |
| [StatusRegistry : `status_effects`](#statusregistry--status_effects) | Enregistre les statuts |
| [StatusEffect](#statuseffect) | Le comportement d'un statut |
| [BattleController](#battlecontroller) | Les choix du joueur en combat (tu l'écris) |
| [BattleObserver](#battleobserver) | Reçoit ce qui se passe en combat (tu l'écris) |
| [BattleAI](#battleai) | Les choix de l'adversaire |
| [BattleAIRegistry : `battle_ais`](#battleairegistry--battle_ais) | Enregistre les IA |
| [BattleSessionService : `battle_sessions`](#battlesessionservice--battle_sessions) | Combats dans une boucle à images |

## BattleEngine : `battle_engine`

`run(setup, controller, observer)` exécute tout le combat et renvoie l'issue : `Won`, `Lost`, `Caught`, `Escaped`. L'observer peut être omis.

### Méthodes

| `BattleSetup` | Fait |
|---|---|
| `against_wild(player, pokemon)` | combat sauvage, même avec un vecteur |
| `against_trainer(player, npc)` | combat avec un dresseur |
| `.with_active_per_side(n)` | doubles, triples... |
| `.with_weather(id)`, `.with_terrain(id)` | météo ou terrain initial |

### Exemple

```python
automatic = game.battle_ais.create_controller("smart")
setup = pokelib.BattleSetup.against_wild(
    player,
    game.pokemon_factory.create("zubat", 10),
    active_per_side=1,
    weather="rain",
)

outcome = game.battle_engine.run(setup, automatic)
```

`run` n'exécute pas les événements de fin de combat. Après un combat sauvage, appelle `exploration.finish_wild`. Après une défaite, appelle `defeat.resolve`. Pour les dresseurs sur la carte, utilise `trainer_encounters.challenge`, qui s'occupe aussi de la victoire.

### Ce que tu peux en faire

Arènes, combats d'essai, simulations IA contre IA, combats doubles sous la pluie.

### Remplacer

Le moteur non. Tu le changes avec `config/battle.json` (chiffres, météo, terrains), avec capacités, talents et objets en JSON, et avec les IA.

### Utilisé par la bibliothèque dans

Dresseurs sur la carte et sessions de combat.

## StatusRegistry : `status_effects`

Il tient le comportement de chaque statut. Les six classes standard sont déjà enregistrées. L'explication, les tableaux et les exemples sont dans [Combats : les statuts](../guide/06-battles.md#les-statuts).

### Méthodes

| Méthode | Fait |
|---|---|
| `add(effet)` | enregistre un comportement ; `ValueError` si l'id est déjà enregistré ou n'est pas déclaré |
| `replace(effet)` | enregistre ou remplace |
| `has(id)` | y a-t-il un comportement pour cet id ? |
| `effect(statut)` | le comportement d'un statut (un qui ne fait rien s'il manque) |
| `missing()` | les statuts déclarés sans comportement |

### Remplacer

`replace`. Les nouveaux statuts se déclarent dans `custom_statuses` de `battle.json`.

### Utilisé par la bibliothèque dans

Le moteur de combat, le calcul des dégâts, les objets qui soignent et la sauvegarde (pour reconnaître les id).

## StatusEffect

Le comportement d'**un** statut. **Tu l'écris** si tu veux un statut nouveau ou différent, puis tu l'enregistres dans `status_effects`.

Seul `id` est obligatoire : chaque autre méthode a un comportement par défaut qui ne change rien.

### Méthodes

| Méthode | Décide |
|---|---|
| `id` | à quel statut il se rapporte |
| `initial_counter` | le compteur initial (par exemple les tours de sommeil) |
| `phase` | s'il agit avant ou après l'apeurement |
| `before_action` | si le Pokémon agit, et s'il guérit |
| `residual_damage` | les dégâts de fin de tour |
| `modify_speed`, `physical_attack_multiplier` | les modificateurs des statistiques |
| `catch_bonus` | combien il aide la capture |
| `cured_by(soin)` | si un certain soin l'enlève |

Les exemples complets sont dans [Combats : les statuts](../guide/06-battles.md#les-statuts).

## BattleController

Il décide ce que fait le joueur. **Tu l'écris.**

### Méthodes

| Méthode | Quand |
|---|---|
| `choose_action(battle)` | à chaque tour, une fois par place active (`battle.acting_slot`) |
| `choose_switch(battle)` | quand tu dois envoyer un autre Pokémon |

Si l'action n'est pas valide, elle est redemandée. Après 8 tentatives fausses de suite, le moteur lève une erreur.

### Ce que tu peux en faire

Menus, commandes par réseau, replay, joueur automatique dans les tests.

### Remplacer

C'est fait pour ça. `create_ai_controller(ia)` transforme une IA en controller.

## BattleObserver

`on_event(event)` reçoit tout ce qui se passe. **Tu l'écris.**

### Exemple

```python
class Sounds(pokelib.BattleObserver):
    def on_event(self, event):
        if event.key == "critical":
            print("BAM")
```

### Ce que tu peux en faire

Texte, animations, sons, journal, statistiques. La liste des clés est dans [événements de combat](07-events.md#événements-de-combat).

## BattleAI

Elle décide pour l'adversaire.

### Méthodes

| Méthode | Fait |
|---|---|
| `choose_action(battle, cote, place)` | la capacité |
| `choose_switch(battle, cote)` | le remplaçant |

`random`, `greedy` et `smart` sont incluses.

## BattleAIRegistry : `battle_ais`

### Méthodes

| Méthode | Fait |
|---|---|
| `add(id, fabrique)` | enregistre, et **remplace** si l'id existe |
| `has(id)`, `ids` | pour savoir ce qu'il y a |
| `create(id)` | une nouvelle IA |

### Remplacer

**Remplacer une IA :** écris la classe et enregistre-la. Un dresseur l'utilise avec `"ai": "first_move"` dans son JSON. Si tu enregistres `"smart"`, tu changes l'IA de tous ceux qui l'utilisent.

```python
class FirstMoveAi(pokelib.BattleAI):
    def choose_action(self, battle, side, slot):
        moves = battle.active(side, slot).moves

        for index, move in enumerate(moves):
            if move.pp > 0:
                return pokelib.BattleAction.fight(index)

        return pokelib.BattleAction.fight(0)

    def choose_switch(self, battle, side):
        return battle.first_able_index(side)
```

```python
game.battle_ais.add("first_move", FirstMoveAi)
```

Enregistre-la tout de suite après `create_game_context()`.

## BattleSessionService : `battle_sessions`

Il sert quand ton jeu a une boucle à images et ne peut pas rester figé dans `run`.

### Méthodes

| Méthode | Fait |
|---|---|
| `wild(player, pokemon)` | combat sauvage, avec événements de fin de combat |
| `trainer(player, id)` | dresseur sur la carte, avec `victory` |
| `start(player, adversaires, fight)` | un combat que tu construis toi-même |
| `menu(battle, place, force)` | les choix licites, utile aussi dans ton controller |

La `BattleSession` a deux méthodes : `poll()` et `answer(action)`. `poll` renvoie `BattleStep` (une phrase et un changement à animer), `BattlePrompt` (c'est à toi) ou `BattleFinished`.

### Exemple

```python
session = game.battle_sessions.wild(player, [game.pokemon_factory.create("pidgey", 4)])
over = False

while not over:
    update = session.poll()

    if update is None:
        continue

    if isinstance(update, pokelib.BattleStep):
        print(update.message)

    if isinstance(update, pokelib.BattlePrompt):
        session.answer(pokelib.BattleAction.run())

    over = isinstance(update, pokelib.BattleFinished)
```

Le combat tourne sur un autre thread. Tes événements exécutés pendant le combat tournent aussi là. Tant que la session est ouverte, ne modifie pas le joueur depuis ton thread, sauf pour répondre. Détruire la session interrompt le combat.

### Remplacer

Avec `start` tu passes ta propre fonction de combat, par exemple pour ajouter la météo :

```python
foes = [game.pokemon_factory.create("geodude", 12)]


def fight(controller, observer):
    setup = pokelib.BattleSetup.against_wild(player, foes, weather="rain")

    return game.battle_engine.run(setup, controller, observer)


rainy = game.battle_sessions.start(player, foes, fight)
```

### Utilisé par la bibliothèque dans

Aucun. Une enveloppe suffit.
