# 3. Combat

[← Référence](00-index.md)

Chapitre du guide : [Combats](../guide/06-battles.md). Les objets `Battle` et `BattleAction` sont dans les [modèles](06-models.md#combat).

**Dans cette page**

| Entrée | À quoi elle sert |
|---|---|
| [IBattleEngine : `battleEngine()`](#ibattleengine--battleengine) | Exécute un combat entier |
| [IStatusRegistry : `statusEffects()`](#istatusregistry--statuseffects) | Enregistre les statuts |
| [IStatusEffect](#istatuseffect) | Le comportement d'un statut |
| [IBattleController](#ibattlecontroller) | Les choix du joueur en combat (tu l'écris) |
| [IBattleObserver](#ibattleobserver) | Reçoit ce qui se passe en combat (tu l'écris) |
| [IBattleAI](#ibattleai) | Les choix de l'adversaire |
| [IBattleAIRegistry : `battleAis()`](#ibattleairegistry--battleais) | Enregistre les IA |
| [IBattleSessionService : `battleSessions()`](#ibattlesessionservice--battlesessions) | Combats dans une boucle à images |

## IBattleEngine : `battleEngine()`

`run(setup, controller, observer)` exécute tout le combat et renvoie l'issue : `Won`, `Lost`, `Caught`, `Escaped`. L'observer peut être omis.

### Méthodes

| `BattleSetup` | Fait |
|---|---|
| `againstWild(player, pokemon)` | combat sauvage, aussi avec un vecteur |
| `againstTrainer(player, npc)` | combat avec un dresseur |
| `.withActivePerSide(n)` | doubles, triples... |
| `.withWeather(id)`, `.withTerrain(id)` | météo ou terrain initial |

### Déclaration

```cpp
class IBattleEngine {
public:
    BattleOutcome run(BattleSetup setup, IBattleController& controller,
                      IBattleObserver& observer) const;

    BattleOutcome run(BattleSetup setup, IBattleController& controller) const;
};
```

### Exemple

```cpp
auto automatic = createAiController(game.battleAis().create("smart"));
auto setup = BattleSetup::againstWild(player, game.pokemonFactory().create("zubat", 10))
                 .withActivePerSide(1)
                 .withWeather("rain");
BattleOutcome outcome = game.battleEngine().run(std::move(setup), *automatic);
```

`run` n'exécute pas les événements de fin de combat. Après un combat sauvage, appelle `exploration().finishWild`. Après une défaite, appelle `defeat().resolve`. Pour les dresseurs sur la carte, utilise `trainerEncounters().challenge`, qui s'occupe aussi de la victoire.

### Ce que tu peux en faire

Arènes, combats d'essai, simulations IA contre IA, combats doubles sous la pluie.

### Remplacer

Le moteur non. Tu le changes avec `config/battle.json` (chiffres, météo, terrains), avec capacités, talents et objets en JSON, et avec les IA.

### Utilisé par la bibliothèque dans

Dresseurs sur la carte et sessions de combat.

## IStatusRegistry : `statusEffects()`

Tient le comportement de chaque statut. Les six classes standard sont déjà enregistrées. L'explication, les tableaux et les exemples sont dans [Combats : les statuts](../guide/06-battles.md#les-statuts).

### Méthodes

| Méthode | Fait |
|---|---|
| `add(effet)` | enregistre un comportement ; `std::invalid_argument` si l'id est déjà enregistré ou n'est pas déclaré |
| `replace(effet)` | enregistre ou remplace |
| `has(id)` | y a-t-il un comportement pour cet id ? |
| `effect(statut)` | le comportement d'un statut (un qui ne fait rien s'il manque) |
| `missing()` | les statuts déclarés sans comportement |

### Déclaration

```cpp
class IStatusRegistry {
public:
    void add(std::unique_ptr<IStatusEffect> effect);
    void replace(std::unique_ptr<IStatusEffect> effect);
    bool has(std::string_view id) const;
    const IStatusEffect& effect(const Status& status) const;
    std::vector<std::string> missing() const;
};
```

### Remplacer

`replace`. Les nouveaux statuts se déclarent dans `customStatuses` de `battle.json`.

### Utilisé par la bibliothèque dans

Le moteur de combat, le calcul des dégâts, les objets qui soignent et la sauvegarde (pour reconnaître les id).

## IStatusEffect

Le comportement d'**un** statut. **Tu l'écris** si tu veux un statut nouveau ou différent, puis tu l'enregistres dans `statusEffects()`.

Seul `id()` est obligatoire : chaque autre méthode a un comportement par défaut qui ne change rien.

### Méthodes

| Méthode | Décide |
|---|---|
| `id()` | à quel statut il se réfère |
| `initialCounter` | le compteur initial (par exemple les tours de sommeil) |
| `phase()` | s'il agit avant ou après l'apeurement |
| `beforeAction` | si le Pokémon agit, et s'il guérit |
| `residualDamage` | les dégâts en fin de tour |
| `modifySpeed`, `physicalAttackMultiplier` | les modificateurs des statistiques |
| `catchBonus` | combien il aide la capture |
| `curedBy(soin)` | si un certain soin l'enlève |

Les exemples complets sont dans [Combats : les statuts](../guide/06-battles.md#les-statuts).

### Déclaration

```cpp
enum class StatusPhase { BeforeFlinch, AfterFlinch };

struct StatusTurn {
    bool acts = true;
    bool cure = false;
    std::string event;
};

class IStatusEffect {
public:
    std::string id() const;

    int initialCounter(IRandom&, const BattleConfig&) const;
    StatusPhase phase() const;
    StatusTurn beforeAction(int&, IRandom&, const BattleConfig&) const;
    int residualDamage(int&, int, const BattleConfig&) const;
    int modifySpeed(int speed) const;
    double physicalAttackMultiplier(const BattleConfig&) const;
    double catchBonus(const BattleConfig& config) const;
    bool curedBy(const Status& cure) const;
};
```

## IBattleController

Décide ce que fait le joueur. **Tu l'écris.**

### Méthodes

| Méthode | Quand |
|---|---|
| `chooseAction(battle)` | à chaque tour, une fois par place active (`battle.actingSlot()`) |
| `chooseSwitch(battle)` | quand tu dois envoyer un autre Pokémon |

Si l'action n'est pas valide, elle est redemandée. Après 8 tentatives ratées de suite, le moteur lève une erreur.

### Déclaration

```cpp
class IBattleController {
public:
    BattleAction chooseAction(const Battle& battle);
    std::size_t chooseSwitch(const Battle& battle);
};

std::unique_ptr<IBattleController> createAiController(std::unique_ptr<IBattleAI> ai);
```

### Ce que tu peux en faire

Menus, commandes par réseau, replays, joueur automatique dans les tests.

### Remplacer

C'est fait pour ça. `createAiController(ia)` transforme une IA en controller.

## IBattleObserver

`onEvent(event)` reçoit tout ce qui se passe. **Tu l'écris.**

### Déclaration

```cpp
class IBattleObserver {
public:
    void onEvent(const BattleEvent& event);
};
```

### Exemple

```cpp
class Sounds final : public IBattleObserver {
public:
    void onEvent(const BattleEvent& event) override {
        if (event.key() == "critical")
            std::cout << "BAM\n";
    }
};
```

### Ce que tu peux en faire

Texte, animations, sons, log, statistiques. La liste des clés est dans [événements de combat](07-events.md#événements-de-combat).

## IBattleAI

Décide pour l'adversaire.

### Méthodes

| Méthode | Fait |
|---|---|
| `chooseAction(battle, côté, place)` | la capacité |
| `chooseSwitch(battle, côté)` | le remplaçant |

`random`, `greedy` et `smart` sont incluses.

### Déclaration

```cpp
class IBattleAI {
public:
    BattleAction chooseAction(const Battle& battle, std::size_t side, std::size_t slot);
    std::size_t chooseSwitch(const Battle& battle, std::size_t side);
};
```

## IBattleAIRegistry : `battleAis()`

### Méthodes

| Méthode | Fait |
|---|---|
| `add(id, fabrique)` | enregistre, et **remplace** si l'id existe |
| `has(id)`, `ids()` | pour savoir ce qu'il y a |
| `create(id)` | une nouvelle IA |

### Déclaration

```cpp
using BattleAiFactory =
    std::function<std::unique_ptr<IBattleAI>(const IDataRepository&, IRandom&)>;

class IBattleAIRegistry {
public:
    void add(std::string id, BattleAiFactory factory);
    bool has(std::string_view id) const;
    std::vector<std::string> ids() const;
    std::unique_ptr<IBattleAI> create(std::string_view id) const;
};
```

### Remplacer

**Remplacer une IA :** écris la classe et enregistre-la. Un dresseur l'utilise avec `"ai": "first_move"` dans son JSON. Si tu enregistres `"smart"`, tu changes l'IA de tous ceux qui l'utilisent.

```cpp
class FirstMoveAi final : public IBattleAI {
public:
    BattleAction chooseAction(const Battle& battle, std::size_t side,
                              std::size_t slot) override {
        const auto& moves = battle.active(side, slot).moves();
        for (std::size_t i = 0; i < moves.size(); ++i)
            if (moves[i].pp > 0)
                return BattleAction::fight(i);
        return BattleAction::fight(0);
    }

    std::size_t chooseSwitch(const Battle& battle, std::size_t side) override {
        return *battle.trainer(side).firstAbleIndex();
    }
};
```

```cpp
game.battleAis().add("first_move", [](const IDataRepository&, IRandom&) {
    return std::make_unique<FirstMoveAi>();
});
```

Enregistre-la tout de suite après `createGameContext()`.

## IBattleSessionService : `battleSessions()`

Sert quand ton jeu a une boucle à images et ne peut pas rester figé dans `run`.

### Méthodes

| Méthode | Fait |
|---|---|
| `wild(player, pokemon)` | combat sauvage, avec événements de fin de combat |
| `trainer(player, id)` | dresseur sur la carte, avec `victory` |
| `start(player, adversaires, fight)` | un combat que tu construis toi-même |
| `menu(battle, place, forcé)` | les choix licites, utile aussi dans ton controller |

La `IBattleSession` a deux méthodes : `poll()` et `answer(action)`. `poll` renvoie `BattleStep` (une phrase et un changement à animer), `BattlePrompt` (c'est à toi) ou `BattleFinished`.

### Déclaration

```cpp
class IBattleSessionService {
public:
    std::unique_ptr<IBattleSession>
    start(const Player& player, const std::vector<Pokemon>& foes, BattleFight fight) const;
    std::unique_ptr<IBattleSession> wild(Player& player, std::vector<Pokemon> wild) const;
    std::unique_ptr<IBattleSession> trainer(Player& player, std::string trainerId) const;

    BattleMenu menu(const Battle& battle, std::size_t slot, bool forcedSwitch) const;
};
```

### Exemple

```cpp
auto session = game.battleSessions().wild(player, {game.pokemonFactory().create("pidgey", 4)});
bool over = false;
while (!over) {
    auto update = session->poll();
    if (!update)
        continue;
    if (const auto* step = std::get_if<BattleStep>(&*update))
        std::cout << step->message << "\n";
    if (std::holds_alternative<BattlePrompt>(*update))
        session->answer(BattleAction::run());
    over = std::holds_alternative<BattleFinished>(*update);
}
```

Le combat tourne sur un autre thread. Tes événements exécutés pendant le combat tournent eux aussi là. Tant que la session est ouverte, ne modifie pas le joueur depuis ton thread, sauf pour répondre. Détruire la session interrompt le combat.

### Remplacer

Avec `start` tu passes ta propre fonction de combat, par exemple pour ajouter la météo :

```cpp
std::vector<Pokemon> foes{game.pokemonFactory().create("geodude", 12)};
auto rainy = game.battleSessions().start(
    player, foes,
    [&game, &player, foes](IBattleController& controller, IBattleObserver& observer) {
        return game.battleEngine().run(
            BattleSetup::againstWild(player, foes).withWeather("rain"), controller, observer);
    });
```

### Utilisé par la bibliothèque dans

Personne. Une enveloppe suffit.
