# 2. Événements : les règles du jeu

[Italiano](../../it/guide/02-events.md) · [English](../../en/guide/02-events.md) · [Index](../00-index.md) · [Référence des événements](../reference/07-events.md)

Un événement est une petite classe qui dit **ce qui se passe à un certain moment** : quand tu gagnes, quand tu achètes, quand tu entres dans une carte. La bibliothèque en enregistre 46 déjà prêts. Tu peux les remplacer, les étendre ou leur en ajouter à côté.

C'est la façon principale de faire ton jeu à toi sans toucher à la bibliothèque.

## Comment ça marche

```mermaid
flowchart LR
    tu["Ton jeu : shops().buy"] --> servizio["Le service vérifie que c'est possible"]
    servizio --> evento["Événement shop_bought"]
    evento --> effetto["Argent et objets bougent"]
```

Le service vérifie. L'événement agit. Si tu changes l'événement, tu changes la règle.

## Ton premier événement

Trois étapes : écris la classe, enregistre-la au démarrage, laisse-la partir.

```cpp
#include "pokelib/events/StandardEvents.hpp"

class DefaiteDouce final : public pokelib::IGameEvent {
public:
    std::string id() const override {
        return pokelib::DefeatEvent::kId;
    }

    void run(pokelib::EventContext& c) override {
        c.player.healAll();
    }
};
```

```cpp
game->events().replace(std::make_unique<DefaiteDouce>());
```

Désormais perdre ne coûte pas d'argent et ne te déplace pas.

| Méthode | Quand l'utiliser |
|---|---|
| `replace` | pour un id qui existe déjà (tous les standard) |
| `add` | pour un nouvel id, à toi. Erreur s'il existe déjà |
| `run(player, id, sujet)` | pour le déclencher à la main. Erreur si l'id n'existe pas |

Enregistre tes événements **juste après `createGameContext`**, avant `newGame` et avant de charger une partie.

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

```cpp
class MusiqueDeCarte final : public pokelib::IGameEvent {
public:
    std::string id() const override {
        return pokelib::MapEnterEvent::kId;
    }

    void run(pokelib::EventContext& c) override {
        base_.run(c);
        std::cout << "musique de " << c.subject << '\n';
    }

private:
    pokelib::MapEnterEvent base_;
};
```

```cpp
game->events().replace(std::make_unique<MusiqueDeCarte>());
```

Chaque id a **un seul événement**. Si tu veux deux réactions, mets-les dans la même classe.

## Donner à ton événement ce dont il a besoin

Ton événement est un objet à toi : passe-lui dans le constructeur ton système audio, les menus, ce que tu veux.

```cpp
struct Sons {
    void joue(const std::string& nom) {
        std::cout << "son " << nom << '\n';
    }
};

class FanfareBadge final : public pokelib::IGameEvent {
public:
    explicit FanfareBadge(Sons& sons) : sons_(sons) {}

    std::string id() const override {
        return pokelib::BadgeEarnedEvent::kId;
    }

    void run(pokelib::EventContext& c) override {
        base_.run(c);
        sons_.joue("badge_" + c.subject);
    }

private:
    Sons& sons_;
    pokelib::BadgeEarnedEvent base_;
};
```

```cpp
Sons sons;
game->events().replace(std::make_unique<FanfareBadge>(sons));
```

`sons` doit vivre aussi longtemps que `game`.

## Quels moments existent

L'id `shop_bought` correspond à la classe `pokelib::ShopBoughtEvent`, avec la constante `kId`. Cela vaut pour tous.

### Ceux qui contiennent une règle

Si tu les remplaces, **cette chose, c'est à toi de la faire**.

