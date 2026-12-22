# 8. Sauvegarder et charger

[Italiano](../../../../it/porting/python/guide/08-saving.md) · [English](../../../../en/porting/python/guide/08-saving.md) · [Index](../00-index.md)

## En bref

| Je veux... | J'utilise |
|---|---|
| sauvegarder | `save_service.save_game(state, file)` |
| charger | `save_service.load_state(file)` |
| plusieurs slots | `save_slots("saves").list()` |
| des données à moi | `state.set_setting("cle", "valeur")` |

- **Événements qui partent :** `game_saved`, `game_loaded`
- **Tu peux changer :** où écrire, avec `serialize` ; le format non
- **Tous les détails :** [sauvegardes](../reference/01-context-data.md)

## Une ligne pour sauvegarder, une pour charger

```python
game.save_service.save(state, "sauvegarde.json")
reprise = game.save_service.load_state("sauvegarde.json")
```

Tout est sauvegardé : équipe, PC, sac, argent, badges, Pokédex, pension, position, buissons coupés, drapeaux d'histoire, quêtes, temps de jeu, horloge et réglages. Les PNJ ne servent pas : ils se reconstruisent à partir des données. **Le combat en cours ne se sauvegarde pas** : sauvegarde avant ou après.

L'écriture est atomique : si le courant saute, l'ancien fichier reste intact.

Si tu veux réagir à la sauvegarde (un message, un son), utilise `save_game` : il écrit le même fichier et exécute l'événement `game_saved`.

```python
game.save_service.save_game(state, "sauvegarde.json")
```

`save` et les slots n'exécutent pas l'événement. En chargeant, `game_loaded` part toujours.

## Plusieurs slots

Pour le classique menu « Continuer / Nouvelle partie » :

```python
slot = game.save_slots("sauvegardes")
slot.save("un", state)

for info in slot.list():  # du plus récent
    if not info.valid:
        continue  # info.error dit pourquoi
    print(f"{info.slot} : {info.summary.player_name}, badges {info.summary.badges}")

chargee = slot.load("un")
slot.remove("un")
```

`list()` ne charge pas les parties : il lit seulement le résumé (nom, argent, badges, équipe, capturés, temps, carte). Les noms de slot font 1 à 32 lettres, chiffres, `_` ou `-`.

## Tes réglages

`GameState` a un petit dictionnaire pour ce que tu veux mémoriser :

```python
state.set_setting("vitesse_texte", "haute")
state.setting("vitesse_texte", "normale")  # "normale" s'il n'existe pas
```

## Quand quelque chose tourne mal

```python
try:
    partie = game.save_service.load_state("save.json")
except pokelib.SaveError as erreur:
    print(erreur)    # dit quel champ est faux
```

Le fichier est contrôlé en entier : une sauvegarde trafiquée ou avec des contenus qui n'existent plus est refusée, pas chargée à moitié. Attention si tu **retires** des espèces, capacités ou objets des données après avoir publié le jeu.

Les sauvegardes des versions précédentes du format (de 1 à 5) se lisent encore.

## Sans fichier

Pour le cloud ou une console avec ses propres API, travaille avec des chaînes :

```python
texte = game.save_service.serialize(state)
reprise = game.save_service.deserialize_state(texte)
```

Exemples : `save_service_example`, `save_slots_example`, `game_state_example`.

Suite : [9. Tes contenus](09-your-content.md)
