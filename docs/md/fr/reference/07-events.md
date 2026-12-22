# 7. Événements

[← Référence](00-index.md)

Il y a trois familles, différentes entre elles.

| Famille | Ce que c'est | Tu l'écris pour |
|---|---|---|
| `IGameEvent` | une règle qui se déclenche à un moment | changer ce qui se passe |
| `BattleEvent` | un message venant du combat | montrer le combat |
| `IDescriptiveEvent` | une scène à monde figé | raconter |

**Dans cette page**

| Entrée | À quoi elle sert |
|---|---|
| [IGameEvent](#igameevent) | La règle d'une action (tu peux la remplacer) |
| [Événements de combat](#événements-de-combat) | `IBattleObserver` les reçoit |
| [Scènes](#scènes) | Vois [IDescriptiveEventService](05-story-places.md#idescriptiveeventservice--descriptiveevents) |

## IGameEvent

Il a deux méthodes : `id()` et `run(context)`. `EventContext` porte `game`, `player`, `subject`, `index` (position dans l'équipe, ou `kNoPartyIndex`) et `amount` (une quantité).

Après chaque exécution, le joueur reçoit le drapeau `event:<id>`.

### Événements standard

Ils sont **tous déjà enregistrés** quand tu crées le contexte. On les change avec `replace` ; `add` ne sert que pour tes propres id.

Remplacer un événement signifie remplacer sa règle. Si tu réécris `shop_bought` et que tu ne retires pas l'argent, l'achat ne coûte rien et ne livre rien.

La classe de chaque événement porte le nom de l'id (`shop_bought` est `ShopBoughtEvent`) et la constante `kId`. On les inclut toutes avec `pokelib/events/StandardEvents.hpp`.

#### Partie et combat

| Id | Quand | `subject` | Ce qu'il fait de base |
|---|---|---|---|
| `new_game` | `newGame` | | équipe, sac, argent, drapeaux et position de `newgame.json` |
| `defeat` | `defeat().resolve` | | retire de l'argent, soigne, déplace |
| `victory` | dresseur battu | id dresseur | évolutions, drapeaux, badge |
| `wild_victory`, `caught`, `fled` | fin de combat sauvage | espèce | évolutions |
| `trainer_challenged` | début du défi | id dresseur | rien |
| `level_up` | gain de niveau (`index`) | espèce | amitié |
| `level_cap_reached` | niveau maximum (`index`) | espèce | rien |
| `move_learn_requested` | capacité en attente en combat | espèce | rien |
| `pokemon_fainted` | un de tes Pokémon est K.O. (`index`) | espèce | amitié -1 |
| `evolution` | après une évolution | nouvelle espèce | note dans le Pokédex |
| `status_applied` | un de tes Pokémon reçoit un statut en combat (`index`) | id du statut | rien |
| `status_cured` | un de tes Pokémon guérit d'un statut en combat (`index`) | id du statut | rien |
| `badge_earned` | nouveau badge (`amount` = niveau) | id badge | **augmente l'obéissance** |

`wild_victory`, `caught` et `fled` partent avec `battleSessions().wild` ou avec `exploration().finishWild`.

#### Monde

| Id | Quand | `subject` | Ce qu'il fait de base |
|---|---|---|---|
| `step_taken` | chaque pas | id carte | pension et œufs |
| `map_enter` | changement de carte | id carte | note la carte comme visitée |
| `map_exit` | changement de carte | id carte | rien |
| `building_enter`, `building_exit` | bâtiment | id bâtiment | tourne le joueur vers le haut ou le bas |
| `talk` | dialogue | clé du texte | rien |
| `item_found` | objet ramassé (`amount`) | id objet | **sac**, ou PC s'il est plein |
| `shiny_found` | sauvage chromatique | espèce | rien |
| `field_move_used` | capacité pour se déplacer | id capacité | rien |
| `fly_to` | Vol | id carte | déplace le joueur à destination et le tourne vers le bas |
| `time_of_day_changed` | changement de plage | id plage | rien |

#### Lieux, collections et histoire

| Id | Quand | `subject` | Ce qu'il fait de base |
|---|---|---|---|
| `shop_bought` | `shops().buy` (`amount`) | id objet | **paie et livre** |
| `shop_sold` | `shops().sell` (`amount`) | id objet | **retire et encaisse** |
| `center_healed` | `center().heal` | id carte | **soigne** et mémorise le Centre |
| `pc_opened` | `center().openPc` | id carte | **ouvre la boîte** avec de la place |
| `pc_deposit` | `center().deposit` (`index`) | espèce | **dépose** |
| `pc_withdraw` | `center().withdraw` (`index` boîte, `amount` case) | espèce | **retire** |
| `quest_started` | `quests().start` | id quête | **démarre** la quête |
| `quest_completed` | `quests().complete` | id quête | **récompenses** et clôture |
| `pokemon_received` | `gifts().give` | espèce | Pokédex |
| `starter_chosen` | `gifts().chooseStarter` | espèce | drapeau `has_starter` |
| `trade_completed` | échange, une fois par joueur | espèce reçue | Pokédex |
| `egg_hatched` | œuf éclos (`index`) | espèce | Pokédex, amitié 120 |
| `item_used` | `useOnParty` | id objet | rien |
| `friendship_changed` | amitié (`index`) | espèce | rien |
| `story_flag_set` | nouveau drapeau | le drapeau | rien |
| `game_won` | Ligue gagnée | `champion` | rien |
| `game_saved` | `saveGame` | id carte | rien |
| `game_loaded` | chargement | | si la carte n'existe pas, te ramène au début |
| `heal_party` | depuis une carte | | soigne l'équipe |
| `hall_of_fame` | depuis une carte | | badge `champion`, 20000, `game_won` |

Les événements « rien » existent pour être remplis par toi (textes, sons, scènes) et on peut les [observer](../guide/02-events.md#observer-les-événements-depuis-le-jeu) sans les remplacer.

### Déclaration

```cpp
inline constexpr std::size_t kNoPartyIndex = static_cast<std::size_t>(-1);

struct EventPayload {
    std::string subject;
    std::size_t index = kNoPartyIndex;
    int amount = 0;
};

struct EventContext {
    IGameContext& game;
    Player& player;
    std::string subject;
    std::size_t index = kNoPartyIndex;
    int amount = 0;
};

class IGameEvent {
public:
    std::string id() const;
    void run(EventContext& context);
};
```

### Exemple

Remplacer de zéro :

```cpp
class SoftDefeat final : public IGameEvent {
public:
    std::string id() const override {
        return DefeatEvent::kId;
    }

    void run(EventContext& context) override {
        context.player.healAll();
    }
};
```

```cpp
game.events().replace(std::make_unique<SoftDefeat>());
```

Garder la règle de base et en ajouter une :

```cpp
class VictoryWithPrize final : public IGameEvent {
public:
    std::string id() const override {
        return VictoryEvent::kId;
    }

    void run(EventContext& context) override {
        standard_.run(context);
        context.player.bag().add("potion", 1);
    }

private:
    VictoryEvent standard_;
};
```

```cpp
game.events().replace(std::make_unique<VictoryWithPrize>());
```

Pour ajouter quelque chose à un événement qui ne fait rien, il suffit de le remplacer :

```cpp
class MapMusic final : public IGameEvent {
public:
    std::string id() const override {
        return MapEnterEvent::kId;
    }

    void run(EventContext& context) override {
        standard_.run(context);
        std::cout << "musique de " << context.subject << "\n";
    }

private:
    MapEnterEvent standard_;
};
```

```cpp
game.events().replace(std::make_unique<MapMusic>());
```

Il y a **un seul événement par id**. Si tu as besoin de deux réactions, mets-les dans la même classe.

### Événements de carte

Ce sont des événements avec un id à toi, écrit dans la carte : ils se déclenchent au pas ou à la touche action. Le texte est la clé `event.<id>`. `events().missing()` liste ceux qu'on a oubliés. Vois le [guide](../guide/11-places-and-people.md#écrire-un-événement).

### Ce que tu peux en faire

Objectifs, musique par carte, statistiques, sauvegarde automatique, règles économiques à toi.

## Événements de combat

`IBattleObserver` les reçoit. `describeBattleEvent(événement, localization)` les transforme en phrases.

| Moment | Clés |
|---|---|
| début et fin | `start_wild`, `start_trainer`, `battle_won`, `battle_lost`, `ran_away`, `cannot_escape`, `money_gained` |
| terrain de jeu | `send_out`, `switch_out`, `fainted`, `form_changed`, `transformed`, `move_copied` |
| capacités | `move_used`, `missed`, `no_effect`, `no_moves_left`, `charging`, `hit_count`, `one_hit_ko` |
| dégâts | `damage`, `critical`, `super_effective`, `not_very_effective`, `drained`, `recoil`, `hurt_itself`, `residual_damage` |
| statuts | `status_inflicted`, `status_failed`, `status_cured`, `asleep`, `woke_up`, `frozen_solid`, `thawed`, `full_paralysis`, `flinched` |
| statuts volatils | `confusion_inflicted`, `confused`, `confusion_ended`, `infatuated`, `in_love`, `immobilized_by_love`, `trapped`, `trap_damage`, `trap_ended` |
| statistiques | `stat_rose`, `stat_rose_sharply`, `stat_fell`, `stat_fell_sharply`, `stat_cant_go_higher`, `stat_cant_go_lower` |
| protections | `protect_up`, `protected`, `protect_failed`, `screen_up`, `screen_ended` |
| météo et terrain | `weather_started`, `weather_ended`, `weather_damage`, `terrain_started`, `terrain_ended`, `terrain_heal`, `terrain_blocked` |
| talents et objets | `ability_activated`, `ability_immune`, `ability_blocked`, `held_item_used`, `held_item_heal`, `held_item_survived`, `held_item_recoil`, `held_item_contact` |
| sac et capture | `item_used`, `foe_item_used`, `hp_restored`, `revived`, `ball_thrown`, `ball_shakes`, `broke_free`, `caught`, `sent_to_pc` |
| croissance | `exp_gained`, `level_up`, `move_learned`, `wants_to_learn` |

Les paramètres les plus courants sont `side`, `slot`, `index`, `species`, `nickname`, `hp`, `maxHp`, `move` et `amount`. Contrôle avec `has` avant de les lire.

**Remplacer :** les phrases se changent dans `locales/`, à l'entrée `battle.<clé>`. Les clés sont fixes.

## Scènes

Vois [IDescriptiveEventService](05-story-places.md#idescriptiveeventservice--descriptiveevents). On les ajoute mais on ne les remplace pas. Il n'y a pas de scènes déjà prêtes.
