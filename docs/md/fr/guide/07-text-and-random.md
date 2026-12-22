# 7. Texte, langues et hasard

[Italiano](../../it/guide/07-text-and-random.md) · [English](../../en/guide/07-text-and-random.md) · [Index](../00-index.md)

## En bref

| Je veux... | J'utilise |
|---|---|
| un texte traduit | `localization().text("move.ember")` |
| changer de langue | `localization().setLanguage("fr")` |
| lancer un dé | `random().nextInt(1, 6)` |

- **Événements qui partent :** aucun
- **Tu peux changer :** textes dans `locales/*.json` ; le seed avec `GameOptions::randomSeed`
- **Tous les détails :** [textes et hasard](../reference/01-context-data.md)

## Des id entrent, du texte sort

Dans le code il n'y a pas de phrases pour le joueur. Les objets te donnent des id (`charmander`, `ember`), et la localisation les traduit.

```cpp
auto& loc = game->localization();
loc.text("species." + pokemon.species().id);
loc.text("move.thunderbolt");
loc.text("message.item.hp_restored", {{"pokemon", "Pikachu"}, {"amount", "20"}});
loc.setLanguage("en");   // tu changes quand tu veux
```

Pour le menu des langues : `loc.languages()` et `loc.languageName("fr")`.

## Les clés

| Quoi | Clé |
|---|---|
| espèce, capacité, objet | `species.<id>`, `move.<id>`, `item.<id>` |
| description de l'espèce, groupe d'œufs | `species_description.<id>`, `egg_group.<id>` |
| talent | `ability.<id>`, `ability_description.<id>` |
| type, nature, statistique, statut, sexe | `type.<id>`, `nature.<id>`, `stat.<id>`, `status.<id>`, `gender.<id>` |
| poches du sac | `category.<id>` |
| cartes, bâtiments, tuiles | `map.name.<id>`, `building.name.<id>`, `building_kind.<type>`, `tile.<id>` |
| moment de la journée, météo, terrain | `time_of_day.<id>`, `weather.<id>`, `terrain.<id>` |
| dresseurs | `trainer.name.<id>`, `trainer_class.<classe>` |
| quêtes | `quest.name.<id>`, `quest.description.<id>`, `quest.objective.<id>.<objectif>` |
| boutiques | `shop.name.<id>` |

Tu peux ajouter **tes propres clés** (menus, dialogues) dans les mêmes fichiers et les lire avec `text`.

Si une clé manque dans la langue choisie, on utilise l'anglais ; si elle manque aussi là, tu vois la clé à l'écran. Pas de crash, et l'erreur saute aux yeux.

## Hasard

Tout le hasard passe par un seul service. Utilise-le aussi pour tes propres choses :

```cpp
auto& hasard = game->random();
hasard.nextInt(1, 6);   // bornes comprises
hasard.chance(25);      // vrai une fois sur quatre
hasard.nextDouble();    // entre 0 et 1
```

Avec le même `randomSeed` et les mêmes choix, la partie se répète à l'identique : précieux pour les tests, les replays et pour reproduire un bug.

Exemples : `localization_example`, `random_example`.

Suite : [8. Sauvegarder](08-saving.md)
