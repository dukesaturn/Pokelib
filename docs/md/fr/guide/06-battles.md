# 6. Combats

[Italiano](../../it/guide/06-battles.md) · [English](../../en/guide/06-battles.md) · [Index](../00-index.md)

La boucle du combat est déjà écrite. Tu réponds à deux questions : **que fait le joueur ?** et **comment je montre ce qui se passe ?**

```mermaid
sequenceDiagram
    participant G as Ton jeu
    participant M as Moteur de combat
    G->>M: run(setup, controller, observer)
    loop chaque tour
        M->>G: chooseAction (controller)
        M->>G: onEvent, onEvent... (observer)
    end
    M-->>G: issue : gagné, perdu, capturé, fui
```

## En bref

| Je veux... | J'utilise |
|---|---|
| combat depuis le terminal ou test | `battleEngine().run(setup, controller, observer)` |
| combat dans un jeu à images | `battleSessions().wild(player, sauvages)` |
| dresseur sur la carte | `trainerEncounters().challenge(player, id, controller, observer)` |
| un joueur automatique | `createAiController(battleAis().create("smart"))` |

- **Événements qui partent :** `level_up`, `pokemon_fainted`, `move_learn_requested` ; à la fin `victory`, `wild_victory`, `caught` ou `fled`
- **Tu peux changer :** controller, observer et IA avec des classes à toi ; chiffres et météo dans `battle.json`
- **Tous les détails :** [combat](../reference/03-battle.md)

## Le combat le plus simple

Les décisions sont dans le **controller**, la présentation dans l'**observer** :

```cpp
#include <iostream>
#include "pokelib/Services.hpp"
using namespace pokelib;

struct PremiereCapacite : IBattleController {
    BattleAction chooseAction(const Battle&) override {
        return BattleAction::fight(0);
    }

    std::size_t chooseSwitch(const Battle& b) override {
        return *b.trainer(0).firstAbleIndex();
    }
};

struct Affiche : IBattleObserver {
    const ILocalizationService& texte;

    explicit Affiche(const ILocalizationService& t) : texte(t) {}

    void onEvent(const BattleEvent& e) override {
        std::cout << describeBattleEvent(e, texte) << '\n';
    }
};

int main() {
    auto game = createGameContext();
    GameState state = game->newGame("player", "Rouge");
    state.player().receivePokemon(game->pokemonFactory().create("charmander", 8));

    PremiereCapacite controller;
    Affiche observer(game->localization());
    const BattleOutcome issue = game->battleEngine().run(
        BattleSetup::againstWild(state.player(), game->pokemonFactory().create("pidgey", 4)),
        controller, observer);

    game->defeat().resolve(state.player(), issue);   // si tu as perdu, applique les conséquences
}
```

C'est le contrôle le plus bas : `run` exécute le combat et c'est tout. Après un combat sauvage, appelle `finishWild`, qui déclenche `wild_victory`, `caught` ou `fled` (et donc les évolutions) :

```cpp
const std::vector<pokelib::Pokemon> ennemis{game->pokemonFactory().create("pidgey", 4)};
const auto resultat = game->battleEngine().run(
    pokelib::BattleSetup::againstWild(player, ennemis), controller, observer);
game->exploration().finishWild(player, resultat, ennemis);
game->defeat().resolve(player, resultat);
```

`battleSessions().wild` le fait déjà tout seul.

Contre un dresseur, seule la préparation change :

```cpp
pokelib::Npc rival = game->trainerFactory().createNpc("rival_blue");
game->battleEngine().run(pokelib::BattleSetup::againstTrainer(player, rival), controller,
                         observer);
```