| Id | Part quand | Règle de série |
|---|---|---|
| `new_game` | `newGame` | dotation de `newgame.json` |
| `defeat` | `defeat().resolve` | retire de l'argent, soigne, te ramène en arrière |
| `victory` | tu bats un dresseur | évolutions, drapeaux, badge |
| `wild_victory`, `caught`, `fled` | un combat sauvage se termine | évolutions |
| `level_up` | un niveau est gagné | amitié en plus |
| `pokemon_fainted` | l'un des tiens est K.O. | amitié -1 |
| `evolution` | une évolution | Pokédex |
| `step_taken` | un pas | pension et œufs |
| `egg_hatched` | un œuf éclôt | Pokédex, amitié 120 |
| `shop_bought`, `shop_sold` | `shops().buy`, `sell` | argent et objets bougent |
| `center_healed` | `center().heal` | soigne et mémorise le Centre |
| `pc_deposit`, `pc_withdraw` | `center().deposit`, `withdraw` | déplace le Pokémon |
| `quest_started`, `quest_completed` | `quests()` | démarre, récompense et clôt |
| `pokemon_received`, `trade_completed` | cadeaux et échanges | Pokédex |
| `starter_chosen` | `gifts().chooseStarter` | drapeau `has_starter` |
| `map_enter` | tu arrives sur une carte | carte visitée, utile pour Vol |
| `building_enter`, `building_exit`, `fly_to` | bâtiments et Vol | oriente le joueur ; `fly_to` le déplace aussi à destination |
| `game_loaded` | tu charges une partie | si la carte n'existe plus, retour au début |
| `item_found` | tu ramasses un objet par terre | le met dans le sac ou, s'il est plein, dans le PC |
| `badge_earned` | nouveau badge | augmente l'obéissance (le niveau vient du champion d'arène) |
| `pc_opened` | `center().openPc` | ouvre le PC sur la boîte qui a de la place |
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

```cpp
const int handle = game->events().addObserver(
    [](const pokelib::EventNotice& notice, const pokelib::Player& player) {
        if (notice.id == "badge_earned")
            afficherBadge(notice.subject);
        if (notice.id == "map_enter")
            changerMusique(notice.subject);
    });
```

`removeObserver(handle)` la retire. La fonction tourne sur le thread qui a lancé l'événement : avec `battleSessions()`, ceux du combat partent du thread du combat, donc mets les messages en file au lieu de dessiner là.

## Pourquoi mon événement ne part pas ?

Les événements partent des **services**. En appelant les modèles ou les niveaux bas, tu les contournes.

| Si tu appelles | Ne part pas | Appelle plutôt |
|---|---|---|
| `pokemon.evolveTo` | `evolution` | `evolutions().evolve` |
| `pokemon.changeFriendship` | `friendship_changed` | `friendship().change` |
| `player.receivePokemon` | `pokemon_received` | `gifts().give` |
| `player.depositToPc` | `pc_deposit` | `center().deposit` |
| `player.setFlag` | `story_flag_set` | `story().set` |
| `world().move` | `step_taken`, `map_enter` | `exploration().step` |
| `itemService().useFromBag` | `item_used` | `itemService().useOnParty` |
| `battleEngine().run` contre des sauvages | `wild_victory`, `caught`, `fled` | ajoute `exploration().finishWild` |
| `saveService().save` | `game_saved` | `saveService().saveGame` |

Avec `battleSessions()`, le combat tourne sur un autre thread, et donc aussi les événements qui partent pendant le combat.

## Événements sur la carte

Ce sont des événements avec un id à toi, écrit dans le fichier de la carte : un panneau, une rencontre d'histoire, le starter. Vois [Personnages, lieux et histoire](11-places-and-people.md#événements).

## Les deux autres « événements »

| Nom | Ce que c'est | Où |
|---|---|---|
| `BattleEvent` | un message du combat (« a utilisé Flammèche ») à afficher | [Combats](06-battles.md#montrer-les-événements) |
| `IDescriptiveEvent` | une scène à monde figé (introduction, cérémonie) | [Scènes](11-places-and-people.md#scènes-qui-figent-le-monde) |

## Changer le reste

Les événements couvrent les règles. Pour tout le reste :

| Je veux changer | Comment |
|---|---|
| chiffres, espèces, cartes, textes | les [données JSON](09-your-content.md) |
| les choix en combat | ton `IBattleController` |
| l'IA adverse | `battleAis().add`, [ici](06-battles.md#ladversaire--lia) |
| quand une action est permise | une classe à toi [qui enveloppe le service](../reference/00-index.md#lenveloppe) |

Les services ne peuvent pas être remplacés à l'intérieur de la bibliothèque : `createGameContext` les crée lui-même.

Suite : [3. Pokémon](03-pokemon.md)
