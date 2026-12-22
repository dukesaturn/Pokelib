# 4. Dresseurs, PC, Pokédex, échanges et œufs

[Italiano](../../it/guide/04-trainers.md) · [English](../../en/guide/04-trainers.md) · [Index](../00-index.md)

Il y a deux types de dresseur : le `Player` (celui qui joue) et le `Npc` (les autres). Tous deux ont **équipe, sac et argent**.

```cpp
pokelib::Player moi = game->trainerFactory().createPlayer("player", "Rouge");
pokelib::Npc rival = game->trainerFactory().createNpc("rival_blue");   // depuis data/trainers/
```

Le joueur a deux identifiants. `id()` est la clé textuelle que tu choisis (ici `"player"`) : elle sert pour les Pokémon (`ownerId`) et pour la sauvegarde. `trainerNumber()` est l'**ID dresseur** : 16 chiffres décimaux aléatoires, générés quand le `Player` est créé et écrits dans le fichier de sauvegarde (`trainerNumber`), si bien qu'ils ne changent pas à chaque chargement. Une ancienne sauvegarde sans ce champ en reçoit un nouveau ; une valeur qui n'est pas de 16 chiffres fait lever `SaveError`. Les `Npc` n'en ont pas ; les Pokémon se souviennent du nom et du numéro de leur premier dresseur.

D'ordinaire tu ne crées pas le joueur ainsi : tu utilises `game->newGame(...)`, qui lui donne aussi la [dotation initiale](12-game-loop.md#la-nouvelle-partie).

## En bref

| Je veux... | J'utilise |
|---|---|
| donner un Pokémon | `gifts().give(player, pokemon)` |
| le starter | `gifts().chooseStarter(player, pokemon)` |
| un dresseur des données | `trainerFactory().createNpc("rival_blue")` |
| échanger | `pokemonTrade().trade(a, 0, b, 0)` |
| utiliser la pension | `breeding().deposit(player, 0)` |

- **Événements qui partent :** `pokemon_received`, `starter_chosen`, `trade_completed`, `egg_hatched`
- **Tu peux changer :** ce qui se passe après, avec les [événements](02-events.md) ; œufs dans `game.json`
- **Tous les détails :** [services](../reference/02-pokemon-trainers.md), [modèles](../reference/06-models.md)

## L'équipe

```cpp
player.party();                   // jusqu'à 6 Pokémon
player.swapParty(0, 1);           // change l'ordre
player.partyMember(0).heal(10);   // modifie un Pokémon
player.ableCount();               // combien peuvent combattre
player.healAll();                 // soigne tout le monde
```

## Donner un Pokémon au joueur

Starter, capture, cadeau : l'appel est toujours le même.

```cpp
const auto destination = player.receivePokemon(game->pokemonFactory().create("pidgey", 4));
if (destination == pokelib::ReceiveDestination::Pc) {
    /* « a été envoyé au PC » */
}
if (destination == pokelib::ReceiveDestination::None) {
    /* il n'y a plus de place */
}
```

Il remplit l'équipe, puis le PC, et note l'espèce dans le Pokédex.

Si c'est un moment du jeu (un cadeau, le starter), passe par `gifts()` : il fait la même chose et exécute l'événement, ce qui te permet de réagir.

```cpp
game->gifts().give(player, game->pokemonFactory().create("eevee", 10));
// définit has_starter
game->gifts().chooseStarter(player, game->pokemonFactory().create("squirtle", 5));
```

## Le PC

```cpp
player.depositToPc(1);               // false si ce serait le dernier apte à combattre
player.withdrawFromPc(0, 0);         // boîte 0, case 0
if (auto p = player.pc().at(0, 0)) {
    /* p->get() est le Pokémon dans cette case */
}
```

