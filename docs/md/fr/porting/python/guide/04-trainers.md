# 4. Dresseurs, PC, Pokédex, échanges et œufs

[Italiano](../../../../it/porting/python/guide/04-trainers.md) · [English](../../../../en/porting/python/guide/04-trainers.md) · [Index](../00-index.md)

Il y a deux types de dresseur : le `Player` (celui qui joue) et le `Npc` (les autres). Tous deux ont **équipe, sac et argent**.

```python
moi = game.trainer_factory.create_player("player", "Rouge")
rival = game.trainer_factory.create_npc("rival_blue")  # depuis data/trainers/
```

Le joueur a deux identifiants. `id` est la clé textuelle que tu choisis (ici `"player"`) : elle sert pour les Pokémon (`owner_id`) et pour la sauvegarde. `trainer_number` est l'**ID dresseur** : 16 chiffres décimaux aléatoires, générés quand le `Player` est créé et écrits dans le fichier de sauvegarde (`trainer_number`), si bien qu'ils ne changent pas à chaque chargement. Une ancienne sauvegarde sans ce champ en reçoit un nouveau ; une valeur qui n'est pas de 16 chiffres fait lever `SaveError`. Les `Npc` n'en ont pas ; les Pokémon se souviennent du nom et du numéro de leur premier dresseur.

D'ordinaire tu ne crées pas le joueur ainsi : tu utilises `game.new_game(...)`, qui lui donne aussi la [dotation initiale](12-game-loop.md#la-nouvelle-partie).

## En bref

| Je veux... | J'utilise |
|---|---|
| donner un Pokémon | `gifts.give(player, pokemon)` |
| le starter | `gifts.choose_starter(player, pokemon)` |
| un dresseur des données | `trainer_factory.create_npc("rival_blue")` |
| échanger | `pokemon_trade.trade(a, 0, b, 0)` |
| utiliser la pension | `breeding.deposit(player, 0)` |

- **Événements qui partent :** `pokemon_received`, `starter_chosen`, `trade_completed`, `egg_hatched`
- **Tu peux changer :** ce qui se passe après, avec les [événements](02-events.md) ; œufs dans `game.json`
- **Tous les détails :** [services](../reference/02-pokemon-trainers.md), [modèles](../reference/06-models.md)

## L'équipe

```python
player.party  # jusqu'à 6 Pokémon
player.swap_party(0, 1)  # change l'ordre
player.party_member(0).heal(10)  # modifie un Pokémon
player.able_count  # combien peuvent combattre
player.heal_all()  # soigne tout le monde
```

## Donner un Pokémon au joueur

Starter, capture, cadeau : l'appel est toujours le même.

```python
destination = player.receive_pokemon(game.pokemon_factory.create("pidgey", 4))
if destination == pokelib.ReceiveDestination.PC:
    ...  # « a été envoyé au PC »
if destination == pokelib.ReceiveDestination.NONE:
    ...  # il n'y a plus de place
```

Il remplit l'équipe, puis le PC, et note l'espèce dans le Pokédex.

Si c'est un moment du jeu (un cadeau, le starter), passe par `gifts` : il fait la même chose et exécute l'événement, ce qui te permet de réagir.

```python
game.gifts.give(player, game.pokemon_factory.create("eevee", 10))
# définit has_starter
game.gifts.choose_starter(player, game.pokemon_factory.create("squirtle", 5))
```

## Le PC

```python
player.deposit_to_pc(1)  # False si ce serait le dernier apte à combattre
player.withdraw_from_pc(0, 0)  # boîte 0, case 0
p = player.pc.at(0, 0)
if p:
    ...  # p->get() est le Pokémon dans cette case
```

Dans le PC il y a aussi les objets (`player.pc_items`). Nombre et taille des boîtes sont dans les données. Si le PC ne doit fonctionner que dans les Centres, utilise le [service Centre](11-places-and-people.md#centre-pokémon-et-pc).

## Le Pokédex

Chaque espèce est non vue, vue ou capturée. Les combats le mettent à jour tout seuls.

```python
player.pokedex.mark_seen("mew")  # par exemple après une cinématique
player.pokedex.caught_count
for entree in player.pokedex.entries():
    ...  # dexNumber, speciesId, status
```

La fiche d'une espèce (taille, poids, talents, sexe, groupes d'œufs, capture et description) se lit dans les données, sans services en plus :

```python
species = game.data.species("bulbasaur")

species.height_dm       # décimètres : 7 = 0,7 m
species.weight_hg       # hectogrammes : 69 = 6,9 kg
species.abilities       # id ; le nom est ability.<id>
species.male_percent    # vide = asexué
species.egg_groups      # id ; le nom est egg_group.<id>
species.catch_rate

game.localization.text("species_description." + species.id)
```

## Argent, badges et pas

```python
player.add_money(500)
if player.spend_money(200):
    ...  # payé
player.add_badge("boulder")
player.has_badge("boulder")
```

## Les dresseurs PNJ

Ils sont écrits dans les données. Un `Npc` te dit aussi comment le présenter :

```python
texte = game.localization
texte.text(rival.name_key)  # le nom
rival.trainer_class  # la classe, pour choisir le sprite
ligne = rival.dialogue_key("intro")
if ligne:
    texte.text(ligne)
```

Pour les placer sur la carte et te faire défier, vois le [chapitre 11](11-places-and-people.md#dresseurs-sur-la-carte).

## Échanges

L'échange a lieu entre deux joueurs (deux parties, ou un PNJ que tu as construit comme `Player`).

```python
ami = game.trainer_factory.create_player("ami", "Vert")
ami.receive_pokemon(game.pokemon_factory.create("kadabra", 20))

echanges = game.pokemon_trade
if echanges.can_trade(player, 0, ami, 0):
    resultat = echanges.trade(player, 0, ami, 0)
    if resultat.first_evolved_into:
        ...  # le Pokémon reçu par player a évolué
```

Le Pokémon se souvient de son premier dresseur : `original_trainer_id` (la clé textuelle), `original_trainer_name` (le nom) et `original_trainer_number` (l'ID dresseur à 16 chiffres, vide pour les `Npc`), et les évolutions par échange se déclenchent ici. Faire passer les données d'une machine à l'autre (réseau, fichier) est ton affaire.

## Pension et œufs

Tu décides où se trouve la pension ; la bibliothèque gère ce qui se passe dedans.

```python
pension = game.breeding
pension.deposit(player, 0)  # laisse le premier Pokémon (deux au maximum)
pension.deposit(player, 0)
pension.step(player, 1)  # fait avancer la pension d'un pas
if pension.has_egg(player):
    pension.collect_egg(player)

for i in pension.step_eggs(player, 1):
    ...  # l'œuf à la place i a éclos
pension.withdraw(player, 0)
```

- Deux Pokémon font des œufs s'ils sont mâle et femelle et ont un groupe d'œufs en commun (`compatible`).
- Le petit est la première évolution de la mère et hérite de certains IV.
- Un œuf (`is_egg`) ne combat pas et ne se soigne pas.
- Probabilités et pas nécessaires se règlent dans `config/game.json`.

Si tu déplaces le joueur avec [`exploration.step`](12-game-loop.md), pension et œufs avancent déjà tout seuls (événement `step_taken`) : **n'**appelle **pas** `step` et `step_eggs`, tu compterais chaque pas deux fois.

Exemples : `trainer_factory_example`, `trade_example`, `breeding_example`.

Suite : [5. Objets](05-items.md)
