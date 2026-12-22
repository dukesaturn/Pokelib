# 6. Modelle

[← Referenz](00-index.md)

Die Modelle sind die Objekte, die dir die Services geben. Sie lassen sich nicht ersetzen: Die Bibliothek erzeugt sie. Um eigene Informationen hinzuzufügen, benutze die Flags, `GameState.set_setting` oder eine eigene Map, die du getrennt hältst.

**Auf dieser Seite**

| Eintrag | Wofür |
|---|---|
| [Pokemon](#pokemon) | Ein lebendiges Pokémon |
| [Trainer, Player, Npc](#trainer-player-npc) | Trainer und Spieler |
| [Bag, PcStorage, DayCare, Pokedex](#bag-pcstorage-daycare-pokedex) | Beutel, PC, Pension und Pokédex |
| [GameState](#gamestate) | Der Spielstand, der gespeichert wird |
| [Spieldaten](#spieldaten) | Sind schreibgeschützt und kommen aus `data` |
| [Welt](#welt) | Position, Richtungen und die Ansicht der Karte |
| [Kampf](#kampf) | Seite 0 bist du, Seite 1 ist der Gegner |
| [Fehler](#fehler) | Indizes außerhalb der Grenzen und negative Mengen lösen die Standard-Exceptions aus |

## Pokemon

Ein lebendiges Pokémon. Wird mit `pokemon_factory` erzeugt.

| Gruppe | Methoden |
|---|---|
| Identität | `species`, `base_species`, `nature`, `nickname`, `set_nickname`, `gender`, `ability_id`, `shiny`, `owner_id`, `original_trainer_id`, `original_trainer_name`, `original_trainer_number` |
| Wachstum | `level`, `max_level`, `experience`, `experience_for_next_level`, `gain_experience` |
| Werte | `stats`, `stat`, `ivs`, `evs`, `ev`, `total_evs`, `add_ev` |
| Gesundheit | `hp`, `max_hp`, `is_fainted`, `take_damage`, `heal`, `revive`, `restore_fully` |
| Status | `status`, `can_have_status`, `set_status`, `clear_status` |
| Attacken | `moves`, `knows_move`, `can_learn_by_machine`, `has_free_move_slot`, `learn_move`, `replace_move`, `can_forget_move`, `use_pp`, `restore_pp`, `raise_max_pp`, `relearnable_moves` |
| ausstehende Attacken | `pending_moves`, `learn_pending_move`, `discard_pending_move` |
| Item und Freundschaft | `held_item_id`, `set_held_item`, `friendship`, `change_friendship` |
| Eier | `is_egg`, `egg_steps`, `step_egg` |
| Entwicklung | `level_evolution`, `item_evolution`, `friendship_evolution`, `trade_evolution`, `evolve_to` |
| Kampf | `transform_into`, `override_move`, `assume_form`, `revert_transform`, `is_transformed`, `is_battle_form` |
| Kopie | `snapshot` |

**Was du damit tun kannst:** Übersichtsbildschirm, Erfahrungsbalken, „will eine Attacke lernen“, Attacken-Erinnerer.

```python
pokemon = player.party_member(0)
pokemon.set_nickname("Flamme")
if pokemon.pending_moves:
    pokemon.learn_pending_move(pokemon.pending_moves[0], 0)
```

Die Methoden des Modells führen keine Events aus. Um zu entwickeln oder die Freundschaft zu ändern, benutze die Services.

## Trainer, Player, Npc

`Trainer` ist die Basis.

| Aller | Methoden |
|---|---|
| Identität | `id`, `gender` |
| Geld und Beutel | `money`, `add_money`, `spend_money`, `bag` |
| Team | `party`, `party_member`, `party_full`, `add_to_party`, `remove_from_party`, `swap_party`, `first_able_index`, `able_count`, `has_able_pokemon`, `heal_all` |

| Nur `Player` | Methoden |
|---|---|
| Name, Trainer-ID und Sammlungen | `name`, `trainer_number`, `set_trainer_number`, `pokedex`, `pc`, `day_care` |
| empfangen | `receive_pokemon`, `deposit_to_pc`, `withdraw_from_pc` |
| Orden und Flags | `add_badge`, `has_badge`, `badges`, `flags`, `has_flag`, `set_flag`, `clear_flag` |
| Position | `location`, `facing`, `front`, `last_center` |
| Gehorsam und PC | `obedience_level`, `pc_items` (Items, die in den PC gelegt wurden) |
| Welt | `visited_maps`, `has_visited`, `mark_visited`, `repel_steps`, `tile_changes`, `change_tile` |

| Nur `Npc` | Methoden |
|---|---|
| Daten | `name_key`, `trainer_class`, `reward`, `ai_id`, `active_per_side`, `dialogue_key` |

```python
player.swap_party(0, 1)
for badge in player.badges:
    print(badge)
```

`set_flag` des Modells prüft den Namen nicht. `story.set` schon.

## Bag, PcStorage, DayCare, Pokedex

| Modell | Methoden |
|---|---|
| `Bag` | `add`, `can_add`, `remove`, `count`, `has`, `empty`, `pocket(kategorie)`, `entries` |
| `PcStorage` | `box_count`, `box_size`, `count`, `count_in_box`, `is_full`, `at`, `deposit`, `deposit_at`, `withdraw` |
| `DayCare` | `pokemon`, `full`, `empty`, `has_egg`, `egg`, `steps` |
| `Pokedex` | `status`, `mark_seen`, `mark_caught`, `seen_count`, `caught_count`, `total_species`, `entries` |

```python
for entry in player.bag.pocket(pokelib.ItemCategory.BALL):
    print(f"{entry.item_id} x{entry.quantity}")
print(f"{player.pokedex.caught_count}/{player.pokedex.total_species}")
```

## GameState

Das ganze Spiel: Es ist das, was gespeichert wird. Er ist ein Container, der den Spieler, die Spielzeit, die Weltzeit und deine Einstellungen zusammenhält, sodass das Speichern nur eine Zeile ist. Er wird mit `new_game` erzeugt. Die vollständige Erklärung steht in [Wie die Bibliothek denkt](../guide/00-concepts.md#gamestate-der-ganze-spielstand).

| Methode | Tut |
|---|---|
| `player` | der Spieler |
| `play_time_seconds`, `add_play_time` | Spielzeit |
| `game_seconds` (assignable) | Spieluhr |
| `setting`, `set_setting`, `clear_setting`, `settings` | deine Daten, Text für Text |

```python
state.set_setting("difficulty", "hard")
difficulty = state.setting("difficulty", "normal")
```

## Spieldaten

Sie sind schreibgeschützt und kommen aus `data`.

| Typ | Enthält |
|---|---|
| `SpeciesData` | Typen, Basiswerte, Fähigkeiten, Attacken nach Level (`learnset`), Attacken per TM/VM (`machine_moves`), Entwicklungen, Formen, Begegnungen, Eier |
| `MoveData` | Typ, Kategorie, Stärke, Genauigkeit, AP, Priorität, Ziel, Effekte |
| `AbilityData` | Effekte |
| `ItemData` | Kategorie, Preis, Effekte, getragenes Item, Angel, Schutz-Item |
| `Nature` | Wert, der steigt und der sinkt |
| `GrowthRate` | Erfahrung pro Level |
| `TypeChart` | Typen und Effektivität |
| `TrainerData` | Team, Beutel, Preisgeld, KI, Dialoge, `obedience_level` (für die, die Orden geben) |
| `ShopData`, `QuestData` | Ware; Bedingungen, Ziele und Belohnungen |
| `GameConfig`, `BattleConfig`, `WorldConfig`, `NewGameConfig` | die numerischen Regeln |

Die Effekte sind verschiedene Klassen, eine pro Typ. Mit `isinstance` findest du heraus, was eine Attacke tut:

```python
for effect in game.data.move("ember").effects:
    if isinstance(effect, pokelib.InflictStatusEffect):
        print(pokelib.status_id(effect.status), f"{effect.chance_percent}%")
```

## Welt

| Typ | Enthält |
|---|---|
| `MapData` | Felder, Gebäude, Ausgänge, Trainer, Events, Personen, Gegenstände |
| `TileData` | Art (`Walkable`, `Blocked`, `Water`, `Air`, `Breakable`), verlangte Attacke, Begegnungen |
| `BuildingData` | Tür, Innenraum, Laden, Dienste, Fassade |
| `Location` | Karte, Position, Gebäude, Rückkehrpunkt |
| `WorldView` | alles, was zum Zeichnen der Szene nötig ist |
| `TileChange` | ein durch Zerschneider oder Zertrümmerer verändertes Feld |

```python
view = game.exploration.view(player)

for y in range(view.height):
    for x in range(view.width):
        print(view.tiles[y * view.width + x], end=" ")
```

## Kampf

| Typ | Enthält |
|---|---|
| `Battle` | der Zustand, schreibgeschützt: `turn`, `trainer(seite)`, `active(seite, platz)`, `stage`, `weather`, `terrain`, `is_trapped`, `log`, `history` |
| `BattleAction` | `fight`, `switch_to`, `use_item`, `throw_ball`, `run`, mit `.from(platz)` und `.at(seite, platz)` |
| `BattleSetup` | gegen wen und unter welchen Bedingungen |
| `BattleEvent` | Schlüssel und Parameter: `key`, `has`, `number`, `text` |
| `BattleHistory` | benutzte Attacken, Einwechslungen, Besiegte |
| `BattleMenu`, `BattlePrompt`, `BattleStep` | was eine Sitzung liefert |

Seite 0 bist du, Seite 1 ist der Gegner.

## Fehler

| Typ | Wann |
|---|---|
| `DataError` | falsches JSON, unbekannte Id |
| `SaveError` | Spielstand nicht lesbar oder nicht schreibbar |
| `WorldError` | Aktion in der Welt nicht möglich |

Indizes außerhalb der Grenzen und negative Mengen lösen die Standard-Exceptions aus.
