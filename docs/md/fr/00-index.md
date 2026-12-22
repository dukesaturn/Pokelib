# Documentation de Pokélib

[Italiano](../it/00-index.md) · [English](../en/00-index.md)

Pokélib est le moteur de règles d'un jeu Pokémon. Il sait comment se calculent les dégâts, quand un Pokémon évolue, ce qui se passe si tu marches dans les hautes herbes ou si tu perds un combat. **Il ne dessine rien et ne lit pas le clavier** : cela, c'est ton jeu.

Le pacte est toujours le même :

```mermaid
flowchart LR
    giocatore["Le joueur appuie sur une touche"] --> gioco["Ton jeu"]
    gioco -- "demande" --> lib["Pokélib"]
    lib -- "répond avec des données" --> gioco
    gioco --> schermo["Dessins, sons, menus"]
```

## Le guide

Les chapitres suivent l'ordre dans lequel un jeu prend forme. Tu peux les lire à la suite ou sauter directement à celui dont tu as besoin.

| # | Chapitre | Lis-le quand tu veux... |
|---|---|---|
| 0 | [Comment raisonne la bibliothèque](guide/00-concepts.md) | comprendre contexte, données, modèles, services, événements et `GameState` |
| 1 | [Premiers pas](guide/01-first-steps.md) | brancher la bibliothèque et comprendre comment on l'utilise |
| 2 | [Événements : les règles du jeu](guide/02-events.md) | changer ce qui se passe, sans toucher à la bibliothèque |
| 3 | [Pokémon](guide/03-pokemon.md) | créer des Pokémon, les faire grandir et évoluer |
| 4 | [Dresseurs, PC, Pokédex, échanges et œufs](guide/04-trainers.md) | donner des Pokémon à quelqu'un |
| 5 | [Objets et sac](guide/05-items.md) | potions, balls, CT, objets tenus |
| 6 | [Combats](guide/06-battles.md) | faire combattre |
| 7 | [Texte, langues et hasard](guide/07-text-and-random.md) | écrire à l'écran dans la bonne langue |
| 8 | [Sauvegarder et charger](guide/08-saving.md) | ne pas perdre la progression |
| 9 | [Tes contenus](guide/09-your-content.md) | inventer espèces, capacités, cartes et tout le reste |
| 10 | [Le monde](guide/10-world.md) | marcher, entrer dans les maisons, trouver des Pokémon sauvages |
| 11 | [Personnages, lieux et histoire](guide/11-places-and-people.md) | boutiques, Centres, dresseurs, quêtes, scènes |
| 12 | [La boucle de jeu](guide/12-game-loop.md) | tout assembler |
| 13 | [L'éditeur de données](guide/13-data-editor.md) | créer des contenus sans écrire de JSON |

Chaque chapitre commence par **En bref** : les appels dont tu as besoin, les événements qui partent et ce que tu peux changer. Si tu es pressé, lis le 0, le 2 et le 12.

## Référence

La [référence](reference/00-index.md) liste services, modèles et événements : ce qu'ils font, ce que tu peux en faire et ce que tu peux remplacer.

## « Je veux... »

| Je veux... | Va à |
|---|---|
| réagir quand quelque chose se produit | [événements](guide/02-events.md) |
| comprendre pourquoi un événement ne part pas | [liste](guide/02-events.md#pourquoi-mon-événement-ne-part-pas-) |
| faire choisir le starter | [événements](guide/11-places-and-people.md#événements) |
| un champion d'arène qui donne un badge | [dresseurs sur la carte](guide/11-places-and-people.md#dresseurs-sur-la-carte) |
| une route bloquée tant que quelque chose ne se produit pas | [drapeaux d'histoire](guide/11-places-and-people.md#drapeaux-dhistoire) |
| combats en double | [plusieurs Pokémon par côté](guide/06-battles.md#combats-en-double-et-au-delà) |
| combats dans un jeu à images | [sessions de combat](guide/06-battles.md#combats-dans-un-jeu-à-images) |
| une équipe de départ différente | [nouvelle partie](guide/12-game-loop.md#la-nouvelle-partie) |
| changer ce qui se passe quand on perd | [événements](guide/02-events.md#ton-premier-événement) |
| une IA bien à moi | [IA](guide/06-battles.md#ladversaire--lia) |

## Autres sujets

- Utiliser Pokélib depuis Python : [panorama](porting/python/01-python.md), [guide et référence](porting/python/00-index.md), API ([services](porting/python/03-python-api-services.md), [modèles](porting/python/04-python-api-model.md), [données et enums](porting/python/05-python-api-data.md)), [exemples et tests](porting/python/06-python-examples.md)
- Pour qui modifie la bibliothèque elle-même : [architecture](01-architecture.md), [core](core/00-index.md)
