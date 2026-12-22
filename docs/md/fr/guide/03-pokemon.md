# 3. Pokémon

[Italiano](../../it/guide/03-pokemon.md) · [English](../../en/guide/03-pokemon.md) · [Index](../00-index.md)

Un `Pokemon` est un objet complet : il a des statistiques, des capacités, de l'expérience, un état de santé. C'est la fabrique qui le crée, ensuite tu lui parles directement.

## En bref

| Je veux... | J'utilise |
|---|---|
| créer un Pokémon | `pokemonFactory().create("pikachu", 12)` |
| en décider les détails | `pokemonFactory().create(spec)` |
| le faire évoluer | `evolutions().evolve(player, 0)` |
| augmenter l'amitié | `friendship().change(player, 0, 5)` |
| le soigner | `pokemon.restoreFully()` |

- **Événements qui partent :** `level_up`, `evolution`, `friendship_changed`
- **Tu peux changer :** les effets des niveaux et des évolutions avec les [événements](02-events.md) ; les limites dans `game.json`
- **Tous les détails :** [services](../reference/02-pokemon-trainers.md), [modèle `Pokemon`](../reference/06-models.md)

## En créer un

```cpp
auto& factory = game->pokemonFactory();
pokelib::Pokemon simple = factory.create("charmander", 5);
```

Si tu veux décider des détails (un légendaire, un cadeau, le starter du rival), remplis une `PokemonSpec`. Tout ce que tu n'écris pas est choisi pour toi.

```cpp
pokelib::PokemonSpec spec;
spec.speciesId = "pikachu";
spec.level = 12;
spec.nickname = "Étincelle";
spec.natureId = "jolly";
spec.gender = pokelib::Gender::Female;
spec.shiny = true;
spec.heldItemId = "oran_berry";
spec.moves = std::vector<std::string>{"thunder_shock", "quick_attack"};
pokelib::Pokemon etincelle = game->pokemonFactory().create(spec);
```

Tu peux aussi fixer `ivs` et `abilityId`. Sans `moves`, il connaît les quatre dernières capacités que l'espèce apprend jusqu'à ce niveau.

## Le lire (pour les écrans)

| Tu veux montrer | Appelle |
|---|---|
| nom et espèce | `nickname()`, `species().id` |
| niveau et expérience | `level()`, `experience()`, `experienceForNextLevel()` |
| santé | `hp()`, `maxHp()`, `isFainted()`, `status()` |
| statistiques | `stat(pokelib::Stat::Attack)`, `ivs()`, `evs()` |
| nature | `nature()`, `gender()`, `abilityId()`, `shiny()` |
| capacités | `moves()` (id, PP actuels et maximum) |
| le reste | `heldItemId()`, `friendship()`, `originalTrainerId()` |

Rappelle-toi que ce sont des **id** : le texte, tu l'obtiens de la [localisation](07-text-and-random.md).

## Santé et statut

```cpp
pokemon.takeDamage(10);   // renvoie les dégâts réellement infligés
pokemon.heal(20);
pokemon.setStatus(pokelib::Status::Poison);   // false s'il ne peut pas le recevoir
pokemon.restoreFully();                       // PV, statut et PP
```

- Un Pokémon n'a qu'un seul statut à la fois : brûlure, gel, paralysie, poison, poison grave ou sommeil.
- Certains types sont immunisés (un type Feu ne brûle pas). La liste est dans les données.
- À 0 PV il est K.O. ; `revive(pv)` le ranime.

## Expérience, niveaux et nouvelles capacités

En combat l'expérience arrive toute seule. Dehors, c'est toi qui la donnes :

```cpp
pokelib::LevelUpResult mont = pokemon.gainExperience(5000);
for (const std::string& capacite : mont.learnedMoves) {
    /* annonce : a appris... */
}
```

Si les quatre cases sont pleines, la nouvelle capacité reste **en attente** : demande au joueur ce qu'il veut faire.

```cpp
while (!pokemon.pendingMoves().empty()) {
    const std::string capacite = pokemon.pendingMoves().front();
    if (pokemon.canForgetMove(0))
        pokemon.learnPendingMove(capacite, 0);   // à la place de la première
    else
        pokemon.discardPendingMove(capacite);    // ou y renoncer
}
```

Les capacités CS ne peuvent pas être oubliées : c'est pour cela qu'il y a `canForgetMove`.

**Rappel de capacités :** `relearnableMoves()` liste les capacités que le Pokémon pourrait récupérer. Fais-en un personnage de ton jeu, puis utilise `learnMove` (case libre) ou `replaceMove(case, capacite)`.

## Évolution

Pour les Pokémon de l'équipe, utilise le service `evolutions()` : il fait évoluer, note l'espèce dans le Pokédex et exécute l'événement `evolution`.

```cpp
auto& evolutions = game->evolutions();
if (auto nouvelle = evolutions.pending(player, 0)) {   // peut-il évoluer par niveau ?
    // montre l'animation, laisse annuler
    evolutions.evolve(player, 0);
}
evolutions.evolveTo(player, 0, "raichu");   // l'espèce, c'est toi qui la décides
```

Pour les pierres, utilise l'[objet](05-items.md). Avec le Pokémon en main, tu peux aussi demander les autres déclencheurs : `itemEvolution("fire_stone")` et `friendshipEvolution("night")`. L'évolution par échange est appliquée par le [service d'échanges](04-trainers.md#échanges).

**Attention :** après un combat bien terminé (dresseur, sauvage, capture, fuite), les événements standard font évoluer d'eux-mêmes ceux qui sont prêts. Si tu veux demander confirmation au joueur, remplace `victory`, `wild_victory`, `caught` et `fled` ([comment faire](11-places-and-people.md#les-événements-déjà-prêts)).

## Affection

`friendship()` va de 0 à 255. Elle monte toute seule à chaque niveau gagné, baisse de 1 quand le Pokémon est K.O. et un Pokémon qui vient de naître part d'au moins 120. Ce sont des [événements standard](11-places-and-people.md#les-événements-déjà-prêts) : tu peux les remplacer.

Pour l'augmenter avec tes propres choses (massages, baies, promenades), passe par le service :

```cpp
game->friendship().change(player, 0, 5);
```

## Formes différentes

Une forme régionale ou alternative est simplement une autre espèce avec son fichier. Les formes qui n'apparaissent qu'en combat (sous la pluie, avec une méga-gemme, à peu de PV) sont expliquées [ici](09-your-content.md#formes-en-combat).

Exemples : `pokemon_factory_example`, `collection_example`.

Suite : [4. Dresseurs](04-trainers.md)