(Pour les dresseurs sur la carte il est plus commode d'utiliser [`challenge`](11-places-and-people.md#dresseurs-sur-la-carte), qui enregistre aussi la victoire.)

## Les actions du joueur

| Action | Ce qu'elle fait | Notes |
|---|---|---|
| `BattleAction::fight(case)` | utilise une capacité | il faut au moins 1 PP |
| `BattleAction::switchTo(place)` | change de Pokémon | pas s'il est piégé |
| `BattleAction::useItem(id, place)` | utilise un objet | sur un membre de l'équipe |
| `BattleAction::throwBall(id)` | lance une Ball | seulement les sauvages |
| `BattleAction::run()` | fuit | seulement les sauvages |

Quand tous les PP sont épuisés, le Pokémon utilise tout seul Lutte.

Une action impossible ne fait pas perdre le tour : le moteur la redemande. Après 8 mauvaises réponses de suite il lève `std::runtime_error`, donc contrôle bien le menu.

## Ce que le controller peut lire

```cpp
battle.active(0);                              // ton Pokémon sur le terrain
battle.active(1);                              // l'adversaire
battle.stage(0, pokelib::StageStat::Attack);   // améliorations
battle.weather();
battle.terrain();
battle.turn();
battle.kind();                 // sauvage ou dresseur
battle.history().lastMove();   // ce qui s'est passé avant
```

Le côté 0 est le joueur, le côté 1 l'adversaire.

## Montrer les événements

Tout ce qui arrive parvient sous forme de `BattleEvent` : une clé plus des paramètres. Pour un texte prêt, il y a `describeBattleEvent`. Pour les animations, tu regardes la clé :

```cpp
void animer(const pokelib::BattleEvent& e) {
    if (e.key() == "damage") {
        const int cote = e.number("side");
        const int pv = e.number("hp");
        const int maximum = e.number("maxHp");
        // fais descendre la barre
    }
}
```

Les clés les plus utiles : `send_out`, `switch_out`, `move_used`, `missed`, `damage`, `critical`, `super_effective`, `fainted`, `status_inflicted`, `stat_rose`, `stat_fell`, `ball_thrown`, `ball_shakes`, `caught`, `exp_gained`, `level_up`, `wants_to_learn`, `money_gained`, `battle_won`, `battle_lost`. La liste complète, ce sont les entrées `battle.*` de `data/locales/it.json`.

## Combats dans un jeu à images

`run` ne revient pas tant que le combat n'est pas fini : parfait depuis un terminal, gênant si tu dois dessiner 60 fois par seconde. Utilise une **session** : le combat tourne de son côté et tu l'interroges à chaque image.

```cpp
// ou wild(player, sauvages)
auto session = game->battleSessions().trainer(player, "youngster_joey");

// dans ta boucle de dessin :
if (auto nouveaute = session->poll()) {
    if (auto* etape = std::get_if<pokelib::BattleStep>(&*nouveaute)) {
        // etape->message : la phrase
        // etape->change : quoi animer (entre, sort, perd des PV, K.O., attaque)
    } else if (auto* choix = std::get_if<pokelib::BattlePrompt>(&*nouveaute)) {
        // choix->menu : capacités, réservistes, objets, si on peut fuir
        // choix->fighters : qui est sur le terrain
        session->answer(pokelib::BattleAction::fight(0));   // quand le joueur a choisi
    } else if (auto* fin = std::get_if<pokelib::BattleFinished>(&*nouveaute)) {
        // fin->outcome ; fin->error si quelque chose s'est mal passé
    }
}
```

- `poll()` n'attend jamais : il renvoie la prochaine nouveauté, ou rien.
- Le menu est déjà prêt : noms traduits, seulement les objets qui ont du sens, seulement les changements possibles.
- Tant que le combat est en cours, **ne modifie pas le joueur** : le moteur est en train d'y travailler. Attends `BattleFinished`.
- Détruire la session interrompt le combat.

## L'adversaire : l'IA

Chaque dresseur choisit la sienne dans le fichier (`"ai": "smart"`).

| Id | Comment elle joue |
|---|---|
| `random` | au hasard (les sauvages) |
| `greedy` | la capacité qui fait le plus de dégâts |
| `smart` | comme `greedy`, mais change de Pokémon et utilise les soins |

Tu veux la tienne ? Implémente `IBattleAI` et enregistre-la au démarrage :

```cpp
struct Tetue : pokelib::IBattleAI {
    pokelib::BattleAction chooseAction(const pokelib::Battle&, std::size_t,
                                       std::size_t) override {
        return pokelib::BattleAction::fight(0);
    }

    std::size_t chooseSwitch(const pokelib::Battle& b, std::size_t cote) override {
        return *b.trainer(cote).firstAbleIndex();
    }
};

game->battleAis().add("tetue", [](const pokelib::IDataRepository&, pokelib::IRandom&) {
    return std::make_unique<Tetue>();
});
```

Une IA peut aussi jouer **à la place du joueur** (démo, tests, combats automatiques) :

```cpp
auto pilote = pokelib::createAiController(game->battleAis().create("greedy"));
game->battleEngine().run(pokelib::BattleSetup::againstWild(player, sauvage), *pilote);
```

## Combats en double et au-delà

Combien de Pokémon par côté est une donnée : dans `config/battle.json`, dans le fichier du dresseur, ou pour le combat en question.

```cpp
game->battleEngine().run(
    pokelib::BattleSetup::againstTrainer(player, rival).withActivePerSide(2), controller,
    observer);
```

- `chooseAction` est appelée une fois pour chacun de tes Pokémon sur le terrain ; `battle.actingSlot()` dit lequel.
- La cible se choisit ainsi : `BattleAction::fight(0).at(1, 1)` (côté 1, place 1).
- Certaines capacités touchent tout le monde, et font moins de dégâts à chacun.
- Pour un combat double entre sauvages, passe un `std::vector<Pokemon>` à `againstWild`.

## Les statuts

Brûlure, gel, paralysie, poison, poison grave et sommeil sont des **comportements en code**, un par classe, enregistrés par id. À chaque tour, le moteur demande au statut que le Pokémon porte ce qu'il faut faire.

```mermaid
flowchart TD
    turno["Début du tour d'un Pokémon"] --> early{"Statut de la phase<br/>BeforeFlinch ?"}
    early -- "oui (sommeil, gel)" --> a1["beforeAction : peut-il agir ?"]
    early -- non --> flinch
    a1 -- oui --> flinch["Apeurement"]
    a1 -- non --> fine["Saute le tour"]
    flinch --> late{"Statut de la phase<br/>AfterFlinch ?"}
    late -- "oui (paralysie)" --> a2["beforeAction : peut-il agir ?"]
    a2 -- oui --> mossa["Utilise la capacité"]
    a2 -- non --> fine
    late -- non --> mossa
    mossa --> res["En fin de tour : residualDamage"]
```

Les six classes standard sont dans `include/pokelib/status/` (`BurnStatusEffect`, `FreezeStatusEffect`, `ParalysisStatusEffect`, `PoisonStatusEffect`, `BadPoisonStatusEffect`, `SleepStatusEffect`) et s'enregistrent toutes seules. **Les chiffres** (pourcentages, durées, fractions de dégâts) restent dans le JSON : ce sont ceux de `battle.json`, et la classe les lit de là.

Un comportement (`IStatusEffect`) peut définir, tous facultatifs :

| Méthode | Quand le moteur l'appelle | Base |
|---|---|---|
| `initialCounter(random, config)` | quand le statut est appliqué : durée ou compteur initial | 0 |
| `phase()` | si le contrôle de début de tour passe avant ou après l'apeurement | `AfterFlinch` |
| `beforeAction(counter, random, config)` | en début de tour : renvoie `StatusTurn{acts, cure, event}` : peut agir, doit être soigné, quel message montrer | agit |
| `residualDamage(counter, maxHp, config)` | en fin de tour : les PV à retirer (0 = rien) | 0 |
| `modifySpeed(speed)` | quand on calcule l'ordre des tours | inchangée |
| `physicalAttackMultiplier(config)` | quand un physique attaque | 1 |
| `catchBonus(config)` | quand tu lances une Poké Ball | `catchOtherStatusBonus` |
| `curedBy(statut)` | quand un objet soigne : l'Antidote soigne aussi le poison grave | ne soigne que le sien |

### Remplacer un statut standard

```cpp
#include "pokelib/status/StandardStatuses.hpp"

class BrulureLourde final : public pokelib::IStatusEffect {
public:
    std::string id() const override {
        return pokelib::BurnStatusEffect::kId;
    }

    double physicalAttackMultiplier(const pokelib::BattleConfig&) const override {
        return 0.25;
    }

    int residualDamage(int&, int maxHp, const pokelib::BattleConfig&) const override {
        return std::max(1, maxHp / 4);
    }
};

game->statusEffects().replace(std::make_unique<BrulureLourde>());
```

Désormais la brûlure retire un quart des PV et ramène l'attaque physique à 25 %. Si tu veux garder la règle de base et ajouter quelque chose, garde une `BurnStatusEffect` dans ta classe et appelle-la, comme pour les événements.

### Ajouter un nouveau statut

Il faut trois choses : **déclarer l'id** dans les données, **écrire le comportement** et **l'utiliser**.

1. Dans `config/battle.json`, la liste `"customStatuses": ["drowsy"]`. Les id ne peuvent pas être vides, répétés ou égaux à un standard. Ajoute aussi le texte `status.drowsy` dans les langues, pour le voir dans les écrans.
2. Écris la classe et enregistre-la. L'id doit avoir été déclaré, sinon `add` lève `std::invalid_argument` :

```cpp
class Somnolence final : public pokelib::IStatusEffect {
public:
    std::string id() const override {
        return "drowsy";
    }

    pokelib::StatusPhase phase() const override {
        return pokelib::StatusPhase::BeforeFlinch;
    }

    pokelib::StatusTurn beforeAction(int&, pokelib::IRandom& random,
                                     const pokelib::BattleConfig&) const override {
        if (random.chance(50))
            return {false, false, "dozing"};
        return {};
    }

    int modifySpeed(int speed) const override {
        return speed * 3 / 4;
    }
};

game->statusEffects().add(std::make_unique<Somnolence>());
```

3. Dans une capacité, un objet ou un talent, utilise `"status": "drowsy"` comme pour les standard.

`dozing` est la clé de l'événement de combat qui apparaît quand le Pokémon saute son tour : ton interface peut l'afficher (la liste de celles de série est dans [Montrer les événements](#montrer-les-événements)).

Si tu déclares un statut et oublies d'en enregistrer le comportement, **il ne se passe rien de grave** : le statut s'applique, se sauvegarde et se charge, mais ne fait rien. `game->statusEffects().missing()` te liste ceux sans comportement : contrôle-le au démarrage.

La sauvegarde se souvient du statut sous forme de texte, donc les nouveaux statuts se sauvegardent et se chargent tout seuls. Rappelle-toi cependant qu'une sauvegarde contenant `drowsy` est **refusée** si tu retires ensuite `drowsy` de `customStatuses`.

Depuis le jeu tu peux écouter `status_applied` et `status_cured` (événements vides, voir [Événements](02-events.md#observer-les-événements-depuis-le-jeu)) : le `subject` est l'id du statut et `index` le Pokémon dans l'équipe. Ils ne partent que pour **tes** Pokémon, sur le thread du combat.

Exemple complet : `status_effects_example`.

## Météo et terrains

Un combat peut commencer avec une atmosphère, par exemple dans un désert :

```cpp
auto setup = pokelib::BattleSetup::againstWild(player, sauvage)
                 .withWeather("sandstorm")   // rain, sun, sandstorm, hail
                 .withTerrain("grassy");     // grassy, electric, misty
```

Pendant le combat, ce sont les capacités qui les changent. Tu peux en inventer de nouveaux dans les données.

## Ce que gère le moteur

Priorité et vitesse, coups critiques, types, statuts, améliorations, météo, terrains, talents, objets tenus, capacités à plusieurs coups, en deux tours, qui piègent, confusion, attraction, protection, écrans, Morphing, Copie, Copie-Conforme, formes en combat, capture, fuite, expérience, points de base et gain d'argent.

Ce que `run` **ne** fait **pas** tout seul : les événements de fin de combat (`finishWild` pour les sauvages, `challenge` pour les dresseurs) et les conséquences de la défaite ([`defeat()`](10-world.md#défaite)).

Exemples : `battle_engine_example`, `battle_session_example`, `battle_mechanics_example`.

Suite : [7. Texte et hasard](07-text-and-random.md)
