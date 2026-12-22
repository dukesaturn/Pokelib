# 13. L'éditeur de données

[Italiano](../../it/guide/13-data-editor.md) · [English](../../en/guide/13-data-editor.md) · [Index](../00-index.md)

`pokelib_editor` est un outil de bureau en Qt pour modifier les données du jeu sans toucher au JSON. Il se trouve dans `tools/editor/` et ne fait pas partie de la bibliothèque : un jeu ne le lie jamais.

## Compiler et lancer

Il demande Qt 6 (ou Qt 5) Widgets, par exemple `qt6-qtbase-devel` sur Fedora. Sans Qt, CMake le saute et tout le reste se compile comme d'habitude. `-DPOKELIB_BUILD_TOOLS=OFF` exclut tout le dossier `tools`.

```
build/Debug/tools/editor/pokelib_editor data/
```

Passe un dossier de données quelconque : `data/` (la base, sans contenus de jeu), `tests/data/` (le monde d'essai complet, utile pour voir comment est fait un jeu) ou le dossier d'override de ton jeu (`GameOptions::dataOverrideDirectory`). Pour créer ton jeu, pars de `data/` et ajoute cartes, bâtiments, boutiques, dresseurs et quêtes avec les pages de l'éditeur. Sans argument, utilise **File > Open data folder...**.

## Une page par catégorie

La barre latérale regroupe les données comme tu raisonnes sur un jeu. Chaque catégorie a son formulaire, construit pour ce qu'elle contient.

| Groupe | Catégorie | Ce qu'offre la page |
|--------|-----------|---------------------|
| Pokémon | **Pokémon** | Types, talents et talents cachés en menus déroulants, six statistiques de base, courbe de croissance, EV cédés, tableau des capacités apprises (niveau + capacité), évolutions (niveau ou objet) et où il vit (carte, terrain, niveaux, poids, moment de la journée) |
| | **Moves** | Type, catégorie, puissance, précision, PP, priorité, cible et une liste d'effets où chaque type ne montre que ses propres champs |
| | **Abilities** | Les effets (bonus à peu de PV, statut au contact, immunité à un type, immunité à un statut) avec leurs champs |
| | **Items** | Catégorie, prix, pile, effets à l'utilisation et ce qu'il fait quand il est tenu |
| Personnages | **Trainers** | Classe, sexe, IA, récompense, une équipe de fiches (espèce, niveau, nature, talent, objet tenu, capacités, IV), le sac et les répliques |
| Monde | **Quests** | Conditions, objectifs et récompenses |
| | **Shops** | Un tableau de marchandises : objet et prix facultatif |
| | **Buildings** | Type, boutique, services, intérieur ; une grille **Footprint and door** et une fiche **Interior** avec la carte intérieure en grille de tuiles |
| | **Maps** | L'éditeur à grille (voir plus bas) |
| Règles et réglages | **World** | Position initiale, types de tuile, moments de la journée, drapeaux d'histoire, types de bâtiment, pourcentage de vente |
| | **Game limits**, **Battle rules**, **Natures**, **Growth rates** | Les chiffres du jeu, chacun avec étiquette et intervalle valide |
| | **Types** | Le tableau des efficacités en matrice colorée : clique une cellule pour faire tourner x1, x2, x1/2, 0 |
| Textes | **Texts and languages** | Chaque texte côte à côte dans toutes les langues, avec filtre et interrupteur « seulement manquants » |
| Avancé | **Raw JSON files** | Un éditeur en arbre pour n'importe quel fichier, pour ce que les formulaires ne couvrent pas |

Tout ce qui renvoie à autre chose est un **menu déroulant** rempli à partir de tes données : la liste des capacités montre tes capacités, celle des cartes tes cartes, les drapeaux viennent des réglages du monde. Une nouvelle capacité apparaît dans chaque menu dès que tu la sauvegardes.

## Nouveau, dupliquer, supprimer

Chaque liste a **New Pokémon** (ou move, item, trainer...), **Duplicate** et **Delete**.

- **New** demande un id, crée le fichier avec des valeurs initiales valides et met l'id comme nom provisoire dans chaque langue, si bien que les textes existent tout de suite. Ensuite tu remplis les détails et tu appuies sur **Save**.
- **Duplicate** copie l'entité et ses textes avec un nouvel id.
- **Delete** supprime le fichier et ses textes. La confirmation liste les autres fichiers qui en citent l'id. Ils ne sont pas touchés ; **Tools > Validate data** (`F5`) les liste.

L'id d'une entité existante est fixe : pour la renommer, duplique et supprime.

## Les noms à côté des données

Chaque formulaire se termine par **Names and texts** : un champ par langue pour le nom, la description du talent, les répliques du dresseur et ainsi de suite. Ils se sauvegardent dans `locales/*.json` avec l'entité, donc tu ne modifies jamais à la main un fichier de langue.

## Cartes et bâtiments

L'éditeur de cartes est une grille avec une cellule par tuile.

- **Tuile** : choisis-en une dans la palette (colorée par type) et clique ou fais glisser pour peindre.
- **Bâtiments, dresseurs, sorties** : fais glisser un id de la palette sur la grille. Le bâtiment est dessiné à sa taille réelle avec la porte assombrie. Les positions hors carte ou superposées à un autre bâtiment ou repère sont refusées.
- **Déplace** un élément posé en le faisant glisser. **Edit selected...** ouvre un formulaire avec menus pour carte, dresseur, bâtiment et drapeaux. **Add event marker...** pose un id d'événement ; les événements s'écrivent dans ton jeu.
- **Map size...** redimensionne la grille. **New map** crée une carte avec une grille praticable.

Un bâtiment n'a pas de carte propre dans le monde ; la fiche **Footprint and door** règle sa taille en tuiles et où se trouve la porte (clique une cellule). Avec l'outil **Paint the facade**, tu fais glisser les tuiles sur l'emprise pour dessiner comment est le bâtiment vu de l'extérieur (`facade` dans son fichier) ; **Clear facade** l'enlève. La façade est aussi dessinée sur la grille de la carte. La fiche **Interior** est la carte intérieure en grille que tu peins avec les tuiles, exactement comme n'importe quelle autre carte. **Create interior map** crée `maps/<bâtiment>_inside.json` et le relie.

## Sauvegarder et valider

**Edit > Undo** (`Ctrl+Z`) et **Redo** (`Ctrl+Shift+Z`) parcourent les modifications de l'entité ouverte (champs du formulaire, grille de la carte, emprise et façade), jusqu'à 200 pas, tant que tu n'ouvres pas une autre entité. Les textes écrits dans les champs des noms restent tels quels quand tu annules. Dans un champ de texte, pendant que tu écris, c'est son propre annuler qui reste actif.

**Save** écrit l'entité et ses textes. La barre latérale marque d'un `*` les pages avec des modifications non sauvegardées, et changer d'entité ou fermer demande d'abord de les écarter. **Tools > Validate data** (`F5`) sauvegarde et charge tout le dossier avec le chargeur de la bibliothèque, donc signale les mêmes erreurs, en indiquant le fichier. Les fichiers gardent l'ordre des clés, donc sauvegarder ce que tu n'as pas changé le laisse identique. On enregistre avec `Ctrl+S` (`Ctrl+Shift+S` enregistre toutes les pages).
