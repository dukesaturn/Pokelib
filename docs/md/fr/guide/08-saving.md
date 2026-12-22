# 8. Sauvegarder et charger

[Italiano](../../it/guide/08-saving.md) · [English](../../en/guide/08-saving.md) · [Index](../00-index.md)

## En bref

| Je veux... | J'utilise |
|---|---|
| sauvegarder | `saveService().saveGame(state, file)` |
| charger | `saveService().loadState(file)` |
| plusieurs slots | `saveSlots("saves")->list()` |
| des données à moi | `state.setSetting("cle", "valeur")` |

- **Événements qui partent :** `game_saved`, `game_loaded`
- **Tu peux changer :** où écrire, avec `serialize` ; le format non
- **Tous les détails :** [sauvegardes](../reference/01-context-data.md)

## Une ligne pour sauvegarder, une pour charger

```cpp
game->saveService().save(state, "sauvegarde.json");
pokelib::GameState reprise = game->saveService().loadState("sauvegarde.json");
```

Tout est sauvegardé : équipe, PC, sac, argent, badges, Pokédex, pension, position, buissons coupés, drapeaux d'histoire, quêtes, temps de jeu, horloge et réglages. Les PNJ ne servent pas : ils se reconstruisent à partir des données. **Le combat en cours ne se sauvegarde pas** : sauvegarde avant ou après.

L'écriture est atomique : si le courant saute, l'ancien fichier reste intact.

Si tu veux réagir à la sauvegarde (un message, un son), utilise `saveGame` : il écrit le même fichier et exécute l'événement `game_saved`.

```cpp
game->saveService().saveGame(state, "sauvegarde.json");
```

`save` et les slots n'exécutent pas l'événement. En chargeant, `game_loaded` part toujours.

## Plusieurs slots

Pour le classique menu « Continuer / Nouvelle partie » :

```cpp
auto slot = game->saveSlots("sauvegardes");
slot->save("un", state);

for (const pokelib::SaveSlotInfo& info : slot->list()) {   // du plus récent
    if (!info.valid)
        continue;   // info.error dit pourquoi
    std::cout << info.slot << " : " << info.summary.playerName << ", badges "
              << info.summary.badges << '\n';
}

pokelib::GameState chargee = slot->load("un");
slot->remove("un");
```

`list()` ne charge pas les parties : il lit seulement le résumé (nom, argent, badges, équipe, capturés, temps, carte). Les noms de slot font 1 à 32 lettres, chiffres, `_` ou `-`.

## Tes réglages

`GameState` a un petit dictionnaire pour ce que tu veux mémoriser :

```cpp
state.setSetting("vitesse_texte", "haute");
state.setting("vitesse_texte", "normale");   // "normale" s'il n'existe pas
```

## Quand quelque chose tourne mal

```cpp
try {
    auto partie = game->saveService().loadState("sauvegarde.json");
} catch (const pokelib::SaveError& erreur) {
    std::cerr << erreur.what() << '\n';   // dit quel champ est faux
}
```

Le fichier est contrôlé en entier : une sauvegarde trafiquée ou avec des contenus qui n'existent plus est refusée, pas chargée à moitié. Attention si tu **retires** des espèces, capacités ou objets des données après avoir publié le jeu.

Les sauvegardes des versions précédentes du format (de 1 à 5) se lisent encore.

## Sans fichier

Pour le cloud ou une console avec ses propres API, travaille avec des chaînes :

```cpp
const std::string texte = game->saveService().serialize(state);
auto reprise = game->saveService().deserializeState(texte);
```

Exemples : `save_service_example`, `save_slots_example`, `game_state_example`.

Suite : [9. Tes contenus](09-your-content.md)
