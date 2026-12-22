# 3. Pokémon

[Italiano](../../../../it/porting/python/guide/03-pokemon.md) · [English](../../../../en/porting/python/guide/03-pokemon.md) · [Index](../00-index.md)

Un `Pokemon` est un objet complet : il a des statistiques, des capacités, de l'expérience, un état de santé. C'est la fabrique qui le crée, ensuite tu lui parles directement.

## En bref

| Je veux... | J'utilise |
|---|---|
| créer un Pokémon | `pokemon_factory.create("pikachu", 12)` |
| en décider les détails | `pokemon_factory.create(spec)` |
| le faire évoluer | `evolutions.evolve(player, 0)` |
| augmenter l'amitié | `friendship.change(player, 0, 5)` |
| le soigner | `pokemon.restore_fully()` |

- **Événements qui partent :** `level_up`, `evolution`, `friendship_changed`
- **Tu peux changer :** les effets des niveaux et des évolutions avec les [événements](02-events.md) ; les limites dans `game.json`
- **Tous les détails :** [services](../reference/02-pokemon-trainers.md), [modèle `Pokemon`](../reference/06-models.md)

## En créer un

```python
factory = game.pokemon_factory
simple = factory.create("charmander", 5)
```

Si tu veux décider des détails (un légendaire, un cadeau, le starter du rival), remplis une `PokemonSpec`. Tout ce que tu n'écris pas est choisi pour toi.

```python
spec = pokelib.PokemonSpec()
spec.species_id = "pikachu"
spec.level = 12
spec.nickname = "Étincelle"
spec.nature_id = "jolly"
spec.gender = pokelib.Gender.FEMALE
spec.shiny = True
spec.held_item_id = "oran_berry"
spec.moves = ["thunder_shock", "quick_attack"]
etincelle = game.pokemon_factory.create(spec)
```

Tu peux aussi fixer `ivs` et `ability_id`. Sans `moves`, il connaît les quatre dernières capacités que l'espèce apprend jusqu'à ce niveau.

## Le lire (pour les écrans)

| Tu veux montrer | Appelle |
|---|---|
| nom et espèce | `nickname`, `species.id` |
| niveau et expérience | `level`, `experience`, `experience_for_next_level` |
| santé | `hp`, `max_hp`, `is_fainted`, `status` |
| statistiques | `stat(pokelib.Stat.ATTACK)`, `ivs`, `evs` |
| nature | `nature`, `gender`, `ability_id`, `shiny` |
| capacités | `moves` (id, PP actuels et maximum) |
| le reste | `held_item_id`, `friendship`, `original_trainer_id` |

Rappelle-toi que ce sont des **id** : le texte, tu l'obtiens de la [localisation](07-text-and-random.md).

## Santé et statut

```python
pokemon.take_damage(10)  # renvoie les dégâts réellement infligés
pokemon.heal(20)
pokemon.set_status(pokelib.Status.POISON)  # False s'il ne peut pas le recevoir
pokemon.restore_fully()  # PV, statut et PP
```

- Un Pokémon n'a qu'un seul statut à la fois : brûlure, gel, paralysie, poison, poison grave ou sommeil.
- Certains types sont immunisés (un type Feu ne brûle pas). La liste est dans les données.
- À 0 PV il est K.O. ; `revive(pv)` le ranime.

## Expérience, niveaux et nouvelles capacités

En combat l'expérience arrive toute seule. Dehors, c'est toi qui la donnes :

```python
mont = pokemon.gain_experience(5000)
for capacite in mont.learned_moves:
    ...  # annonce : a appris...
```

Si les quatre cases sont pleines, la nouvelle capacité reste **en attente** : demande au joueur ce qu'il veut faire.

```python
while pokemon.pending_moves:
    capacite = pokemon.pending_moves[0]
    if pokemon.can_forget_move(0):
        pokemon.learn_pending_move(capacite, 0)  # à la place de la première
    else:
        pokemon.discard_pending_move(capacite)  # ou y renoncer
```

Les capacités CS ne peuvent pas être oubliées : c'est pour cela qu'il y a `can_forget_move`.

**Rappel de capacités :** `relearnable_moves()` liste les capacités que le Pokémon pourrait récupérer. Fais-en un personnage de ton jeu, puis utilise `learn_move` (case libre) ou `replace_move(case, capacite)`.

## Évolution

Pour les Pokémon de l'équipe, utilise le service `evolutions` : il fait évoluer, note l'espèce dans le Pokédex et exécute l'événement `evolution`.

```python
evolutions = game.evolutions
nouvelle = evolutions.pending(player, 0)  # peut-il évoluer par niveau ?
if nouvelle:
    # montre l'animation, laisse annuler
    evolutions.evolve(player, 0)
evolutions.evolve_to(player, 0, "raichu")  # l'espèce, c'est toi qui la décides
```

Pour les pierres, utilise l'[objet](05-items.md). Avec le Pokémon en main, tu peux aussi demander les autres déclencheurs : `item_evolution("fire_stone")` et `friendship_evolution("night")`. L'évolution par échange est appliquée par le [service d'échanges](04-trainers.md#échanges).

**Attention :** après un combat bien terminé (dresseur, sauvage, capture, fuite), les événements standard font évoluer d'eux-mêmes ceux qui sont prêts. Si tu veux demander confirmation au joueur, remplace `victory`, `wild_victory`, `caught` et `fled` ([comment faire](11-places-and-people.md#les-événements-déjà-prêts)).

## Affection

`friendship` va de 0 à 255. Elle monte toute seule à chaque niveau gagné, baisse de 1 quand le Pokémon est K.O. et un Pokémon qui vient de naître part d'au moins 120. Ce sont des [événements standard](11-places-and-people.md#les-événements-déjà-prêts) : tu peux les remplacer.

Pour l'augmenter avec tes propres choses (massages, baies, promenades), passe par le service :

```python
game.friendship.change(player, 0, 5)
```

## Formes différentes

Une forme régionale ou alternative est simplement une autre espèce avec son fichier. Les formes qui n'apparaissent qu'en combat (sous la pluie, avec une méga-gemme, à peu de PV) sont expliquées [ici](09-your-content.md#formes-en-combat).

Exemples : `pokemon_factory_example`, `collection_example`.

Suite : [4. Dresseurs](04-trainers.md)