Dans le PC il y a aussi les objets (`player.pcItems()`). Nombre et taille des boîtes sont dans les données. Si le PC ne doit fonctionner que dans les Centres, utilise le [service Centre](11-places-and-people.md#centre-pokémon-et-pc).

## Le Pokédex

Chaque espèce est non vue, vue ou capturée. Les combats le mettent à jour tout seuls.

```cpp
player.pokedex().markSeen("mew");   // par exemple après une cinématique
player.pokedex().caughtCount();
for (const auto& entree : player.pokedex().entries()) {
    /* dexNumber, speciesId, status */
}
```

La fiche d'une espèce (taille, poids, talents, sexe, groupes d'œufs, capture et description) se lit dans les données, sans services en plus :

```cpp
const auto& espece = context.data().species("bulbasaur");
espece.heightDm;      // décimètres : 7 = 0,7 m
espece.weightHg;      // hectogrammes : 69 = 6,9 kg
espece.abilities;     // id ; le nom est ability.<id>
espece.malePercent;   // vide = asexué
espece.eggGroups;     // id ; le nom est egg_group.<id>
espece.catchRate;
context.localization().text("species_description." + espece.id);
```

## Argent, badges et pas

```cpp
player.addMoney(500);
if (player.spendMoney(200)) {
    /* payé */
}
player.addBadge("boulder");
player.hasBadge("boulder");
```

## Les dresseurs PNJ

Ils sont écrits dans les données. Un `Npc` te dit aussi comment le présenter :

```cpp
auto& texte = game->localization();
texte.text(rival.nameKey());   // le nom
rival.trainerClass();          // la classe, pour choisir le sprite
if (auto ligne = rival.dialogueKey("intro"))
    texte.text(*ligne);
```

Pour les placer sur la carte et te faire défier, vois le [chapitre 11](11-places-and-people.md#dresseurs-sur-la-carte).

## Échanges

L'échange a lieu entre deux joueurs (deux parties, ou un PNJ que tu as construit comme `Player`).

```cpp
pokelib::Player ami = game->trainerFactory().createPlayer("ami", "Vert");
ami.receivePokemon(game->pokemonFactory().create("kadabra", 20));

auto& echanges = game->pokemonTrade();
if (echanges.canTrade(player, 0, ami, 0)) {
    const auto resultat = echanges.trade(player, 0, ami, 0);
    if (resultat.firstEvolvedInto) {
        /* le Pokémon reçu par player a évolué */
    }
}
```

Le Pokémon se souvient de son premier dresseur : `originalTrainerId()` (la clé textuelle), `originalTrainerName()` (le nom) et `originalTrainerNumber()` (l'ID dresseur à 16 chiffres, vide pour les `Npc`), et les évolutions par échange se déclenchent ici. Faire passer les données d'une machine à l'autre (réseau, fichier) est ton affaire.

## Pension et œufs

Tu décides où se trouve la pension ; la bibliothèque gère ce qui se passe dedans.

```cpp
auto& pension = game->breeding();
pension.deposit(player, 0);   // laisse le premier Pokémon (deux au maximum)
pension.deposit(player, 0);
pension.step(player, 1);   // fait avancer la pension d'un pas
if (pension.hasEgg(player))
    pension.collectEgg(player);

for (std::size_t i : pension.stepEggs(player, 1)) {
    /* l'œuf à la place i a éclos */
}
pension.withdraw(player, 0);
```

- Deux Pokémon font des œufs s'ils sont mâle et femelle et ont un groupe d'œufs en commun (`compatible`).
- Le petit est la première évolution de la mère et hérite de certains IV.
- Un œuf (`isEgg()`) ne combat pas et ne se soigne pas.
- Probabilités et pas nécessaires se règlent dans `config/game.json`.

Si tu déplaces le joueur avec [`exploration().step`](12-game-loop.md), pension et œufs avancent déjà tout seuls (événement `step_taken`) : **n'**appelle **pas** `step` et `stepEggs`, tu compterais chaque pas deux fois.

Exemples : `trainer_factory_example`, `trade_example`, `breeding_example`.

Suite : [5. Objets](05-items.md)
